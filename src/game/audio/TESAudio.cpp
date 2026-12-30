// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "BSSimpleList.h"
#include <stdint.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "NiPoint3.h"
#include <type_traits>
#include "BSPointerHandle.h"
#include <stdarg.h>
#include "shared/ArrayCount.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/Counts.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashMapEntry.h"
#include "shared/ManagedObject.h"
#include "shared/Member8_Object.h"
#include "shared/OwnedObject.h"
#include "shared/PointerEntry.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefCounted.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/Visitor.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSIMusicType.h"
#include "BSFixedString.h"
#include "shared/HashTable.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "BSScrapArray.h"
#include "fields/TESForm.h"
#include "types/BGSSoundCategorySnapshot.h"
#include "types/BGSScene.h"
#include "types/BSSoundCategoryHandle.h"
#include "types/BGSAudioEffectChain.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSSoundCategory.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BGSLocation.h"
#include "AIProcess.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/TESPackage.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/BGSDialogueBranch.h"
#include "types/CastPowerItem.h"
#include "types/TESRace.h"
#include "types/Perks.h"
#include "types/BipedAnim.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSIReverbType.h"
#include "types/BGSReverbParameters.h"
#include "types/BSAudioManager.h"
#include "types/TESFullName.h"
#include "types/TESLoadGameEvent.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESTopic.h"
#include "types/BGSSoundKeywordMapping.h"
#include "types/BGSActorCellEvent.h"
#include "enums/BSContainer.h"

// @f4 0x140c8bdf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESAudio_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TESAudio_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESAudio_lambda_3917b636_operator_call

// @f4 0x140c8be40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESAudio_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESAudio_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESAudio_lambda_4b841932_operator_call

// @f4 0x140c8c190  game/audio/TESAudio.cpp:2216
namespace ns_TESAudio_CategorizeVoice {
// Builds a named entry for a form and adds it to the global entry list.

class TESFileArray;
struct TESForm {
    void* vtable;      // 00
    TESFileArray* SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;   // 14
    uint16_t sInGameFormFlags;
    uint8_t formType;  // 1A
};

class TESBoundObject;
class BGSInventoryList;
class MovementControllerNPC;
struct Actor : TESForm {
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
    ExtraDataList* spExtraList_pPtr;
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
    void* pSinksA_pBuffer;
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
    void* pPendingUnregistersA_pBuffer;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* pPendingRegistersA_pBuffer;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController_pPtr;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* unk340;
    void* unk348;
    void* AVStorage_ModifiersA_pBuffer;
    void* unk358;
    void* unk360;
    void* unk368;
    BGSDialogueBranch* pExclusiveBranch;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped_pPtr;
    void* unk430;
    void* unk438;
    uint32_t actorFlags;  // 440
};

struct NameSource {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* name;  // 30
};

struct BSSoundHandle {
    const char* text;  // 00
};

// A ref-counted list entry (count at +0).
struct ListEntry {
    long refCount;
};

extern TESForm* TESObjectREFR_pPlayerRefr;
extern uint8_t TESAudio_DuckingMgmt_DuckingLock;
extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern const char NonHighlightSpeech[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern BSSpinLock TESAudio_VoiceCategoryMgmt_SpeechLock;
extern BSTArrayHeapAllocator TESAudio_VoiceCategoryMgmt_SpeakingA;
extern BSTArrayBase TESAudio_VoiceCategoryMgmt_SpeakingA_iSize;

NameSource* BGSAudio_QPlayerVoiceSoundCategory();
NameSource* BGSAudio_QDialogVoiceSoundCategory();
void BSSoundHandle_SetSoundCategory(BSSoundHandle* dst, const void* src, uint32_t maxLength);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int mode, bool flag);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
ListEntry* TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor(void* mem, TESForm* form, const char* name, void* arg3, void* arg4, void* arg5);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

void TESAudio_CategorizeVoice(TESForm* arSpeaker, BSSoundHandle* arVoiceHandle, void* apScene, void* apTopic, void* apOutputModel)
{
    if (arSpeaker == TESObjectREFR_pPlayerRefr) {
        NameSource* source = BGSAudio_QPlayerVoiceSoundCategory();
        BSSoundHandle_SetSoundCategory(arVoiceHandle, source ? &source->name : 0, 1000);
        BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
        if (TESAudio_DuckingMgmt_DialogueMenuDuckingQueued) {
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = false;
            TESAudio_DuckingMgmt_AddRemoveCategoryDucking(2, true);
        }
        BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
    } else {
        Actor* actor = arSpeaker->formType == 0x41 ? static_cast<Actor*>(arSpeaker) : 0;
        if (actor && (bool)((actor->actorFlags >> 3) & 1)) {
            NameSource* source = BGSAudio_QDialogVoiceSoundCategory();
            BSSoundHandle_SetSoundCategory(arVoiceHandle, source ? &source->name : 0, 1000);
        } else {
            BSSoundHandle_SetSoundCategory(arVoiceHandle, NonHighlightSpeech, 1000);
        }
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    ListEntry* entry;
    if (mem) {
        entry = TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor(mem, arSpeaker, arVoiceHandle->text, apScene, apTopic, apOutputModel);
        if (entry)
            _InterlockedIncrement(&entry->refCount);
    } else {
        entry = 0;
    }
    BSSpinLock_Lock(&TESAudio_VoiceCategoryMgmt_SpeechLock, 0);
    {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
    uint32_t index = TESAudio_VoiceCategoryMgmt_SpeakingA_iSize.AddUninitialized(functor, TESAudio_VoiceCategoryMgmt_SpeakingA.capacity, 8);
    if (index != 0xffffffff) {
        ListEntry** slot = static_cast<ListEntry**>(TESAudio_VoiceCategoryMgmt_SpeakingA.data) + index;
        if (slot) {
            *slot = entry;
            if (entry)
                _InterlockedIncrement(&entry->refCount);
        }
    }
    }
    TESAudio_VoiceCategoryMgmt_SpeechLock.Unlock();
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    }
}
}   // namespace ns_TESAudio_CategorizeVoice

// @f4 0x140c8c570  game/audio/TESAudio.cpp:1066
namespace ns_TESAudio_DoUpdates {
void BGSAnimSoundStateManager_Update();
void BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds();
void RefrAudioUtils_UpdateRefrLoopingSounds();
void TESAudio_UpdateVoiceCategories();
void TESAudio_UpdateTimeSensitiveAudio();
void TESAudio_UpdateRegionSounds();
void TESAudio_UpdateCategoryDucking();
void TESAudio_UpdateRepeaterRefs();
void TESAudio_UpdateActiveSnapshot();
void RadioManager_Update();
void BGSAcousticSpaceListener_Update();

void TESAudio_DoUpdates()
{
    TESAudio_UpdateTimeSensitiveAudio();
    TESAudio_UpdateVoiceCategories();
    TESAudio_UpdateRegionSounds();
    RadioManager_Update();
    TESAudio_UpdateActiveSnapshot();
    TESAudio_UpdateCategoryDucking();
    BGSAcousticSpaceListener_Update();
    TESAudio_UpdateRepeaterRefs();
    RefrAudioUtils_UpdateRefrLoopingSounds();
    BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds();
    BGSAnimSoundStateManager_Update();
}
}   // namespace ns_TESAudio_DoUpdates

// @f4 0x140c8cff0  game/audio/TESAudio.cpp:1051
namespace ns_TESAudio_SoundDistanceTest {
// addr: 0x140c8cff0
// src: PC_PDB_2019 0x140c8cff0
// src: public symbol name, PC_PDB_2019 0x140c8cff0

struct __declspec(align(16)) NiPoint3
{
    float x;
    float y;
    float z;
};


struct TESObjectREFR
{
    uint8_t aucForm[0xd0];
    NiPoint3 location;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

bool BGSSoundDescriptorForm_GetIsLoop(BGSSoundDescriptorForm const& arSound, TESObjectREFR const& arRef);
bool TESObjectREFR_IsCellAttached(TESObjectREFR const& arRef);
void* BSAudioManager_QInstance();
NiPoint3* BSAudioManager_GetListenerPosition(void* apAudioManager);
float BGSSoundDescriptorForm_GetMaxAudibleDistance(BGSSoundDescriptorForm const* apSound);

bool TESAudio_SoundDistanceTest(BGSSoundDescriptorForm const& arSound, TESObjectREFR const& arRef,
                   NiPoint3 const* apOverrideLoc)
{
    if (&arRef == TESObjectREFR_pPlayerRefr || BGSSoundDescriptorForm_GetIsLoop(arSound, arRef))
        return true;

    if (TESObjectREFR_IsCellAttached(arRef))
    {
        const NiPoint3& rSourceLoc = apOverrideLoc ? *apOverrideLoc : arRef.location;
        NiPoint3 soundLoc;
        soundLoc.x = rSourceLoc.x;
        soundLoc.y = rSourceLoc.y;
        soundLoc.z = rSourceLoc.z;
        NiPoint3 const& rListen = *BSAudioManager_GetListenerPosition(BSAudioManager_QInstance());
        NiPoint3 listenLoc;
        listenLoc.x = rListen.x;
        listenLoc.y = rListen.y;
        listenLoc.z = rListen.z;
        float fDistance = BGSSoundDescriptorForm_GetMaxAudibleDistance(&arSound);

        __m128 vOffset = _mm_sub_ps(_mm_load_ps(&soundLoc.x), _mm_load_ps(&listenLoc.x));
        __m128 vAbsOffset = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), vOffset), vOffset);

        return (_mm_movemask_ps(_mm_cmple_ps(vAbsOffset, _mm_set1_ps(fDistance))) & 7) == 7 ? true : false;
    }

    return false;
}
}   // namespace ns_TESAudio_SoundDistanceTest

// @f4 0x140c8d100  game/audio/TESAudio.cpp:963
namespace BSResource {
class IEntryDB
{
public:
    bool LoadIfSameOrBetter(unsigned int priority, bool wait);
};
}
extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;     // entry database served while the audio system waits

// Callback given to BSAudioManager::Initialize.
void TESAudio_AudioThreadPostProc()
{
    BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->LoadIfSameOrBetter(1, true);
}

// @f4 0x140c8d120  game/audio/TESAudio.cpp:1352
namespace ns_TESAudio_HandleParentedSoundMarkers {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : raw(aRhs.raw) {}
    bool operator==(const BSPointerHandle& aRhs) const { return raw.iHandle == aRhs.raw.iHandle; }
    bool operator!=(const BSPointerHandle& aRhs) const { return raw.iHandle != aRhs.raw.iHandle; }

    Handle raw;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<TESObjectREFR> GetAcousticParent() const;
};

namespace TESAudio {
    bool HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach);
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the null handle
extern BSPointerHandle<TESObjectREFR> hCurrentSpaceRef;   // hCurrentSpaceRef
extern BSSpinLock SpaceLock;                       // SpaceLock

void RegisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // RegisterAcousticChildMarker
void UnregisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // UnregisterAcousticChildMarker

// src: PC_PDB_2019 0x140c8d120
bool TESAudio::HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach)
{
    bool bResult = false;
    BSPointerHandle<TESObjectREFR> spaceHndl = arMarkerRef.GetAcousticParent();
    if (spaceHndl != BSUntypedPointerHandle_21_5_hNull) {
        if (aAttach) {
            RegisterAcousticChildMarker(spaceHndl, arMarkerRef.GetHandle());
            BSAutoLock<BSSpinLock> lock(SpaceLock);
            bResult = spaceHndl != hCurrentSpaceRef;
        } else {
            UnregisterAcousticChildMarker(spaceHndl, arMarkerRef.GetHandle());
        }
    }
    return bResult;
}
}   // namespace ns_TESAudio_HandleParentedSoundMarkers

// @f4 0x140c8d200  game/audio/TESAudio.cpp:1378
namespace ns_TESAudio_LockAcousticSpace {
void BSSpinLock_Lock(void* lock, const char* id);

extern unsigned char bLockAcousticSpace;
extern int SpaceLock;
extern long SpaceLock_uiLockCount;

void TESAudio_LockAcousticSpace(bool abIn)
{
    BSSpinLock_Lock(&SpaceLock, 0);
    bLockAcousticSpace = abIn;
    int count = SpaceLock_uiLockCount;
    int remaining = count - 1;
    if (remaining == 0)
    {
        SpaceLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&SpaceLock_uiLockCount);
    }
}
}   // namespace ns_TESAudio_LockAcousticSpace

// @f4 0x140c8d260  game/audio/TESAudio.cpp:1386
namespace ns_TESAudio_SetAcousticSpace {
extern "C" {
    void BSSoundHandle_Stop(void* p);
    void BSSoundHandle_Release(void* p, bool b);
    uint16_t BSAudioUtil_ClampFadeTimeSeconds(float f);
    void BSSoundHandle_FadeOutAndRelease(void* p, uint16_t v);
    void* BSAudioManager_QInstance();
    void BSAudioManager_ApplyReverbType(void* a, int b, void* c, uint32_t d);
    void BSAudioManager_GetSoundHandle(void* a, void* b, void* c, float d, int e, uint64_t f);
    void BSSoundHandle_FadeInPlay(void* p, uint16_t v);
    char* BGSAudio_QWeatherSoundCategory();
    void BSSoundCategoryHandle_ctor(void* dst, void* src);
    void BSSoundCategoryHandle_FadeTo(void* a, int b, uint16_t c, uint16_t d);

    extern BSSpinLock SpaceLock;
    extern void* pCurrentSpace;
    extern uint8_t AmbientLoop[];
    extern float fASFadeOutTime_uValue_str;
    extern float fReverbTransitionTime_uValue_str;
    extern float fASFadeInTime_uValue_str;
    extern void* pReverbOverride;
    extern uint16_t WeatherFadeOutMS;
    extern uint16_t WeatherFadeInMS;
    struct Mgr898 {
        uint64_t unk[0x3c]; // 0x1e0
        uint32_t val_1e0;
    };
    extern Mgr898* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}

struct Obj {
    uint64_t unk00[13]; // 0x68
    uint8_t* ptr_68;    // +0x68
    uint64_t unk70;
    uint8_t* ptr_78;    // +0x78
    uint16_t val_80;    // +0x80
};

void LocalFn(Obj* self) {
    BSAutoLock<BSSpinLock> guard(SpaceLock);
    if (pCurrentSpace == self) {
        return;
    }
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->val_1e0 > 0) {
        BSSoundHandle_Stop(AmbientLoop);
        BSSoundHandle_Release(AmbientLoop, true);
    } else {
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fASFadeOutTime_uValue_str);
        BSSoundHandle_FadeOutAndRelease(AmbientLoop, v);
    }
    uint8_t* ptr78 = self->ptr_78;
    if (ptr78 && !pReverbOverride) {
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
        BSAudioManager_ApplyReverbType(BSAudioManager_QInstance(), 0, ptr78 + 0x20, v);
    }
    if (self->ptr_68) {
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), AmbientLoop, self->ptr_68 + 0x20, 0.0f, 0x82, 0);
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fASFadeInTime_uValue_str);
        BSSoundHandle_FadeInPlay(AmbientLoop, v);
    }
    char* p = BGSAudio_QWeatherSoundCategory();
    if (p) {
        uint64_t tmp;
        BSSoundCategoryHandle_ctor(&tmp, p + 0x30);
        uint16_t a = self->val_80;
        uint16_t b = (a == 0) ? WeatherFadeInMS : WeatherFadeOutMS;
        BSSoundCategoryHandle_FadeTo(&tmp, 0, a, b);
    }
    pCurrentSpace = self;
}
}   // namespace ns_TESAudio_SetAcousticSpace

// @f4 0x140c8d3f0  game/audio/TESAudio.cpp:1421
namespace ns_TESAudio_ClearAcousticSpace {
class BGSAcousticSpace;
struct BGSReverbParameters { uint8_t pad00[0x20]; BSIReverbType reverbType; };
struct UIPanel { uint8_t unk00[0x1e0]; uint32_t itemCount; };

extern void BSSoundHandle_Stop(void*);
extern bool BSSoundHandle_Release(void*, bool);
extern bool BSSoundHandle_FadeOutAndRelease(void*, unsigned short);
extern unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);
extern void BSAudioManager_ApplyReverbType(void*, uint32_t, const BSIReverbType*, uint32_t);
extern void BSSoundCategoryHandle_ctor(void*, void*);
extern void BSSoundCategoryHandle_FadeTo(void*, uint32_t, uint32_t, uint32_t);

extern BSSpinLock SpaceLock;
extern bool bLockAcousticSpace;
extern void* pCurrentSpace;
extern unsigned short WeatherFadeInMS;
extern uint32_t hCurrentSpaceRef;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern const float fASFadeOutTime_uValue_str;
extern const float fReverbTransitionTime_uValue_str;
extern BSSoundHandle AmbientLoop;
extern UIPanel* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BGSReverbParameters* pReverbOverride;
extern "C" void* BGSAudio_QDefaultReverb();
extern "C" void* BSAudioManager_QInstance();
extern "C" void* BGSAudio_QWeatherSoundCategory();
extern "C" void UpdateAcousticChildMarkers(uint32_t*, bool);

// src: PC_PDB_2019 0x140c8d3f0
void TESAudio_ClearAcousticSpace(BGSAcousticSpace* apSpace)
{
    unsigned int zero = 0;
    SpaceLock.Lock();
    if (!bLockAcousticSpace) {
        void* current = pCurrentSpace;
        if (current && (!apSpace || apSpace == current)) {
            UIPanel* panel = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (panel && panel->itemCount > zero) {
                BSSoundHandle_Stop(&AmbientLoop);
                BSSoundHandle_Release(&AmbientLoop, true);
            } else {
                unsigned short fade = BSAudioUtil_ClampFadeTimeSeconds(fASFadeOutTime_uValue_str);
                BSSoundHandle_FadeOutAndRelease(&AmbientLoop, fade);
            }
            BGSReverbParameters* reverb = pReverbOverride;
            if (!reverb) reverb = (BGSReverbParameters*)BGSAudio_QDefaultReverb();
            if (reverb) {
                const BSIReverbType* type = reverb ? &reverb->reverbType : 0;
                unsigned short fade = BSAudioUtil_ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
                void* manager = BSAudioManager_QInstance();
                BSAudioManager_ApplyReverbType(manager, 0, type, fade);
            }
            void* category = BGSAudio_QWeatherSoundCategory();
            if (category) {
                uint64_t handle;
                BSSoundCategoryHandle_ctor(&handle, (char*)category + 0x30);
                BSSoundCategoryHandle_FadeTo(&handle, false, 0, WeatherFadeInMS);
            }
            uint32_t local = hCurrentSpaceRef;
            pCurrentSpace = (void*)zero;
            UpdateAcousticChildMarkers(&local, false);
            hCurrentSpaceRef = BSUntypedPointerHandle_21_5_hNull;
        }
    }
    SpaceLock.Unlock();
}
}   // namespace ns_TESAudio_ClearAcousticSpace

// @f4 0x140c8d570  game/audio/TESAudio.cpp:1456
namespace ns_TESAudio_QCurrentAcousticSpace {
extern long SpaceLock;
extern long SpaceLock_uiLockCount;
extern void* pCurrentSpace;

void BSSpinLock_Lock(long*, int);

void* TESAudio_QCurrentAcousticSpace()
{
    BSSpinLock_Lock(&SpaceLock, 0);
    long count = SpaceLock_uiLockCount;
    void* object = pCurrentSpace;
    long remaining = count - 1;
    if (remaining == 0)
    {
        SpaceLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceLock_uiLockCount, remaining, count);
        return object;
    }
    else
    {
        _InterlockedDecrement(&SpaceLock_uiLockCount);
        return object;
    }
}
}   // namespace ns_TESAudio_QCurrentAcousticSpace

// @f4 0x140c8d5d0  game/audio/TESAudio.cpp:1464
namespace ns_TESAudio_QCurrentSpaceIsExterior {
extern BSSpinLock SpaceLock;
extern uint32_t SpaceLock_uiLockCount;
extern uint8_t* pCurrentSpace;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);

bool TESAudio_QCurrentSpaceIsExterior()
{
    BSSpinLock_Lock(&SpaceLock, 0);

    bool result;
    if (pCurrentSpace != nullptr && pCurrentSpace[0x82] != 0)
        result = false;
    else
        result = true;

    uint32_t count = SpaceLock_uiLockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        SpaceLock.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&SpaceLock_uiLockCount, next, count);
    }
    else
    {
        _InterlockedDecrement((long*)&SpaceLock_uiLockCount);
    }

    return result;
}
}   // namespace ns_TESAudio_QCurrentSpaceIsExterior

// @f4 0x140c8d640  game/audio/TESAudio.cpp:1473
namespace ns_TESAudio_EnterAcousticSpaceBound {
class TESBoundObject;
struct TESObjectREFR {
    uint64_t m_o0;
    uint64_t SourceFiles;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint64_t m_o38;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t m_o70;
    uint64_t m_o78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t m_o88;
    uint64_t m_o90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t m_oa0;
    uint64_t m_oa8;
    uint64_t m_ob0;
    uint64_t pParentCell;
    uint64_t m_oc0;
    uint64_t m_oc8;
    uint64_t m_od0;
    uint64_t m_od8;
    TESBoundObject* data_pObjectReference;
};

extern BSSpinLock SpaceLock;
extern uint32_t hCurrentSpaceRef;

void TESObjectREFR_GetHandle(void*, uint32_t*);
void TESAudio_SetAcousticSpace(void*);
void UpdateAcousticChildMarkers(uint32_t*, uint8_t);

void TESAudio_EnterAcousticSpaceBound(TESObjectREFR& arSpaceRef) {
    SpaceLock.Lock(0);
    uint32_t hnewSpaceRef;
    TESObjectREFR_GetHandle(&arSpaceRef, &hnewSpaceRef);
    if (hCurrentSpaceRef != hnewSpaceRef && arSpaceRef.data_pObjectReference) {
        TESAudio_SetAcousticSpace(arSpaceRef.data_pObjectReference);
        hCurrentSpaceRef = hnewSpaceRef;
        uint32_t copy = hnewSpaceRef;
        UpdateAcousticChildMarkers(&copy, 1);
    }
    SpaceLock.Unlock();
}
}   // namespace ns_TESAudio_EnterAcousticSpaceBound

// @f4 0x140c8d6e0  game/audio/TESAudio.cpp:1489
namespace ns_TESAudio_ExitAcousticSpaceBound {
extern BSSpinLock SpaceLock;
extern uint32_t hCurrentSpaceRef;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t SpaceLock_uiLockCount;

void TESObjectREFR_GetHandle(void* object, uint32_t* out);
void TESAudio_ClearAcousticSpace(void* ptr);

class TESBoundObject;
struct TESObjectREFR
{
    uint8_t unk000[0xe0];
    TESBoundObject* data_pObjectReference;
};

void TESAudio_ExitAcousticSpaceBound(TESObjectREFR& arSpaceRef)
{
    uint32_t hexitSpaceRef;
    TESObjectREFR_GetHandle(&arSpaceRef, &hexitSpaceRef);

    SpaceLock.Lock();

    if (hCurrentSpaceRef == hexitSpaceRef)
    {
        void* target = arSpaceRef.data_pObjectReference;
        if (target != 0)
        {
            TESAudio_ClearAcousticSpace(target);
            hCurrentSpaceRef = BSUntypedPointerHandle_21_5_hNull;
        }
    }

    uint32_t count = SpaceLock_uiLockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        SpaceLock.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&SpaceLock_uiLockCount, (long)remaining, (long)count);
    }
    else
    {
        _InterlockedDecrement((long*)&SpaceLock_uiLockCount);
    }
}
}   // namespace ns_TESAudio_ExitAcousticSpaceBound

// @f4 0x140c8d770  game/audio/TESAudio.cpp:1504
namespace ns_TESAudio_SetReverbOverride {
class BGSReverbParameters;
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flag);
extern "C" uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);
extern "C" void* BSAudioManager_QInstance();
extern "C" void BSAudioManager_ApplyReverbType(void* self, uint32_t a, void* b, uint32_t c);

extern "C" BSSpinLock SpaceLock;
extern "C" void* pReverbOverride;
extern "C" volatile long SpaceLock_uiLockCount;
extern "C" float fReverbTransitionTime_uValue_str;

extern "C" void TESAudio_SetReverbOverride(BGSReverbParameters* apReverbOverride)
{
    if (apReverbOverride == nullptr) {
        return;
    }
    BSSpinLock_Lock(&SpaceLock, 0);
    pReverbOverride = apReverbOverride;
    uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
    void* obj = BSAudioManager_QInstance();
    BSAudioManager_ApplyReverbType(obj, 0, reinterpret_cast<uint8_t*>(apReverbOverride) + 0x20, v);
    long old = SpaceLock_uiLockCount;
    long val = old - 1;
    if (val == 0) {
        SpaceLock.owningThread = static_cast<uint32_t>(val);
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceLock_uiLockCount, val, old);
    } else {
        _InterlockedDecrement(&SpaceLock_uiLockCount);
    }
}
}   // namespace ns_TESAudio_SetReverbOverride

// @f4 0x140c8d800  game/audio/TESAudio.cpp:1515
namespace ns_TESAudio_ClearReverbOverride {



class BGSAcousticSpace {
public:
    uint64_t formHeader00;
    uint64_t formHeader08;
    uint64_t formHeader10;
    uint64_t formHeader18;
    uint64_t formHeader20;
    uint64_t formHeader28;
    uint64_t formHeader30;
    uint64_t formHeader38;
    uint64_t formHeader40;
    uint64_t formHeader48;
    uint64_t formHeader50;
    uint64_t formHeader58;
    uint64_t formHeader60;
    uint64_t formHeader68;
    uint64_t formHeader70;
    BGSReverbParameters* reverbParameters;
};


namespace BSAudioUtil {
uint16_t ClampFadeTimeSeconds(float seconds);
}

extern BSSpinLock SpaceLock;
extern BGSAcousticSpace* pCurrentSpace;
extern BGSReverbParameters* pReverbOverride;
extern float fReverbTransitionTime_uValue_str;

BGSReverbParameters* BGSAudio_QDefaultReverb();
BSAudioManager* BSAudioManager_QInstance();

namespace TESAudio {

// src: PC_PDB_2019 0x140c8d800
void ClearReverbOverride() {
    SpaceLock.Lock();
    BGSAcousticSpace* currentSpace = pCurrentSpace;
    pReverbOverride = 0;

    BGSReverbParameters* reverb = currentSpace ? currentSpace->reverbParameters : 0;
    if (!reverb) {
        reverb = BGSAudio_QDefaultReverb();
    }
    if (reverb) {
        const BSIReverbType* reverbType = reverb;
        uint16_t fadeTimeMs = BSAudioUtil::ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
        BSAudioManager* audioManager = BSAudioManager_QInstance();
        audioManager->ApplyReverbType(0, reverbType, fadeTimeMs);
    }

    SpaceLock.Unlock();
}

}  // namespace TESAudio
}   // namespace ns_TESAudio_ClearReverbOverride

// @f4 0x140c8d8b0  game/audio/TESAudio.cpp:1526
namespace ns_TESAudio_QCurrentReverbClass {
struct Node {
    uint8_t unk0[0x38];
    uint32_t m_38;
};

struct Holder {
    uint8_t unk0[0x78];
    Node* m_78;
};

extern "C" {
    Node* __fastcall BGSAudio_QDefaultReverb();
    extern BSSpinLock SpaceLock;
    extern Node* pReverbOverride;
    extern Holder* pCurrentSpace;
}

uint32_t __fastcall TESAudio_QCurrentReverbClass() {
    SpaceLock.Lock();
    Node* p = pReverbOverride;
    if (!p) {
        Holder* h = pCurrentSpace;
        if (!h || (p = h->m_78) == nullptr) {
            p = BGSAudio_QDefaultReverb();
        }
    }
    uint32_t ret = p ? p->m_38 : 0;
    SpaceLock.Unlock();
    return ret;
}
}   // namespace ns_TESAudio_QCurrentReverbClass

// @f4 0x140c8d990  game/audio/TESAudio.cpp:1554
namespace ns_TESAudio_GetReverbDescriptor {
extern "C" uint32_t TESAudio_QCurrentReverbClass(void* self);
extern "C" void* BGSSoundKeywordMapping_GetReverbDescriptor(void* self, uint32_t id);
extern "C" bool TESAudio_QCurrentSpaceIsExterior();


extern "C" bool TESAudio_GetReverbDescriptor(BGSSoundKeywordMapping* arMapping, void** arpDescriptor, bool* arSoundIsTail)
{
    bool dil = false;
    uint32_t id = TESAudio_QCurrentReverbClass(arMapping);
    void* rbx = BGSSoundKeywordMapping_GetReverbDescriptor(arMapping, id);
    if (rbx == nullptr) {
        if (TESAudio_QCurrentSpaceIsExterior()) {
            rbx = arMapping->pExteriorTail;
            dil = (rbx != nullptr);
        }
    }
    *arpDescriptor = rbx;
    *arSoundIsTail = dil;
    return rbx != nullptr;
}
}   // namespace ns_TESAudio_GetReverbDescriptor

// @f4 0x140c8dbc0  game/audio/TESAudio.cpp:1863
namespace ns_TESAudio_PushCategorySnapshot {
// The smallest value accepted for the weight.  src: reasoned name
extern "C" const float TESAudio_SnapshotLoadGame_data;

// The derived and base vtables of the allocator functor.
// src: RTTI (BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>)
extern "C" char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" char BSTArrayBase_IAllocatorFunctor_vftable[];

// The global lock's acquire side.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);

// Runs the post-append step for the new element.  src: traced callee
extern "C" void BSTBinaryHeap_MoveUp_TESAudio(BSTArrayHeapAllocator* allocator, uint32_t index);

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor {
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// One stored element: the owner pointer and its weight.  src: reasoned name
struct WeightedEntry {
    void* owner;    // 0x00
    float value;    // 0x08
    uint32_t pad;   // 0x0c
};

// The lock-guarded global array of weighted entries.  src: reasoned name
struct WeightedList {
    BSSpinLock lock;                  // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08
    BSTArrayBase base;                // 0x18
};

extern "C" WeightedList TESAudio_SnapshotLock;

// Appends the owner with its clamped weight under the global lock.
// src: reasoned name
void WeightedList_Add(void* apSnapshot, float afTransitionSecs)
{
    float clamped = afTransitionSecs > TESAudio_SnapshotLoadGame_data ? afTransitionSecs : TESAudio_SnapshotLoadGame_data;

    BSSpinLock_Lock(&TESAudio_SnapshotLock.lock, 0);

    uint32_t capacity = TESAudio_SnapshotLock.allocator.capacity;

    WeightedEntry entry;
    entry.owner = apSnapshot;
    entry.value = clamped;

    StackFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &TESAudio_SnapshotLock.allocator;

    uint32_t index = TESAudio_SnapshotLock.base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(WeightedEntry));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFF) {
        WeightedEntry* element = (WeightedEntry*)
            ((char*)TESAudio_SnapshotLock.allocator.data + (uint64_t)index * sizeof(WeightedEntry));
        if (element != NULL)
            *element = entry;

        BSTBinaryHeap_MoveUp_TESAudio(&TESAudio_SnapshotLock.allocator, index);
    }

    TESAudio_SnapshotLock.lock.Unlock();
}
}   // namespace ns_TESAudio_PushCategorySnapshot

// @f4 0x140c8ddb0  game/audio/TESAudio.cpp:1979
namespace ns_TESAudio_QActiveCategorySnapshot {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
extern "C" BSSpinLock TESAudio_SnapshotLock;
extern "C" volatile long TESAudio_SnapshotLock_at_4;
extern "C" void* TESAudio_pCurrentSnapshot;

extern "C" void* TESAudio_QActiveCategorySnapshot()
{
    BSSpinLock_Lock(&TESAudio_SnapshotLock, 0);
    long count = TESAudio_SnapshotLock_at_4;
    void* result = TESAudio_pCurrentSnapshot;
    long next = count - 1;
    if (next == 0) {
        TESAudio_SnapshotLock.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange(&TESAudio_SnapshotLock_at_4, next, count);
    } else {
        _InterlockedDecrement(&TESAudio_SnapshotLock_at_4);
    }
    return result;
}
}   // namespace ns_TESAudio_QActiveCategorySnapshot

// @f4 0x140c8de10  game/audio/TESAudio.cpp:2683
namespace ns_TESAudio_ActivateCategoryDucking {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

extern BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;
extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;

void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(uint32_t state, bool flag);

// On state 2 sets the pending flag under the write lock; otherwise forwards the state.
void TESAudio_ActivateCategoryDucking(uint32_t aeType) {
    if (aeType == 2) {
        BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = true;
        TESAudio_DuckingMgmt_DuckingLock.UnlockWrite();
    } else {
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(aeType, true);
    }
}
}   // namespace ns_TESAudio_ActivateCategoryDucking

// @f4 0x140c8de50  game/audio/TESAudio.cpp:2697
namespace ns_TESAudio_DisableCategoryDucking {
extern unsigned char TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DisableCategoryDucking(int aeType)
{
    if (aeType == 2)
    {
        BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = 0;
        BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
    }
    TESAudio_DuckingMgmt_AddRemoveCategoryDucking(aeType, 0);
}
}   // namespace ns_TESAudio_DisableCategoryDucking

// @f4 0x140c8de90  game/audio/TESAudio.cpp:2707
namespace ns_TESAudio_InitCategoryDucking {
extern unsigned char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut[];
extern unsigned char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn[];
extern unsigned char TESAudio_DuckingMgmt_DialogueAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_InterestingAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_HighlightAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_HolotapeAttenSettings[];
void TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange();
void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange();
void TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(void*);
void SettingHandlerMap_InstallSettingHandler(void*, void (*)());

void TESAudio_InitCategoryDucking()
{
    SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut, TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange);
    SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn, TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_DialogueAttenSettings);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_InterestingAttenSettings);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_HolotapeAttenSettings);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_HighlightAttenSettings);
}
}   // namespace ns_TESAudio_InitCategoryDucking

// @f4 0x140c8df00  game/audio/TESAudio.cpp:2719
namespace ns_TESAudio_UpdateCategoryDucking {
// src: PC_PDB_2019 0x140c8df00 — TESAudio::UpdateCategoryDucking

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int length, unsigned int seed);
}


class BGSScene {
    char m_pad[0x28];
public:
    uint32_t m_flags;
};

class PlayerCharacter {
public:
    const BGSScene* QHoloTapeScene() const;
};

namespace TESAudio {
    enum CategoryDuckingType { kDucking = 1 };
    namespace DuckingMgmt {
        void AddRemoveCategoryDucking(CategoryDuckingType type, bool add);
    }
}

extern "C" {
    __declspec(dllimport) uint64_t GetTickCount64(void);

    extern uint64_t uiLastUpdate;                       // uiLastUpdate
    extern BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;                // audio read/write lock
    extern BSSimpleList<uint32_t>* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable;        // bucket array
    extern uint32_t TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize;                       // bucket count
    extern BSSimpleList<uint32_t>* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator;        // chain terminator
    extern PlayerCharacter* pPlayer_2;               // player character
}

namespace TESAudio {

void UpdateCategoryDucking() // src: PC_PDB_2019 0x140c8df00
{
    const uint64_t now = GetTickCount64();
    if (now - uiLastUpdate <= 500)
        return;
    uiLastUpdate = now;

    TESAudio_DuckingMgmt_DuckingLock.LockForRead();

    bool bDuckingOn;
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, 1, 0);

        BSSimpleList<uint32_t>* found = nullptr;
        BSSimpleList<uint32_t>* buckets = TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable;
        if (buckets) {
            BSSimpleList<uint32_t>* node = buckets + (crc & (TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize - 1));
            if (node && node->m_pkNext) {
                BSSimpleList<uint32_t>* end = TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator;
                do {
                    if (node->m_item == 1) {
                        found = node;
                        break;
                    }
                    node = node->m_pkNext;
                } while (node && node != end);
            }
        }
        bDuckingOn = found != nullptr;
    }

    TESAudio_DuckingMgmt_DuckingLock.UnlockRead();

    PlayerCharacter* player = pPlayer_2;
    bool holo = false;
    if (player) {
        const BGSScene* scene = player->QHoloTapeScene();
        if (scene && (uint8_t)(scene->m_flags & 1) && !(uint8_t)((scene->m_flags >> 2) & 1))
            holo = true;
    }

    if (holo) {
        if (!bDuckingOn)
            DuckingMgmt::AddRemoveCategoryDucking(kDucking, true);
    } else if (bDuckingOn) {
        DuckingMgmt::AddRemoveCategoryDucking(kDucking, false);
    }
}

} // namespace TESAudio
}   // namespace ns_TESAudio_UpdateCategoryDucking

// @f4 0x140c8e010  game/audio/TESAudio.cpp:2745
namespace ns_TESAudio_GetActiveDuckingTypes {
struct SoundDebugString {
    char* text;
    unsigned short length;
    unsigned short capacity;

    const char* c_str() const { return text ? text : ""; }
};

struct SoundDebugLine {
    char storage[128];
    SoundDebugString string;
};

struct VoiceStateEntry {
    unsigned key;
    VoiceStateEntry* next;
};

extern unsigned TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize;
extern VoiceStateEntry* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator;
extern VoiceStateEntry* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable;
extern BSSpinLock TESAudio_DuckingMgmt_DuckingLock;
extern unsigned short NonHighlightSpeech_usAttenuation_3;
extern unsigned short HighlightSpeech_usAttenuation_3;

extern void BSCRC32_GenerateCRC_2(unsigned*, unsigned, unsigned);
extern void BSReadWriteLock_LockForRead(BSSpinLock*);
extern void BSReadWriteLock_UnlockRead(BSSpinLock*);
extern void BSStringT_char_1_DynamicMemoryManagementPol_Set(SoundDebugString*, const char*, unsigned);
extern void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(SoundDebugString*, const char*);
extern void BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(SoundDebugLine*, const char*, ...);

struct BGSSoundCategory {
    virtual void slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot5();
    virtual unsigned short getAttenuation(unsigned);
};

struct AudioCategory {
    unsigned char form[0x30];
    BGSSoundCategory category;
};

extern AudioCategory* BGSAudio_QFadeFXDuringDialogueSoundCategory();
extern AudioCategory* BGSAudio_QHolotapeSoundCategory();

template<unsigned key>
static bool hasVoiceState()
{
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    if (TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable) {
        VoiceStateEntry* entry = &TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable[hash & (TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key)
                    return true;
                entry = entry->next;
            } while (entry && entry != TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator);
        }
    }
    return false;
}

SoundDebugString TESAudio_GetActiveDuckingTypes()
{
    SoundDebugString result;
    result.text = 0;
    result.length = result.capacity = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&result, "", 0);

    bool dialogue = false;
    bool interrupt = false;
    bool highlighted = false;
    bool holotape = false;
    BSReadWriteLock_LockForRead(&TESAudio_DuckingMgmt_DuckingLock);
    if (hasVoiceState<2>() || hasVoiceState<3>() || hasVoiceState<4>())
        dialogue = true;
    if (hasVoiceState<5>())
        interrupt = true;
    if (hasVoiceState<6>())
        highlighted = true;
    if (hasVoiceState<0>() || hasVoiceState<1>())
        holotape = true;
    BSReadWriteLock_UnlockRead(&TESAudio_DuckingMgmt_DuckingLock);

    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, dialogue ? "Dia " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, interrupt ? "Int " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, highlighted ? "HiLi " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, holotape ? "Holo " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, "\n");

    AudioCategory* music = BGSAudio_QFadeFXDuringDialogueSoundCategory();
    int musicLevel = music ? music->category.getAttenuation(3) : 0;
    AudioCategory* tape = BGSAudio_QHolotapeSoundCategory();
    int tapeLevel = tape ? tape->category.getAttenuation(3) : 0;
    unsigned normalLevel = NonHighlightSpeech_usAttenuation_3;
    unsigned highlightedLevel = HighlightSpeech_usAttenuation_3;
    if (normalLevel > 10000u)
        normalLevel = 10000;
    if (highlightedLevel > 10000u)
        highlightedLevel = 10000;

    SoundDebugLine buf;
    buf.string.text = 0;
    buf.string.length = buf.string.capacity = 0;
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&buf, "BGFX/Mus\t-%0.1f\n", musicLevel * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, buf.string.c_str());
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&buf, "Holotape\t\t-%0.1f\n", tapeLevel * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, buf.string.c_str());
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&buf, "NHLVoices\t-%0.1f\n", static_cast<unsigned short>(normalLevel) * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, buf.string.c_str());
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&buf, "HLVoices\t\t-%0.1f\n", static_cast<unsigned short>(highlightedLevel) * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, buf.string.c_str());
    return result;
}
}   // namespace ns_TESAudio_GetActiveDuckingTypes

// @f4 0x140c8e730  game/audio/TESAudio.cpp:2871
namespace ns_TESAudio_UnregisterRepeaterRef {
class TESBoundObject {
public:
    enum FormType { kSoundMarker = 0x12 };

    uint8_t formData[0x1a];
    uint8_t formType;
};

struct OBJ_REFR {
    float angle[3];
    float position[3];
    void* parent;
    TESBoundObject* objectReference;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};


class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    uint8_t referenceData[0xc0];
    OBJ_REFR data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

namespace TESAudio {
namespace {
class RepeaterData;
}
}

struct RepeaterEntry {
    ObjectRefHandle key;
    TESAudio::RepeaterData* value;
    RepeaterEntry* next;
};

extern "C" unsigned TESAudio_RegisterRepeaterRef_data;
extern "C" unsigned TESAudio_UnregisterRepeaterRef_data;
extern "C" RepeaterEntry* TESAudio_RegisterRepeaterRef_data_2;
extern "C" RepeaterEntry* TESAudio_RegisterRepeaterRef_data_3;
extern "C" void BSTScatterTableEntry_dtor_TESAudio(RepeaterEntry* entry);

namespace TESAudio {
// src: PC_PDB_2019 0x140c8e730
void UnregisterRepeaterRef(TESObjectREFR& arMarkerRef)
{
    if (arMarkerRef.data.objectReference && arMarkerRef.data.objectReference->formType == TESBoundObject::kSoundMarker) {
        const ObjectRefHandle markerHndl = arMarkerRef.GetHandle();
        unsigned hash;
        BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
        RepeaterEntry* table = TESAudio_RegisterRepeaterRef_data_3;
        if (table) {
            RepeaterEntry* entry = table + (hash & (TESAudio_RegisterRepeaterRef_data - 1));
            if (entry->next) {
                RepeaterEntry* previous = nullptr;
                do {
                    if (entry->key.value == markerHndl.value) {
                        RepeaterEntry* next = entry->next;
                        if (next == TESAudio_RegisterRepeaterRef_data_2) {
                            if (previous)
                                previous->next = TESAudio_RegisterRepeaterRef_data_2;
                            BSTScatterTableEntry_dtor_TESAudio(entry);
                        } else {
                            BSTScatterTableEntry_dtor_TESAudio(entry);
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++TESAudio_UnregisterRepeaterRef_data;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != TESAudio_RegisterRepeaterRef_data_2);
            }
        }
    }
}
}
}   // namespace ns_TESAudio_UnregisterRepeaterRef

// @f4 0x140c8e830  game/audio/TESAudio.cpp:2882
namespace ns_TESAudio_UpdateRepeaterRefs {
struct Player
{
    char pad00[0x2a];
    bool flag2a;                      // 0x2a
    char pad2b[0x1d0 - 0x2b];
    bool flag1d0;                     // 0x1d0
};

struct Manager;

extern Player* appMain;
extern Manager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern float appTimer_fDelta;
extern char TESAudio_UpdateRepeaterRefs_data;

void* InterfaceStrings_QPipboyMenu();
bool UI_GetMenuOpen_BSFixedString(Manager* self, void* arg);

struct FloatRef
{
    float* value;
};

void BSTScatterTableBase_ConditionalRemoveImpl_TESAudio(void* target, FloatRef* ref);

static bool IsAvailable()
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    return UI_GetMenuOpen_BSFixedString(manager, InterfaceStrings_QPipboyMenu());
}
static bool IsActive()
{
    Player* player = appMain;
    if (!player->flag2a && (!player->flag1d0 || IsAvailable()))
        return true;
    return false;
}
void TESAudio_UpdateRepeaterRefs()
{
    bool active = IsActive();
    float deltaSecs = appTimer_fDelta;
    if (active && deltaSecs > 0.0f)
    {
        FloatRef ref;
        ref.value = &deltaSecs;
        BSTScatterTableBase_ConditionalRemoveImpl_TESAudio(&TESAudio_UpdateRepeaterRefs_data, &ref);
    }
}
}   // namespace ns_TESAudio_UpdateRepeaterRefs

// @f4 0x140c8e8c0  game/audio/TESAudio.cpp:1621
namespace ns_TESAudio_SetNoActivationSound {
// The global task owner.  src: reasoned name
extern "C" void* pNoActivationSound;

// The task owner getter.  src: traced callee
extern "C" void* BSAudioManager_QInstance();

// The task registration.  src: traced callee
extern "C" void BSAudioManager_PrecacheDescriptor(void* a1, void* a2, float a3, uint32_t a4, void* a5);

// The task owner.  src: reasoned name
struct BGSSoundDescriptorForm {
    uint8_t m_pad000[0x20];
    uint8_t m_field20[4];   // +0x20
};

// Registers the owner with the task system.  src: reasoned name
void TESAudio_SetNoActivationSound(BGSSoundDescriptorForm* apNoActivateSnd)
{
    pNoActivationSound = apNoActivateSnd;
    if (!apNoActivateSnd)
        return;

    BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), &apNoActivateSnd->m_field20, 0.0f, 0x10, 0);
}
}   // namespace ns_TESAudio_SetNoActivationSound

// @f4 0x140c8e910  game/audio/TESAudio.cpp:1610
namespace ns_TESAudio_GetNoActivationSound {
// Returns the cached object (pNoActivationSound), fetching it on first use from +0x5c0 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance
// returns and registering its member at +0x20 with the manager from BSAudioManager_QInstance (BSAudioManager_PrecacheDescriptor). Real names
// unknown.

struct Cached
{
    char unk00[0x20];
    char registered[0x10];   // 20
};

struct Source
{
    char unk000[0x5c0];
    Cached* cached;   // 5c0
};

struct Manager;

extern Cached* pNoActivationSound;
Source* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
Manager* BSAudioManager_QInstance();
void BSAudioManager_PrecacheDescriptor(Manager* manager, void* entry, float delay, uint32_t flags, void* context);

Cached* GetCached()
{
    if (!pNoActivationSound) {
        pNoActivationSound = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->cached;
        if (pNoActivationSound)
            BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), pNoActivationSound->registered, 0.0f, 0x10, 0);
    }
    return pNoActivationSound;
}
}   // namespace ns_TESAudio_GetNoActivationSound

// @f4 0x140c8e980  game/audio/TESAudio.cpp:1630
namespace ns_TESAudio_UpdatePlayerHeartbeatSound {
extern unsigned char hPlayerStatusSoundHandle[];
void UpdateHeartbeatSound(void*, void*);

void TESAudio_UpdatePlayerHeartbeatSound(void* afHealthPct)
{
    UpdateHeartbeatSound(afHealthPct, hPlayerStatusSoundHandle);
}
}   // namespace ns_TESAudio_UpdatePlayerHeartbeatSound

// @f4 0x140c8e9a0  game/audio/TESAudio.cpp:1636
namespace ns_TESAudio_StopPlayerHeartbeatSound {
extern uint32_t iPlayerHealthHeartbeatFadeMS_uValue_str;
extern unsigned char hPlayerStatusSoundHandle[];

void BSSoundHandle_FadeOutAndRelease(void*, uint32_t);
uint16_t BSAudioUtil_ClampFadeTimeMS(uint32_t);

void TESAudio_StopPlayerHeartbeatSound()
{
    BSSoundHandle_FadeOutAndRelease(hPlayerStatusSoundHandle, BSAudioUtil_ClampFadeTimeMS(iPlayerHealthHeartbeatFadeMS_uValue_str));
}
}   // namespace ns_TESAudio_StopPlayerHeartbeatSound

// @f4 0x140c8e9d0  game/audio/TESAudio.cpp:1643
namespace ns_TESAudio_SaveGame {
class BGSSaveGameBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;
extern void* pNoActivationSound;

void TESAudio_ScriptedMusicState_SaveGame(void*, void*);
void TESAudio_SnapshotSaveGame(void*);
void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
void BGSSaveGameBuffer_SaveFormID_TESForm(void*, void*, int);
void BGSAcousticSpaceListener_SaveGame(void*);
void BGSPlayerMusicChanger_SaveGame(void*, void*);

void TESAudio_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pNoActivationSound, 0);
    TESAudio_ScriptedMusicState_SaveGame(BSTSingletonSDMBase_pinstanceS_TESAudio, apSaveGameBuffer);
    BGSPlayerMusicChanger_SaveGame(BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance(), apSaveGameBuffer);
    TESAudio_SnapshotSaveGame(apSaveGameBuffer);
    BGSAcousticSpaceListener_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESAudio_SaveGame

// @f4 0x140c8ea30  game/audio/TESAudio.cpp:1654
extern "C" {
    extern uint8_t hPlayerStatusSoundHandle;
    extern uint8_t BGSSoundDescriptorForm_RTTI_Type_Descriptor;
    extern uint8_t TESForm_RTTI_Type_Descriptor;
    extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;
    extern void* pNoActivationSound;

    void BSSoundHandle_Stop(void* allocator);
    void BSSoundHandle_Release(void* allocator, bool flag);
    void BGSLoadGameBuffer_LoadFormID(void* reader, uint32_t* value);
    void* TESForm_GetFormByNumericID(uint32_t formID);
    void* RTDynamicCast(void* object, int add, void* sourceType, void* targetType, int flags);
    void TESAudio_ScriptedMusicState_LoadGame(void* target, void* reader);
    void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
    void BGSPlayerMusicChanger_LoadGame(void* value, void* reader);
    void TESAudio_SnapshotLoadGame(void* reader);
    int BGSAcousticSpaceListener_LoadGame(void* reader);
}

inline void* ReadForm(void* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

extern "C" int TESAudio_LoadGame(void* reader)
{
    BSSoundHandle_Stop(&hPlayerStatusSoundHandle);
    BSSoundHandle_Release(&hPlayerStatusSoundHandle, true);

    void* form = ReadForm(reader);
    void* castResult = RTDynamicCast(form, 0, &TESForm_RTTI_Type_Descriptor, &BGSSoundDescriptorForm_RTTI_Type_Descriptor, 0);

    void* target = BSTSingletonSDMBase_pinstanceS_TESAudio;
    pNoActivationSound = castResult;
    TESAudio_ScriptedMusicState_LoadGame(target, reader);

    void* value = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
    BGSPlayerMusicChanger_LoadGame(value, reader);

    TESAudio_SnapshotLoadGame(reader);
    return BGSAcousticSpaceListener_LoadGame(reader);
}

// @f4 0x140c8eae0  game/audio/TESAudio.cpp:1668
struct EntryC8EAE0 {
    uint64_t m00;
    void* ptr;
    uint64_t flag;
};

struct Obj5A6B3C8 {
    void* ptr;
    uint64_t m08;
    uint32_t m10;
};

extern "C" {
    void BSSoundHandle_FadeOutAndRelease(void* p, uint32_t a2);
    void MemoryManager_UpdateInitState(void* a1, uint32_t* a2);
    void MemoryManager_Deallocate(void* a1, void* p, uint64_t a3);
    void TESAudio_ScriptedMusicState_Revert(void* p);
    void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
    void BGSPlayerMusicChanger_Revert(void* p);
    void BSTArrayHeapAllocator_Deallocate(Obj5A6B3C8* p);
    void RevertAcousticChildMarkers();
    void BGSAcousticSpaceListener_ClearStack();
    void TESAudio_ClearAcousticSpace(uint32_t a1);
    void RefrAudioUtils_RevertRefrLoopingSounds();
    void BGSAnimSoundStateManager_Revert();
    void BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
    extern EntryC8EAE0* CurrentRegionSounds_pTable;
    extern uint32_t CurrentRegionSounds_uiSize;
    extern uint32_t CurrentRegionSounds_uiFree;
    extern uint32_t CurrentRegionSounds_uiLastFree;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;
    extern BSSpinLock TESAudio_SnapshotLock;
    extern Obj5A6B3C8 TESAudio_SnapQueue;
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
    extern uint32_t hCurrentSpaceRef;
}

void Match() {
    EntryC8EAE0* arr = CurrentRegionSounds_pTable;
    if (arr) {
        uint32_t n = CurrentRegionSounds_uiSize;
        if (n != 0) {
            EntryC8EAE0* e = arr;
            do {
                --n;
                if (e->flag != 0) {
                    void* p = e->ptr;
                    if (p) {
                        BSSoundHandle_FadeOutAndRelease(p, 300);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, 0);
                    }
                    e->flag = 0;
                }
                ++e;
            } while (n != 0);
        }
    } else {
        CurrentRegionSounds_uiSize = 0;
    }
    CurrentRegionSounds_uiFree = CurrentRegionSounds_uiSize;
    CurrentRegionSounds_uiLastFree = CurrentRegionSounds_uiSize;
    TESAudio_ScriptedMusicState_Revert(BSTSingletonSDMBase_pinstanceS_TESAudio);
    BGSPlayerMusicChanger_Revert(BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance());
    TESAudio_SnapshotLock.Lock();
    if (TESAudio_SnapQueue.ptr != 0) {
        BSTArrayHeapAllocator_Deallocate(&TESAudio_SnapQueue);
        TESAudio_SnapQueue.m10 = 0;
    }
    TESAudio_SnapshotLock.Unlock();
    RevertAcousticChildMarkers();
    BGSAcousticSpaceListener_ClearStack();
    hCurrentSpaceRef = BSUntypedPointerHandle_21_5_hNull;
    TESAudio_ClearAcousticSpace(0);
    RefrAudioUtils_RevertRefrLoopingSounds();
    BGSAnimSoundStateManager_Revert();
    BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
}

// @f4 0x140c8ec40  game/audio/TESAudio.cpp:969
extern char TESAudio_fAudioMasterVolume;

class BGSProcedureRangeExecState
{
public:
    const void* TESAudio_QMasterAudioVolumeSetting() const;
};

const void* BGSProcedureRangeExecState::TESAudio_QMasterAudioVolumeSetting() const
{
    return &TESAudio_fAudioMasterVolume;
}

// @f4 0x140c8ec50  game/audio/TESAudio.cpp:1007
namespace ns_TESAudio_ApplyAllCategoryPrefSettings {
class BGSSoundCategory;

struct FormArrayIterator
{
    BGSSoundCategory** pCurrent;

    FormArrayIterator() : pCurrent(0) {}
    FormArrayIterator(BGSSoundCategory** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FormArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    FormArrayIterator& operator++() { ++pCurrent; return *this; }
    BGSSoundCategory*& operator*() const { return *pCurrent; }
};

struct FormPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    FormArrayIterator begin()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data));
    }

    FormArrayIterator end()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data) + size);
    }
};

struct TESDataHandler
{
    uint64_t uiHandlerState[12];
    void* pObjectList;
    FormPointerArray pFormArrayA[159];
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual bool Matches(const BSISoundCategory* apOther, bool abRecursive) const;
    virtual float GetCategoryVolume() const;
    virtual void SetCategoryVolume(float afVolume);
};


class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    void LoadVolumeFromSettings(float afVolume);

    bool IsInMenu() const { return ((uiAppFlags >> 1) & 1) != 0; }
    bool IsDeletedForm() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDefaultMenuVolume() const { return static_cast<float>(usDefaultMenuValue) * (1.0f / 65535.0f); }

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    uint32_t uiAppFlags;
    uint16_t usAttenuation[6];
    uint16_t usStateFlags;
    uint16_t usStaticMult;
    uint16_t usDefaultMenuValue;
};

struct AudioPrefSetting
{
    SettingT<INIPrefSettingCollection> uIDSetting;
    SettingT<INIPrefSettingCollection> fValueSetting;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool GetSliderSettingFor(uint32_t auiFormID, AudioPrefSetting*& arpSetting);

namespace TESAudio
{
    // src: PC_PDB_2019 0x140c8ec50
    void ApplyAllCategoryPrefSettings()
    {
        TESDataHandler* pHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        if (!pHandler)
        {
            return;
        }

        FormPointerArray& rCategories = pHandler->pFormArrayA[134];
        for (BGSSoundCategory* pCategory : rCategories)
        {
            if (pCategory && !pCategory->IsDeletedForm() && pCategory->IsInMenu())
            {
                AudioPrefSetting* pSetting = 0;
                if (!GetSliderSettingFor(pCategory->iFormID, pSetting))
                {
                    pCategory->SetCategoryVolume(pCategory->GetDefaultMenuVolume());
                }
                else if (pSetting)
                {
                    pCategory->LoadVolumeFromSettings(pSetting->fValueSetting.uValue.f);
                }
            }
        }
    }
}
}   // namespace ns_TESAudio_ApplyAllCategoryPrefSettings

// @f4 0x140c8ed50  game/audio/TESAudio.cpp:976
extern uint32_t MenuModeHandler_RadioPauseCounter;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TESAudio_QRadioCategoryPaused()
{
    uint32_t value1 = MenuModeHandler_RadioPauseCounter;
    bool value2 = value1 > 0;
    return value2;
}

// @f4 0x140c8ee70  game/audio/TESAudio.cpp:1686
namespace ns_TESAudio_ScriptedMusicState_ctor {
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;
extern const void* const TESAudio_ScriptedMusicState_vftable[];

extern "C" void BSTArrayBase_ctor(void* a_array);

namespace TESAudio
{
class ScriptedMusicState
{
public:
	ScriptedMusicState();

	void* m_vtable;
	unsigned int m_header;
	unsigned int m_pad14;
	unsigned int m_pad18;
	unsigned int m_pad1c;
	void* m_array0;
	void* m_array1;
	unsigned int m_arraySize;
	unsigned int m_pad2c;
};
}

// src: PC_PDB_2019 0x140c8ee70
TESAudio::ScriptedMusicState::ScriptedMusicState()
{
	char* self = (char*)this;
	char* instance = self + 8;
	if (instance) {
		BSTSingletonSDMBase_pinstanceS_TESAudio = instance - 8;
	} else {
		BSTSingletonSDMBase_pinstanceS_TESAudio = 0;
	}
	((void**)self)[0] = (void*)TESAudio_ScriptedMusicState_vftable;
	char* base = self + 0x28;
	*(unsigned int*)(base - 0x18) = 0x80000000;
	BSTArrayBase_ctor(base);
}
}   // namespace ns_TESAudio_ScriptedMusicState_ctor

// @f4 0x140c8ef70  game/audio/TESAudio.cpp:1736
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };




class BGSMusicType
{
public:
    char pad00[0x20];
    char musicEvent[1];     // 0x20
};

class BSIMusicType;
struct BSMusicEvent
{
    const void* pMusicType;     // 0x00
    int iFlags;                 // 0x08
    const char* pName;          // 0x10

    BSMusicEvent(const void* apType, int aiFlags, const char* apName) : pMusicType(apType), iFlags(aiFlags), pName(apName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);
};

extern const char str_empty[];

class TESAudio
{
public:
    class ScriptedMusicState : public BSTEventSink<TESLoadGameEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*);

        char pad08[8];                  // BSTSingletonSDM
        unsigned int uiCapacity;        // 0x10 (bit 31: local storage)
        unsigned int pad14;
        union
        {
            BGSMusicType* local[2];
            BGSMusicType** pData;
        };                              // 0x18
        unsigned int uiSize;            // 0x28

        BGSMusicType** begin()
        {
            if (!uiSize)
                return 0;
            return (uiCapacity & 0x80000000) ? local : pData;
        }
        BGSMusicType** end()
        {
            if (!uiSize)
                return 0;
            BGSMusicType** base = (uiCapacity & 0x80000000) ? local : pData;
            return base + uiSize;
        }
    };
};

// src: PC_PDB_2019 0x140c8ef70
BSEventNotifyControl TESAudio::ScriptedMusicState::ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*)
{
    BGSMusicType** it = begin();
    BGSMusicType** last = end();
    for (; it != last; ++it)
    {
        BGSMusicType* pType = *it;
        BSMusicEvent ev(pType ? pType->musicEvent : 0, 0, str_empty);
        BSMusicEvent::ProcessEvent(ev);
    }
    return kContinue;
}

// @f4 0x140c8f020  game/audio/TESAudio.cpp:1697
namespace ns_TESAudio_ScriptedMusicState_Add {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;      // top bit: elements are stored locally
    union
    {
        void* heap;
        char local[N];
    };

    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
};



class BGSMusicType : public TESForm, public BSIMusicType
{
public:
};

struct BSMusicEvent
{
    BSMusicEvent(BSIMusicType* apType, uint32_t aeType, const char* acName) : pMusicType(apType), eType(aeType), cName(acName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);

    BSIMusicType* pMusicType;
    uint32_t eType;
    const char* cName;
};

extern const char str_empty[];

class BSTEventSink_TESLoadGameEvent
{
public:
    virtual void ProcessEvent();
};

struct SmallArray : public BSTSmallArrayHeapAllocator<16>
{
    BSTArrayBase base;          // 0x18 (0x28 in the owner)

    void push_back(BGSMusicType* const& item)
    {
        uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(this),
                                               capacity & 0x7fffffff, 8);
        if (index != 0xffffffff)
        {
            BGSMusicType** slot = (BGSMusicType**)GetData() + index;
            if (slot)
                *slot = item;
        }
    }
};

namespace TESAudio
{
class ScriptedMusicState : public BSTEventSink_TESLoadGameEvent
{
public:
    void Add(BGSMusicType* apToAdd);

    uint64_t singletonBase;     // 0x08
    SmallArray CurrentTypesA;   // 0x10
};

// src: PC_PDB_2019 0x140c8f020
void ScriptedMusicState::Add(BGSMusicType* apToAdd)
{
    CurrentTypesA.push_back(apToAdd);
    BSMusicEvent::ProcessEvent(BSMusicEvent(apToAdd, 0, str_empty));
}
}
}   // namespace ns_TESAudio_ScriptedMusicState_Add

// @f4 0x140c8f0d0  game/audio/TESAudio.cpp:1705
namespace ns_TESAudio_ScriptedMusicState_Remove {
class BGSMusicType;
struct InlineArray {
    uint32_t flags;
    uint32_t unk04;
    void* heap;
    uint64_t unk10;
    uint32_t count;
    uint32_t unk1c;
};

struct ScriptedMusicState {
    uint64_t unk00;
    uint64_t unk08;
    InlineArray array;
    void Remove(void* item);
};


struct BSMusicEvent {
    RefCounted* pMusicType;
    uint32_t eMsgType;
    uint32_t unk0c;
    void* pDebugMessage;
};

extern "C" uint8_t str_empty;

void EraseOrderedInlineRangeOfItemSize8(uint8_t* data, uint32_t index, uint32_t count);
void BSMusicEvent_ProcessEvent(BSMusicEvent* holder);

void ScriptedMusicState::Remove(void* apToRemove)
{
    InlineArray* array = &this->array;
    uint32_t found = UINT32_MAX;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
    {
        void** items;
        if (array->flags & 0x80000000)
            items = &array->heap;
        else
            items = static_cast<void**>(array->heap);
        if (items[i] == apToRemove)
            found = i;
    }

    if (found != UINT32_MAX)
        EraseOrderedInlineRangeOfItemSize8(reinterpret_cast<uint8_t*>(array), found, 1);

    RefCounted* ref = 0;
    if (apToRemove != 0)
        ref = reinterpret_cast<RefCounted*>(static_cast<uint8_t*>(apToRemove) + 0x20);

    BSMusicEvent holder;
    holder.pMusicType = ref;
    holder.eMsgType = 1;
    holder.pDebugMessage = &str_empty;
    BSMusicEvent_ProcessEvent(&holder);
}
}   // namespace ns_TESAudio_ScriptedMusicState_Remove

// @f4 0x140c8f170  game/audio/TESAudio.cpp:1713
namespace ns_TESAudio_ScriptedMusicState_SaveGame {
// addr: 0x140c8f170
// src: reasoned name, PC_PDB_2019 0x140c8f170, scripted music state save

class TESForm;
class BGSMusicType;

class LocalBGSSaveGameBuffer;

// BGSSaveGameBuffer::SaveVariableSizedValue
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(LocalBGSSaveGameBuffer* apBuffer, unsigned int auiValue);
// BGSSaveGameBuffer::SaveFormID
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(LocalBGSSaveGameBuffer* apBuffer, const TESForm* apForm, unsigned int auiFlags);

template <class T, unsigned int N>
struct BSTSmallArray
{
    unsigned int uiCapacity;    // +0x00, high bit set when using local storage
    union
    {
        T* pHeap;
        T aLocal[N];
    };                          // +0x08
    unsigned int uiSize;        // +0x18

    T* GetData() { return (uiCapacity & 0x80000000) ? aLocal : pHeap; }
    T& operator[](unsigned int i) { return GetData()[i]; }
};

template <class ARRAY>
__forceinline void SaveFormArray(LocalBGSSaveGameBuffer* apBuffer, ARRAY* apArray, unsigned int uiCount)
{
    BGSSaveGameBuffer_SaveVariableSizedValue(apBuffer, uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        BGSSaveGameBuffer_SaveFormID_TESForm(apBuffer, (const TESForm*)(*apArray)[i], 0);
}

struct ScriptedMusicState
{
    char pad00[0x10];
    BSTSmallArray<BGSMusicType*, 2> Curr;   // +0x10

    void TESAudio_ScriptedMusicState_SaveGame(LocalBGSSaveGameBuffer* apSaveGameBuffer);
};

// Writes the count of current music types, then each form id.
void ScriptedMusicState::TESAudio_ScriptedMusicState_SaveGame(LocalBGSSaveGameBuffer* apSaveGameBuffer)
{
    SaveFormArray(apSaveGameBuffer, &Curr, &Curr ? Curr.uiSize : 0);
}
}   // namespace ns_TESAudio_ScriptedMusicState_SaveGame

// @f4 0x140c8f200  game/audio/TESAudio.cpp:1722
namespace ns_TESAudio_ScriptedMusicState_LoadGame {
// src: PC_PDB_2019 0x140c8f200


class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSMusicType : public TESForm
{
public:
    uint8_t pad08[0x20];
    uint8_t ucFlags; // +0x28
};

class BGSMusicTypePtrArraySmall16
{
public:
    uint32_t uiAlloc;    // +0x00 (bit 31 = local storage)
    uint32_t pad04;
    union
    {
        BGSMusicType** pHeap;
        BGSMusicType* pLocal[2];
    };                   // +0x08
    BSTArrayBase base;   // +0x18

    bool SetSize(uint32_t auiSize);

    BGSMusicType** Data()
    {
        return (uiAlloc & 0x80000000) ? pLocal : pHeap;
    }

    void Remove(uint32_t auiIndex)
    {
        if (base.size == 1)
        {
            if (Data())
            {
                base.size = 0;
            }
        }
        else
        {
            uint32_t uiMoveCount = base.size - auiIndex - 1;
            base.MoveItems(Data(), auiIndex, auiIndex + 1, uiMoveCount, sizeof(BGSMusicType*));
            --base.size;
        }
    }
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        uint8_t pad00[0x10];
        BGSMusicTypePtrArraySmall16 CurrentTypesA; // +0x10

        // src: PC_PDB_2019 0x140c8f200
        void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    };
}

// src: PC_PDB_2019 0x140c8f200
void TESAudio::ScriptedMusicState::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    CurrentTypesA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        BGSMusicType*& pSlot = CurrentTypesA.Data()[i];
        uint32_t uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        pSlot = dynamic_cast<BGSMusicType*>(TESForm::GetFormByNumericID(uiFormID));
        if (!pSlot || (pSlot->ucFlags & 1))
        {
            CurrentTypesA.Remove(i);
            --uiCount;
            --i;
        }
    }
}
}   // namespace ns_TESAudio_ScriptedMusicState_LoadGame

// @f4 0x140c8f330  game/audio/TESAudio.cpp:1746
namespace ns_TESAudio_ScriptedMusicState_Revert {
// src: PC_PDB_2019 0x140c8f330 (TESAudio::ScriptedMusicState::Revert, Game/Audio/TESAudio.cpp)


class BGSMusicType
{
public:
    unsigned char unk00[0x20];
    BSIMusicType* AsMusicType() { return reinterpret_cast<BSIMusicType*>(unk00 + 0x20); }
};

extern const char str_empty[];

struct BSMusicEvent
{
    enum MUSIC_MESSAGE_TYPE
    {
        MUSIC_TYPE_ADD = 0,
        MUSIC_TYPE_START = 1,
        MUSIC_TYPE_REMOVE = 2
    };

    BSMusicEvent(BSIMusicType* pType, MUSIC_MESSAGE_TYPE eType) : pMusicType(pType), eMsgType(eType), pName(str_empty) {}

    static void ProcessEvent(const BSMusicEvent& kEvent);

    BSIMusicType* pMusicType;
    MUSIC_MESSAGE_TYPE eMsgType;
    const char* pName;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <class T, unsigned N>
class BSTSmallArray
{
public:
    T* GetBuffer() { return kCore.bLocal ? Local : pHeap; }
    T* begin() { return kBase.size == 0 ? 0 : GetBuffer(); }
    T* end() { return kBase.size == 0 ? 0 : GetBuffer() + kBase.size; }
    void clear()
    {
        if (GetBuffer())
        {
            kCore.Deallocate();
            kBase.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore kCore;
    union
    {
        T* pHeap;
        T Local[N];
    };
    BSTArrayBase kBase;
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        void Revert();

        void* pSinkVtable;
        unsigned char unk08[0x8];
        BSTSmallArray<BGSMusicType*, 2> CurrentTypesA;
    };

    void ScriptedMusicState::Revert()
    {
        for (BGSMusicType** ppType = CurrentTypesA.begin(), **ppEnd = CurrentTypesA.end(); ppType != ppEnd; ++ppType)
        {
            if (*ppType)
                BSMusicEvent::ProcessEvent(BSMusicEvent((*ppType)->AsMusicType(), BSMusicEvent::MUSIC_TYPE_REMOVE));
        }
        CurrentTypesA.clear();
    }
}
}   // namespace ns_TESAudio_ScriptedMusicState_Revert

// @f4 0x140c8f400  game/audio/TESAudio.cpp:119
namespace ns_HandleWeatherFadeOutIniChange {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t WeatherFadeOutMS;

void HandleWeatherFadeOutIniChange(ValueHolder* arSetting)
{
    WeatherFadeOutMS = BSAudioUtil_ClampFadeTimeSeconds(arSetting->value);
}
}   // namespace ns_HandleWeatherFadeOutIniChange

// @f4 0x140c8f420  game/audio/TESAudio.cpp:120
namespace ns_HandleWeatherFadeInIniChange {
// Converts a duration in seconds to whole milliseconds, saturating at 0xffff.
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float seconds);

extern unsigned short WeatherFadeInMS;

// Stores the settings object's third float, a duration in seconds, as the
// global timeout in milliseconds.
void HandleWeatherFadeInIniChange(const float* arSetting)
{
    WeatherFadeInMS = BSAudioUtil_ClampFadeTimeSeconds(arSetting[2]);
}
}   // namespace ns_HandleWeatherFadeInIniChange

// @f4 0x140c8f440  game/audio/TESAudio.cpp:125
namespace ns_ApplyWeatherAtten {
class CategoryBase
{
public:
    virtual ~CategoryBase();
    char pad8[0x28];
};


class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void FadeTo(bool abImmediate, uint16_t ausVolume, uint16_t ausTime);
    void* pCategory;
};

BGSSoundCategory* BGSAudio_QWeatherSoundCategory();

extern uint16_t WeatherFadeOutMS;
extern uint16_t WeatherFadeInMS;

struct AcousticSpace
{
    char pad0[0x80];
    uint16_t usWeatherAttenuation;
};

namespace {
void ApplyWeatherAtten(AcousticSpace* apSpace)
{
    BGSSoundCategory* pCategory = BGSAudio_QWeatherSoundCategory();
    if (pCategory)
    {
        BSSoundCategoryHandle weatherCatHndl(pCategory);
        uint16_t usAtten = apSpace ? apSpace->usWeatherAttenuation : 0;
        weatherCatHndl.FadeTo(false, usAtten, !usAtten ? WeatherFadeInMS : WeatherFadeOutMS);
    }
}
}

void (*g_keep)(AcousticSpace*) = ApplyWeatherAtten;
}   // namespace ns_ApplyWeatherAtten

// @f4 0x140c8f4b0  game/audio/TESAudio.cpp:141
float BSRandom_Float(float low, float high);
uint32_t BSRandom_UnsignedInt();

struct Offset2D
{
    float x;
    float y;

    void RandomizeXZPosition(float low, float high);
};

// Adds an independent random offset to each axis, flipping its sign about half of the time.
void Offset2D::RandomizeXZPosition(float low, float high)
{
    float deltaX = BSRandom_Float(low, high);
    if (BSRandom_UnsignedInt() < 0x7fffffff)
    {
        deltaX *= -1.0f;
    }
    x += deltaX;
    float deltaY = BSRandom_Float(low, low);
    if (BSRandom_UnsignedInt() < 0x7fffffff)
    {
        deltaY *= -1.0f;
    }
    y += deltaY;
}

// @f4 0x140c8f540  game/audio/TESAudio.cpp:458
namespace ns_PauseUnpauseCategory {
extern "C" void BSSoundCategoryHandle_ctor(void* self);
extern "C" void BSSoundCategoryHandle_Pause(void* self, uint8_t a, uint16_t b);
extern "C" void BSSoundCategoryHandle_Unpause(void* self, uint8_t a, uint16_t b);

extern "C" void PauseUnpauseCategory(uint8_t aPause, void* arg, uint8_t aExclusive, uint16_t aFadeMS)
{
    if (arg == nullptr) {
        return;
    }
    uint8_t local[8];
    BSSoundCategoryHandle_ctor(local);
    if (aPause != 0) {
        BSSoundCategoryHandle_Pause(local, aExclusive, aFadeMS);
    } else {
        BSSoundCategoryHandle_Unpause(local, aExclusive, aFadeMS);
    }
}
}   // namespace ns_PauseUnpauseCategory

// @f4 0x140c8f7b0  game/audio/TESAudio.cpp:492
namespace ns_MenuModeHandler_HandleMenuFadeOutIniChange {
struct Setting
{
    uint8_t unknown000[8];
    float uValue_i;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t MenuModeHandler_MenuFadeOutMS;

void MenuModeHandler_HandleMenuFadeOutIniChange(const Setting& arSetting)
{
    MenuModeHandler_MenuFadeOutMS = BSAudioUtil_ClampFadeTimeSeconds(arSetting.uValue_i);
}
}   // namespace ns_MenuModeHandler_HandleMenuFadeOutIniChange

// @f4 0x140c8f7d0  game/audio/TESAudio.cpp:493
namespace ns_MenuModeHandler_HandleMenuFadeInIniChange {
struct Setting
{
    uint8_t unknown000[8];
    float uValue_i;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t MenuModeHandler_MenuFadeInMS;

void MenuModeHandler_HandleMenuFadeInIniChange(const Setting& arSetting)
{
    MenuModeHandler_MenuFadeInMS = BSAudioUtil_ClampFadeTimeSeconds(arSetting.uValue_i);
}
}   // namespace ns_MenuModeHandler_HandleMenuFadeInIniChange

// @f4 0x140c8fd80  game/audio/TESAudio.cpp:527
namespace ns_TESAudio_lambda_7d06f4ab_operator_call {
struct Form {
    uint8_t pad00[0x10];
    uint32_t flags10;
    uint8_t pad14[0x4c];
    uint32_t flags60;
};

struct Entry {
    Form* key;
    Entry* next;
    __forceinline Entry(Form* k, Entry* n) : key(k), next(n) {}
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy(void* pBase);
extern uint32_t MenuModeHandler_PausableUICats_at_8;
extern uint32_t MenuModeHandler_PausableUICats_uiSize;
extern uint32_t MenuModeHandler_PausableUICats_uiFree;
extern uint32_t MenuModeHandler_PausableUICats_uiLastFree;
extern Entry* MenuModeHandler_PausableUICats_pTerminator;
extern Entry* MenuModeHandler_PausableUICats_pTable;
}

static __forceinline uint32_t Hash(Form* k) {
    uint32_t uiHash;
    BSCRC32_GenerateCRC_uint64(&uiHash, (uint64_t)k, 0);
    return uiHash;
}

static __forceinline Entry* GetFreeEntry(Entry* pEntries) {
    Entry* pSpare = 0;
    if (MenuModeHandler_PausableUICats_uiFree) {
        uint32_t uiMask = MenuModeHandler_PausableUICats_uiSize - 1;
        do {
            MenuModeHandler_PausableUICats_uiLastFree = (MenuModeHandler_PausableUICats_uiLastFree - 1) & uiMask;
            Entry* pCand = &pEntries[MenuModeHandler_PausableUICats_uiLastFree];
            if (!pCand->next) {
                pSpare = pCand;
            }
        } while (!pSpare);
        --MenuModeHandler_PausableUICats_uiFree;
    }
    return pSpare;
}

static __forceinline int SetAtIfNotPresent(Entry* pEntries, uint32_t uiHash, Form* k) {
    int result = 0;
    if (pEntries) {
        Entry* pSlot = &pEntries[(MenuModeHandler_PausableUICats_uiSize - 1) & uiHash];
        if (!pSlot->next) {
            new (pSlot) Entry(k, MenuModeHandler_PausableUICats_pTerminator);
            --MenuModeHandler_PausableUICats_uiFree;
            result = 1;
        } else {
            Entry* pCur = pSlot;
            bool bFound = false;
            do {
                if (pCur->key == k) {
                    bFound = true;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != MenuModeHandler_PausableUICats_pTerminator);
            if (bFound) {
                result = -1;
            } else {
                Entry* pSpare = GetFreeEntry(pEntries);
                if (pSpare) {
                    uint32_t uiHomeHash = Hash(pSlot->key);
                    Entry* pHome = &pEntries[(MenuModeHandler_PausableUICats_uiSize - 1) & uiHomeHash];
                    if (pSlot == pHome) {
                        new (pSpare) Entry(k, pSlot->next);
                        pSlot->next = pSpare;
                    } else {
                        Entry* pPrev = pHome;
                        while (pPrev->next != pSlot) {
                            pPrev = pPrev->next;
                        }
                        memcpy_s(pSpare, sizeof(Entry), pSlot, sizeof(Entry));
                        pPrev->next = pSpare;
                        new (pSlot) Entry(k, MenuModeHandler_PausableUICats_pTerminator);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Filters a form by flags and inserts matching entries into the global scatter set.
// src: PC_PDB_2019 0x140c8fd80
uint32_t CollectForm(void* pSelf, Form* apForm) {
    (void)pSelf;
    if (!((uint8_t)(apForm->flags10 >> 5) & 1) && ((uint8_t)(apForm->flags60 >> 6) & 1)) {
        uint32_t uiHash = Hash(apForm);
        while (!SetAtIfNotPresent(MenuModeHandler_PausableUICats_pTable, uiHash, apForm)) {
            BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy(&MenuModeHandler_PausableUICats_at_8);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_7d06f4ab_operator_call

// @f4 0x140c8ff40  game/audio/TESAudio.cpp:543
namespace ns_TESAudio_lambda_ea1aad2f_operator_call {

void BSFixedString_ctor_2(void* string, const BSFixedString& other); // copy constructor
void BSFixedString_dtor(void* string);                             // destructor

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

bool UI_GetMenuOpen_BSFixedString(Manager* manager);

struct Event
{
    void* name; // 0x00, a BSFixedString
    bool  flag; // 0x08
};

struct Source;
extern Source MenuModeHandler_MenuListener;

void MenuModeHandler_MenuModeCounterListener_ProcessEvent(Source* source, Event* event, void* unk);

struct Sink
{
    uint32_t TESAudio_lambda_ea1aad2f_operator_call(const BSFixedString& name);
};

// Sends a named event with its flag set while the manager allows it; always asks to continue.
uint32_t Sink::TESAudio_lambda_ea1aad2f_operator_call(const BSFixedString& aMenuName)
{
    if (UI_GetMenuOpen_BSFixedString(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer))
    {
        Event evt;
        BSFixedString_ctor_2(&evt.name, aMenuName);
        evt.flag = true;
        MenuModeHandler_MenuModeCounterListener_ProcessEvent(&MenuModeHandler_MenuListener, &evt, NULL);
        BSFixedString_dtor(&evt.name);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_ea1aad2f_operator_call

// @f4 0x140c8ffa0  game/audio/TESAudio.cpp:550
namespace ns_TESAudio_lambda_ea1aad2f_helper_func_cdecl {
uint8_t UI_GetMenuOpen_BSFixedString(char*, char*);
void BSFixedString_ctor_2(void*, char*);
void MenuModeHandler_MenuModeCounterListener_ProcessEvent(char*, void*, uint32_t);
void BSFixedString_dtor(void*);
extern char MenuModeHandler_MenuListener[];
extern char* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TESAudio_lambda_ea1aad2f_helper_func_cdecl(char* aMenuName)
{
    struct Local20 {
        uint64_t f0;
        uint8_t f8;
    };
    Local20 out1;
    char* value1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    uint8_t result2 = UI_GetMenuOpen_BSFixedString(value1, aMenuName);
    if (result2 != 0) {
        BSFixedString_ctor_2(&out1, aMenuName);
        out1.f8 = 0x1;
        MenuModeHandler_MenuModeCounterListener_ProcessEvent(MenuModeHandler_MenuListener, &out1, 0);
        BSFixedString_dtor(&out1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_ea1aad2f_helper_func_cdecl

// @f4 0x140c90050  game/audio/TESAudio.cpp:579
namespace ns_MenuModeHandler_IsSFXCategory {
// src: RTTI (class key)
class BGSSoundCategory;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

namespace BGSAudio {
// BGSAudio::QPlayerVoiceSoundCategory: the category of the player's voice.  src: modding community (Buffout 4 PDB)
BGSSoundCategory* QPlayerVoiceSoundCategory();
}

// One slot of the set of sound categories that menus leave alone.  src: reasoned (key, next: 16 bytes)
struct SoundCategoryEntry {
    const BGSSoundCategory* key;
    SoundCategoryEntry* next;
};

// A set of sound categories.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end marker at +0x18,
// the entries at +0x28)
struct SoundCategorySet {
    SoundCategoryEntry* Find(const BGSSoundCategory* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SoundCategoryEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                return entry;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }

    bool Contains(const BGSSoundCategory* const& key) const { return Find(key) != 0; }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SoundCategoryEntry* sentinel;
    uint64_t pad20;
    SoundCategoryEntry* entries;
};

// The sound categories that are not sound effects for the menu mode.  src: reasoned (read below)
extern SoundCategorySet MenuModeHandler_PausableUICats;

// `anonymous namespace'::MenuModeHandler::IsSFXCategory: whether a sound category counts as sound effects while a
// menu is open (not the player's voice and not in the excluded set).  src: modding community (Buffout 4 PDB); the
// placeholder name, because a name in an anonymous namespace cannot be written in another file
bool MenuModeHandler_IsSFXCategory(BGSSoundCategory* apCat)
{
    return apCat != BGSAudio::QPlayerVoiceSoundCategory() && !MenuModeHandler_PausableUICats.Contains(apCat);
}
}   // namespace ns_MenuModeHandler_IsSFXCategory

// @f4 0x140c900d0  game/audio/TESAudio.cpp:588
namespace ns_MenuModeHandler_PauseUnpauseSFXCategories {

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BSISoundCategory HighlightSpeech;
extern BSISoundCategory NonHighlightSpeech;

struct SoundCategoryConfig {
    uint64_t unk00[12];
    uint32_t uiFlags;

    bool IsBit3() const { return ((uiFlags >> 3) & 1) != 0; }
    bool IsBit4() const { return ((uiFlags >> 4) & 1) != 0; }
};

struct BSSoundCategoryHandle {
    BSISoundCategory* pCategory;

    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeMS);
    void Unpause(bool abUnpause, unsigned short ausFadeMS);
};

struct PauseSFXFunctor {
    unsigned short* pFadeMS;
    bool* pPause;
};

void TESDataHandler_ForEachFormOfType_lambda_4fc26ab7(void* apDataHandler, uint32_t auiFormType, PauseSFXFunctor* apFunctor);
SoundCategoryConfig* BGSAudio_QNonDialogVoiceSoundCategory();

static inline void PauseOrUnpauseCategory(BSISoundCategory* apCategory, bool aPause, unsigned short aFadeMS)
{
    BSSoundCategoryHandle kHandle(apCategory);
    if (aPause) {
        kHandle.Pause(true, aFadeMS);
    } else {
        kHandle.Unpause(true, aFadeMS);
    }
}

namespace {

namespace MenuModeHandler {

// src: PC_PDB_2019 0x140c900d0
void PauseUnpauseSFXCategories(bool aPause, unsigned short aFadeMS)
{
    PauseSFXFunctor kFunctor;
    kFunctor.pFadeMS = &aFadeMS;
    kFunctor.pPause = &aPause;
    TESDataHandler_ForEachFormOfType_lambda_4fc26ab7(BSTSingletonSDMBase_pinstanceS_TESDataHandler, SNCT_ID, &kFunctor);

    SoundCategoryConfig* pConfig = BGSAudio_QNonDialogVoiceSoundCategory();
    if (pConfig) {
        if (pConfig->IsBit3() || pConfig->IsBit4()) {
            unsigned short usFadeMS = pConfig->IsBit3() ? 0 : aFadeMS;
            PauseOrUnpauseCategory(&HighlightSpeech, aPause, usFadeMS);
            PauseOrUnpauseCategory(&NonHighlightSpeech, aPause, usFadeMS);
        }
    }
}

}
}
}   // namespace ns_MenuModeHandler_PauseUnpauseSFXCategories

// @f4 0x140c901f0  game/audio/TESAudio.cpp:591
namespace ns_TESAudio_lambda_4fc26ab7_operator_call {
uint8_t PauseUnpauseCategory(uint8_t, int64_t, uint8_t, uint16_t);
char MenuModeHandler_IsSFXCategory(int64_t);
inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }
inline bool bit_4(uint32_t f) { return (f >> 4) & 1; }

uint64_t TESAudio_lambda_4fc26ab7_operator_call(uint64_t *self,int64_t apForm)
{
    char sFXCategory;
    uint8_t v2;
    uint16_t v3;

    if (!bit_5(((fields::TESForm *)apForm)->iFormFlags)) {
        sFXCategory = MenuModeHandler_IsSFXCategory(apForm);
        if (sFXCategory != '\0') {
            v2 = *(uint32_t *)(apForm + 0x60) >> 3;
            if (((v2 & 1) != 0) || (bit_4(*(uint32_t *)(apForm + 0x60)))) {
                if ((v2 & 1) != 0) {
                    v3 = 0;
                }
                else {
                    v3 = *(uint16_t *)*self;
                }
                PauseUnpauseCategory(*(uint8_t *)self[1],apForm + 0x30,1,v3);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_4fc26ab7_operator_call

// @f4 0x140c90280  game/audio/TESAudio.cpp:631
namespace ns_TESAudio_lambda_2eb0e3dc_operator_call {
struct SceneOperationHandle {
  uintptr_t value;
};
extern void BSSoundCategoryHandle_ctor(SceneOperationHandle *handle, void *component);
extern void BSSoundCategoryHandle_Pause(SceneOperationHandle *handle, bool enabled,
                          void *context);
extern void BSSoundCategoryHandle_Unpause(SceneOperationHandle *handle, bool enabled,
                          void *context);
// src: reasoned — chooses one of two scene operations from a captured boolean.
uint32_t ApplyCapturedSceneOperation(const bool *enabled, void *apCat) {
  void *component = apCat ? static_cast<uint8_t *>(apCat) + 0x30 : 0;
  bool state = *enabled;
  if (component) {
    SceneOperationHandle handle;
    BSSoundCategoryHandle_ctor(&handle, component);
    if (state)
      BSSoundCategoryHandle_Pause(&handle, true, 0);
    else
      BSSoundCategoryHandle_Unpause(&handle, true, 0);
  }
  return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_2eb0e3dc_operator_call

// @f4 0x140c902e0  game/audio/TESAudio.cpp:679
namespace ns_PlayerOPMMgr_InitOPMArray {
extern unsigned char BSTSingletonSDMBase_pinstanceS_TESDataHandler[];
extern unsigned char PlayerOPMMgr_OPMArray[];
extern unsigned char PlayerOPMMgr_OPMArray_iSize[];
void TESDataHandler_ForEachFormOfType_lambda_4d886659(__int64, int, __int64);
void BSTArrayHeapAllocator_Deallocate(__int64);

void PlayerOPMMgr_InitOPMArray()
{
    if (*(__int64*)PlayerOPMMgr_OPMArray != 0)
    {
        __int64 arrayPtr = (__int64)PlayerOPMMgr_OPMArray;
        BSTArrayHeapAllocator_Deallocate(arrayPtr);
        *(int*)PlayerOPMMgr_OPMArray_iSize = 0;
    }
    __int64 manager = *(__int64*)BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    __int64 cellAddr;
    {
        __int64 cell;
        cellAddr = (__int64)&cell;
    }
    return TESDataHandler_ForEachFormOfType_lambda_4d886659(manager, SOPM_ID, cellAddr);
}
}   // namespace ns_PlayerOPMMgr_InitOPMArray

// @f4 0x140c90330  game/audio/TESAudio.cpp:682
namespace ns_TESAudio_lambda_4d886659_operator_call {
uint64_t BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(uint64_t);

extern unsigned char PlayerOPMMgr_OPMArray[];

uint32_t TESAudio_lambda_4d886659_operator_call(uint64_t self, uint64_t apForm)
{
    if (apForm == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apForm + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return BSContainer::Continue;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apForm + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return BSContainer::Continue;
    }
    BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(reinterpret_cast<uintptr_t>(PlayerOPMMgr_OPMArray));
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_4d886659_operator_call

// @f4 0x140c90370  game/audio/TESAudio.cpp:689
namespace ns_TESAudio_lambda_4d886659_helper_func_cdecl {
uint64_t BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(uint64_t, uint64_t);

extern unsigned char PlayerOPMMgr_OPMArray[];

uint32_t TESAudio_lambda_4d886659_helper_func_cdecl(uint64_t apForm)
{
    if (apForm == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apForm + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return BSContainer::Continue;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apForm + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return BSContainer::Continue;
    }
    BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(reinterpret_cast<uintptr_t>(PlayerOPMMgr_OPMArray), apForm);
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_4d886659_helper_func_cdecl

// @f4 0x140c903c0  game/audio/TESAudio.cpp:695
namespace ns_PlayerOPMMgr_SetSoundFrequencyMult {
struct AudioManager;
struct AudioSource;
struct AudioSourceList
{
    AudioSource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct AudioSourceIterator
{
    AudioSource** cursor;

    explicit AudioSourceIterator(AudioSource** cursor) : cursor(cursor) {}
    AudioSource* Get() const { return *cursor; }
    void Advance() { ++cursor; }
    bool operator!=(const AudioSourceIterator& other) const { return cursor != other.cursor; }
};

extern AudioSourceList PlayerOPMMgr_OPMArray;

AudioManager* BSAudioManager_QInstance();
void BSAudioManager_SetOPMFrequencyOverride(AudioManager* manager, AudioSource* source, float value);

void PlayerOPMMgr_SetSoundFrequencyMult(float afMultiplier)
{
    AudioSource** entries = PlayerOPMMgr_OPMArray.entries;
    const uint32_t count = PlayerOPMMgr_OPMArray.count;
    AudioSource** end = 0;
    AudioSourceIterator current(count == 0 ? end : entries);
    if (count)
        end = entries + count;
    const AudioSourceIterator finish(end);
    for (; current != finish; current.Advance())
    {
        AudioSource* source = current.Get();
        BSAudioManager_SetOPMFrequencyOverride(BSAudioManager_QInstance(), source, afMultiplier);
    }
}
}   // namespace ns_PlayerOPMMgr_SetSoundFrequencyMult

// @f4 0x140c90440  game/audio/TESAudio.cpp:787
namespace ns_GetSliderSettingFor {
// One entry of the fixed eight-slot table; the id sits at +0x08.
// src: reasoned name
struct TableEntry {
    uint32_t m_hash;     // +0x00
    uint32_t m_pad04;
    uint32_t m_id;       // +0x08
    uint8_t m_pad0c[0x44];
};

// The engine's fixed table.  src: reasoned name
extern "C" TableEntry AudioVolumeSettings[];

// Finds the entry for a key, or claims an empty slot for it.  src: reasoned name
bool InsertEntry(int32_t auiCategoryID, TableEntry** arpSettingsOut)
{
    bool found = false;
    int32_t result = -1;
    *arpSettingsOut = NULL;

    for (uint32_t i = 0; i < 8 && *arpSettingsOut == NULL; ++i) {
        uint32_t id = AudioVolumeSettings[i].m_id;
        if (result < 0 && id == 0) {
            result = i;
        } else if (id == auiCategoryID) {
            found = true;
            *arpSettingsOut = &AudioVolumeSettings[i];
        }
    }

    if (*arpSettingsOut == NULL && result >= 0) {
        *arpSettingsOut = &AudioVolumeSettings[result];
        AudioVolumeSettings[result].m_id = auiCategoryID;
    }

    return found;
}
}   // namespace ns_GetSliderSettingFor

// @f4 0x140c90500  game/audio/TESAudio.cpp:819
namespace ns_ScrubSettings {
// Validates the eight global slots: any slot whose form is missing, not of type 0x86 or lacks flag bit 1 is reset to
// no form with a scale of 1.0.

struct SlotForm
{
	bool IsFlag1Set() const { return ((flags60 >> 1) & 1) != 0; }

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint16_t unk18;     // 18
	uint8_t formType;   // 1A
	uint8_t unk1B;      // 1B
	uint32_t unk1C;     // 1C
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint32_t flags60;   // 60
};

SlotForm* TESForm_GetFormByNumericID(uint32_t a_formID);  // looks up a form by id

struct GlobalSlot
{
	uint32_t formID;  // 00
	uint32_t unk04;   // 04
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	float scale;      // 18
	uint32_t unk1C;   // 1C
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint64_t unk38;   // 38
	uint64_t unk40;   // 40
	uint64_t unk48;   // 48
};

extern GlobalSlot AudioVolumeSettings_0_uIDSetting_uValue_str[8];

void ScrubSettings()
{
	GlobalSlot* slot = AudioVolumeSettings_0_uIDSetting_uValue_str;
	for (int64_t i = 8; i != 0; --i) {
		SlotForm* form = TESForm_GetFormByNumericID(slot->formID);
		if (!form || form->formType != 0x86 || !form->IsFlag1Set()) {
			slot->formID = 0;
			slot->scale = 1.0f;
		}
		++slot;
	}
}
}   // namespace ns_ScrubSettings

// @f4 0x140c90570  game/audio/TESAudio.cpp:2191
namespace ns_TESAudio_VoiceCategoryMgmt_InitVoiceCategorizer {
extern unsigned char TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs[];
void TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI();
void TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI();
void TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI();
void TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI();
void SettingHandlerMap_InstallSettingHandler(void*, void (*)());

void TESAudio_VoiceCategoryMgmt_InitVoiceCategorizer()
{
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs, TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI);
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_InitVoiceCategorizer

// @f4 0x140c905d0  game/audio/TESAudio.cpp:1011
namespace ns_TESAudio_lambda_cb8c165d_operator_call {
struct TableEntry
{
    char pad[0x20];
    float weight;           // 0x20
};

struct Notifier
{
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void SetValue(float value);     // 0x18
};

struct BGSSoundCategory
{
    char pad00[0x10];
    uint32_t iFormFlags;                       // 0x10
    int iFormID;                           // 0x14
    char pad18[0x30 - 0x18];
    Notifier notifier;            // 0x30
    char pad38[0x60 - 0x38];
    uint32_t uiAppFlags;                       // 0x60
    char pad64[0x74 - 0x64];
    uint16_t usDefaultMenuValue;                         // 0x74

    bool IsX() const { return ((iFormFlags >> 5) & 1) == 1; }
    bool IsY() const { return ((uiAppFlags >> 1) & 1) == 1; }
};

extern float real_37800080;

bool InsertEntry(int key, TableEntry** out);
void BGSSoundCategory_LoadVolumeFromSettings(BGSSoundCategory* obj, float weight);

int TESAudio_lambda_cb8c165d_operator_call(void* unused, BGSSoundCategory* obj)
{
    if (obj && !obj->IsX() && obj->IsY())
    {
        TableEntry* entry = 0;
        if (!InsertEntry(obj->iFormID, &entry))
        {
            obj->notifier.SetValue((float)obj->usDefaultMenuValue * real_37800080);
            return BSContainer::Continue;
        }
        if (entry)
            BGSSoundCategory_LoadVolumeFromSettings(obj, entry->weight);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_cb8c165d_operator_call

// @f4 0x140c90680  game/audio/TESAudio.cpp:1885
namespace ns_TESAudio_SnapshotSaveGame {
// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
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
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry;   // one active sound snapshot
    }
}

// The lambda that saves each snapshot to the buffer it captures.
struct SaveSnapshotFunctor
{
    explicit SaveSnapshotFunctor(BGSSaveGameBuffer*& arpSaveGameBuffer) : ppBuffer(&arpSaveGameBuffer) {}

    BGSSaveGameBuffer** ppBuffer;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void ForEach(const SaveSnapshotFunctor& arFunctor) throw();   // BSTArray<...>::ForEach<lambda>: saves each snapshot
};

extern BSSpinLock TESAudio_SnapshotLock;                        // the snapshot list's lock
extern BSTArray<TESAudio::SnapshotEntry> TESAudio_SnapQueue;       // the active sound snapshots

// src: PC_PDB_2019 (TESAudio)
namespace TESAudio
{
    void SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Saves the active sound snapshots: their count, then each one.
// src: PC_PDB_2019 0x140c90680
void TESAudio::SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSAutoLock<BSSpinLock> kLock(TESAudio_SnapshotLock);
    const unsigned int uicount = TESAudio_SnapQueue.size;
    apSaveGameBuffer->SaveData(uicount);
    TESAudio_SnapQueue.ForEach(SaveSnapshotFunctor(apSaveGameBuffer));
}
}   // namespace ns_TESAudio_SnapshotSaveGame

// @f4 0x140c90730  game/audio/TESAudio.cpp:1900
namespace ns_TESAudio_SnapshotLoadGame {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);


TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// A save game buffer being read.
class Unknown_Stream;

void BGSLoadGameBuffer_LoadDataEndian(Unknown_Stream* stream, void* data, uint32_t size, uint32_t count);
void BGSLoadGameBuffer_LoadFormID(Unknown_Stream* stream, uint32_t* formID);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An active snapshot and its value.
struct Unknown_Entry {
    BGSSoundCategorySnapshot* snapshot;
    float value;
};

static const uint32_t kUnknown_EntrySize = sizeof(Unknown_Entry);

// The active snapshots, kept in order by BSTBinaryHeap_MoveUp_TESAudio.
struct Unknown_Queue {
    void BSTBinaryHeap_MoveUp_TESAudio(uint32_t index);

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(const Unknown_Entry& entry)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_EntrySize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Entry*>(allocator.data) + index) Unknown_Entry(entry);
            BSTBinaryHeap_MoveUp_TESAudio(index);
        }
    }

    bool Top(Unknown_Entry& entry) const
    {
        if (base.size == 0) {
            return false;
        }
        entry = *static_cast<Unknown_Entry*>(allocator.data);
        return true;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BSSpinLock TESAudio_SnapshotLock;
extern Unknown_Queue TESAudio_SnapQueue;
extern float TESAudio_SnapshotLoadGame_data;

void TESAudio_TransitionActiveSnapshot(BGSSoundCategorySnapshot* snapshot, float fade);

// Reads the active sound category snapshots from the save and applies the first one.
void TESAudio_SnapshotLoadGame(Unknown_Stream* apLoadGameBuffer)
{
    BSSpinLock_Lock(&TESAudio_SnapshotLock, nullptr);
    TESAudio_SnapQueue.Clear();
    uint32_t uicount = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uicount, 4, 4);
    for (uint32_t i = 0; i < uicount; ++i) {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        Unknown_Entry newEntry;
        newEntry.snapshot = dynamic_cast<BGSSoundCategorySnapshot*>(TESForm_GetFormByNumericID(formID));
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &newEntry.value, 4, 4);
        TESAudio_SnapQueue.Push(newEntry);
    }
    Unknown_Entry highestPrioritySnap;
    TESAudio_TransitionActiveSnapshot(!TESAudio_SnapQueue.Top(highestPrioritySnap) ? nullptr : highestPrioritySnap.snapshot, TESAudio_SnapshotLoadGame_data);
    uint32_t lockCount = TESAudio_SnapshotLock.lockCount;
    if (lockCount - 1 == 0) {
        TESAudio_SnapshotLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&TESAudio_SnapshotLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&TESAudio_SnapshotLock.lockCount);
    }
}
}   // namespace ns_TESAudio_SnapshotLoadGame

// @f4 0x140c90920  game/audio/TESAudio.cpp:1923
namespace ns_TESAudio_SnapshotRevert {
extern BSSpinLock TESAudio_SnapshotLock;
extern BSTArrayHeapAllocator TESAudio_SnapQueue;
extern uint32_t TESAudio_SnapQueue_at_10;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);

void TESAudio_SnapshotRevert()
{
    BSSpinLock_Lock(&TESAudio_SnapshotLock, 0);

    if (TESAudio_SnapQueue.data != nullptr)
    {
        TESAudio_SnapQueue.Deallocate();
        TESAudio_SnapQueue_at_10 = 0;
    }

    uint32_t count = TESAudio_SnapshotLock.lockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        TESAudio_SnapshotLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&TESAudio_SnapshotLock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&TESAudio_SnapshotLock.lockCount);
    }
}
}   // namespace ns_TESAudio_SnapshotRevert

// @f4 0x140c91140  game/audio/TESAudio.cpp:1315
namespace ns_TESAudio_lambda_34daa4db_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void RefrAudioUtils_ControlParentedMarkers(void* self, uint8_t a, uint32_t b);

struct Cls {
    uint8_t* unk00;
};

extern "C" int TESAudio_lambda_34daa4db_operator_call(Cls* self, void* aMarkerHndl)
{
    void* spmarker = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aMarkerHndl, &spmarker);
    void* ptr = spmarker;
    if (ptr != nullptr) {
        uint8_t* rax = self->unk00;
        RefrAudioUtils_ControlParentedMarkers(ptr, *rax, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_34daa4db_operator_call

// @f4 0x140c911c0  game/audio/TESAudio.cpp:1328
namespace ns_RevertAcousticChildMarkers {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct Member10
{
    uint64_t unk00;
};
void BSTScatterTableBase_dtor_PipboyMapData(Member10* a_member);

// Operation applied to each item of the member's walk.
struct LocalOperation
{
    bool unk00;
};

// Visitor handed to the member's walk; it refers to the operation to apply.
struct LocalVisitor
{
    LocalVisitor(const LocalOperation& a_operation) : operation(&a_operation) {}

    const LocalOperation* operation;
};
void BSTScatterTableBase_ForEachImpl_lambda_5856d309(Member10* a_member, const LocalVisitor& a_visitor);

struct RefCountedData
{
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    Member10 unk10;
};

// Reference-counted pointer to the stored data.
struct DataPtr
{
    RefCountedData* ptr;

    ~DataPtr()
    {
        RefCountedData* data = ptr;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            BSTScatterTableBase_dtor_PipboyMapData(&data->unk10);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(data, false);
        }
    }
};

// One slot of the hash table: key, value and the chain link (null when the slot is empty).
struct Entry
{
    uint64_t key;
    DataPtr value;
    Entry* next;
};

struct Table
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

extern BSSpinLock AcousticChildLock;
extern Table AcousticChildMarkerMap;

// Empties the table under its lock, releasing every stored value.
void RevertAcousticChildMarkers()
{
    AcousticChildLock.Lock();
    Entry* entry = AcousticChildMarkerMap.entries;
    if (entry) {
        uint32_t i = AcousticChildMarkerMap.capacity;
        while (i) {
            --i;
            if (entry->next) {
                BSTScatterTableBase_ForEachImpl_lambda_5856d309(&entry->value.ptr->unk10, LocalVisitor(LocalOperation()));
                DataPtr value;
                value.ptr = entry->value.ptr;
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        AcousticChildMarkerMap.capacity = 0;
    }
    AcousticChildMarkerMap.freeCount = AcousticChildMarkerMap.capacity;
    AcousticChildMarkerMap.lastFree = AcousticChildMarkerMap.capacity;
    AcousticChildLock.Unlock();
}
}   // namespace ns_RevertAcousticChildMarkers

// @f4 0x140c912f0  game/audio/TESAudio.cpp:1331
namespace ns_TESAudio_lambda_f0a1b286_operator_call {
struct Target
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Flag
{
    uint8_t unknown000;
};

void BSTScatterTableBase_ForEachImpl_lambda_5856d309(void* object, Flag** flagPtr);

uint32_t TESAudio_lambda_f0a1b286_operator_call(void* context, void* source, Target* const& target)
{
    Flag flag = {};
    Flag* flagPtr = &flag;
    BSTScatterTableBase_ForEachImpl_lambda_5856d309(&target->unknown010, &flagPtr);
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_f0a1b286_operator_call

// @f4 0x140c91330  game/audio/TESAudio.cpp:1342
namespace ns_TESAudio_lambda_f0a1b286_helper_func_cdecl {
struct Argument
{
    uint8_t unknown000;
    uint8_t unknown001[7];
};

struct ChildMarkerSet
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Holder
{
    ChildMarkerSet* value;
};

void BSTScatterTableBase_ForEachImpl_lambda_5856d309(void* object, Argument** context);

int TESAudio_lambda_f0a1b286_helper_func_cdecl(Argument argument, Holder* holder)
{
    Argument* context;
    memset(&argument.unknown000, 0, 1);
    context = &argument;
    BSTScatterTableBase_ForEachImpl_lambda_5856d309(&holder->value->unknown010, &context);
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_f0a1b286_helper_func_cdecl

// @f4 0x140c91380  game/audio/TESAudio.cpp:1333
namespace ns_TESAudio_lambda_5856d309_operator_call {
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* handle, void** out);
void RefrAudioUtils_ControlParentedMarkers(void* ref, int edx, bool flag);

// Refcounted game object: the count lives 8 bytes past a sub-object whose first word is a vtable.
struct MarkerObject {
    char pad[0x20];
    void** vtbl;
    long refs;
};

// src: PC_PDB_2019 0x140c91380
int TESAudio_lambda_5856d309_operator_call(void* self, void* aMarkerRef) {
    void* spmarker = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aMarkerRef, &spmarker);
    MarkerObject* m = (MarkerObject*)spmarker;
    if (m) {
        RefrAudioUtils_ControlParentedMarkers(m, 0, true);
        void** sub = (void**)&m->vtbl;
        if (((_InterlockedExchangeAdd((long*)(sub + 1), -1) - 1) & 0x3ff) == 0) {
            typedef void (*VFn)(void*);
            ((VFn*)(*sub))[1](sub);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_5856d309_operator_call

// @f4 0x140c913e0  game/audio/TESAudio.cpp:1333
namespace ns_TESAudio_lambda_5856d309_helper_func_cdecl {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, void* b);
extern "C" void RefrAudioUtils_ControlParentedMarkers(void* self, int a, bool b);

struct Cls {
    uint32_t unk00;
};

extern "C" int TESAudio_lambda_5856d309_helper_func_cdecl(Cls* self)
{
    uint32_t val = self->unk00;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&val, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RefrAudioUtils_ControlParentedMarkers(ptr, 0, true);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_5856d309_helper_func_cdecl

// @f4 0x140c91460  game/audio/TESAudio.cpp:1829
namespace ns_TESAudio_TransitionActiveSnapshot {
// TESAudio TransitionActiveSnapshot (0x140c91460): starts a timed transition to a new sound category snapshot
// (or to the default one): clears the instanced ducking INIs and applies the snapshot to each sound category.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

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

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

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

namespace TESAudio
{
    namespace DuckingMgmt
    {
        class InstancedIni;
    }
}


namespace BGSAudio
{
    BGSSoundCategorySnapshot* QDefaultCategorySnapshot();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

// src: PC_PDB_2019 (TESDataHandler, reduced: the sound category form array)
class TESDataHandler
{
public:
    char cPad000[0xcf8];
    BSTArray<TESForm*> SoundCategoryA;   // cf8
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

// The instanced ducking INIs, per setting.
extern BSTHashMap<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTDefaultScatterTable> TESAudio_SnapTransitionM;

// The active snapshot transition.
extern const BGSSoundCategorySnapshot* TESAudio_pCurrentSnapshot;   // the new snapshot
extern unsigned __int64 TESAudio_uiSnapTransitionLastUpdate;                  // the start time
extern unsigned __int64 TESAudio_uiSnapTransitionEnd;                  // the end time

// The lambda of TransitionActiveSnapshot: applies the snapshot to one sound category.
class lambda_b8533e123c19b201f44378bca55b9501
{
public:
    lambda_b8533e123c19b201f44378bca55b9501(const BGSSoundCategorySnapshot*& arpSnap, float& arfMSecs) : rpsnapForCalcs(arpSnap), rftransitionMSecs(arfMSecs) {}
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    const BGSSoundCategorySnapshot*& rpsnapForCalcs;
    float& rftransitionMSecs;
};

namespace TESAudio
{
namespace
{

void TransitionActiveSnapshot(const BGSSoundCategorySnapshot* apNewSnap, float afTransitionSecs);

}
}

void* TESAudio_TransitionActiveSnapshot_ref = (void*)&TESAudio::TransitionActiveSnapshot;

namespace TESAudio
{
namespace
{

// src: PC_PDB_2019 0x140c91460
void TransitionActiveSnapshot(const BGSSoundCategorySnapshot* apNewSnap, float afTransitionSecs)
{
    const unsigned __int64 uiStart = GetTickCount64();
    float ftransitionMSecs = afTransitionSecs * 1000.0f;
    const unsigned __int64 uiDuration = (unsigned __int64)ftransitionMSecs;
    const BGSSoundCategorySnapshot* psnapForCalcs = apNewSnap ? apNewSnap : BGSAudio::QDefaultCategorySnapshot();
    TESAudio_SnapTransitionM.Clear();
    lambda_b8533e123c19b201f44378bca55b9501 kFunc(psnapForCalcs, ftransitionMSecs);
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->SoundCategoryA.ForEach(kFunc);
    TESAudio_uiSnapTransitionLastUpdate = uiStart;
    TESAudio_pCurrentSnapshot = apNewSnap;
    TESAudio_uiSnapTransitionEnd = uiStart + uiDuration;
}

}
}
}   // namespace ns_TESAudio_TransitionActiveSnapshot

// @f4 0x140c91730  game/audio/TESAudio.cpp:1890
namespace ns_TESAudio_lambda_c2931b7d_operator_call {
struct ByteBuffer {
    char pad0[8];
    char* data;
    unsigned int capacity;
    unsigned int used;
};
struct Writer { ByteBuffer* buf; };
struct WriterRef { Writer* w; };
struct FloatField {
    void* key;
    float value;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(ByteBuffer* a, void* b, int c);
void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* b, unsigned int n);

int TESAudio_lambda_c2931b7d_operator_call(WriterRef* ctx, FloatField* arEntry)
{
    WriterRef* c = ctx;
    FloatField* f = arEntry;
    BGSSaveGameBuffer_SaveFormID_TESForm(c->w->buf, f->key, 0);
    ByteBuffer* buf = c->w->buf;
    float value = f->value;
    unsigned int newUsed = buf->used + 4;
    if (newUsed > buf->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buf, newUsed);
    *(float*)(buf->data + buf->used) = value;
    buf->used = newUsed;
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_c2931b7d_operator_call

// @f4 0x140c91830  game/audio/TESAudio.cpp:1995
// src: RTTI
struct Other;

struct Thing
{
    char unknown00[0xB0];
    Other* m_pOther;
    unsigned int m_flags;
};

bool BGSScene_QPlayerDialogueScene(Other* other);

// Flag 5 of the partner object, or of our own flags when there is no partner.
static bool HasFlag5(Thing* self, Other* other)
{
    if (other)
        return BGSScene_QPlayerDialogueScene(other);
    return (self->m_flags >> 5) & 1;
}

bool TESAudio_VoiceCategoryMgmt_IsInterestingScene(Thing* self)
{
    if (!self)
        goto fail;

    {
        Other* other = self->m_pOther;
        if (HasFlag5(self, other))
            goto pass;

        // Bit 11 of our flags, inverted when flag 5 is set.
        unsigned int bit = HasFlag5(self, other) ? ((unsigned char)(~(unsigned char)(self->m_flags >> 11)) & 1) : ((unsigned char)(self->m_flags >> 11) & 1);
        if ((unsigned char)bit == 0)
            goto fail;
    }

pass:
    return true;

fail:
    return false;
}

// @f4 0x140c91920  game/audio/TESAudio.cpp:2026
// The tested object: a flags byte and a form-type word.
// src: reasoned name
struct TypedObject {
    uint8_t pad00[0x30];
    uint8_t flags30;  // 0x30
    uint8_t pad31;    // 0x31
    uint16_t type32;  // 0x32
};

// Tells whether the object is usable: it has no flags, no type word and one of
// the accepted form types.
// src: reasoned name
bool TypedObject_IsUsable(TypedObject* self)
{
    bool excluded;
    if (self == NULL) {
        excluded = false;
    } else if ((self->flags30 & 6) == 2) {
        excluded = false;
    } else {
        int32_t type = self->type32;
        if ((uint32_t)(type - 0x19) <= 0x14) {
            excluded = false;
        } else {
            excluded = true;
            if (type >= 0x69 && (type <= 0x6b || (uint32_t)(type - 0x6e) <= 2))
                excluded = false;
        }
    }
    return !excluded;
}

// @f4 0x140c91960  game/audio/TESAudio.cpp:2183
namespace ns_TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI {
struct Setting
{
    uint8_t unknown000[8];
    float uValue_i;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS;

void TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI(const Setting& arSetting)
{
    TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS = BSAudioUtil_ClampFadeTimeSeconds(arSetting.uValue_i);
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI

// @f4 0x140c91980  game/audio/TESAudio.cpp:2184
namespace ns_TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI {
struct Setting;

struct Setting
{
	char pad00[0x8];
	float uValue_i;
};

extern unsigned int TESAudio_VoiceCategoryMgmt_DialogueCtrlr_CooldownMS;
extern unsigned int TESAudio_VoiceCategoryMgmt_DialogueCamCtrlr_CooldownMS;
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);

void TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI(const Setting& arSetting)
{
	unsigned short r0 = BSAudioUtil_ClampFadeTimeSeconds(arSetting.uValue_i);
	TESAudio_VoiceCategoryMgmt_DialogueCtrlr_CooldownMS = (unsigned short)r0;
	unsigned int v0 = (unsigned short)r0;
	float v1 = arSetting.uValue_i;
	unsigned short clampFadeTimeSeconds = BSAudioUtil_ClampFadeTimeSeconds(v1);
	unsigned int v2 = (unsigned short)clampFadeTimeSeconds;
	TESAudio_VoiceCategoryMgmt_DialogueCamCtrlr_CooldownMS = v2;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI

// @f4 0x140c919c0  game/audio/TESAudio.cpp:2186
namespace ns_TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI {
struct Setting;

struct Setting
{
	char pad00[0x8];
	float uValue_i;
};

extern unsigned int TESAudio_VoiceCategoryMgmt_InterestingCtrlr_CooldownMS;
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);

void TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI(const Setting& arSetting)
{
	float v0 = arSetting.uValue_i;
	unsigned short clampFadeTimeSeconds = BSAudioUtil_ClampFadeTimeSeconds(v0);
	unsigned int v1 = (unsigned short)clampFadeTimeSeconds;
	TESAudio_VoiceCategoryMgmt_InterestingCtrlr_CooldownMS = v1;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI

// @f4 0x140c919f0  game/audio/TESAudio.cpp:2187
namespace ns_TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI {
struct Setting;

struct Setting
{
	char pad00[0x8];
	float uValue_i;
};

extern unsigned int TESAudio_VoiceCategoryMgmt_HighlightCtrlr_CooldownMS;
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);

void TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI(const Setting& arSetting)
{
	float v0 = arSetting.uValue_i;
	unsigned short clampFadeTimeSeconds = BSAudioUtil_ClampFadeTimeSeconds(v0);
	unsigned int v1 = (unsigned short)clampFadeTimeSeconds;
	TESAudio_VoiceCategoryMgmt_HighlightCtrlr_CooldownMS = v1;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI

// @f4 0x140c91a20  game/audio/TESAudio.cpp:2667
namespace ns_TESAudio_DuckingMgmt_ResolveQueuedDialogueDucking {
extern unsigned char TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int, unsigned char);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DuckingMgmt_ResolveQueuedDialogueDucking()
{
    BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
    if (TESAudio_DuckingMgmt_DialogueMenuDuckingQueued != 0)
    {
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = 0;
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(2, 1);
    }
    BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace ns_TESAudio_DuckingMgmt_ResolveQueuedDialogueDucking

// @f4 0x140c91a80  game/audio/TESAudio.cpp:2260
namespace ns_TESAudio_lambda_804b1305_operator_call {
// TESAudio_lambda_804b1305_operator_call: the closest-actor distance of a scene, through a per-scene cache.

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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
    template <class> friend class BSTScatterTableKernel;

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

private:
    void Rehash();

protected:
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

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};


template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

// Caches each scene's closest-actor distance for one pass.
class SceneDistanceCache
{
public:
    float TESAudio_lambda_804b1305_operator_call(const BGSScene* apScene);

    BSTScrapHashMap<const BGSScene*, float>* pDistances;
};

float SceneDistanceCache::TESAudio_lambda_804b1305_operator_call(const BGSScene* arScene)
{
    float dist;
    if (pDistances->GetValue(arScene, dist))
        return dist;
    dist = arScene->CalcClosestActorDistSq();
    pDistances->SetAt(arScene, dist);
    return dist;
}
}   // namespace ns_TESAudio_lambda_804b1305_operator_call

// @f4 0x140c91cd0  game/audio/TESAudio.cpp:2279
namespace ns_TESAudio_lambda_26f296d4_operator_call {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BGSSoundCategory {
public:
  char formHeader[0x30];
  BSISoundCategory category;
};
class Foo;
class Bar;

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refs;
  void Release() {
    if (!(_InterlockedDecrement(&refs) & 1023))
      DeleteThis();
  }
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void vfunc05();
  virtual void vfunc06();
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
  virtual void vfunc50();
  virtual void vfunc51();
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
  virtual void vfunc76();
  virtual void vfunc77();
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
  virtual void *GetCurrentScene();
  char pad1[0x1a - 8];
  unsigned char formType;
  char pad2[0x20 - 0x1b];
  NiRefObject handle;
  char pad3[0xd0 - 0x30];
  float x, y, z;
};

class Actor : public TESObjectREFR {
public:
  char pad4[0x440 - 0xdc - 4];
  unsigned flags;
  bool IsFlagged() const { return (flags >> 3) & 1; }
};

struct SpeechEntry {
  unsigned refCount;
  unsigned hSpeaker;
  BSSoundHandle sound;
  unsigned __int64 tick;
  bool b18, b19, b1a, b1b, b1c;
};
struct SpeechPtr {
  SpeechEntry *ptr;
  SpeechEntry *operator->() const { return ptr; }
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned &, TESObjectREFR *&);
extern bool BSSoundHandle_IsValid(BSSoundHandle const *self);
extern bool BSSoundHandle_IsPaused(BSSoundHandle const *self);
extern BGSSoundCategory *BGSAudio_QDialogVoiceSoundCategory();
extern bool ActorUtils_IsDogmeat(TESObjectREFR const &arActor);
extern void BSSoundHandle_SetSoundCategory(BSSoundHandle *self, BSISoundCategory const *apCategory, unsigned short ausTransitionOver);
extern void BSSoundHandle_SetFollowsListener(BSSoundHandle *self, bool abFollowsListener);
extern bool TESAudio_lambda_b8ce1088_operator_call(Foo *, TESObjectREFR *);
extern float TESAudio_lambda_804b1305_operator_call(Bar *, void *);

extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern Actor *pPlayer_2;
extern BSISoundCategory HighlightSpeech, NonHighlightSpeech;
extern unsigned short TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS;

struct __declspec(align(16)) PackedPoint {
  float x, y, z, w;
  PackedPoint() {}
  __m128 packed() const { return _mm_load_ps(&x); }
};

static __forceinline float SqrDistance(PackedPoint &d, const NiPoint3 &a, const TESObjectREFR *b) {
  d.x = a.x - b->x;
  d.y = a.y - b->y;
  d.z = a.z - b->z;
  __m128 squares = _mm_mul_ps(d.packed(), d.packed());
  __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
  squares = _mm_add_ss(squares, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  squares = _mm_add_ss(squares, yz);
  return _mm_cvtss_f32(_mm_shuffle_ps(squares, squares, 0));
}

struct SpeakerPtr {
  TESObjectREFR *ptr;
  SpeakerPtr(TESObjectREFR *p) : ptr(p) {}
  TESObjectREFR *operator->() const { return ptr; }
  operator TESObjectREFR *() const { return ptr; }
};

static __forceinline bool IsFlaggedActor(TESObjectREFR *ref) {
  Actor *actor = ref->formType == 0x41 ? static_cast<Actor *>(ref) : 0;
  return actor && actor->IsFlagged();
}

class lambda_26f296d4447897fe0edbd042418c4ea5 {
public:
  int &nPlayer;
  int &nB;
  NiPoint3 &listenerPos;
  float &sqrRange;
  int &nC;
  Foo &foo;
  int &nE;
  Bar &bar;
  bool &followsListener;
  int operator()(SpeechPtr &arEntry, bool *arbShouldRemove) const;
};

// src: PC_PDB_2019 0x140c91cd0
int lambda_26f296d4447897fe0edbd042418c4ea5::operator()(SpeechPtr &arEntry, bool *arbShouldRemove) const {
  TESObjectREFR *resolved = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arEntry.ptr->hSpeaker, resolved);
  SpeakerPtr spspeaker = resolved;
  PackedPoint delta1, delta2;
  if (spspeaker) {
    SpeechEntry *entry = arEntry.ptr;
    __int64 elapsed = GetTickCount64() - entry->tick;
    if (!BSSoundHandle_IsValid(&entry->sound) && elapsed >= 0) {
      goto remove;
    } else if (!BSSoundHandle_IsPaused(&arEntry->sound)) {
      bool voice = false;
      BSISoundCategory *category = 0;
      bool setCategory = false;
      if (spspeaker == TESObjectREFR_pPlayerRefr) {
        nPlayer += !arEntry->b1a;
        voice = true;
      } else {
        if (arEntry->b18 || IsFlaggedActor(spspeaker)) {
          voice = true;
          if (arEntry->b18) {
            ++nB;
          } else if (!(SqrDistance(delta2, listenerPos, spspeaker) > sqrRange)) {
            ++nC;
          }
          BGSSoundCategory *c = BGSAudio_QDialogVoiceSoundCategory();
          if (c) {
            category = &c->category;
            setCategory = true;
          }
        } else if (arEntry->b19 && TESAudio_lambda_b8ce1088_operator_call(&foo, spspeaker)) {
          ++nE;
          voice = true;
          if (pPlayer_2->IsFlagged()) {
            category = &HighlightSpeech;
            setCategory = true;
          } else {
            BGSSoundCategory *c = BGSAudio_QDialogVoiceSoundCategory();
            if (c) {
              category = &c->category;
              setCategory = true;
            }
          }
        } else if (arEntry->b1b) {
          BGSSoundCategory *c = BGSAudio_QDialogVoiceSoundCategory();
          if (c) {
            category = &c->category;
            setCategory = true;
          }
        } else {
          void *p = spspeaker->GetCurrentScene();
          float d2 = p ? TESAudio_lambda_804b1305_operator_call(&bar, p) : SqrDistance(delta1, listenerPos, spspeaker);
          if (d2 > sqrRange || arEntry->b1a || ActorUtils_IsDogmeat(*spspeaker)) {
            category = &NonHighlightSpeech;
          } else {
            ++nC;
            category = &HighlightSpeech;
          }
          setCategory = true;
        }
        if (setCategory && category)
          BSSoundHandle_SetSoundCategory(&arEntry->sound, category, TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS);
      }
      if (voice && followsListener != arEntry->b1c) {
        BSSoundHandle_SetFollowsListener(&arEntry->sound, followsListener);
        arEntry->b1c = followsListener;
      }
    }
  } else {
  remove:
    *arbShouldRemove = true;
  }
  if (spspeaker)
    spspeaker->handle.Release();
  return 1;
}
}   // namespace ns_TESAudio_lambda_26f296d4_operator_call

// @f4 0x140c91fe0  game/audio/TESAudio.cpp:2370
namespace ns_TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange {
// Caches a saturating float-to-word conversion in a process-wide slot.

int BSAudioUtil_ClampFadeTimeSeconds(float input);
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;

// Object carrying the scale factor used by the conversion.
struct Setting {
    uint64_t header;    // fields preceding the scale
    float uValue_i;        // location of the scale factor
};

void TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange(const Setting& arSetting) {
    TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS = BSAudioUtil_ClampFadeTimeSeconds(arSetting.uValue_i);
}
}   // namespace ns_TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange

// @f4 0x140c92000  game/audio/TESAudio.cpp:2371
namespace ns_TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange {
struct Setting
{
    char pad00[8];
    float value;            // 0x08
};

extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange(const Setting& arSetting)
{
    TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS = BSAudioUtil_ClampFadeTimeSeconds(arSetting.value);
}
}   // namespace ns_TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange

// @f4 0x140c92020  game/audio/TESAudio.cpp:2564
namespace ns_TESAudio_DuckingMgmt_FadeCategory {
class BSISoundCategory;
// A handle to an object, built from its pointer.
struct Handle {
    void* value;
};
void BSSoundCategoryHandle_ctor(Handle* handle, void* object);
void BSSoundCategoryHandle_FadeTo(Handle* handle, uint8_t kind, uint16_t first, uint16_t second);

// Send (kind, first, second) to `object` through a handle, when there is an object.
void TESAudio_DuckingMgmt_FadeCategory(BSISoundCategory* object, uint16_t ausTarget, uint16_t ausTime, bool aExclusive)
{
    if (object != NULL)
    {
        Handle handle;
        BSSoundCategoryHandle_ctor(&handle, object);
        BSSoundCategoryHandle_FadeTo(&handle, aExclusive, ausTarget, ausTime);
    }
}
}   // namespace ns_TESAudio_DuckingMgmt_FadeCategory

// @f4 0x140c92080  game/audio/TESAudio.cpp:2576
namespace ns_TESAudio_DuckingMgmt_AddRemoveCategoryDucking {
namespace TESAudio {
enum CategoryDuckingType : int;
}
using TESAudio::CategoryDuckingType;
extern "C" BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
struct DuckingEntry {
  CategoryDuckingType key;
  DuckingEntry *next;
};
inline bool IsEmpty(DuckingEntry *cur, DuckingEntry *end) {
  return cur < end && !cur->next;
}
struct ActiveRange {
  DuckingEntry *cur;
  DuckingEntry *end;
  ActiveRange() : cur(0), end(0) {}
};
struct DuckingSet {
  unsigned reserved, size, freeCount, lastFree;
  DuckingEntry *sentinel;
  void *allocator;
  DuckingEntry *entries;
  void insert(CategoryDuckingType &key, CategoryDuckingType value);
};
extern "C" DuckingSet TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8;
extern bool BSTScatterTableKernel_SetAt_TESAudio_3(DuckingSet *, DuckingEntry *, unsigned,
                          const CategoryDuckingType &,
                          const CategoryDuckingType &, void *);
extern void BSTScatterTableBase_Rehash_CategoryDuckingType(DuckingSet *);
inline void DuckingSet::insert(CategoryDuckingType &key,
                               CategoryDuckingType value) {
  unsigned crc;
  BSCRC32_GenerateCRC_2(crc, value, 0);
  unsigned hash = crc;
  struct NoOp {
  } previous;
  while (!BSTScatterTableKernel_SetAt_TESAudio_3(this, entries, hash, key, key, &previous))
    BSTScatterTableBase_Rehash_CategoryDuckingType(this);
}
class BGSSoundCategory {
public:
  char formHeader[0x30];
  BSISoundCategory category;
};
extern BGSSoundCategory *BGSAudio_QHolotapeSoundCategory();
class BSSoundCategoryHandle {
  BSISoundCategory *pCategory;

public:
  BSSoundCategoryHandle(BSISoundCategory *);
  void FadeTo(bool, unsigned short, unsigned short);
};
extern "C" BSISoundCategory NonHighlightSpeech, HighlightSpeech;
extern "C" BSISoundCategory *NonDialogSubCategory_pNonDialogVoiceCategory;
extern "C" unsigned short TESAudio_DuckingMgmt_BGFXAttenMgr, TESAudio_DuckingMgmt_HolotapeAttenMgr, TESAudio_DuckingMgmt_NHLVAttenMgr,
    TESAudio_DuckingMgmt_HLVAttenMgr, TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS, TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
struct FadeVoices {};
extern void TESAudio_lambda_1b69ba95_operator_call(const FadeVoices &, unsigned short, unsigned short);
// The captures of the lambda in AddRemoveCategoryDucking: the four attenuations it raises.
struct LevelsClosure {
  unsigned short *pHLVoices, *pHolo, *pNHLVoices, *pBGFX;
};
// That lambda's body, which the game compiled as its own function: raises each attenuation to the level
// the ducking type sets for it.
static int TESAudio_lambda_1472f570_operator_call(const LevelsClosure *apLevels, CategoryDuckingType type) {
    switch (type) {
    case 2:
    case 3:
    case 4:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    case 5:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    case 0:
    case 1:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    case 6:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    }
    return 1;
  }
namespace TESAudio {
namespace DuckingMgmt {
// src: PC_PDB_2019 0x140c92080
void AddRemoveCategoryDucking(CategoryDuckingType aParamType, bool aAdd) {
  CategoryDuckingType value = aParamType;
  BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
  if (aAdd)
    TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.insert(aParamType, value);
  else {
    unsigned crc;
    const CategoryDuckingType key = value;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    if (!TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries)
      goto erased;
    DuckingEntry *entry = TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries +
                          (static_cast<size_t>(crc) & (TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.size - 1));
    if (!entry->next)
      goto erased;
    DuckingEntry *prev = 0;
    do {
      if (entry->key == key) {
        DuckingEntry *next = entry->next;
        if (next == TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.sentinel) {
          if (prev)
            prev->next = TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.freeCount;
        goto erased;
      }
      prev = entry;
      entry = entry->next;
    } while (entry != TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.sentinel);
  }
erased:
  unsigned short attenBGFX = 0, attenHolo = 0, attenNHLVoices = 0,
                 attenHLVoices = 0;
  LevelsClosure levels = {&attenBGFX, &attenHolo, &attenNHLVoices,
                          &attenHLVoices};

  DuckingEntry *first = TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries;
  ActiveRange range;
  if (first) {
    range.end = first + TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.size;
    range.cur = first;
    while (IsEmpty(range.cur, range.end))
      ++range.cur;
  }
  DuckingEntry *last =
      TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries ? TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries + TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.size : 0;
  int result = 1;
  while (range.cur != last && result == 1) {
    result = TESAudio_lambda_1472f570_operator_call(&levels, range.cur->key);
    do {
      ++range.cur;
    } while (range.cur < range.end && !range.cur->next);
  }
  {
    unsigned short level = attenBGFX;
    if (TESAudio_DuckingMgmt_BGFXAttenMgr != level) {
      FadeVoices fade;
      TESAudio_lambda_1b69ba95_operator_call(fade, level,
                    level > TESAudio_DuckingMgmt_BGFXAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS);
      TESAudio_DuckingMgmt_BGFXAttenMgr = level;
    }
  }
  {
    unsigned short level = attenHolo;
    if (TESAudio_DuckingMgmt_HolotapeAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_HolotapeAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      BGSSoundCategory *holo = BGSAudio_QHolotapeSoundCategory();
      BSISoundCategory *category = holo ? &holo->category : 0;
      if (category) {
        BSSoundCategoryHandle handle(category);
        handle.FadeTo(false, level, time);
      }
      TESAudio_DuckingMgmt_HolotapeAttenMgr = level;
    }
  }
  {
    unsigned short level = attenNHLVoices;
    if (TESAudio_DuckingMgmt_NHLVAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_NHLVAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      {
        BSSoundCategoryHandle handle(&NonHighlightSpeech);
        handle.FadeTo(false, level, time);
      }
      if (NonDialogSubCategory_pNonDialogVoiceCategory) {
        BSSoundCategoryHandle handle(NonDialogSubCategory_pNonDialogVoiceCategory);
        handle.FadeTo(true, level, time);
      }
      TESAudio_DuckingMgmt_NHLVAttenMgr = level;
    }
  }
  {
    unsigned short level = attenHLVoices;
    if (TESAudio_DuckingMgmt_HLVAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_HLVAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      {
        BSSoundCategoryHandle handle(&HighlightSpeech);
        handle.FadeTo(false, level, time);
      }
      TESAudio_DuckingMgmt_HLVAttenMgr = level;
    }
  }
  BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
}
} // namespace DuckingMgmt
} // namespace TESAudio
}   // namespace ns_TESAudio_DuckingMgmt_AddRemoveCategoryDucking

// @f4 0x140c92410  game/audio/TESAudio.cpp:2592
namespace ns_TESAudio_lambda_1472f570_operator_call {
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;

// Four values that are raised to per-mode minimums.
struct UnkMinimumTargets
{
    uint16_t* first;
    uint16_t* second;
    uint16_t* third;
    uint16_t* fourth;
};

inline void RaiseTo(uint16_t* value, uint16_t minimum)
{
    *value = minimum > *value ? minimum : *value;
}

int TESAudio_lambda_1472f570_operator_call(UnkMinimumTargets* targets, int aSetType)
{
    switch (aSetType)
    {
    case 2:
    case 3:
    case 4:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::Continue;
    case 5:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::Continue;
    case 0:
    case 1:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::Continue;
    case 6:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal);
        break;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESAudio_lambda_1472f570_operator_call

// @f4 0x140c92600  game/audio/TESAudio.cpp:2633
namespace ns_TESAudio_lambda_1b69ba95_operator_call {
struct Notifier
{
    void* handle;

    void BSSoundCategoryHandle_ctor(void* source);                                                  // binds to the source
    void BSSoundCategoryHandle_FadeTo(void* unused, uint32_t a, uint32_t b);                          // sends the change
};

char* BGSAudio_QFadeFXDuringDialogueSoundCategory();
char* BGSAudio_QPipboyRadioSoundCategory();
char* BGSAudio_QMusicCategory();

static void Notify(char* object, uint16_t a, uint16_t b)
{
    if (object)
    {
        char* source = object + 0x30;
        if (source)
        {
            Notifier notifier;
            notifier.BSSoundCategoryHandle_ctor(source);
            notifier.BSSoundCategoryHandle_FadeTo(0, a, b);
        }
    }
}

void TESAudio_lambda_1b69ba95_operator_call(void* unused, uint16_t aAtten, uint16_t aFadeMS)
{
    Notify(BGSAudio_QFadeFXDuringDialogueSoundCategory(), aAtten, aFadeMS);
    Notify(BGSAudio_QPipboyRadioSoundCategory(), aAtten, aFadeMS);
    Notify(BGSAudio_QMusicCategory(), aAtten, aFadeMS);
}
}   // namespace ns_TESAudio_lambda_1b69ba95_operator_call

// @f4 0x140c926f0  game/audio/TESAudio.cpp:2640
namespace ns_TESAudio_lambda_71af7551_operator_call {
struct Result0;
struct Local20;

struct Member30_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x30];
	Member30_Result0 k30;
};

struct Local20
{
	char pad00[0x8];
};

Result0* BGSAudio_QHolotapeSoundCategory();
void BSSoundCategoryHandle_ctor(void*, void*);
void BSSoundCategoryHandle_FadeTo(void*, unsigned int, unsigned int, unsigned int);

void TESAudio_lambda_71af7551_operator_call(void*, unsigned short aAtten, unsigned short aFadeMS)
{
	Local20 kLocal20;
	Result0* holotapeSoundCategory = BGSAudio_QHolotapeSoundCategory();
	if (holotapeSoundCategory)
	{
	if (&holotapeSoundCategory->k30)
	{
	BSSoundCategoryHandle_ctor(&kLocal20, &holotapeSoundCategory->k30);
	BSSoundCategoryHandle_FadeTo(&kLocal20, 0, (unsigned short)((unsigned short)aAtten), (unsigned short)((unsigned short)aFadeMS));
	}
	}
}
}   // namespace ns_TESAudio_lambda_71af7551_operator_call

// @f4 0x140c92750  game/audio/TESAudio.cpp:2642
namespace ns_TESAudio_lambda_71af7551_helper_func_cdecl {
// The provider returned by the thread-local lookup: a fixed header followed by the item block.  src: reasoned name
struct Provider {
    char pad00[0x30];
    char items[0x10];  // 0x30
};

// A one-word token that names the item block a queued operation applies to.  src: reasoned name
struct QueueToken {
    void* items;  // 0x00
};

extern "C" Provider* BGSAudio_QHolotapeSoundCategory();
extern "C" void BSSoundCategoryHandle_ctor(QueueToken* token, void* items);
extern "C" void BSSoundCategoryHandle_FadeTo(QueueToken* token, bool reversed, uint16_t first, uint16_t second);

// Queues the pair of values against the current provider's item block.  src: reasoned name
void Provider_AddPair(uint16_t aAtten, uint16_t aFadeMS)
{
    Provider* provider = BGSAudio_QHolotapeSoundCategory();
    if (provider != NULL && provider->items != NULL) {
        QueueToken token;
        BSSoundCategoryHandle_ctor(&token, provider->items);
        BSSoundCategoryHandle_FadeTo(&token, false, aAtten, aFadeMS);
    }
}
}   // namespace ns_TESAudio_lambda_71af7551_helper_func_cdecl

// @f4 0x140c927c0  game/audio/TESAudio.cpp:2645
namespace ns_TESAudio_lambda_32a83c72_operator_call {
struct Packet
{
    uint64_t data;
};

extern char NonHighlightSpeech;
extern void* NonDialogSubCategory_pNonDialogVoiceCategory;

void BSSoundCategoryHandle_ctor(Packet* packet, const void* source);
void BSSoundCategoryHandle_FadeTo(Packet* packet, bool flag, uint16_t a, uint16_t b);

void TESAudio_lambda_32a83c72_operator_call(void* unused, uint16_t aAtten, uint16_t aFadeMS)
{
    Packet packet;
    BSSoundCategoryHandle_ctor(&packet, &NonHighlightSpeech);
    BSSoundCategoryHandle_FadeTo(&packet, false, aAtten, aFadeMS);
    if (NonDialogSubCategory_pNonDialogVoiceCategory)
    {
        BSSoundCategoryHandle_ctor(&packet, NonDialogSubCategory_pNonDialogVoiceCategory);
        BSSoundCategoryHandle_FadeTo(&packet, true, aAtten, aFadeMS);
    }
}
}   // namespace ns_TESAudio_lambda_32a83c72_operator_call

// @f4 0x140c92840  game/audio/TESAudio.cpp:2648
namespace ns_TESAudio_lambda_32a83c72_helper_func_cdecl {
// Sends the two 16-bit values to the default target (NonHighlightSpeech) and, when the optional second target
// (NonDialogSubCategory_pNonDialogVoiceCategory) exists, to that one too with the flag set. Real names unknown.

struct Target;
extern Target NonHighlightSpeech;
extern Target* NonDialogSubCategory_pNonDialogVoiceCategory;

struct Sender
{
    void* target;
};

void BSSoundCategoryHandle_ctor(Sender* sender, Target* target);
void BSSoundCategoryHandle_FadeTo(Sender* sender, bool secondary, uint16_t first, uint16_t second);

void TESAudio_lambda_32a83c72_helper_func_cdecl(uint16_t aAtten, uint16_t aFadeMS)
{
    Sender sender;
    BSSoundCategoryHandle_ctor(&sender, &NonHighlightSpeech);
    BSSoundCategoryHandle_FadeTo(&sender, false, aAtten, aFadeMS);
    if (NonDialogSubCategory_pNonDialogVoiceCategory) {
        BSSoundCategoryHandle_ctor(&sender, NonDialogSubCategory_pNonDialogVoiceCategory);
        BSSoundCategoryHandle_FadeTo(&sender, true, aAtten, aFadeMS);
    }
}
}   // namespace ns_TESAudio_lambda_32a83c72_helper_func_cdecl

// @f4 0x140c928c0  game/audio/TESAudio.cpp:2651
namespace ns_TESAudio_lambda_51baddc5_operator_call {
extern unsigned char HighlightSpeech[];

// src: PDB 1.10.155
void BSSoundCategoryHandle_ctor(void* handle, const void* category);
// src: PDB 1.10.155
void BSSoundCategoryHandle_FadeTo(void* handle, bool immediate, unsigned short fadeMS, unsigned short targetVolume);

// src: PDB 1.10.155

void TESAudio_lambda_51baddc5_operator_call(void*, unsigned short aAtten, unsigned short aFadeMS)
{
    BSSoundCategoryHandle category;
    BSSoundCategoryHandle_ctor(&category, &HighlightSpeech);
    BSSoundCategoryHandle_FadeTo(&category, false, aAtten, aFadeMS);
}
}   // namespace ns_TESAudio_lambda_51baddc5_operator_call

// @f4 0x140c92910  game/audio/TESAudio.cpp:2653
namespace ns_TESAudio_lambda_51baddc5_helper_func_cdecl {
struct ResourceSet;
extern ResourceSet HighlightSpeech;

struct ResourceAccess {
    void BSSoundCategoryHandle_ctor(ResourceSet* resources);
    void BSSoundCategoryHandle_FadeTo(uint32_t flags, uint16_t first, uint16_t second);

    void* resources;
};

// Links two resource ids.
void TESAudio_lambda_51baddc5_helper_func_cdecl(uint16_t aAtten, uint16_t aFadeMS) {
    ResourceAccess access;
    access.BSSoundCategoryHandle_ctor(&HighlightSpeech);
    access.BSSoundCategoryHandle_FadeTo(0, aAtten, aFadeMS);
}
}   // namespace ns_TESAudio_lambda_51baddc5_helper_func_cdecl

// @f4 0x140c92970  game/audio/TESAudio.cpp:2660
namespace ns_TESAudio_DuckingMgmt_SetDialogueDuckingQueued {
extern uint8_t TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];

void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DuckingMgmt_SetDialogueDuckingQueued(bool aQueued)
{
    BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
    TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = aQueued;
    BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace ns_TESAudio_DuckingMgmt_SetDialogueDuckingQueued

// @f4 0x140c92c10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESAudio_lambda_9f9cf601_operator_call {
struct Resource;
struct ResourceCache {};

struct ResourceManager
{
    std::aligned_storage<0x200, 8>::type registry;
    ResourceCache cache;
};

struct RequestPriority
{
    uint32_t value;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(ResourceCache* cache, Resource* resource, uint32_t priority);

bool TESAudio_lambda_9f9cf601_operator_call(const RequestPriority& priority, Resource* const& aHandle)
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->cache, resource, priority.value);
    return false;
}
}   // namespace ns_TESAudio_lambda_9f9cf601_operator_call

// @f4 0x140c92c90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESAudio_lambda_a0d07c4f_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool TESAudio_lambda_a0d07c4f_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_TESAudio_lambda_a0d07c4f_operator_call

// @f4 0x140c92d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESAudio_lambda_8861b397_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESAudio_lambda_8861b397_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESAudio_lambda_8861b397_operator_call

// @f4 0x140c92d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESAudio_lambda_8861b397_helper_func_cdecl {
struct EventSource;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, void* sink);

// Registers the sink with the global event source; always succeeds.
bool TESAudio_lambda_8861b397_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESAudio_lambda_8861b397_helper_func_cdecl

// @f4 0x140c92d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESAudio_lambda_9ded3bbf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TESAudio_lambda_9ded3bbf_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_TESAudio_lambda_9ded3bbf_operator_call

// @f4 0x140c92de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESAudio_lambda_9ded3bbf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESAudio_lambda_9ded3bbf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESAudio_lambda_9ded3bbf_helper_func_cdecl

// @f4 0x140c92ec0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput {

// A sound output model form: TESForm at 0, BSISoundOutputModel at 32.  src: PC_PDB_2019 0x140c92ec0


// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	uint32_t Add(P0 aP0);

	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			new (item) T(aP0);
		}
	}
};

// Appends one element converted from aP0 and returns its index, or 0xFFFFFFFF when the array
// cannot grow.  src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
template <class P0>
uint32_t BSTArray<T, Allocator>::Add(P0 aP0)
{
	BSTArrayAllocatorFunctor<Allocator> functor(this);

	const uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
	if (index != static_cast<uint32_t>(-1)) {
		ConstructItems(index, 1, aP0);
	}
	return index;
}

template uint32_t BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>::Add<BGSSoundOutput*>(BGSSoundOutput*);
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput

// @f4 0x140c92f40  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_Setting_TESAudio {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

// src: reasoned name (hashes a string key with a seed)
uint32_t HashCStringKey(const char* const& aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_Setting_TESAudio

// @f4 0x140c92f60  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_Setting_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t BSCRC32_CRC_Setting(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_Setting_BSIntToType

// @f4 0x140c92f80  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_TESAudio_CategoryDuckingType(const uint32_t* aData, int aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *aData, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType

// @f4 0x140c92fa0  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_TESAudio_CategoryDuckingType_BSIntToType(int* aData, int aInitialValue, void* apUnused)
{
	int uiCRC;
	BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
	return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType_BSIntToType

// @f4 0x140c93210  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor

// @f4 0x140c932e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor

// @f4 0x140c933b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x140c93470  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_ChildMarkerSet(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_ChildMarkerSet(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_ChildMarkerSet(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet

// @f4 0x140c93560  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_TESAudio(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_TESAudio(entry);
                    } else {
                        BSTScatterTableEntry_dtor_TESAudio(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData

// @f4 0x140c93650  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType

// @f4 0x140c93710  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_TESAudio {
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 0x140c98f90
namespace TESAudio
{
namespace
{
class RepeaterData
{
public:
    long refCount; // src: reasoned from the intrusive reference increment
};
}
}

template <>
class BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    BSTSmartPointer(TESAudio::RepeaterData* repeater) : pPtr(repeater)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    TESAudio::RepeaterData* Get() const { return pPtr; }

    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    TESAudio::RepeaterData* pPtr; // src: shared smart pointer layout
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RepeaterHandle;
typedef BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount> RepeaterPtr;


// src: PC_PDB_2019 0x140c98790
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry();

    Key GetKey() const { return key; }

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

typedef BSTScatterTableEntry<RepeaterHandle, RepeaterPtr, BSTScatterTableDefaultKVStorage> RepeaterEntry;

// src: reasoned from the callback's loop continuation test
enum ConditionalRemoveResult
{
    kStop = 0,
    kContinue = 1
};

struct RepeaterPredicate // src: reasoned name for the removal predicate
{
    ConditionalRemoveResult TESAudio_lambda_cfc6498f_operator_call(const RepeaterHandle& handle,
        RepeaterPtr repeater, bool& shouldDelete) const;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: reasoned from the iterator's current position and table boundary
struct RepeaterIterator
{
    RepeaterEntry* entry;
    const RepeaterEntry* const end;

    // Q14: Share the occupancy test between the initial scan and the scan after removal.
    static bool IsUnoccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        return entry < end && !entry->next;
    }

    static RepeaterEntry* FindOccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        while (IsUnoccupied(entry, end))
            ++entry;
        return entry;
    }

    void SkipEmpty()
    {
        entry = FindOccupied(entry, end);
    }

    void Advance()
    {
        do
            ++entry;
        while (entry < end && !entry->next);
    }

    RepeaterEntry& operator*() const { return *entry; }
};

// src: PC_PDB_2019 0x140c93710, with field names reasoned from their uses
class RepeaterTable
{
public:
    void BSTScatterTableBase_ConditionalRemoveImpl_TESAudio(const RepeaterPredicate& aFunctor);

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchPosition;
    RepeaterEntry* sentinel;
    size_t allocatorData;
    RepeaterEntry* pTable;
};

// src: PC_PDB_2019 0x140c93710
void RepeaterTable::BSTScatterTableBase_ConditionalRemoveImpl_TESAudio(const RepeaterPredicate& aFunctor)
{
    RepeaterEntry* first = 0;
    RepeaterEntry* tableEnd = 0;
    if (pTable)
    {
        first = pTable;
        tableEnd = pTable + capacity;
        first = RepeaterIterator::FindOccupied(first, tableEnd);
    }
    RepeaterIterator curr = { first, tableEnd };

    RepeaterEntry* end = pTable ? pTable + capacity : 0;
    ConditionalRemoveResult result = kContinue;
    while (curr.entry != end && result == kContinue)
    {
        TESAudio::RepeaterData* repeater = curr.entry->value.Get();
        RepeaterPtr& currentValue = curr.entry->value;
        bool bshouldDelete = false;
        result = aFunctor.TESAudio_lambda_cfc6498f_operator_call(curr.entry->GetKey(), repeater, bshouldDelete);
        if (bshouldDelete)
        {
            RepeaterEntry*& entry = curr.entry;
            RepeaterEntry* next = entry->next;
            if (next)
            {
                if (next == sentinel)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, entry->key.iBits, 0);
                    RepeaterEntry* head = pTable + (hash & (capacity - 1));
                    if (head != entry)
                    {
                        while (head->next != entry)
                            head = head->next;
                        head->next = sentinel;
                    }
                    next = entry;
                    ++entry;
                }
                else
                {
                    entry->key = next->key;
                    currentValue = next->value;
                    entry->next = next->next;
                    if (next < entry)
                        ++entry;
                }
                next->~BSTScatterTableEntry();
                ++freeCount;
            }
            curr.SkipEmpty();
        }
        else
        {
            curr.Advance();
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_TESAudio

// @f4 0x140c93a00  bscore/bstarrayalg.h:197
namespace ns_Find_TESRegionSound {
struct Node
{
    uint8_t unknown000[0x14];
    uint32_t value;
};

struct Entry
{
    Node* node;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int Find_TESRegionSound(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint64_t index = aiStartIndex; aiStartIndex < count; ++aiStartIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = arArray->entries[index];
        if (entry->node->value == arValue->value)
            found = (int)aiStartIndex;
    }
    return found;
}
}   // namespace ns_Find_TESRegionSound

// @f4 0x140c93a60  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MenuModeCounterChangedEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140c93ab0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MenuModeCounterChangedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MenuModeCounterChangedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MenuModeCounterChangedEvent

// @f4 0x140c93b00  bscore/bstarrayalg.h:197
uint32_t Find_BGSMusicType(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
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

// @f4 0x140c93b70  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_TESAudio {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult TESAudio_lambda_1472f570_operator_call(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return TESAudio_lambda_1472f570_operator_call(this, aeType);
}

// BSTSetBase<...CategoryDuckingType...>::ForEach<lambda>: calls the lambda on every ducking type in the set (the
// lambda's type name cannot be spelled, so the function keeps its placeholder name).
// src: PC_PDB_2019 0x140c93b70
void BSTSetBase_ForEach_TESAudio(const DuckingTypeSet* apSet, const RaiseToMinimums& arFunctor)
{
    apSet->kTable.ForEach(arFunctor);
}
}   // namespace ns_BSTSetBase_ForEach_TESAudio

// @f4 0x140c93c00  bscore/bstset.h:102
void BSTScatterTableBase_ForEachImpl_lambda_34daa4db(void* self, void** value);

void BSTSetBase_ForEach_lambda_34daa4db(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_34daa4db((uint8_t*)self + 8, &saved);
}

// @f4 0x140c93c30  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_5856d309 {
void BSTScatterTableBase_ForEachImpl_lambda_5856d309(void* self, void** value);

void BSTSetBase_ForEach_lambda_5856d309(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_5856d309((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5856d309

// @f4 0x140c93ce0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_TESAudio {
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void*, void*, int);
extern "C" void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

struct SaveBufferLayout {
    void* pVTable;
    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiPosition;
};

class BGSSaveGameBuffer : public SaveBufferLayout {
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            BGSSaveGameBuffer_ExpandBuffer(this, uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }
};

struct SnapshotEntry {
    void* pForm;
    float fValue;
};

struct SaveFormFunctor {
    BGSSaveGameBuffer** ppBuffer;
};

struct SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        SnapshotEntry* p;
        iterator(SnapshotEntry* apEntry) : p(apEntry) {}
        bool operator!=(const iterator& arOther) const { return p != arOther.p; }
        void operator++() { ++p; }
        SnapshotEntry* operator->() const { return p; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<SnapshotEntry*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<SnapshotEntry*>(data) + size); }

    int BSTArray_ForEach_TESAudio(SaveFormFunctor& arFunctor);
};

int SnapshotEntryArray::BSTArray_ForEach_TESAudio(SaveFormFunctor& functor)
{
    for (iterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter) {
        BGSSaveGameBuffer_SaveFormID_TESForm(functor.ppBuffer[0], iter->pForm, 0);
        functor.ppBuffer[0]->Put(iter->fValue, sizeof(float));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_TESAudio

// @f4 0x140c93db0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_BGSSoundCategory {
void BSTScatterTableBase_ForEachImpl_lambda_2eb0e3dc(void* self, void** value);

void BSTSetBase_ForEach_BGSSoundCategory(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_2eb0e3dc((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_BGSSoundCategory

// @f4 0x140c93dd0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_b8533e12 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int TESAudio_lambda_b8533e12_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && TESAudio_lambda_b8533e12_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_b8533e12

// @f4 0x140c93e40  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_4d886659 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A form.  src: RTTI (TESForm)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

// The part of the form that is collected.
class Unknown_Part {
public:
    virtual ~Unknown_Part();

    void* unk08;
    void* unk10;
    void* unk18;
};

// A form of the type walked here.
class Unknown_Form : public TESForm {
public:
    Unknown_Part part;
    uint32_t flags;

    bool IsMarked() const { return (flags >> 4) & 1; }
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown_Iterator<T>(last);
    }
};

// The parts collected from the forms.
extern Unknown_Array<Unknown_Part*> PlayerOPMMgr_OPMArray;

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource layout)
class Unknown_EventSource {
public:
    BSSpinLock lock;
    Unknown_Array<void*> sinks;
    Unknown_Array<void*> pendingRegisters;
    Unknown_Array<void*> pendingUnregisters;
    int8_t notifying;
};

// src: PC_PDB_2019 (BSTSingletonSDM)
class Unknown_Singleton {
};

class TESObjectList;

// The function object passed in: it has no state.
struct Unknown_Lambda {
};

// The game's form tables.  src: PC_PDB_2019 0x140c93e40 (TESDataHandler layout)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<lambda>  src: PC_PDB_2019 0x140c93e40
    void ForEachFormOfType(int aeType, const Unknown_Lambda& arFunc);

    Unknown_EventSource hotloadEvents;
    Unknown_Singleton singleton;
    TESObjectList* pObjectList;
    Unknown_Array<TESForm*> pFormArrayA[159];
};

// Collects the part of every form of the type whose flags mark it, skipping deleted forms.
void TESDataHandler::ForEachFormOfType(int aeType, const Unknown_Lambda& arFunc)
{
    (void)arFunc;
    for (auto& entry : pFormArrayA[aeType]) {
        Unknown_Form* form = static_cast<Unknown_Form*>(entry);
        if (form && !form->IsDeleted() && form->IsMarked()) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &PlayerOPMMgr_OPMArray;
            uint32_t index = PlayerOPMMgr_OPMArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), PlayerOPMMgr_OPMArray.capacity, sizeof(Unknown_Part*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != (uint32_t)-1) {
                Unknown_Part** slot = static_cast<Unknown_Part**>(PlayerOPMMgr_OPMArray.data) + index;
                if (slot) {
                    *slot = &form->part;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_4d886659

// @f4 0x140c93f30  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d06f4ab {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int TESAudio_lambda_7d06f4ab_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && TESAudio_lambda_7d06f4ab_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d06f4ab

// @f4 0x140c93fa0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_cb8c165d {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int TESAudio_lambda_cb8c165d_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && TESAudio_lambda_cb8c165d_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_cb8c165d

// @f4 0x140c94100  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BSSoundHandle {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

int NotInRegionFinder_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_BSSoundHandle(EntryTable* table, Visitor* aFunctor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = NotInRegionFinder_operator_call(aFunctor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSSoundHandle

// @f4 0x140c941a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40257349 {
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

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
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

// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    char cFormData[0x4c];
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fStartVolume;
            float fTargetVolume;
        };

        // The lambda passed to ForEach: snap each category to its target volume.
        struct SnapToTargetFunctor
        {
            BSContainer::ForEachResult operator()(BGSSoundCategory* const& arpCategory, const SnapTransitionData& arData) const
            {
                arpCategory->fCurrentVolume = arData.fTargetVolume;
                return BSContainer::kContinue;
            }
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<TESAudio::SnapToTargetFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x140c941a0
void BSTScatterTableBase_ForEachImpl_lambda_40257349(const TargetTable* apTable, const TESAudio::SnapToTargetFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40257349

// @f4 0x140c94220  bscore/bstbinaryheap.inl:253
namespace ns_BSTBinaryHeap_ForEachImpl {
void BSTArray_ForEach_TESAudio();

void BSTBinaryHeap_ForEachImpl(void)
{
    BSTArray_ForEach_TESAudio();
    return;
}
}   // namespace ns_BSTBinaryHeap_ForEachImpl

// @f4 0x140c94230  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f1e205ac {
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{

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
        bool operator==(const const_iterator& rhs) const { return pEntry == rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint32_t fVolumeMult;
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fVolumeRate;
            float fTargetVolume;
        };

        // The lambda passed to ForEach (captures the elapsed time by reference): step each category's volume.
        struct StepTransitionFunctor
        {
            const float& rfTimeDelta;
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// src: PC_PDB_2019 0x140c94230
void BSTScatterTableBase_ForEachImpl_lambda_f1e205ac(const TargetTable* apTable, const TESAudio::StepTransitionFunctor& aFunctor)
{
    TargetTable::const_iterator it = apTable->begin();
    TargetTable::const_iterator itEnd = apTable->end();
    if (it == itEnd) return;
    const float& delta = aFunctor.rfTimeDelta;
    do {
        BGSSoundCategory* category = it->kKey;
        category->fCurrentVolume += it->kValue.fVolumeRate * delta;
        ++it;
    } while (it != itEnd);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f1e205ac

// @f4 0x140c942b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_CategoryDuckingType {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pTable)
        {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pTable ? pTable + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pTable;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult TESAudio_lambda_1472f570_operator_call(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return TESAudio_lambda_1472f570_operator_call(this, aeType);
}

// src: PC_PDB_2019 (BSTSetBase<...CategoryDuckingType...>::SetForEachConstShimFunctor<lambda>: passes each key on to
// the lambda it points at)
struct DuckingTypeSetForEachConstShim
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const { return (*pFunctor)(aeType); }

    const RaiseToMinimums* pFunctor;
};

// BSTScatterTableBase<...CategoryDuckingType...>::ForEachImpl<SetForEachConstShimFunctor<lambda>>: calls the shim on
// every ducking type in the table (the lambda's type name cannot be spelled, so the function keeps its placeholder
// name).
// src: PC_PDB_2019 0x140c942b0
void BSTScatterTableBase_ForEachImpl_CategoryDuckingType(const DuckingTypeScatterTable* apTable, const DuckingTypeSetForEachConstShim& aFunctor)
{
    apTable->ForEach(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CategoryDuckingType

// @f4 0x140c94340  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_34daa4db {

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned int& aHandle, NiPointer<TESObjectREFR>& aOut) throw();
extern "C" void RefrAudioUtils_ControlParentedMarkers(TESObjectREFR* aRef, unsigned char aMarker, bool aFirst) throw();

static inline void releaseRef(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = (BSHandleRefObject*)((char*)p + 0x20);
    long previous = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((previous - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T>
struct BSTScatterTableEntry {
    unsigned int key;
    unsigned int value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableTraits {
    typedef Entry EntryType;
};

template <class T> struct FWrap { T value; };

struct ParentMarkerFunctor {
    void* m_parent;

    void operator()(unsigned int const& aKey, unsigned int const&) const throw()
    {
        unsigned int key = aKey;
        void* parent = m_parent;
        NiPointer<TESObjectREFR> sp;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(key, sp);
        FWrap<TESObjectREFR*> ref = { sp.m_pObject };
        if (ref.value) {
            void* vtable = *(void**)parent;
            unsigned char marker = *(unsigned char*)vtable;
            RefrAudioUtils_ControlParentedMarkers(ref.value, marker, false);
            releaseRef(ref.value);
        }
    }
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType Entry;
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    Entry* pTable;

    template <class F>
    void ForEachImpl(F const& aFunctor) const
    {
        Entry* p = 0;
        Entry* end1 = 0;
        if (pTable) {
            end1 = pTable + uiSize;
            p = pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = pTable ? pTable + uiSize : 0;
        if (p != end2) {
            do {
                aFunctor(p->key, p->value);
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
    }
};

typedef BSTScatterTableEntry<ParentMarkerFunctor> TargetEntry;
typedef BSTScatterTableTraits<TargetEntry> TargetTraits;

// src: PC_PDB_2019 0x140c94340
template void BSTScatterTableBase<TargetTraits>::ForEachImpl<ParentMarkerFunctor>(
    ParentMarkerFunctor const& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_34daa4db

// @f4 0x140c94430  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5856d309 {
// src: PC_PDB_2019 0x140c94430
// Iterates occupied TESObjectREFR pointer handles in a set and disables parented audio markers.


struct TESObjectREFR
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    BSHandleRefObject refCountObj;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;
};

struct ObjectRefPtr
{
    TESObjectREFR* ptr;

    ObjectRefPtr() : ptr(0) {}
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, ObjectRefPtr& outPtr);
extern void RefrAudioUtils_ControlParentedMarkers(TESObjectREFR& refr, bool enable, bool stop);

struct ObjectRefHolder
{
    TESObjectREFR* ptr;

    void Release()
    {
        if (ptr)
            ptr->refCountObj.DecRefCount();
    }
};

struct AudioMarkerFunctor
{
    void operator()(ObjectRefHandle handle) const
    {
        ObjectRefPtr refPtr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, refPtr);
        ObjectRefHolder holder = { refPtr.ptr };
        if (holder.ptr)
        {
            RefrAudioUtils_ControlParentedMarkers(*holder.ptr, false, true);
            holder.Release();
        }
    }
};

struct RefHandleSetEntry
{
    ObjectRefHandle key;
    RefHandleSetEntry* next;
};

struct RefHandleScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RefHandleSetEntry* sentinel;
    uint64_t pad18;
    RefHandleSetEntry* entries;

    struct Iterator
    {
        RefHandleSetEntry* current;
        RefHandleSetEntry* end;

        Iterator() : current(0), end(0) {}

        void Start(RefHandleSetEntry* first, RefHandleSetEntry* last)
        {
            current = first;
            end = last;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }

        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void BSTScatterTableBase_ForEachImpl_lambda_5856d309(const AudioMarkerFunctor& aFunctor) const;
};

void RefHandleScatterTable::BSTScatterTableBase_ForEachImpl_lambda_5856d309(const AudioMarkerFunctor& aFunctor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefHandleSetEntry* stop = entries ? (entries + capacity) : 0;
    for (; it.current != stop; it.Advance())
        aFunctor(it.current->key);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5856d309

// @f4 0x140c94510  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2eb0e3dc {
// Pauses or unpauses every sound category kept in a hash table.

// src: PC_PDB_2019 0x141aee0e0
class BSSoundCategoryHandle {
public:
    BSSoundCategoryHandle(BSISoundCategory* category);
    void Pause(bool immediate, uint16_t fadeMs);
    void Unpause(bool immediate, uint16_t fadeMs);

    BSISoundCategory* category;
};

// The form part that comes before the sound category interface.  src: reasoned name
class SoundCategoryFormPart {
public:
    virtual ~SoundCategoryFormPart();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};


// One slot of the table; `next` is null while the slot is free.
struct Entry {
    BGSSoundCategory* value;
    Entry* next;
};

// Walks the used slots of the table.
struct Iterator {
    Iterator(Entry* first, uint32_t count) : current(0), end(0)
    {
        if (first) {
            current = first;
            end = first + count;
            SkipFree();
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }
    void SkipFree()
    {
        while (OnFreeSlot()) {
            ++current;
        }
    }
    Iterator& operator++()
    {
        do {
            ++current;
        } while (OnFreeSlot());
        return *this;
    }

    Entry* current;
    Entry* end;
};

class CategoryTable {
public:
    Iterator begin() { return Iterator(entries, capacity); }
    Entry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

// What the walk applies: the pause flag it reads.  src: reasoned name
struct PauseVisitor {
    static void Apply(BSISoundCategory* category, const bool* pause)
    {
        bool shouldPause = *pause;
        if (category) {
            BSSoundCategoryHandle handle(category);
            if (shouldPause) {
                handle.Pause(true, 0);
            } else {
                handle.Unpause(true, 0);
            }
        }
    }

    void operator()(BGSSoundCategory* form) const { const bool* p = pause; Apply(form, p); }

    bool* pause;
};
void BSTScatterTableBase_ForEachImpl_lambda_2eb0e3dc(CategoryTable* table, PauseVisitor* aFunctor)
{
    Iterator it = table->begin();
    Entry* last = table->end();
    for (; it.current != last; ++it) {
        (*aFunctor)(it.current->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2eb0e3dc

// @f4 0x140c946a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESAudio {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_TESAudio(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio

// @f4 0x140c94710  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio

// @f4 0x140c94780  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_2 {
extern "C" void BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESAudio_2(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_2

// @f4 0x140c947f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_3 {
extern "C" void BSTSmartPointer_operator_assign_TESAudio(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESAudio_3(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_TESAudio(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_3

// @f4 0x140c948c0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESRegionSound {
struct Found {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t key;
};

struct Wrapper {
    Found* inner;
};

struct Table {
    Wrapper** entries;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

bool IsInArray_TESRegionSound(Table* arArray, uint32_t* arValue)
{
    int found = -1;
    uint32_t i = 0;
    while (i < arArray->count) {
        if (found != -1)
            break;
        Found* item = arArray->entries[i]->inner;
        if (item->key == *arValue)
            found = (int)i;
        ++i;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_TESRegionSound

// @f4 0x140c94930  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MenuModeCounterChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent>*, BSTEventSink<MenuModeCounterChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeCounterChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeCounterChangedEvent* a, const BSTEventSinkMenuModeCounterChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& arArray, BSTEventSinkMenuModeCounterChangedEvent*& arValue, BSTEventSinkMenuModeCounterChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MenuModeCounterChangedEvent_ArrayEqualFunctor

// @f4 0x140c94990  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MenuModeCounterChangedEvent {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& arArray, BSTEventSinkMenuModeCounterChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MenuModeCounterChangedEvent

// @f4 0x140c949f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSSoundHandle {
struct BSTScatterTableBase_KillTable_uint_BSSoundHandle_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableBase_KillTable_uint_BSSoundHandle_Entry* next;
};

struct BSTScatterTableBase_KillTable_uint_BSSoundHandle_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeCount;
    uint8_t pad[0x10];
    BSTScatterTableBase_KillTable_uint_BSSoundHandle_Entry* entries;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Runs the callback on every used entry, empties the table and optionally releases its storage.
void BSTScatterTableBase_KillTable_uint_BSSoundHandle(BSTScatterTableBase_KillTable_uint_BSSoundHandle_Table* table, void (*aFunctor)(BSTScatterTableBase_KillTable_uint_BSSoundHandle_Entry*, uint64_t*), bool abFreeMemory)
{
    BSTScatterTableBase_KillTable_uint_BSSoundHandle_Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                if (entry->next) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining);
        }
        if (abFreeMemory) {
            BSTScatterTableBase_KillTable_uint_BSSoundHandle_Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->count = table->capacity;
    table->freeCount = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSSoundHandle

// @f4 0x140c94ab0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSSoundCategory_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSSoundCategory_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c94b70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SnapTransitionData {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_SnapTransitionData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SnapTransitionData

// @f4 0x140c94c30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSScene_float_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_BGSScene_float_BSTScatterTableScrapAllocator(Map* m, DestroyFn aFunctor, bool abFreeMemory) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                aFunctor(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSScene_float_BSTScatterTableScrapAllocator

// @f4 0x140c94cd0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_DuckingMgmt {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_DuckingMgmt(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_DuckingMgmt

// @f4 0x140c94d90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_ChildMarkerSet {
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,
//     BSTSmartPointer<ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>, ...>, 8>::KillTable
// src: PDB 1.10.155

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,...>, BSTSmartPointer<ChildMarkerSet,...>,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    uint32_t     key;      // +0: BSPointerHandle stores as 32-bit handle
    void        *value;    // +8: BSTSmartPointer pPtr
    KillTableEntry *pNext; // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char                   pad_0;    // +0
    unsigned int           uiSize;   // +4
    unsigned int           uiFree;   // +8
    unsigned int           uiLastFree; // +0xC
    char                   pad_10[0x10]; // +0x10
    KillTableEntry        *pTable;  // +0x20
};

typedef void (__fastcall *KillTableFunctor)(uint32_t *key, void *const *value);

// MemoryManager globals // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager::Instance
extern unsigned      MemoryManager_Instance_uiinitFence;   // MemoryManager::Instance::uiinitFence

void __fastcall BSTScatterTableBase_dtor_PipboyMapData(void *pObj); // ChildMarkerSet destructor // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(unsigned char *pInstance, void *pMemory, bool aFree); // MemoryManager::Deallocate // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char *pInstance, void *pInitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_BSPointerHandle_ChildMarkerSet(KillTableScatterTable *pThis, KillTableFunctor aFunctor, bool abFreeMemory)
{
    KillTableEntry *pTable = pThis->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = pThis->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                uint32_t key = pTable->key;
                aFunctor(&key, &pTable->value);
                void *pPtr = pTable->value;
                pTable->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement((long *)pPtr) == 0)
                {
                    BSTScatterTableBase_dtor_PipboyMapData((char *)pPtr + 0x10);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, (char *)&MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            KillTableEntry *pOldTable = pThis->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, (char *)&MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pOldTable, false);
            pThis->uiSize = 0;
            pThis->pTable = nullptr;
        }
    }
    else
    {
        pThis->uiSize = 0;
    }
    unsigned int uiSize = pThis->uiSize;
    pThis->uiFree = uiSize;
    pThis->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_ChildMarkerSet

// @f4 0x140c94ea0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESAudio_RepeaterData {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void BSSoundHandle_FadeOutAndRelease(int* handle, uint16_t timeout);

struct RepeaterData {
    int uiRefCount;
    int CurrSound_iSoundID;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    RepeaterData* value;
    uint64_t used;
};

typedef void (*EntryCallback)(uint32_t* key, RepeaterData** value);

struct Table {
    uint32_t pad00;
    uint32_t count;
    uint32_t savedCount;
    uint32_t savedCount2;
    uint8_t pad10[0x10];
    Entry* entries;
};

uint32_t BSTScatterTableBase_KillTable_TESAudio_RepeaterData(Table* t, EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* e = t->entries;
    if (e) {
        uint32_t n = t->count;
        if (n) {
            do {
                --n;
                if (e->used) {
                    uint32_t key = e->key;
                    aFunctor(&key, &e->value);
                    RepeaterData* obj = e->value;
                    e->used = 0;
                    if (obj) {
                        if (_InterlockedDecrement((long*)&obj->uiRefCount) == 0) {
                            if (obj->CurrSound_iSoundID != -1)
                                BSSoundHandle_FadeOutAndRelease(&obj->CurrSound_iSoundID, 500);
                            if (MemoryManager_Instance_uiinitFence != 2)
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            MemoryManager_Instance_cbuffer.Deallocate(obj, false);
                        }
                    }
                }
                ++e;
            } while (n);
        }
        if (abFreeMemory) {
            Entry* block = t->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            t->count = 0;
            t->entries = 0;
        }
    } else {
        t->count = 0;
    }
    uint32_t c = t->count;
    t->savedCount = c;
    t->savedCount2 = c;
    return c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESAudio_RepeaterData

// @f4 0x140c94fc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CategoryDuckingType {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_CategoryDuckingType(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CategoryDuckingType

// @f4 0x140c95080  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_KillEmAll {
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" void BSTScatterTableBase_KillTable_KillEmAll(Cls* self, uint8_t* aFunctor, uint8_t abFreeMemory)
{
    void* block = self->unk20;
    if (block != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            uint8_t* p = static_cast<uint8_t*>(block) + 0x10;
            do {
                --count;
                if (*reinterpret_cast<void**>(p) != nullptr) {
                    void* item = *reinterpret_cast<void**>(p - 8);
                    if (item != nullptr) {
                        if (*aFunctor != 0) {
                            BSSoundHandle_FadeOutAndRelease(item, 0x12c);
                        }
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, false);
                    }
                    *reinterpret_cast<void**>(p) = nullptr;
                }
                p += 0x18;
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            void* blk = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, blk, false);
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
}   // namespace ns_BSTScatterTableBase_KillTable_KillEmAll

// @f4 0x140c95190  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_f0a1b286 {
struct ChildMarkerSet
{
    long uiRefCount;
    uint64_t unk08;
    uint64_t unk10;
};

struct RefTableEntry
{
    uint64_t unk00;
    ChildMarkerSet* object;
    int64_t unk10;
};

struct RefTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    RefTableEntry* entries;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableBase_ForEachImpl_lambda_5856d309(void*, void**);
void BSTScatterTableBase_dtor_PipboyMapData(void*);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);

int BSTScatterTableBase_KillTable_lambda_f0a1b286(RefTable* self, void* aFunctor, bool abFreeMemory)
{
    RefTableEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                ChildMarkerSet* object = entry->object;
                struct FlagBox { uint8_t f; };
                FlagBox box = {};
                void* holder = &box.f;
                BSTScatterTableBase_ForEachImpl_lambda_5856d309(&object->unk10, &holder);
                entry->unk10 = 0;
                object = entry->object;
                if (object != nullptr && _InterlockedDecrement(&object->uiRefCount) == 0)
                {
                    BSTScatterTableBase_dtor_PipboyMapData(&object->unk10);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
                }
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            RefTableEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_f0a1b286

// @f4 0x140c952a0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundCategorySnapshot {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundCategorySnapshot; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSSoundCategorySnapshot(Reader* reader, BGSSoundCategorySnapshot** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSSoundCategorySnapshot*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundCategorySnapshot

// @f4 0x140c95300  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMusicType {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMusicType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSMusicType(Reader* reader, BGSMusicType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSMusicType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMusicType

// @f4 0x140c95370  bscore/bstbinaryheap.inl:172
namespace ns_BSTBinaryHeap_RemoveAtImpl_TESAudio {
namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, unsigned int auiSize);
}

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry
        {
            const void* pSnapshot;
            float fPriority;
            uint32_t uiOrder;
        };

        struct SnapshotCompareFunctor
        {
        };

        // Matches the entry that refers to the captured snapshot.
        struct SnapshotMatch
        {
            bool operator()(const SnapshotEntry& arEntry) const { return arEntry.pSnapshot == *ppSnapshot; }

            const void* const* ppSnapshot;
        };
    }
}

class SnapshotEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESAudio::SnapshotEntry& operator[](uint32_t auiIndex) { return static_cast<TESAudio::SnapshotEntry*>(data)[auiIndex]; }
};

class SnapshotHeap : public TESAudio::SnapshotCompareFunctor
{
public:
    bool BSTBinaryHeap_RemoveAtImpl_TESAudio(const TESAudio::SnapshotMatch& arFunctor);
    void BSTBinaryHeap_MoveDown_TESAudio(uint32_t auiIndex);

    SnapshotEntryArray HeapArray;
};

// Removes the first entry the functor matches, keeping the heap ordered.
bool SnapshotHeap::BSTBinaryHeap_RemoveAtImpl_TESAudio(const TESAudio::SnapshotMatch& arFunctor)
{
    bool removed = false;
    uint32_t count = HeapArray.size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (arFunctor(HeapArray[i]))
        {
            uint32_t last = count - 1;
            if (i == last)
            {
                HeapArray.size = last;
            }
            else
            {
                char temp[sizeof(TESAudio::SnapshotEntry)];
                BSTArrayInternal::SwapElements(&HeapArray[i], &HeapArray[last], temp, sizeof(TESAudio::SnapshotEntry));
                --HeapArray.size;
                BSTBinaryHeap_MoveDown_TESAudio(i);
            }
            removed = true;
            count = HeapArray.size;
            i = count;
        }
    }

    return removed;
}
}   // namespace ns_BSTBinaryHeap_RemoveAtImpl_TESAudio

// @f4 0x140c95420  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BGSMusicType {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool target(InlineArr* arArray, const uint64_t& arValue) {
    int32_t found = -1;
    for (uint32_t i = 0; i < arArray->size && found == -1; ++i) {
        uint64_t* p = (arArray->flags & 0x80000000u) ? arArray->inlineBuf : arArray->ptr;
        if (p[i] == arValue) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)arArray, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace ns_RemoveFirstEqual_BGSMusicType

// @f4 0x140c95490  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BGSMusicType_BSTSmallArrayHeapAllocator_16_BGSMusicType {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool RemoveFirstEqual_BGSMusicType_BSTSmallArrayHeapAllocator_16_BGSMusicType(InlineArr* arArray, const uint64_t& arValue) {
    int32_t found = -1;
    for (uint32_t i = 0; i < arArray->size && found == -1; ++i) {
        uint64_t* p = (arArray->flags & 0x80000000u) ? arArray->inlineBuf : arArray->ptr;
        if (p[i] == arValue) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)arArray, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace ns_RemoveFirstEqual_BGSMusicType_BSTSmallArrayHeapAllocator_16_BGSMusicType

// @f4 0x140c95500  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_BSSoundHandle(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSSoundHandle(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor

// @f4 0x140c95670  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundCategory_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundCategory_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140c957a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_SnapTransitionData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SnapTransitionData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor

// @f4 0x140c95910  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableScrapAllocator(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140c95a80  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_DuckingMgmt(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DuckingMgmt(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio

// @f4 0x140c95bf0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESAudio {
struct ChildMarkerSet {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTScatterTableBase_dtor_PipboyMapData(uint64_t* m);
}

struct SmartPtr {
    ChildMarkerSet* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        ChildMarkerSet* old = ptr;
        ChildMarkerSet* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_PipboyMapData(&old->member10);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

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
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ChildMarkerSet(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x140c95bf0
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
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ChildMarkerSet(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio

// @f4 0x140c95dd0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_2 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_TESAudio(SmartPtr* dst, const SmartPtr* src);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_TESAudio(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_2

// @f4 0x140c95f60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_3 {
struct ScatterEntry {
    uint32_t key;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CategoryDuckingType(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c95f60
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CategoryDuckingType(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_3

// @f4 0x140c96090  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSoundHandle_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSSoundHandle(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSSoundHandle_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BSSoundHandle(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSoundHandle_BSTScatterTableKernel

// @f4 0x140c96120  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140c961b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_TESAudio_SnapTransitionData_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_SnapTransitionData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSoundCategory_TESAudio_SnapTransitionData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SnapTransitionData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_TESAudio_SnapTransitionData_BSTScatterTableKernel

// @f4 0x140c96240  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x140c962d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_Setting_TESAudio_TESAudio {
void BSTScatterTableBase_Rehash_DuckingMgmt(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_Setting_TESAudio_TESAudio(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_DuckingMgmt(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_Setting_TESAudio_TESAudio

// @f4 0x140c96360  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESAudio(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_ChildMarkerSet(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESAudio(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_ChildMarkerSet(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio

// @f4 0x140c963f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESAudio_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESAudio_RepeaterData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESAudio_2(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TESAudio_RepeaterData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_2

// @f4 0x140c96480  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESAudio_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CategoryDuckingType(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_3(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESAudio_3(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CategoryDuckingType(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_3

// @f4 0x140c96510  game/audio/TESAudio.cpp:2493
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_1b69ba95 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
void TESAudio_lambda_1b69ba95_operator_call(void* target, uint16_t value, uint16_t extra);

void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_1b69ba95(uint16_t* current, uint16_t aNewAtten, void* aFunctor)
{
    if (*current != aNewAtten)
    {
        uint16_t extra = aNewAtten > *current ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
        TESAudio_lambda_1b69ba95_operator_call(aFunctor, aNewAtten, extra);
        *current = aNewAtten;
    }
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_1b69ba95

// @f4 0x140c96560  game/audio/TESAudio.cpp:2493
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_32a83c72 {
extern "C" uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern "C" uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
extern "C" void TESAudio_lambda_32a83c72_operator_call(void* self, uint16_t value, uint16_t limit);

extern "C" void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_32a83c72(uint16_t* self, uint16_t aNewAtten, void* aFunctor)
{
    uint16_t current = *self;
    if (current != aNewAtten) {
        uint16_t limit = TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
        if (aNewAtten > current) {
            limit = TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
        }
        TESAudio_lambda_32a83c72_operator_call(aFunctor, aNewAtten, limit);
        *self = aNewAtten;
    }
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_32a83c72

// @f4 0x140c965b0  game/audio/TESAudio.cpp:2493
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_51baddc5 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;   // id used when the value rises
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;   // id used when the value falls
extern char HighlightSpeech;

struct Notifier
{
    void* handle;

    void BSSoundCategoryHandle_ctor(void* source);                                 // binds to the source
    void BSSoundCategoryHandle_FadeTo(void* unused, uint32_t value, uint32_t id);    // sends the change
};

// Sets the 16-bit value; a change is reported with the rising or falling id.
void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_51baddc5(uint16_t* current, uint16_t aNewAtten)
{
    if (*current == aNewAtten)
        return;
    uint16_t id = aNewAtten > *current ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
    Notifier notifier;
    notifier.BSSoundCategoryHandle_ctor(&HighlightSpeech);
    notifier.BSSoundCategoryHandle_FadeTo(0, aNewAtten, id);
    *current = aNewAtten;
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_51baddc5

// @f4 0x140c96620  game/audio/TESAudio.cpp:2493
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_71af7551 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
uint64_t BGSAudio_QHolotapeSoundCategory(void);
void BSSoundCategoryHandle_ctor(uint64_t, uint64_t);
void BSSoundCategoryHandle_FadeTo(uint64_t, uint64_t, uint64_t, uint64_t);

void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_71af7551(uint16_t *self,uint16_t aNewAtten)
{
  int64_t holotapeSoundCategory;
  uint16_t value2;
  uint8_t value3 [8];

  if (*self != aNewAtten) {
    value2 = TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
    if (aNewAtten > *self) {
      value2 = TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
    }
    holotapeSoundCategory = BGSAudio_QHolotapeSoundCategory();
    if ((holotapeSoundCategory != 0) && (holotapeSoundCategory + 0x30 != 0)) {
      BSSoundCategoryHandle_ctor((uint64_t)(value3), (uint64_t)(holotapeSoundCategory + 0x30));
      BSSoundCategoryHandle_FadeTo((uint64_t)(value3), (uint64_t)(0), (uint64_t)(aNewAtten), (uint64_t)(value2));
    }
    *self = aNewAtten;
  }
  return;
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_71af7551

// @f4 0x140c96720  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_ctor

// @f4 0x140c96750  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_ctor

// @f4 0x140c96770  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_ctor

// @f4 0x140c967d0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_TESAudio {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_TESAudio(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_TESAudio

// @f4 0x140c968c0  bscore/bstbinaryheap.inl:42
namespace ns_BSTBinaryHeap_ctor_TESAudio {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTBinaryHeap_ctor_TESAudio

// @f4 0x140c96920  bscore/bstbinaryheap.h:143
// Internal helpers of the array/allocator pair, called by placeholder address.
extern "C" {
void BSTArrayHeapAllocator_ctor(void* base);
void BSTArrayBase_ctor(void* allocator);
bool BSTArrayBase_InitialReserve(void* allocator, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t count, uint32_t itemSize);
}

// Layout of the array object: the base fields precede the embedded allocator.
struct HeapArrayObject {
    uint32_t size;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    BSTArrayHeapAllocator allocator;
};

// src: unknown; the name is a placeholder for 0x140c96920.
void* BSTDefaultBinaryHeap_ctor_TESAudio(void* array, uint32_t count)
{
    HeapArrayObject* self = (HeapArrayObject*)array;
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->allocator);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(
        (BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(&self->allocator, functor, count, sizeof(BSTArrayHeapAllocator));
    return self;
}

// @f4 0x140c96a20  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BGSScene_float_ctor {
void BSTScatterTableBase_ctor_BGSScene(void* apThis);

void* BSTDefaultScrapScatterTable_BGSScene_float_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BGSScene(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BGSScene_float_ctor

// @f4 0x140c96b70  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BGSScene {
void BSTScatterTableBase_ctor_BGSScene(void*);

void* BSTHashMapBase_ctor_BGSScene(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSScene(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSScene

// @f4 0x140c96bf0  bscore/bstpriorityqueue.h:91
namespace ns_BSTPriorityQueue_ctor_TESAudio {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTPriorityQueue_ctor_TESAudio

// @f4 0x140c96d90  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BGSScene {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_BGSScene_float;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_BGSScene_float),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSScene

// @f4 0x140c97240  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BGSScene {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BGSScene(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BGSScene

// @f4 0x140c97280  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BGSScene_float_ctor {
void BSTScatterTableBase_ctor_BGSScene(void*);

void* BSTScrapHashMap_BGSScene_float_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSScene(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BGSScene_float_ctor

// @f4 0x140c973c0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BGSMusicType_2_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BGSMusicType_2_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BGSMusicType_2_ctor

// @f4 0x140c974e0  game/audio/TESAudio.cpp:2458
namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_ctor {
uint64_t TESAudio_DuckingMgmt_InstancedIni_BuildSettingName(uint64_t);
uint64_t SettingT_INISettingCollection_ctor_float(uint64_t, uint64_t, float);

extern unsigned char TESAudio_DuckingMgmt_InstancedIni_vftable[];
extern unsigned char TESAudio_DuckingMgmt_AttenInstancedIni_vftable[];

uint64_t TESAudio_DuckingMgmt_AttenInstancedIni_ctor(uint64_t self, uint64_t apPrefix, uint64_t apSuffix, uint64_t apSection, float aDefault)
{
    *reinterpret_cast<uint64_t*>((self + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(TESAudio_DuckingMgmt_InstancedIni_vftable);
    const uint64_t callResult1 = TESAudio_DuckingMgmt_InstancedIni_BuildSettingName((self + 0x22));
    SettingT_INISettingCollection_ctor_float(self + 0x8, callResult1, aDefault);
    *reinterpret_cast<uint16_t*>(self + 0x20) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESAudio_DuckingMgmt_AttenInstancedIni_vftable);
    return self;
}
}   // namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_ctor

// @f4 0x140c97530  game/audio/TESAudio.cpp:764
namespace ns_AudioPrefSetting_ctor {
// One INI preference setting (src: RTTI: SettingT<INIPrefSettingCollection>).
struct UnkSettingInner
{
    void* vtable;      // 0x00
    float value;       // 0x08
    char* name;        // 0x10
};

struct AudioPrefSetting
{
    void* vtable;                            // 0x00
    float uIDSetting_uValue_i;                             // 0x08
    char* uIDSetting_pKey;                              // 0x10
    UnkSettingInner fValueSetting;  // 0x18
    char firstName[0x0F];                    // 0x30
    char secondName[0x10];                   // 0x3F
};

// The collection every INI preference setting registers itself with (src: RTTI).
struct UnkSettingCollection
{
    virtual void Unknown00();
    virtual void Register(AudioPrefSetting* setting);
};

extern char SettingT_INIPrefSettingCollection_vftable;            // vtable of the setting type (src: RTTI)
extern UnkSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern char* AudioPrefSetting_pIDPrefixC;           // first name prefix
extern char* AudioPrefSetting_pValPrefixC;           // second name prefix
extern char* AudioPrefSetting_pCategoryNameC;           // name suffix
extern uint32_t AudioPrefSetting_uiCount;        // number woven into the generated names
extern float real_3f800000;           // default value of the inner setting
extern __declspec(thread) int32_t etMemContextS;  // this thread's allocation context

int BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void SettingT_INIPrefSettingCollection_InitCollection();
void SettingT_INIPrefSettingCollection_ctor_float(UnkSettingInner* setting, const char* name, float value);

// Builds a pref setting and the sub-setting that shares its generated name.
AudioPrefSetting* AudioPrefSetting_ctor(AudioPrefSetting* setting)
{
    char* generatedName = setting->firstName;
    BSsprintf_char_uint64(generatedName, 0x0F, "%s%u%s", AudioPrefSetting_pIDPrefixC, AudioPrefSetting_uiCount, AudioPrefSetting_pCategoryNameC);
    setting->uIDSetting_pKey = generatedName;
    setting->uIDSetting_uValue_i = 0.0f;
    setting->vtable = &SettingT_INIPrefSettingCollection_vftable;

    int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(setting);
    etMemContextS = previousContext;

    BSsprintf_char_uint64(setting->secondName, 0x10, "%s%u%s", AudioPrefSetting_pValPrefixC, AudioPrefSetting_uiCount, AudioPrefSetting_pCategoryNameC);
    SettingT_INIPrefSettingCollection_ctor_float(&setting->fValueSetting, setting->secondName, real_3f800000);
    ++AudioPrefSetting_uiCount;
    return setting;
}
}   // namespace ns_AudioPrefSetting_ctor

// @f4 0x140c97740  game/audio/TESAudio.cpp:2529
namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_ctor {
extern int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);

struct FloatIniSetting {
    void* dispatch;
    union {
        float number;
        const char* text;
    } value;
    const char* key;

    void SettingT_INISettingCollection_ctor_float(const char* name, float initial);
};

namespace TESAudio {
namespace DuckingMgmt {

class InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting) = 0;

    InstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
    {
        char* key = name;
        if (prefix && strlen(prefix) + strlen(suffix) + strlen(section) < sizeof(name))
            BSsprintf_char_uint64(key, sizeof(name), "%s%s%s", prefix, suffix, section);
        setting.SettingT_INISettingCollection_ctor_float(key, initial);
        state = 0;
    }

private:
    FloatIniSetting setting;
    unsigned short state;
    char name[64];
};

class AttenInstancedIni : public InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting);
    AttenInstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
        : InstancedIni(prefix, suffix, section, initial) {}
};

struct AttenuationSettings {
    AttenInstancedIni background, holotape, normalVoice, highVoice;
};

}
}

using TESAudio::DuckingMgmt::AttenuationSettings;

AttenuationSettings TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(const char* apPrefix, float aBGFXDefault, float aHoloDefault,
                                 float aNHLVDefault, float aHLVDefault)
{
    using TESAudio::DuckingMgmt::AttenInstancedIni;
    AttenuationSettings settings = {
        AttenInstancedIni(apPrefix, "BGFXAtten", ":Audio", aBGFXDefault),
        AttenInstancedIni(apPrefix, "HoloAtten", ":Audio", aHoloDefault),
        AttenInstancedIni(apPrefix, "NHLVAtten", ":Audio", aNHLVDefault),
        AttenInstancedIni(apPrefix, "HLVAtten", ":Audio", aHLVDefault)
    };
    return settings;
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_ctor

// @f4 0x140c979b0  game/audio/TESAudio.cpp:2432
namespace ns_TESAudio_DuckingMgmt_InstancedIni_ctor {
uint64_t TESAudio_DuckingMgmt_InstancedIni_BuildSettingName(uint64_t);
uint64_t SettingT_INISettingCollection_ctor_float(uint64_t, uint64_t, float);

extern unsigned char TESAudio_DuckingMgmt_InstancedIni_vftable[];

uint64_t TESAudio_DuckingMgmt_InstancedIni_ctor(uint64_t self, uint64_t apPrefix, uint64_t apSuffix, uint64_t apSection, float aDefault)
{
    *reinterpret_cast<uint64_t*>((self + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(TESAudio_DuckingMgmt_InstancedIni_vftable);
    const uint64_t callResult1 = TESAudio_DuckingMgmt_InstancedIni_BuildSettingName((self + 0x22));
    SettingT_INISettingCollection_ctor_float(self + 0x8, callResult1, aDefault);
    *reinterpret_cast<uint16_t*>(self + 0x20) = static_cast<uint16_t>(0);
    return self;
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_ctor

// @f4 0x140c97a10  bsmenu/UI.h:131
namespace ns_MenuModeCounterChangedEvent_ctor {
extern "C" {
    void BSFixedString_ctor_2(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* MenuModeCounterChangedEvent_ctor(BSFixedString* self, void* arName, bool aIncrementing) {
    BSFixedString_ctor_2(self);
    self->unk_field_8 = aIncrementing;
    return self;
}
}   // namespace ns_MenuModeCounterChangedEvent_ctor

// @f4 0x140c97a80  game/audio/TESAudio.cpp:188
namespace ns_NotInRegionFinder_ctor {
void BSTArrayBase_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* NotInRegionFinder_ctor(char* self, char* apRegionSoundsA)
{
    *reinterpret_cast<char**>(((self + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((self + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((self + 0x18) - 0x8)) = 0;
    BSTArrayBase_ctor((self + 0x18));
    *reinterpret_cast<char**>((self + 0x20)) = apRegionSoundsA;
    return self;
}
}   // namespace ns_NotInRegionFinder_ctor

// @f4 0x140c97ae0  game/audio/TESAudio.cpp:2083
namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor {
template<int, int> class BSUntypedPointerHandle;
template<class Object, class Handle> class BSPointerHandle { unsigned handle; };
class TESObjectREFR {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > Handle;
    Handle GetHandle();
};
class TESTopic {
public:
    char formAndFullName[48];
    unsigned char dialogueFlags, category;
    unsigned short subtype;
    static bool PlayerTopicInteresting(TESTopic* topic) {
        if (!topic || (topic->dialogueFlags & 6) == 2) return false;
        int type = topic->subtype;
        if (type >= 25 && type <= 45) return false;
        bool interesting = true;
        if (type >= 105 && (type <= 107 || unsigned(type - 110) <= 2)) interesting = false;
        return interesting;
    }
};
class BGSSoundOutput {
public:
    char formAndInterface[40];
    void *pAttenuation, *pSpeakerOutputArrays, *pEffectChain;
    unsigned uiFlags, eMode;
    bool AvoidsDucking() const { return static_cast<bool>((uiFlags >> 7) & 1); }
    bool Dialogue() const { return static_cast<bool>((uiFlags >> 6) & 1); }
};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
namespace TESAudio { namespace VoiceCategoryMgmt {
bool IsInterestingScene(BGSScene*);
bool TopicIsNotInteresting(const TESTopic*);
class SpeechEntry {
    unsigned refs;
    TESObjectREFR::Handle SpeakerRef;
    BSSoundHandle VoiceSound;
    unsigned __int64 GraceEndTime;
    bool TreatAsDialogue, SceneInteresting, DoNotHighlight, AvoidsDucking, AtListener;
public:
    SpeechEntry(TESObjectREFR&, BSSoundHandle, BGSScene*, TESTopic*, const BGSSoundOutput*);
};
// src: PC_PDB_2019 0x140c97ae0
SpeechEntry::SpeechEntry(TESObjectREFR& arSpeakerRef, BSSoundHandle aVoiceSound, BGSScene* apVoiceScene, TESTopic* apTopic, const BGSSoundOutput* apOutputModel)
    : refs(0), SpeakerRef(arSpeakerRef.GetHandle()), VoiceSound(aVoiceSound), GraceEndTime(GetTickCount64() + 1000),
      TreatAsDialogue(false), SceneInteresting(false), DoNotHighlight(false), AvoidsDucking(apOutputModel && apOutputModel->AvoidsDucking()), AtListener(false) {
    if (&arSpeakerRef == TESObjectREFR_pPlayerRefr) DoNotHighlight = !TESTopic::PlayerTopicInteresting(apTopic);
    else if ((apOutputModel && ((apOutputModel->eMode == ::BGSSoundOutput::USES_SPEAKER_BIAS && !(apOutputModel->uiFlags & 1)) || apOutputModel->Dialogue())) || (apTopic && (apTopic->dialogueFlags & 6) == 4)) TreatAsDialogue = true;
    else if (IsInterestingScene(apVoiceScene) || (apTopic && (apTopic->dialogueFlags & 6) == 6)) SceneInteresting = true;
    else DoNotHighlight = TopicIsNotInteresting(apTopic);
}
}}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor

// @f4 0x140c97c30  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_ChildMarkerSet {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableBase_dtor_PipboyMapData(void* self) throw();

struct ChildMarkerSet
{
    volatile long refCount;
    long pad[3];
    char body[8];
};

struct Holder
{
    void* pad;
    ChildMarkerSet* shared;

    void HandleDetail_AsKeyStorage_dtor_ChildMarkerSet();
};

void Holder::HandleDetail_AsKeyStorage_dtor_ChildMarkerSet()
{
        ChildMarkerSet* p = shared;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            BSTScatterTableBase_dtor_PipboyMapData(p->body);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_ChildMarkerSet

// @f4 0x140c97c90  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_TESAudio {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HandleDetail_AsKeyStorage_dtor_TESAudio(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((value1 + 0x4), 0x1F4);
            }
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_TESAudio

// @f4 0x140c97d00
namespace ns_BSStaticStringT_128_dtor {
struct BSStaticStringT_128_dtor_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void BSStaticStringT_128_dtor(BSStaticStringT_128_dtor_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace ns_BSStaticStringT_128_dtor

// @f4 0x140c97d20  bscore/bsstring.h:670
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_dtor {
struct BSStaticStringT_128_dtor_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void BSStringT_char_128_FixedLengthMemoryManagementPol_dtor(BSStaticStringT_128_dtor_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_dtor

// @f4 0x140c97d40  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor {
// BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x140c97d80  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor {
struct BSISoundOutputModel;  // BSISoundOutputModel
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSISoundOutputModelPtrArray::BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor

// @f4 0x140c97dc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor

// @f4 0x140c97e00  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESAudio {
void BSTArray_Clear_TESAudio(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_TESAudio(void* apArg1)
{
    BSTArray_Clear_TESAudio(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_TESAudio

// @f4 0x140c97ea0  bscore/bstbinaryheap.inl:48
namespace ns_BSTBinaryHeap_dtor_TESAudio {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTBinaryHeap_dtor_TESAudio(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTBinaryHeap_dtor_TESAudio

// @f4 0x140c97ee0
namespace ns_BSTDefaultBinaryHeap_dtor_TESAudio {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTDefaultBinaryHeap_dtor_TESAudio(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTDefaultBinaryHeap_dtor_TESAudio

// @f4 0x140c980c0
namespace ns_BSTPriorityQueue_dtor_TESAudio {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTPriorityQueue_dtor_TESAudio(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTPriorityQueue_dtor_TESAudio

// @f4 0x140c98170  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BSSoundHandle {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSSoundHandle(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BSSoundHandle(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BSSoundHandle(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BSSoundHandle

// @f4 0x140c98230  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c982f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SnapTransitionData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_SnapTransitionData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_SnapTransitionData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_SnapTransitionData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_SnapTransitionData

// @f4 0x140c983b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableScrapAllocator {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableScrapAllocator(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableScrapAllocator(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableScrapAllocator(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableScrapAllocator

// @f4 0x140c98450  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_DuckingMgmt {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_DuckingMgmt(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_DuckingMgmt(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_DuckingMgmt(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_DuckingMgmt

// @f4 0x140c98530  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CategoryDuckingType {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CategoryDuckingType(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_CategoryDuckingType(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_CategoryDuckingType(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CategoryDuckingType

// @f4 0x140c98610  shared/misc/handletypes.h:144
namespace ns_BSTScatterTableDefaultKVStorage_dtor_ChildMarkerSet {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Holder {
    uint64_t unk00;
    void* ptr;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_ChildMarkerSet(Holder* self)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(p)) == 0) {
            BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_ChildMarkerSet

// @f4 0x140c98670  shared/misc/handletypes.h:144
namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESAudio {
// src: reasoned (refcounted block: count at 0x00, handle at 0x04)
struct RepeaterData
{
    volatile long refCount; // 0x00
    int32_t       CurrSound_iSoundID;   // 0x04, -1 when unset
};

extern uint8_t MemoryManager_Instance_cbuffer[];   // the block allocator
extern int32_t MemoryManager_Instance_uiinitFence;     // its init state, 2 once ready

void BSSoundHandle_FadeOutAndRelease(int32_t* handle, uint32_t timeoutMs);
void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);

// src: reasoned
struct Holder
{
    void BSTScatterTableDefaultKVStorage_dtor_TESAudio();

    void*                  unk00;
    RepeaterData* block; // 0x08
};

// Drops the holder's reference; the last reference closes the handle and frees the block.
void Holder::BSTScatterTableDefaultKVStorage_dtor_TESAudio()
{
    RepeaterData* b = block;
    if (b && _InterlockedDecrement(&b->refCount) == 0)
    {
        if (b->CurrSound_iSoundID != -1)
        {
            BSSoundHandle_FadeOutAndRelease(&b->CurrSound_iSoundID, 500);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, b, 0);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESAudio

// @f4 0x140c98730  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_ChildMarkerSet {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSTScatterTableEntry_dtor_ChildMarkerSet_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct BSTScatterTableEntry_dtor_ChildMarkerSet_Ref
{
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_ChildMarkerSet(BSTScatterTableEntry_dtor_ChildMarkerSet_Struct* self)
{
    BSTScatterTableEntry_dtor_ChildMarkerSet_Ref* p = reinterpret_cast<BSTScatterTableEntry_dtor_ChildMarkerSet_Ref*>(self->unk08);
    self->unk10 = 0;
    if (p != nullptr)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
        {
            BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_ChildMarkerSet

// @f4 0x140c98790  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_TESAudio {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_TESAudio(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((value1 + 0x4), 0x1F4);
            }
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_TESAudio

// @f4 0x140c988d0  bscore/BSTScatterTable.h:753
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_ChildMarkerSet()
{
}

// @f4 0x140c988e0  bscore/BSTScatterTable.h:753
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_RepeaterData()
{
}

// @f4 0x140c988f0  bscore/BSTScatterTable.h:753
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_CategoryDuckingType()
{
}

// @f4 0x140c98900  bscore/bstscraphashmap.h:33
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor_BGSScene()
{
}

// @f4 0x140c98910  bscore/bstscraphashmap.h:88
namespace ns_BSTScrapHashMap_BGSScene_float_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableScrapAllocator(void*);

void BSTScrapHashMap_BGSScene_float_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableScrapAllocator(&apArg1->m8);
}
}   // namespace ns_BSTScrapHashMap_BGSScene_float_dtor

// @f4 0x140c98920
namespace ns_BSTSet_BGSSoundCategory_BSTScatterTableDefaultHashPolicy_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(void*);

void BSTSet_BGSSoundCategory_BSTScatterTableDefaultHashPolicy_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(&apArg1->m8);
}
}   // namespace ns_BSTSet_BGSSoundCategory_BSTScatterTableDefaultHashPolicy_dtor

// @f4 0x140c98930
namespace ns_BSTSet_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_CategoryDuckingType(void*);

void BSTSet_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_CategoryDuckingType(&apArg1->m8);
}
}   // namespace ns_BSTSet_dtor

// @f4 0x140c98940  bscore/bstset.h:62
namespace ns_BSTSetBase_dtor_BGSSoundCategory {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(void*);

void BSTSetBase_dtor_BGSSoundCategory(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(&apArg1->m8);
}
}   // namespace ns_BSTSetBase_dtor_BGSSoundCategory

// @f4 0x140c98950  bscore/bstset.h:62
namespace ns_BSTSetBase_dtor_TESAudio {
// src: PC_PDB_2019 0x140c98950
namespace TESAudio
{
    enum CategoryDuckingType : int;
}

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    // src: reasoned from heap-backed entry storage
    size_t allocationSize;
    Entry* entries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits
{
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
};

template <class Traits>
class BSTScatterTableBase : public Traits
{
protected:
    ~BSTScatterTableBase();

    // src: reasoned from scatter table storage and free slot tracking
    typename Traits::HashPolicy hash;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    typename Traits::Entry* sentinel;
    typename Traits::AllocatorType allocator;
};

template <class Key, class Value, class Policy, template <class> class Hash,
          template <class> class Allocator, unsigned Alignment>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Policy, Hash<Key>,
          Allocator<BSTScatterTableEntry<Key, Value, Policy> >, Alignment> >
{};

template <class Key, template <class> class Hash, template <class> class Allocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<Key, Key, BSTSetKeyValuePolicy, Hash, Allocator, 8> Table;
};

template <class Traits>
class BSTSetBase : public Traits, public Traits::Table
{
public:
    ~BSTSetBase();
};

typedef BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
                     BSTScatterTableHeapAllocator> DuckingTraits;

static_assert(sizeof(BSTSetBase<DuckingTraits>) == 48, "Unexpected ducking set size");

// src: PC_PDB_2019 0x140c98950
template <>
BSTSetBase<DuckingTraits>::~BSTSetBase()
{
}
}   // namespace ns_BSTSetBase_dtor_TESAudio

// @f4 0x140c98960  bscore/bstset.h:31
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_BGSSoundCategory_BGSSoundCategory_dtor()
{
}

// @f4 0x140c98970  bscore/bstset.h:31
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_dtor_TESAudio()
{
}

// @f4 0x140c98980  bscore/bstsingleton.h:406
// Does nothing (an empty override or callback).
void BSTSingletonImplicit_BGSPlayerMusicChanger_dtor()
{
}

// @f4 0x140c98990  bscore/bstsingleton.h:179
namespace ns_BSTSingletonSDM_dtor_TESAudio {
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;

void BSTSingletonSDM_dtor_TESAudio()
{
    BSTSingletonSDMBase_pinstanceS_TESAudio = 0;
}
}   // namespace ns_BSTSingletonSDM_dtor_TESAudio

// @f4 0x140c989a0  bscore/bstsingleton.h:92
namespace ns_BSTSingletonSDMBase_dtor_TESAudio {
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;

void BSTSingletonSDMBase_dtor_TESAudio()
{
    BSTSingletonSDMBase_pinstanceS_TESAudio = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_TESAudio

// @f4 0x140c989b0  bscore/bstsingleton.h:210
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_dtor()
{
}

// @f4 0x140c989c0
namespace ns_BSTSmallArray_BGSMusicType_2_dtor {
// BSTSmallArray_BGSMusicType_2_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BGSMusicType_2_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_BGSMusicType_2_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BGSMusicType_2_dtor

// @f4 0x140c98a00  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_PipboyMapData(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_PipboyMapData((value1 + 0x10));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x140c98a60  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_RepeaterData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_RepeaterData(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((value1 + 0x4), 0x1F4);
            }
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_RepeaterData

// @f4 0x140c98ac0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_VoiceCategoryMgmt {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_dtor_VoiceCategoryMgmt(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_VoiceCategoryMgmt

// @f4 0x140c98b20
namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_dtor {
void SettingT_INISettingCollection_InitCollection(char*);
void Setting_dtor(char*);
extern char SettingT_INISettingCollection_vftable[];
extern char* SettingT_INISettingCollection_pCollection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TESAudio_DuckingMgmt_AttenInstancedIni_dtor(char* self)
{
    *reinterpret_cast<char**>((self + 0x8)) = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection(self);
    char* value2 = SettingT_INISettingCollection_pCollection;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (self + 0x8));
    Setting_dtor((self + 0x8));
}
}   // namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_dtor

// @f4 0x140c98b60
namespace ns_AudioPrefSetting_dtor {
uint64_t SettingT_INIPrefSettingCollection_InitCollection();
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Remove(uint64_t) = 0;
};
uint64_t Setting_dtor(uint64_t);
class DispatchInterface_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Remove(uint64_t) = 0;
};

extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
extern uint64_t SettingT_INIPrefSettingCollection_pCollection;

uint64_t AudioPrefSetting_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(SettingT_INIPrefSettingCollection_vftable);
    SettingT_INIPrefSettingCollection_InitCollection();
    const uint64_t value3 = SettingT_INIPrefSettingCollection_pCollection;
    reinterpret_cast<DispatchInterface_30*>(value3)->Remove(self + 0x18);
    Setting_dtor(self + 0x18);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(SettingT_INIPrefSettingCollection_vftable);
    SettingT_INIPrefSettingCollection_InitCollection();
    const uint64_t value9 = SettingT_INIPrefSettingCollection_pCollection;
    reinterpret_cast<DispatchInterface_51*>(value9)->Remove(self);
    return Setting_dtor(self);
}
}   // namespace ns_AudioPrefSetting_dtor

// @f4 0x140c98c80
namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_dtor {
// An INI setting entry.  src: RTTI (SettingT<INISettingCollection>)
struct IniSetting {
    void* vtable;          // 0x00
    uint8_t Add[0x60];
};

// The collection that settings register with.  src: RTTI
struct IniSettingCollection {
    virtual void unk00();
    virtual void Add();
    virtual void Remove(IniSetting* setting);   // 0x10
};

struct DuckingAttenSettings {
    uint8_t unk00[8];
    IniSetting settings[4];   // 0x08, stride 0x68
};

extern void* SettingT_INISettingCollection_vftable[];
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(IniSetting* setting);

static inline void Destroy(IniSetting* setting)
{
    setting->vtable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(setting);
    Setting_dtor(setting);
}

void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(DuckingAttenSettings* group)
{
    Destroy(&group->settings[3]);
    Destroy(&group->settings[2]);
    Destroy(&group->settings[1]);
    Destroy(&group->settings[0]);
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_dtor

// @f4 0x140c98d60
namespace ns_TESAudio_DuckingMgmt_InstancedIni_dtor {
void SettingT_INISettingCollection_InitCollection(char*);
void Setting_dtor(char*);
extern char SettingT_INISettingCollection_vftable[];
extern char* SettingT_INISettingCollection_pCollection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TESAudio_DuckingMgmt_InstancedIni_dtor(char* self)
{
    *reinterpret_cast<char**>((self + 0x8)) = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection(self);
    char* value2 = SettingT_INISettingCollection_pCollection;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (self + 0x8));
    Setting_dtor((self + 0x8));
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_dtor

// @f4 0x140c98de0
namespace ns_NotInRegionFinder_dtor {
struct NotInRegionFinder {
    void* SoundIDArray_pScrapHeap;
    void* SoundIDArray_pBuffer;
    uint32_t SoundIDArray_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void NotInRegionFinder_dtor();
};

void BSScrapArrayAllocator_Deallocate(NotInRegionFinder* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void NotInRegionFinder::NotInRegionFinder_dtor()
{
    if (SoundIDArray_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_NotInRegionFinder_dtor

// @f4 0x140c98e30
// Does nothing (an empty override or callback).
void TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor()
{
}

// @f4 0x140c98e40
// Object whose vtable is installed here (src: RTTI BSTEventSink<MainStatus::StageEvent>).
struct BSTEventSink_MainStatus_StageEvent {
    const void* const* vtable;
};

// vtable of BSTEventSink<MainStatus::StageEvent> (src: RTTI .?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
extern const void* const BSTEventSink_MainStatus_StageEvent_vftable[];

// src: RTTI (constructor of BSTEventSink<MainStatus::StageEvent> with nothing to do but install its vtable)
void ConstructBSTEventSink_MainStatus_StageEvent(BSTEventSink_MainStatus_StageEvent* object)
{
    object->vtable = BSTEventSink_MainStatus_StageEvent_vftable;
}

// @f4 0x140c98e50  bscore/BSTArray.inl:1690
namespace ns_BSTArrayIterator_operator_assign {
struct Object
{
    Object& BSTArrayIterator_operator_assign(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::BSTArrayIterator_operator_assign(const Object& aIt)
{
    value = aIt.value;
    return *this;
}
}   // namespace ns_BSTArrayIterator_operator_assign

// @f4 0x140c98e60  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_TESAudio {
void BSTSmartPointer_operator_assign_TESAudio(uint32_t*, uint32_t*);

void* BSTScatterTableEntry_operator_assign_TESAudio(void* apArg1, void* aRhs)
{
    uint32_t value = *(uint32_t*)(aRhs);
    *(uint32_t*)(apArg1) = value;
    BSTSmartPointer_operator_assign_TESAudio((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)aRhs + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)aRhs + 0x10);
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_TESAudio

// @f4 0x140c98ea0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    RefCounted* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio(Cls* self, RefCounted** aRhs)
{
    RefCounted* rax = *aRhs;
    RefCounted* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(rdi) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio

// @f4 0x140c98f20  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio_2 {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    RefCounted* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio_2(Cls* self, RefCounted* apRhs)
{
    RefCounted* old = self->ptr;
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        self->ptr = apRhs;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(old) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio_2

// @f4 0x140c98f90  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_TESAudio {
extern "C" {
    void BSSoundHandle_FadeOutAndRelease(void* a, uint32_t size);
    void MemoryManager_Deallocate(void* a, void* b, void* c);
    void MemoryManager_UpdateInitState(void* a, void* b);
}

extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct RefObj {
    volatile long refCount;
    int32_t unk04;
};

struct RefPtr {
    RefObj* ptr;
};

RefPtr& BSTSmartPointer_operator_assign_TESAudio(RefPtr* self, const RefPtr& aRhs) {
    RefObj* newPtr = aRhs.ptr;
    RefObj* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        self->ptr = newPtr;
        if (oldPtr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                if (oldPtr->unk04 != -1)
                    BSSoundHandle_FadeOutAndRelease(&oldPtr->unk04, 0x1F4);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldPtr, 0);
            }
        }
    }
    return *self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESAudio

// @f4 0x140c99010  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_TESAudio_2 {
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, uint32_t value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
};

extern "C" Cls* BSTSmartPointer_operator_assign_TESAudio_2(Cls* self, RefCounted* apRhs)
{
    RefCounted* old = static_cast<RefCounted*>(self->ptr);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        self->ptr = apRhs;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (old->unk04 != 0xFFFFFFFFU) {
                    BSSoundHandle_FadeOutAndRelease(&old->unk04, 0x1f4);
                }
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESAudio_2

// @f4 0x140c99410  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_34daa4db_operator_call {
// The handle reference count part of a reference.  src: modding community (BSHandleRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class TESObjectREFR : public TESForm, public NiRefObject {
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, TESObjectREFR** ref);
void RefrAudioUtils_ControlParentedMarkers(TESObjectREFR* ref, uint8_t mode, void* unused);

struct ModeVisitor {
    uint8_t** mode;
};

// Visitor: applies the mode to the reference behind handle; always continues.
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_34daa4db_operator_call(ModeVisitor* visitor, const uint32_t* handlePointer) {
    uint8_t** mode = visitor->mode;
    uint32_t handle = *handlePointer;
    TESObjectREFR* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &found);
    TESObjectREFR* ref = found;
    if (ref) {
        RefrAudioUtils_ControlParentedMarkers(ref, **mode, 0);
        ref->DecRefHandle();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_34daa4db_operator_call

// @f4 0x140c99500  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2eb0e3dc_operator_call {
struct Arg1;
struct Object;
struct Type2_0;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned char u0;
};

struct Local8
{
	char pad00[0x8];
};

void BSSoundCategoryHandle_ctor(void*, unsigned __int64);
void BSSoundCategoryHandle_Pause(void*, unsigned char, unsigned int);
void BSSoundCategoryHandle_Unpause(void*, unsigned char, unsigned int);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_2eb0e3dc_operator_call(Object* apThis, Arg1* akKey)
{
	Local8 kLocal8;
	unsigned __int64 v0 = akKey->u0;
	Type2_0* v1 = apThis->p0;
	unsigned __int64 v2;
	v2 = v0;
	if (v0)
	{
	v2 = v0 + 0x30;
	}
	unsigned char v3 = v1->u0;
	if (v2)
	{
	BSSoundCategoryHandle_ctor(&kLocal8, v2);
	if ((unsigned char)v3)
	{
	BSSoundCategoryHandle_Pause(&kLocal8, 1, 0);
	return BSContainer::Continue;
	}
	BSSoundCategoryHandle_Unpause(&kLocal8, 1, 0);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2eb0e3dc_operator_call

// @f4 0x140c995c0  game/audio/TESAudio.cpp:159
namespace ns_KillEmAll_operator_call {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void KillEmAll_operator_call(char* arg0, char* arg1, char* apValue)
{
    if (apValue != 0) {
        uint8_t value1 = *arg0;
        if (value1 != 0) {
            BSSoundHandle_FadeOutAndRelease(apValue, 0x12C);
        }
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apValue, false);
    }
}
}   // namespace ns_KillEmAll_operator_call

// @f4 0x140c99620  game/audio/TESAudio.cpp:193
namespace ns_NotInRegionFinder_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


namespace BSAudioUtil
{
unsigned short ClampFadeTimeSeconds(float afSeconds);
}

class TESForm
{
public:
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

// region sound entry: first member is the sound form
struct RegionSoundEntry
{
    TESForm* pSound;            // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) const { return ((T*)data)[i]; }
};


struct LocalNotInRegionFinder
{
    BSTArray<unsigned int, BSScrapArrayAllocator> NotFoundA;               // 0x00
    BSTArray<RegionSoundEntry*, BSTArrayHeapAllocator>* pSounds; // 0x20

    BSContainer::ForEachResult NotInRegionFinder_operator_call(unsigned int auiID, BSSoundHandle* apValue);
};

// `anonymous namespace'::NotInRegionFinder::operator() (Game/Audio/TESAudio.cpp); anonymous namespace type, so
// the target keeps its placeholder name.
// src: PC_PDB_2019 0x140c99620
BSContainer::ForEachResult LocalNotInRegionFinder::NotInRegionFinder_operator_call(unsigned int auiID, BSSoundHandle* apValue)
{
    if (pSounds) {
        uint32_t uiFound = 0xffffffff;
        for (uint32_t i = 0; i < pSounds->size && uiFound == 0xffffffff; ++i) {
            if ((*pSounds)[i]->pSound->formID == auiID)
                uiFound = i;
        }
        if (uiFound == 0xffffffff) {
            apValue->FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(8.0f));
            uint32_t uiCapacity = NotFoundA.capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&NotFoundA);
            uint32_t uiIndex = NotFoundA.AddUninitialized(functor, uiCapacity, sizeof(unsigned int));
            if (uiIndex != 0xffffffff)
                new ((unsigned int*)NotFoundA.data + uiIndex) unsigned int(auiID);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_NotInRegionFinder_operator_call

// @f4 0x140c99750
namespace ns_BSTEventSink_BGSActorDeathEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSActorDeathEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorDeathEvent@@@@)
template <>
class BSTEventSink<BGSActorDeathEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorDeathEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorDeathEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorDeathEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSActorDeathEvent_scalar_deleting_dtor

// @f4 0x140c997a0
namespace ns_BSTEventSink_BGSHotloadCompletedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSHotloadCompletedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSHotloadCompletedEvent@@@@)
template <>
class BSTEventSink<BGSHotloadCompletedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSHotloadCompletedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSHotloadCompletedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSHotloadCompletedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSHotloadCompletedEvent_scalar_deleting_dtor

// @f4 0x140c997f0
namespace ns_BSTEventSink_scalar_deleting_dtor_BGSSoundCategoryUtils {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_BGSSoundCategoryUtils

// @f4 0x140c99840
namespace ns_BSTEventSink_TESLoadGameEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct TESLoadGameEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLoadGameEvent@@@@)
template <>
class BSTEventSink<TESLoadGameEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLoadGameEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLoadGameEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLoadGameEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_TESLoadGameEvent_scalar_deleting_dtor

// @f4 0x140c99890
namespace ns_BSTEventSink_MenuModeCounterChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MenuModeCounterChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VMenuModeCounterChangedEvent@@@@)
template <>
class BSTEventSink<MenuModeCounterChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MenuModeCounterChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MenuModeCounterChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<MenuModeCounterChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_MenuModeCounterChangedEvent_scalar_deleting_dtor

// @f4 0x140c998e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSSoundHandle_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSSoundHandle_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSSoundHandle_BSTScatterTableDefaultKVStorage

// @f4 0x140c99930
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundCategory_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c99980
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SnapTransitionData {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_SnapTransitionData(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_SnapTransitionData(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SnapTransitionData

// @f4 0x140c999d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio

// @f4 0x140c99a20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DuckingMgmt {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_DuckingMgmt(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DuckingMgmt

// @f4 0x140c99a70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ChildMarkerSet {
struct Object;
struct ChildMarkerSet;

struct Object
{
    uint8_t pad0[0x8];
    ChildMarkerSet* m8; // +0x8
    void* m10; // +0x10
};

struct ChildMarkerSet
{
    int uiRefCount; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_dtor_PipboyMapData(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BSTScatterTableEntry_scalar_deleting_dtor_ChildMarkerSet(Object* apArg1, int apArg2)
{
    ChildMarkerSet* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
        {
            BSTScatterTableBase_dtor_PipboyMapData(&value->m10, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ChildMarkerSet

// @f4 0x140c99b20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_RepeaterData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_TESAudio(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_RepeaterData(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_TESAudio(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_RepeaterData

// @f4 0x140c99b80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CategoryDuckingType {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_CategoryDuckingType(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CategoryDuckingType

// @f4 0x140c99bd0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESAudio {
struct Object;
struct SpeechEntry;

struct Object
{
    SpeechEntry* m0; // +0x0
};

struct SpeechEntry
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTSmartPointer_scalar_deleting_dtor_TESAudio(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value2 = value;
    }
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
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESAudio

// @f4 0x140c99c70
namespace ns_BGSPlayerMusicChanger_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BGSActorCellEvent_vftable[];
extern uint8_t BSTEventSink_BGSActorDeathEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSPlayerMusicChanger_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[1] = BSTEventSink_BGSActorDeathEvent_vftable;
    self[0] = BSTEventSink_BGSActorCellEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BGSPlayerMusicChanger_scalar_deleting_dtor

// @f4 0x140c99cd0
namespace ns_CategoryPrefSettingApplier_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCategoryPrefSettingApplier@?A0x001ea148@@; in an anonymous namespace in the original)
class CategoryPrefSettingApplier : public BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~CategoryPrefSettingApplier() {}
};

// src: RTTI (slot 0 of CategoryPrefSettingApplier's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CategoryPrefSettingApplier* object, unsigned int flags)
{
    object->CategoryPrefSettingApplier::~CategoryPrefSettingApplier();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CategoryPrefSettingApplier_scalar_deleting_dtor

// @f4 0x140c99d20
namespace ns_CellAcousticSpaceListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCellAcousticSpaceListener@?A0x001ea148@@; in an anonymous namespace in the original)
class CellAcousticSpaceListener : public BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~CellAcousticSpaceListener() {}
};

// src: RTTI (slot 0 of CellAcousticSpaceListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CellAcousticSpaceListener* object, unsigned int flags)
{
    object->CellAcousticSpaceListener::~CellAcousticSpaceListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CellAcousticSpaceListener_scalar_deleting_dtor

// @f4 0x140c99d70
namespace ns_ChildMarkerSet_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_PipboyMapData(void*);

void* ChildMarkerSet_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_PipboyMapData((char*)apArg1 + 0x10);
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
}   // namespace ns_ChildMarkerSet_scalar_deleting_dtor

// @f4 0x140c99dd0
namespace ns_PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSHotloadCompletedEvent;

// src: RTTI (BSTEventSink<BGSHotloadCompletedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSHotloadCompletedEvent>::PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor

// @f4 0x140c99e20
namespace ns_MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MenuModeCounterChangedEvent;

// src: RTTI (BSTEventSink<MenuModeCounterChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<MenuModeCounterChangedEvent>::MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor

// @f4 0x140c99e70
namespace ns_NonDialogSubCategory_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSISoundCategory@@)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory() {}
};

// src: RTTI (.?AUNonDialogSubCategory@?A0x001ea148@@; in an anonymous namespace in the original)
struct NonDialogSubCategory : public BSISoundCategory {
public:
    virtual ~NonDialogSubCategory() {}
};

// src: RTTI (slot 0 of NonDialogSubCategory's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NonDialogSubCategory* object, unsigned int flags)
{
    object->NonDialogSubCategory::~NonDialogSubCategory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NonDialogSubCategory_scalar_deleting_dtor

// @f4 0x140c99ec0
namespace ns_TESAudio_RepeaterData_scalar_deleting_dtor {
struct RepeaterData;
struct Object2;

struct RepeaterData
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

struct Object2
{
    int m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSoundHandle_FadeOutAndRelease(Object2*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESAudio_RepeaterData_scalar_deleting_dtor(RepeaterData* apArg1, int apArg2)
{
    Object2* sub = (Object2*)&apArg1->m4;
    if (sub->m0 != -1)
    {
        BSSoundHandle_FadeOutAndRelease(sub, 0x1f4);
    }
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
}   // namespace ns_TESAudio_RepeaterData_scalar_deleting_dtor

// @f4 0x140c99f30
namespace ns_TESAudio_ScriptedMusicState_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TESAudio {
    class ScriptedMusicState;
}

void TESAudio_ScriptedMusicState_dtor(TESAudio::ScriptedMusicState* object);  // TESAudio::ScriptedMusicState's destructor

// src: RTTI (slot 0 of TESAudio::ScriptedMusicState's vtable, .?AVScriptedMusicState@TESAudio@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudio::ScriptedMusicState* object, unsigned int flags)
{
    TESAudio_ScriptedMusicState_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TESAudio_ScriptedMusicState_scalar_deleting_dtor

// @f4 0x140c99f90
namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESAudio_VoiceCategoryMgmt_SpeechEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_scalar_deleting_dtor

// @f4 0x140c99fe0
namespace ns_TESAudioInitialLoadListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVTESAudioInitialLoadListener@?A0x001ea148@@; in an anonymous namespace in the original)
class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~TESAudioInitialLoadListener() {}
};

// src: RTTI (slot 0 of TESAudioInitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudioInitialLoadListener* object, unsigned int flags)
{
    object->TESAudioInitialLoadListener::~TESAudioInitialLoadListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TESAudioInitialLoadListener_scalar_deleting_dtor

// @f4 0x140c9a060  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_MenuModeCounterChangedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_MenuModeCounterChangedEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_MenuModeCounterChangedEvent

// @f4 0x140c9a0c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 2 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Add

// @f4 0x140c9a140  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct SnapshotEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Add(PairEntryArray* array, const SnapshotEntry& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<SnapshotEntry*>(array->data) + index) SnapshotEntry(aValue);
    return index;
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Add

// @f4 0x140c9a1b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESAudio {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class SpeechEntry : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> TESAudio_VoiceCategoryMgmt_SpeechEntryPtr;

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray::Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESAudio_VoiceCategoryMgmt_SpeechEntryPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESAudio_VoiceCategoryMgmt_SpeechEntryPtr*>(data)[index]) TESAudio_VoiceCategoryMgmt_SpeechEntryPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESAudio

// @f4 0x140c9a240  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MenuModeCounterChangedEvent {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeCounterChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_MenuModeCounterChangedEvent

// @f4 0x140c9a280  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized

// @f4 0x140c9a2c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_AddUninitialized {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSISoundOutputModelPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSISoundOutputModel*));
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140c9a300  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_AddUninitialized {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESAudio_Anonymous_namespace_SnapshotEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESAudio::`anonymous_namespace'::SnapshotEntry) */);
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140c9a340  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESAudio {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESAudio

// @f4 0x140c9a380  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSoundHandle_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSSoundHandle_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSoundHandle_BSTScatterTableDefaultKVStorage

// @f4 0x140c9a3d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundCategory_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSoundCategory_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c9a420  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SnapTransitionData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SnapTransitionData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SnapTransitionData

// @f4 0x140c9a470  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_DuckingMgmt {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_DuckingMgmt(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_DuckingMgmt

// @f4 0x140c9a4c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ChildMarkerSet {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ChildMarkerSet(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ChildMarkerSet

// @f4 0x140c9a510  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_RepeaterData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio_RepeaterData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_RepeaterData

// @f4 0x140c9a560  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CategoryDuckingType {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CategoryDuckingType(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CategoryDuckingType

// @f4 0x140c9a760  game/audio/TESAudio.cpp:754
namespace ns_AudioPrefSetting_BuildSettingName {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);

extern "C" char* AudioPrefSetting_BuildSettingName(char* apDest, uint32_t auiSize, const char* apPrefix, uint32_t uiIndex, uint64_t apPostfix)
{
    BSsprintf_char_uint64(apDest, static_cast<uint64_t>(auiSize), "%s%u%s", apPrefix, uiIndex, apPostfix);
    return apDest;
}
}   // namespace ns_AudioPrefSetting_BuildSettingName

// @f4 0x140c9a7a0  game/audio/TESAudio.cpp:2392
namespace ns_TESAudio_DuckingMgmt_InstancedIni_BuildSettingName {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

char* TESAudio_DuckingMgmt_InstancedIni_BuildSettingName(char* apDest, const char* apPrefix, const char* apSuffix, const char* apSection)
{
    if (apPrefix && apSuffix && apSection)
    {
        size_t la = strlen(apPrefix);
        size_t lb = strlen(apSuffix);
        size_t lc = strlen(apSection);
        if (la + lb + lc < 0x40)
            FormatTextBuffer(apDest, 0x40, "%s%s%s", apPrefix, apSuffix, apSection);
    }
    return apDest;
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_BuildSettingName

// @f4 0x140c9a820  game/audio/TESAudio.cpp:274
namespace ns_NonDialogSubCategory_CategoryMute {
extern "C" void* NonDialogSubCategory_pNonDialogVoiceCategory;

struct NonDialogSubCategory {
    uint8_t unk00[0x1e];
    uint8_t unk1e;
    uint8_t unk1f;
};

extern "C" bool NonDialogSubCategory_CategoryMute(NonDialogSubCategory* self)
{
    if (self->unk1e != 0 || self->unk1f != 0) {
        return true;
    }
    void* obj = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (obj != nullptr) {
        typedef bool (*Func)(void*);
        bool result = (*reinterpret_cast<Func**>(obj))[0x50 / 8](obj);
        if (result) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_CategoryMute

// @f4 0x140c9a860  game/audio/TESAudio.cpp:256
namespace ns_NonDialogSubCategory_CategoryPaused {
extern "C" void* NonDialogSubCategory_pNonDialogVoiceCategory;

struct NonDialogSubCategory {
    uint8_t unk00[0x1c];
    uint8_t b1c;
    uint8_t b1d;
};

extern "C" bool NonDialogSubCategory_CategoryPaused(NonDialogSubCategory* self)
{
    if (self->b1c != 0 || self->b1d != 0) {
        return true;
    }
    void* obj = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn)(void*);
        if (reinterpret_cast<Fn>(vtable[8])(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_CategoryPaused

// @f4 0x140c9a8a0  game/audio/TESAudio.cpp:2105
namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_CheckExpired {
struct SpeechEntry;

struct SpeechEntry
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u10;
    unsigned char CheckExpired();
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
unsigned char BSSoundHandle_IsValid(void*);

unsigned char SpeechEntry::CheckExpired()
{
	unsigned __int64 r0 = GetTickCount64();
	unsigned __int64 u102 = r0 - u10;
	unsigned char r1 = BSSoundHandle_IsValid(&k8);
	if (!(unsigned char)r1)
	{
	if ((__int64)u102 >= 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_CheckExpired

// @f4 0x140c9a8f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray {
    void BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x140c9a930  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Clear {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSISoundOutputModelPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Clear

// @f4 0x140c9a960  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Clear {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140c9a990  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESAudio {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear_TESAudio(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value8 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value7 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value6;
            do
            {
                value6 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    }
                    value6 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace ns_BSTArray_Clear_TESAudio

// @f4 0x140c9aa60  bscore/bstpriorityqueue.h:177
namespace ns_BSTPriorityQueue_Clear_TESAudio {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTPriorityQueue_Clear_TESAudio(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTPriorityQueue_Clear_TESAudio

// @f4 0x140c9aab0  bscore/bstbinaryheap.inl:304
// src: REASONED; Clears the array and optionally frees its storage.
void BSTBinaryHeap_ClearImpl_TESAudio(void* array, bool releaseStorage) {
    if (static_cast<BSTArrayHeapAllocator*>(array)->data) {
        if (releaseStorage) {
            static_cast<BSTArrayHeapAllocator*>(array)->Deallocate();
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}

// @f4 0x140c9ac70  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_Create {
// src: PC_PDB_2019 0x140c9ac70 (declaration types; members are read and written at byte offsets)

extern uint32_t cBuffer_16_TESAudio;
extern uint64_t BSTSingletonSDMBase_pinstanceS_TESAudio;
extern uint8_t TESAudio_ScriptedMusicState_vftable[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio[];
extern uint8_t cBuffer_40_TESAudio[];
void BSTArrayBase_ctor(uint8_t*);

uint8_t* BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_Create()
{
    cBuffer_16_TESAudio = 0x80000000u;
    BSTSingletonSDMBase_pinstanceS_TESAudio = (uint64_t)BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;
    *(uint64_t*)BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio = (uint64_t)TESAudio_ScriptedMusicState_vftable;
    BSTArrayBase_ctor(cBuffer_40_TESAudio);
    return BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_Create

// @f4 0x140c9acc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSSoundHandle {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSSoundHandle(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSSoundHandle

// @f4 0x140c9ad00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundCategory_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSoundCategory_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c9ad40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SnapTransitionData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SnapTransitionData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SnapTransitionData

// @f4 0x140c9ad80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_DuckingMgmt {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_DuckingMgmt(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_DuckingMgmt

// @f4 0x140c9adc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ChildMarkerSet {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ChildMarkerSet(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ChildMarkerSet

// @f4 0x140c9ae00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_RepeaterData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio_RepeaterData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_RepeaterData

// @f4 0x140c9ae40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CategoryDuckingType {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CategoryDuckingType(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CategoryDuckingType

// @f4 0x140c9af50  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140c9af60  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140c9af70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESAudio {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

template<>
// src: PC_PDB_2019 0x140c9af70
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpeechPtr* next = static_cast<SpeechPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SpeechPtr();
}
}   // namespace ns_BSTArray_DestructItems_TESAudio

// @f4 0x140c9b170  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_4 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_TESAudio_4(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_TESAudio_4(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_4

// @f4 0x140c9b220  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSScene_float_BSTScatterTableScrapAllocator {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSScene_float_BSTScatterTableScrapAllocator(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSScene_float_BSTScatterTableScrapAllocator(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSScene_float_BSTScatterTableScrapAllocator

// @f4 0x140c9b280  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2

// @f4 0x140c9b2e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_5 {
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

    TableEntry* BSTScatterTableKernel_GetAt_TESAudio_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESAudio_5(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_5

// @f4 0x140c9b340  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_6 {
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

    TableEntry* BSTScatterTableKernel_GetAt_TESAudio_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESAudio_6(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_6

// @f4 0x140c9b3f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSSoundHandle {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_uint_BSSoundHandle(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSSoundHandle

// @f4 0x140c9b480  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t val;
    Entry* next;
};

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;
    uint64_t f18;
    Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool Table::Find(const uint64_t* aKey, uint64_t* aValue) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *aKey, 0);
    Entry* found = 0;
    if (entries) {
        Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *aKey;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c9b510  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_float_BSTScatterTableScrapAllocator {
struct BGSScene;

struct SceneScatterEntry {
    const BGSScene* key;
    float value;
    SceneScatterEntry* next;
};

struct SceneScatterTable {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneScatterEntry* sentinel;
    uint8_t pad18[0x8];
    SceneScatterEntry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int* hash, uint64_t key, unsigned int seed);

struct SceneScatterTableBase {
    bool GetAtImpl(BGSScene const* const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140c9b510
bool SceneScatterTableBase::GetAtImpl(BGSScene const* const& aKey, float& aValue) const
{
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)aKey, 0);
    SceneScatterEntry* result = 0;
    SceneScatterEntry* entries = ((const SceneScatterTable*)this)->entries;
    if (entries) {
        SceneScatterEntry* entry = &entries[hash & (((const SceneScatterTable*)this)->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ((const SceneScatterTable*)this)->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_float_BSTScatterTableScrapAllocator

// @f4 0x140c9b5b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_DuckingMgmt {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_DuckingMgmt(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_DuckingMgmt

// @f4 0x140c9b650  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ChildMarkerSet {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_ChildMarkerSet(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_TESAudio(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ChildMarkerSet

// @f4 0x140c9b6f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio_RepeaterData {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_TESAudio(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_TESAudio_RepeaterData(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_TESAudio(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio_RepeaterData

// @f4 0x140c9b790  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CategoryDuckingType {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_CategoryDuckingType(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CategoryDuckingType

// @f4 0x140c9b820  game/audio/TESAudio.cpp:236
namespace ns_NonDialogSubCategory_GetBlockSpeedChange {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool NonDialogSubCategory_GetBlockSpeedChange()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[13](value1);
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_GetBlockSpeedChange

// @f4 0x140c9b840  game/audio/TESAudio.cpp:285
namespace ns_NonDialogSubCategory_GetCategoryAttenuation {
namespace BSISoundCategoryUtils { enum FadeType { kFadeCount = 6 }; }

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual void Matches();
    virtual void GetCategoryVolume();
    virtual void SetCategoryVolume();
    virtual void GetCategoryFrequency();
    virtual void SetCategoryFrequency();
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;   // slot 6
};

class SoundCategoryFormBase
{
public:
    virtual ~SoundCategoryFormBase();
    char pad08[0x28];
};

// A set of flag bits stored in an integer of type U.
template <class E, class U>
class BSTEnumSet
{
public:
    bool IsSet(E aeFlag) const { return (uiBits & aeFlag) != 0; }

    U uiBits;
};

namespace BSISoundCategoryFlags
{
enum Flag { kMuted = 1, kMutedINI = 2, kPaused = 4, kPausedINI = 8 };
}

class BGSSoundCategory : public SoundCategoryFormBase, public BSISoundCategory
{
public:
    BGSSoundCategory* pNext;   // 0x38
    char pad40[0x30];
    BSTEnumSet<BSISoundCategoryFlags::Flag, unsigned short> kFlags;   // 0x70
};

extern BSISoundCategory* NonDialogSubCategory_pNonDialogVoiceCategory;

namespace
{
class NonDialogSubCategory : public BSISoundCategory
{
public:
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;

    char pad08[8];
    unsigned short usAttenuation[6];   // 0x10
    bool bFade0;
    bool bFade1;
    bool bFade2;
    bool bFade3;
};
}

// src: PC_PDB_2019 0x140c9b840
unsigned short NonDialogSubCategory::GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const
{
    unsigned int uiTotal = 0;
    if (aeType < BSISoundCategoryUtils::kFadeCount)
    {
        uiTotal = usAttenuation[static_cast<unsigned int>(aeType)];
    }
    else if (aeType == BSISoundCategoryUtils::kFadeCount)
    {
        if (bFade0 || bFade2 || bFade1 || bFade3)
        {
            uiTotal = 4000;
        }
        else
        {
            const unsigned short* pIter = usAttenuation;
            const unsigned short* pEnd = pIter + 6;
            for (; pIter != pEnd; ++pIter)
                uiTotal += *pIter;
            for (BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(NonDialogSubCategory_pNonDialogVoiceCategory); uiTotal < 4000 && pCategory; pCategory = pCategory->pNext)
            {
                if (pCategory->kFlags.IsSet(BSISoundCategoryFlags::kPaused) || pCategory->kFlags.IsSet(BSISoundCategoryFlags::kMuted))
                {
                    uiTotal = 4000;
                    break;
                }
                for (unsigned int i = 0; i < 6; ++i)
                {
                    if (i > 2)
                        uiTotal += pCategory->GetCategoryAttenuation(static_cast<BSISoundCategoryUtils::FadeType>(i));
                }
            }
        }
    }
    if (uiTotal > 10000)
        return 10000;
    return static_cast<unsigned short>(uiTotal);
}
}   // namespace ns_NonDialogSubCategory_GetCategoryAttenuation

// @f4 0x140c9b940  game/audio/TESAudio.cpp:234
namespace ns_NonDialogSubCategory_GetCategoryFrequency {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;
extern float real_3f800000;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetCategoryFrequency()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[4](value1);
    }
    float value2 = real_3f800000;
    return value2;
}
}   // namespace ns_NonDialogSubCategory_GetCategoryFrequency

// @f4 0x140c9b960  game/audio/TESAudio.cpp:233
namespace ns_NonDialogSubCategory_GetCategoryVolume {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetCategoryVolume()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[2](value1);
    }
    return 0.0f;
}
}   // namespace ns_NonDialogSubCategory_GetCategoryVolume

// @f4 0x140c9b980  game/audio/TESAudio.cpp:328
namespace ns_NonDialogSubCategory_GetDebugID {
struct NonDialogSubCategory {
    uint64_t unk00;
    void* pDebugID;
    void* GetDebugID();
};

void* NonDialogSubCategory::GetDebugID() {
    return pDebugID;
}
}   // namespace ns_NonDialogSubCategory_GetDebugID

// @f4 0x140c9b990  bscore/BSTArray.inl:865
int64_t BSTArray_GetIndex_TESAudio(const uint64_t *const *left,
                      const uint64_t *const *right) {
  return *right - *left;
}

// @f4 0x140c9b9a0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_BGSSoundCategory {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_BGSSoundCategory

// @f4 0x140c9ba30  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_TESAudio {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& arElem)
{
    return table->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_TESAudio

// @f4 0x140c9bad0  game/audio/TESAudio.cpp:235
namespace ns_NonDialogSubCategory_GetMinFrequencyMult {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;
extern float real_3dcccccd;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetMinFrequencyMult()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[12](value1);
    }
    float value2 = real_3dcccccd;
    return value2;
}
}   // namespace ns_NonDialogSubCategory_GetMinFrequencyMult

// @f4 0x140c9baf0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSSoundHandle {
// BSTScatterTableEntry<uint, BSSoundHandle*>: one slot of the hash table.
struct UintBSSoundHandleEntry {
    uint32_t key;
    void* value;
    UintBSSoundHandleEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundHandle*: the counts of a hash table.
struct UintBSSoundHandleEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundHandleEntry* GetNewEntry(UintBSSoundHandleEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundHandleEntry* UintBSSoundHandleEntryKernel::GetNewEntry(UintBSSoundHandleEntry* apTable)
{
    UintBSSoundHandleEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSSoundHandle

// @f4 0x140c9bb50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundCategory_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundCategory_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c9bba0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SnapTransitionData {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SnapTransitionData(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_SnapTransitionData(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SnapTransitionData

// @f4 0x140c9bc00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BGSScene*, float>: one slot of the hash table.
struct BGSSceneFloatEntry {
    void* key;
    float value;
    BGSSceneFloatEntry* next;
};

// BSTScatterTableKernel for keys BGSScene* and values float: the counts of a hash table.
struct BGSSceneFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSceneFloatEntry* GetNewEntry(BGSSceneFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSceneFloatEntry* BGSSceneFloatEntryKernel::GetNewEntry(BGSSceneFloatEntry* apTable)
{
    BGSSceneFloatEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableScrapAllocator

// @f4 0x140c9bc60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_DuckingMgmt {


HashEntry* BSTScatterTableKernel_GetNewEntry_DuckingMgmt(HashTable* table, HashEntry* apTable)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &apTable[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_DuckingMgmt

// @f4 0x140c9bcc0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ChildMarkerSet {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ChildMarkerSet

// @f4 0x140c9bd20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_RepeaterData {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_RepeaterData

// @f4 0x140c9bd80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CategoryDuckingType {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_CategoryDuckingType(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CategoryDuckingType

// @f4 0x140c9bdd0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSSoundHandle {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSSoundHandle(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSSoundHandle

// @f4 0x140c9bdf0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSSoundCategory_BSTSetKeyValuePolicy {
// BSTScatterTableKernel_GetOccupied_BGSSoundCategory_BSTSetKeyValuePolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSSoundCategory_BSTSetKeyValuePolicy(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c9be10  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_SnapTransitionData {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_SnapTransitionData(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_SnapTransitionData

// @f4 0x140c9be30  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle {
// BSTScatterTableKernel_GetOccupied_BSPointerHandle: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSPointerHandle(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle

// @f4 0x140c9be50  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_RepeaterData {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_RepeaterData(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_RepeaterData

// @f4 0x140c9be70  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_CategoryDuckingType {
// BSTScatterTableKernel_GetOccupied_CategoryDuckingType: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_CategoryDuckingType(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_CategoryDuckingType

// @f4 0x140c9be90  shared/tesforms/gameplay/BGSAcousticSpace.h:38
namespace ns_BGSAcousticSpace_GetRegion {
class TESRegion;
struct BGSAcousticSpace {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t pLoopingSound;
    TESRegion* pSoundRegion;
    TESRegion* GetRegion();
};

TESRegion* BGSAcousticSpace::GetRegion() {
    return pSoundRegion;
}
}   // namespace ns_BGSAcousticSpace_GetRegion

// @f4 0x140c9bea0  shared/tesforms/gameplay/BGSAcousticSpace.h:35
namespace ns_BGSAcousticSpace_GetReverbType {
class BGSReverbParameters;
struct BGSAcousticSpace {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t pLoopingSound;
    uint64_t pSoundRegion;
    BGSReverbParameters* pReverbType;
    BGSReverbParameters* GetReverbType();
};

BGSReverbParameters* BGSAcousticSpace::GetReverbType() {
    return pReverbType;
}
}   // namespace ns_BGSAcousticSpace_GetReverbType

// @f4 0x140c9beb0  game/audio/TESAudio.cpp:237
namespace ns_NonDialogSubCategory_GetSkipOPMOverrides {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool NonDialogSubCategory_GetSkipOPMOverrides()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[14](value1);
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_GetSkipOPMOverrides

// @f4 0x140c9bfb0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Setting_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Setting_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Setting_Hash

// @f4 0x140c9bfd0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESAudio_CategoryDuckingType_Hash {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_TESAudio_CategoryDuckingType_Hash(void* apThis, int* aKey)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *aKey, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESAudio_CategoryDuckingType_Hash

// @f4 0x140c9c2c0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_TESAudio {
extern "C" void* TESAudio_ScriptedMusicState_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESAudio;
extern "C" void* BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;
extern "C" uint32_t cBuffer_16_TESAudio;
extern "C" char cBuffer_40_TESAudio;
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" void BSTSingletonSDM_InitSDM_TESAudio()
{
    if (BSTSingletonSDMBase_pinstanceS_TESAudio != nullptr) {
        return;
    }
    void* vtable = &TESAudio_ScriptedMusicState_vftable;
    void* obj = &BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;
    cBuffer_16_TESAudio = 0x80000000U;
    BSTSingletonSDMBase_pinstanceS_TESAudio = obj;
    BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio = vtable;
    BSTArrayBase_ctor(&cBuffer_40_TESAudio);
    BSTSingletonSDMBase_pinstanceS_TESAudio = obj;
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TESAudio

// @f4 0x140c9c320  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TESAudio {
extern "C" void* TESAudio_ScriptedMusicState_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESAudio;
extern "C" void* BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;
extern "C" uint32_t cBuffer_16_TESAudio;
extern "C" char cBuffer_40_TESAudio;
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM_TESAudio()
{
    if (BSTSingletonSDMBase_pinstanceS_TESAudio != nullptr) {
        return;
    }
    void* vtable = &TESAudio_ScriptedMusicState_vftable;
    void* obj = &BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;
    cBuffer_16_TESAudio = 0x80000000U;
    BSTSingletonSDMBase_pinstanceS_TESAudio = obj;
    BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio = vtable;
    BSTArrayBase_ctor(&cBuffer_40_TESAudio);
    BSTSingletonSDMBase_pinstanceS_TESAudio = obj;
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESAudio

// @f4 0x140c9c380  game/audio/TESAudio.cpp:2438
namespace ns_TESAudio_DuckingMgmt_InstancedIni_InitSettingHandler {
void TESAudio_DuckingMgmt_InstancedIni_RegisterII(char*, char*);
void SettingHandlerMap_InstallSettingHandler(char*, char*);
extern char TESAudio_DuckingMgmt_InstancedIni_HandleINIChange_address[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TESAudio_DuckingMgmt_InstancedIni_InitSettingHandler(char* self)
{
    TESAudio_DuckingMgmt_InstancedIni_RegisterII((self + 0x8), self);
    SettingHandlerMap_InstallSettingHandler((self + 0x8), TESAudio_DuckingMgmt_InstancedIni_HandleINIChange_address);
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_InitSettingHandler

// @f4 0x140c9c3b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140c9c3f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_TESAudio {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_TESAudio(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_TESAudio(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_TESAudio

// @f4 0x140c9c530  game/audio/TESAudio.cpp:2538
namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers {
extern void TESAudio_DuckingMgmt_InstancedIni_HandleINIChange(void* target);
extern void TESAudio_DuckingMgmt_InstancedIni_RegisterII(void* target, void* owner);
extern void SettingHandlerMap_InstallSettingHandler(void* target, void (*callback)(void*));

struct AudioCallbackEntry {
    void Register() {
        TESAudio_DuckingMgmt_InstancedIni_RegisterII(&unk08, this);
        SettingHandlerMap_InstallSettingHandler(&unk08, TESAudio_DuckingMgmt_InstancedIni_HandleINIChange);
    }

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
};

// src: reasoned
void RegisterAudioCallbackEntries(AudioCallbackEntry* entries) {
    entries[0].Register();
    entries[1].Register();
    entries[2].Register();
    entries[3].Register();
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers

// @f4 0x140c9c5e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_TESAudio {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class ScriptedMusicState {
public:
    virtual ~ScriptedMusicState();
};

extern ScriptedMusicState* BSTSingletonSDMBase_pinstanceS_TESAudio_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>
struct TESAudio_ScriptedMusicStateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TESAudio_global) {
        BSTSingletonSDMBase_pinstanceS_TESAudio_global->~ScriptedMusicState();
        BSTSingletonSDMBase_pinstanceS_TESAudio_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TESAudio

// @f4 0x140c9c610  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_TESAudio {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class ScriptedMusicState {
public:
    virtual ~ScriptedMusicState();
};

extern ScriptedMusicState* BSTSingletonSDMBase_pinstanceS_TESAudio_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>>>
struct TESAudio_ScriptedMusicStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TESAudio_global) {
        BSTSingletonSDMBase_pinstanceS_TESAudio_global->~ScriptedMusicState();
        BSTSingletonSDMBase_pinstanceS_TESAudio_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TESAudio

// @f4 0x140c9c650  game/audio/TESAudio.cpp:228
namespace ns_NonDialogSubCategory_Matches {
struct BSISoundCategory
{
    virtual void unknown000();
    virtual bool Matches();
};

extern BSISoundCategory* NonDialogSubCategory_pNonDialogVoiceCategory;

bool NonDialogSubCategory_Matches(const void* first, const void* apOtherCategory)
{
    if (apOtherCategory != first)
    {
        BSISoundCategory* callback = NonDialogSubCategory_pNonDialogVoiceCategory;
        if (callback != NULL && callback->Matches())
            return true;
        return false;
    }
    return true;
}
}   // namespace ns_NonDialogSubCategory_Matches

// @f4 0x140c9c680  bscore/bstbinaryheap.inl:353
namespace ns_BSTBinaryHeap_MoveDown_TESAudio {
// BSTBinaryHeap::MoveDown  // src: PDB 1.10.155

namespace TESAudio {

struct Snapshot;

// One heap element: the snapshot it orders and one opaque word.
struct SnapshotEntry {
    Snapshot* snapshot;
    uint64_t unk08;
};

struct Snapshot {
    uint8_t unk00[0x50];
    uint8_t priority;
};

struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& left, const SnapshotEntry& right) const {
        return left.snapshot->priority > right.snapshot->priority;
    }
};

} // namespace TESAudio

struct Heap {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    TESAudio::SnapshotCompareFunctor compare;
};

uint32_t BSTBinaryHeap_MoveDown_TESAudio(Heap* heap, uint32_t aiIndex) {
    if (aiIndex >= heap->base.size / 2)
        return aiIndex;

    TESAudio::SnapshotEntry tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer),
        &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[aiIndex],
        sizeof(tempBuffer));

    uint32_t original = aiIndex;
    while (aiIndex < heap->base.size / 2) {
        uint32_t child = aiIndex * 2 + 1;
        if (child < heap->base.size - 1
            && heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child],
                static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child + 1]))
            ++child;
        if (heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], tempBuffer))
            break;
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[aiIndex], sizeof(tempBuffer),
            &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], sizeof(tempBuffer));
        aiIndex = child;
    }

    if (aiIndex != original)
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[aiIndex], sizeof(tempBuffer),
            &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveDown_TESAudio

// @f4 0x140c9c790  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_MenuModeCounterChangedEvent {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_MenuModeCounterChangedEvent

// @f4 0x140c9c7c0  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x8);
}

// @f4 0x140c9c800  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESAudio {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_TESAudio

// @f4 0x140c9c830  bscore/bstbinaryheap.inl:313
namespace ns_BSTBinaryHeap_MoveUp_TESAudio {
extern "C" __declspec(dllimport) errno_t __cdecl memcpy_s(
    void* destination, size_t destinationSize, const void* source, size_t count);

// src: RTTI
class BGSSoundCategorySnapshot {
    std::aligned_storage<0x50, 8>::type formData;

public:
    uint8_t priority;  // src: reasoned from the snapshot heap comparison
};

namespace TESAudio {
namespace {

// src: PC_PDB_2019 0x140c9c830
struct SnapshotEntry {
    const BGSSoundCategorySnapshot* snapshot;  // src: TESAudio::PushCategorySnapshot
    float transitionSeconds;                   // src: TESAudio::PushCategorySnapshot
};

// src: PC_PDB_2019 0x140c9c830
struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& parent, const SnapshotEntry& entry) const
    {
        return parent.snapshot->priority > entry.snapshot->priority;
    }
};

}  // namespace
}  // namespace TESAudio

// src: PC_PDB_2019 0x140c9c830
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 0x140c9c830
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : private Compare {
protected:
    uint32_t MoveUp(uint32_t aiIndex);

private:
    BSTArray<T, Allocator> HeapArray;
};

// src: PC_PDB_2019 0x140c9c830
template <>
uint32_t BSTBinaryHeap<TESAudio::SnapshotEntry, TESAudio::SnapshotCompareFunctor,
                       BSTArrayHeapAllocator>::MoveUp(uint32_t aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TESAudio::SnapshotEntry tempBuffer;
    memcpy_s(&tempBuffer, sizeof tempBuffer, &HeapArray[aiIndex], sizeof tempBuffer);

    const uint32_t originalIndex = aiIndex;
    while (aiIndex > 0) {
        const uint32_t parentIndex = (aiIndex - 1) / 2;
        if (!(*this)(HeapArray[parentIndex], tempBuffer))
            break;

        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &HeapArray[parentIndex],
                 sizeof tempBuffer);
        aiIndex = parentIndex;
    }

    if (aiIndex != originalIndex)
        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &tempBuffer, sizeof tempBuffer);

    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveUp_TESAudio

// @f4 0x140c9c900  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSSoundHandle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BSSoundHandle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSSoundHandle

// @f4 0x140c9c910  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c9c920  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SnapTransitionData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SnapTransitionData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SnapTransitionData

// @f4 0x140c9c930  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableScrapAllocator

// @f4 0x140c9c940  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_DuckingMgmt {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_DuckingMgmt()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_DuckingMgmt

// @f4 0x140c9c950  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ChildMarkerSet()
{
}

// @f4 0x140c9c960  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESAudio_RepeaterData()
{
}

// @f4 0x140c9c970  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CategoryDuckingType {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CategoryDuckingType()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CategoryDuckingType

// @f4 0x140c9c980  bscore/bstpriorityqueue.h:105
namespace ns_BSTPriorityQueue_Peek_TESAudio {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BSTPriorityQueue_Peek_TESAudio(TargetStruct* self, uint64_t* arElement)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    arElement[0] = ptr->unk00;
    arElement[1] = ptr->unk08;

    return true;
}
}   // namespace ns_BSTPriorityQueue_Peek_TESAudio

// @f4 0x140c9c9a0  bscore/bstbinaryheap.inl:132
namespace ns_BSTBinaryHeap_PeekImpl_TESAudio {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BSTBinaryHeap_PeekImpl_TESAudio(TargetStruct* self, uint64_t* arElement)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    arElement[0] = ptr->unk00;
    arElement[1] = ptr->unk08;

    return true;
}
}   // namespace ns_BSTBinaryHeap_PeekImpl_TESAudio

// @f4 0x140c9c9c0  game/audio/TESAudio.cpp:845
namespace ns_CategoryPrefSettingApplier_ProcessEvent {
// Resolves the object described by an id into an out parameter.
// src: reasoned name
extern "C" bool GetSliderSettingFor(int32_t id, void** result);

// The lookup request: the object to resolve and a caller word.
// src: reasoned name
struct Request {
    void* object;      // 0x00
    uint32_t word08;   // 0x08
};

// The resolved object: its lookup id and the field written here.
// src: reasoned name
struct Resolved {
    uint8_t pad00[0x14];
    int32_t id;        // 0x14
    uint8_t pad18[0x08];
    uint32_t field20;  // 0x20
};

// Copies the request word onto the resolved object.
// src: reasoned name
int32_t Request_Resolve(void* self, Request* request)
{
    void* result = NULL;
    if (request->object != NULL
        && GetSliderSettingFor(((Resolved*)request->object)->id, &result)
        && result != NULL) {
        ((Resolved*)result)->field20 = request->word08;
    }
    return 0;
}
}   // namespace ns_CategoryPrefSettingApplier_ProcessEvent

// @f4 0x140c9ca10  game/audio/TESAudio.cpp:406
namespace ns_CellAcousticSpaceListener_ProcessEvent {
struct Arg_c9ca10 {
    uint32_t unk00;
    uint32_t id;
    uint32_t unk08;
};

struct Form_c9ca10 {
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x40 - 0x1b];
    uint8_t flags;
};

struct Obj_c9ca10 {
    uint8_t unk00[8];
    uint32_t state;
};

extern BSSpinLock SpaceLock;
extern void* pCurrentCellSpace;
extern uint32_t hCurrentSpaceRef;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

extern "C" Form_c9ca10* __fastcall TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* __fastcall TESObjectCELL_GetAcousticSpace(Form_c9ca10* form);
extern "C" void __fastcall TESAudio_ClearAcousticSpace(void* p);
extern "C" void __fastcall BGSAcousticSpaceListener_ClearStack();
extern "C" void __fastcall BGSAcousticSpaceListener_EnableDelayedRemoval(uint8_t flag);

uint64_t __fastcall target(Obj_c9ca10* self, Arg_c9ca10* aEvt) {
    Form_c9ca10* raw = TESForm_GetFormByNumericID(aEvt->id);
    Form_c9ca10* obj = (raw->type == 0x3f) ? raw : 0;
    if (!obj) {
        return 0;
    }
    void* r = TESObjectCELL_GetAcousticSpace(obj);
    SpaceLock.Lock();
    if (aEvt->unk08 == 0) {
        if (self->state == 1 || (self->state == 2 && (obj->flags & 1))) {
            TESAudio_ClearAcousticSpace(0);
            BGSAcousticSpaceListener_ClearStack();
        }
        self->state = 0;
        pCurrentCellSpace = r;
        BGSAcousticSpaceListener_EnableDelayedRemoval(1);
    } else {
        pCurrentCellSpace = 0;
        if (r && hCurrentSpaceRef == BSUntypedPointerHandle_21_5_hNull) {
            TESAudio_ClearAcousticSpace(r);
        }
        self->state = (obj->flags & 1) ? 1 : 2;
        BGSAcousticSpaceListener_EnableDelayedRemoval(0);
        if (obj->flags & 1) {
            BGSAcousticSpaceListener_ClearStack();
        }
    }
    SpaceLock.Unlock();
    return 0;
}
}   // namespace ns_CellAcousticSpaceListener_ProcessEvent

// @f4 0x140c9cb30  game/audio/TESAudio.cpp:708
namespace ns_PlayerOPMMgr_HotloadRefresher_ProcessEvent {
// The global array's allocator.  src: reasoned name
extern "C" BSTArrayHeapAllocator PlayerOPMMgr_OPMArray;

// The global array's element count.  src: reasoned name
extern "C" unsigned int PlayerOPMMgr_OPMArray_iSize;

// The table of event listeners.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// Notifies the listeners for one event.  src: reasoned name
extern "C" void TESDataHandler_ForEachFormOfType_lambda_4d886659(void* aTable, int aEvent, void* aContext);

// Releases the global array and reports the event.
// src: reasoned name
int PlayerOPMMgr_HotloadRefresher_ProcessEvent(void* self, void* a2, void* a3)
{
    if (PlayerOPMMgr_OPMArray.data)
    {
        PlayerOPMMgr_OPMArray.Deallocate();
        PlayerOPMMgr_OPMArray_iSize = 0;
    }

    void* context;
    TESDataHandler_ForEachFormOfType_lambda_4d886659(BSTSingletonSDMBase_pinstanceS_TESDataHandler, SOPM_ID, &context);
    return 0;
}
}   // namespace ns_PlayerOPMMgr_HotloadRefresher_ProcessEvent

// @f4 0x140c9cd30  bscore/bstbinaryheap.inl:144
namespace ns_BSTBinaryHeap_PushImpl_TESAudio {
struct SnapshotEntry
{
    void* pSnapForm;
    void* second;
};

struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTBinaryHeap_MoveUp_TESAudio(PairEntryArray* array, uint32_t index);

bool BSTBinaryHeap_PushImpl_TESAudio(PairEntryArray* array, const SnapshotEntry& arElement)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(arElement));
    if (index != uint32_t(-1))
        ::new (static_cast<SnapshotEntry*>(array->data) + index) SnapshotEntry(arElement);
    bool added = index != uint32_t(-1);
    if (added)
        BSTBinaryHeap_MoveUp_TESAudio(array, index);
    return added;
}
}   // namespace ns_BSTBinaryHeap_PushImpl_TESAudio

// @f4 0x140c9ce60  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance {
// What an event sink decides after it has handled an event.
enum BSEventNotifyControl : int;

// A sink for one kind of game event; an event source hands the events to its sinks.

template <class Event>
class BSTEventSink
{
public:
    virtual BSEventNotifyControl ProcessEvent(const Event& a_event, BSTEventSource<Event>* a_source) = 0;
};

struct BGSActorDeathEvent;

class BGSMusicType;

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Changes the music that follows the player.
class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>, public BSTSingletonImplicit<BGSPlayerMusicChanger>
{
public:
    BGSPlayerMusicChanger()
        : pPlayer(0), pLastCellMusic(0)
    {
    }

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& a_event, BSTEventSource<BGSActorCellEvent>* a_source) override;
    virtual BSEventNotifyControl ProcessEvent(const BGSActorDeathEvent& a_event, BSTEventSource<BGSActorDeathEvent>* a_source) override;

private:
    Actor* pPlayer;                 // 0x10
    BGSMusicType* pLastCellMusic;   // 0x18
};

extern long BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier;                         // initBarrier: 0 not built, 1 being built, 2 built
extern BGSPlayerMusicChanger BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance;        // instance
extern unsigned int BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_local_static_guard;                 // instance's constructed flag
extern void atexit_BSTSingletonImplicit_instance_BGSPlayerMusicChanger();                       // destroys the instance at exit

// src: PC_PDB_2019 0x140c9ce60
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    unsigned int flags = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_local_static_guard = flags;
        new (&BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance) BGSPlayerMusicChanger();
        atexit(atexit_BSTSingletonImplicit_instance_BGSPlayerMusicChanger);
    }

    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier = 2;
    }
    return BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance;
}

template class BSTSingletonImplicit<BGSPlayerMusicChanger>;
}   // namespace ns_BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance

// @f4 0x140c9d490  bscore/bstevent.h:131
namespace ns_BSTEventSource_BGSHotloadCompletedEvent_RegisterSink {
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
void BSTEventSource_BGSHotloadCompletedEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_BGSHotloadCompletedEvent_RegisterSink

// @f4 0x140c9d640  bscore/bstevent.h:131
namespace ns_BSTEventSource_MenuModeCounterChangedEvent_RegisterSink {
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
void BSTEventSource_MenuModeCounterChangedEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_MenuModeCounterChangedEvent_RegisterSink

// @f4 0x140c9d7f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_BSSoundHandle {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSSoundHandle_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_uint_BSSoundHandle();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_uint_BSSoundHandle() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSSoundHandle_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSSoundHandle

// @f4 0x140c9d900  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy

// @f4 0x140c9da10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SnapTransitionData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSSoundCategory(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_SnapTransitionData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_SnapTransitionData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSSoundCategory(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SnapTransitionData

// @f4 0x140c9db20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSScene(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSScene(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator

// @f4 0x140c9dbf0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_DuckingMgmt {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_DuckingMgmt();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_DuckingMgmt() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_DuckingMgmt

// @f4 0x140c9dd00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ChildMarkerSet {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESAudio_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_ChildMarkerSet();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_ChildMarkerSet() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ChildMarkerSet

// @f4 0x140c9de10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESAudio_RepeaterData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESAudio_5(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESAudio_RepeaterData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESAudio_RepeaterData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_RepeaterData

// @f4 0x140c9df20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CategoryDuckingType {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CategoryDuckingType
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_CategoryDuckingType* next;
};

struct Table_BSTScatterTableBase_Rehash_CategoryDuckingType
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CategoryDuckingType* entries;
};

void BSTScatterTableKernel_SetAt_TESAudio_6(Table_BSTScatterTableBase_Rehash_CategoryDuckingType* table, Entry_BSTScatterTableBase_Rehash_CategoryDuckingType* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CategoryDuckingType* source);

void BSTScatterTableBase_Rehash_CategoryDuckingType(Table_BSTScatterTableBase_Rehash_CategoryDuckingType* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CategoryDuckingType* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CategoryDuckingType* entries = (Entry_BSTScatterTableBase_Rehash_CategoryDuckingType*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_CategoryDuckingType), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_CategoryDuckingType* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CategoryDuckingType

// @f4 0x140c9e030  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_ChildMarkerSet_Release {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct ChildMarkerSet {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_ChildMarkerSet_Release(ChildMarkerSet* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(apPtr) + 0x10);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_ChildMarkerSet_Release
