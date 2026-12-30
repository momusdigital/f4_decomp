// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <cstdint>
#include "BSTEventSink.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <type_traits>
#include <utility>
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSTArrayIteratorBase.h"
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/TESRegionData.h"
#include "shared/BGSLocalizedString.h"
#include "BSTEventSource.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/PlayerCamera.h"
#include "types/BGSScene.h"
#include "types/PlayerRegionState.h"
#include "types/BGSSoundCategory.h"
#include "types/BSFixedStringCS.h"
#include "types/BSIReverbType.h"
#include "types/BSInputEventReceiver.h"

// @f4 0x140c8be90  game/audio/TESAudio.cpp:929
namespace ns_TESAudio_InitSDM {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned n):old(etMemContextS){etMemContextS=n;}~Tag(){etMemContextS=old;}};
struct Events{void BSTEventSource_BGSActorCellEvent_RegisterSink(void*);};extern Events* pPlayerEventSource;extern char CellSpaceListener[];
struct Audio{void BSAudioManager_SetAudioThreadSleepTime(unsigned);};Audio* BSAudioManager_QInstance();extern unsigned uAudioThreadSleepTimeGameMode_uValue_str;
struct Singleton{void** vtable;unsigned long long unk08;unsigned capacity,unk14;unsigned long long local18,local20;BSTArrayBase base;};extern Singleton BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;extern Singleton* BSTSingletonSDMBase_pinstanceS_TESAudio;extern void* TESAudio_ScriptedMusicState_vftable[];void BSTArrayBase_ctor(BSTArrayBase*);
void BGSSoundDescriptorForm_InitSDM();void MainStatus_RegisterForStageEvents(void*);void BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(void*,bool);extern char InitialLoadListener[],CatPrefApplier[];
void SettingHandlerMap_InstallSettingHandler(const char*,void(*)());
extern char fASWeatherFadeOutSecs[];void HandleWeatherFadeOutIniChange();
extern char fASWeatherFadeInSecs[];void HandleWeatherFadeInIniChange();
extern char TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs[];void TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI();
extern char TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs[];void TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI();
extern char TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs[];void TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI();
extern char TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs[];void TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI();
extern char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut[];void TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange();
extern char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn[];void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange();
struct Settings{void TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();};extern Settings TESAudio_DuckingMgmt_DialogueAttenSettings,TESAudio_DuckingMgmt_InterestingAttenSettings,TESAudio_DuckingMgmt_HolotapeAttenSettings,TESAudio_DuckingMgmt_HighlightAttenSettings;
// src: PC_PDB_2019 0x140c8be90
void TESAudio_InitSDM(Events* apPlayerEventSource){pPlayerEventSource=apPlayerEventSource;Tag tag(0x2f);apPlayerEventSource->BSTEventSource_BGSActorCellEvent_RegisterSink(CellSpaceListener);BSAudioManager_QInstance()->BSAudioManager_SetAudioThreadSleepTime(uAudioThreadSleepTimeGameMode_uValue_str);if(!BSTSingletonSDMBase_pinstanceS_TESAudio){BSTSingletonSDMBase_pinstanceS_TESAudio=&BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio.capacity=0x80000000;BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio.vtable=TESAudio_ScriptedMusicState_vftable;BSTArrayBase_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio.base);BSTSingletonSDMBase_pinstanceS_TESAudio=&BSTSingletonSDMOpStaticBuffer_cBuffer_TESAudio;}BGSSoundDescriptorForm_InitSDM();MainStatus_RegisterForStageEvents(InitialLoadListener);BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(CatPrefApplier,true);
SettingHandlerMap_InstallSettingHandler(fASWeatherFadeOutSecs,HandleWeatherFadeOutIniChange);
SettingHandlerMap_InstallSettingHandler(fASWeatherFadeInSecs,HandleWeatherFadeInIniChange);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs,TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs,TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs,TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs,TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut,TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange);
SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn,TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange);
TESAudio_DuckingMgmt_DialogueAttenSettings.TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();TESAudio_DuckingMgmt_InterestingAttenSettings.TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();TESAudio_DuckingMgmt_HolotapeAttenSettings.TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();TESAudio_DuckingMgmt_HighlightAttenSettings.TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();}
}   // namespace ns_TESAudio_InitSDM

// @f4 0x140c8c030  game/audio/TESAudio.cpp:950
namespace ns_TESAudio_KillSDM {
extern __declspec(thread) int etMemContextS;  // thread-local allocation tag  // src: PDB 1.10.155

extern void* pPlayerEventSource;          // BSTEventSource<BGSActorCellEvent> pPlayerEventSource
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;          // TESDataHandler singleton
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;          // UI singleton
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;          // ScriptedMusicState singleton
extern unsigned char CellSpaceListener[];  // CellSpaceListener
extern unsigned char PlayerOPMMgr_TheHotloadRefresher[];  // PlayerOPMMgr::TheHotloadRefresher
extern unsigned char MenuModeHandler_MenuListener[];  // MenuModeHandler::MenuListener
extern unsigned char CatPrefApplier[];  // CatPrefApplier
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager buffer
extern unsigned int MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
extern void* CurrentRegionSounds_pTable;            // CurrentRegionSounds table
extern unsigned int CurrentRegionSounds_uiSize;     // CurrentRegionSounds size
extern unsigned int CurrentRegionSounds_uiFree;     // CurrentRegionSounds free count
extern unsigned int CurrentRegionSounds_uiLastFree;     // CurrentRegionSounds last free count

extern "C" void BSTEventSource_BGSActorCellEvent_UnregisterSink(void* self, void* sink);
extern "C" void BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(void* self, void* sink);
extern "C" void BSTEventSource_MenuModeCounterChangedEvent_UnregisterSink(void* self, void* sink);
extern "C" void TESObjectREFR_Events_UnregisterForLoadGame(void* self);
extern "C" void BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(void* sink, bool add);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool flag);

// One slot of the region-sound scatter table.  // src: PDB 1.10.155
struct RegionSoundEntry
{
    void* reserved;   // 0x00
    void* sound;      // 0x08
    void* pNext;      // 0x10
};

// The UI singleton's event-source block; the menu-mode source sits at +0xc8.  // src: PDB 1.10.155
struct UIMenuModeEvents
{
    char pad[0xc8];
    void* source;
};

// Saves the thread-local allocation tag on entry and restores it on exit.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = saved; }
};

// The scripted-music state object; vtable slot 0 releases the load-game sink.  // src: PDB 1.10.155
struct ScriptedMusicState
{
    virtual void Release(unsigned __int64);   // 0x00
};

namespace TESAudio {

// src: PC_PDB_2019 0x140c8c030
void KillSDM()
{
    AllocationTagScope tagScope(0x2f);

    BSTEventSource_BGSActorCellEvent_UnregisterSink(pPlayerEventSource, CellSpaceListener);
    BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_TESDataHandler, PlayerOPMMgr_TheHotloadRefresher);

    RegionSoundEntry* table = (RegionSoundEntry*)CurrentRegionSounds_pTable;
    unsigned int uiSize;
    if (table != nullptr)
    {
        uiSize = CurrentRegionSounds_uiSize;
        if (uiSize != 0)
        {
            void** cursor = &table->pNext;
            do
            {
                --uiSize;
                if (*cursor != nullptr)
                {
                    void* sound = cursor[-1];
                    if (sound != nullptr)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, sound, false);
                    }
                    *cursor = nullptr;
                }
                cursor += 3;
            } while (uiSize != 0);
            uiSize = CurrentRegionSounds_uiSize;
        }
    }
    else
    {
        uiSize = 0;
        CurrentRegionSounds_uiSize = 0;
    }
    CurrentRegionSounds_uiFree = uiSize;
    CurrentRegionSounds_uiLastFree = uiSize;

    BSTEventSource_MenuModeCounterChangedEvent_UnregisterSink(&((UIMenuModeEvents*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)->source, MenuModeHandler_MenuListener);

    TESObjectREFR_Events_UnregisterForLoadGame(BSTSingletonSDMBase_pinstanceS_TESAudio);
    void* musicState = BSTSingletonSDMBase_pinstanceS_TESAudio;
    if (musicState != nullptr)
    {
        ((ScriptedMusicState*)musicState)->Release(0);
        BSTSingletonSDMBase_pinstanceS_TESAudio = nullptr;
    }

    BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(CatPrefApplier, false);
}

}
}   // namespace ns_TESAudio_KillSDM

// @f4 0x140c8c3b0  game/audio/TESAudio.cpp:2238
namespace ns_TESAudio_UpdateVoiceCategories {
class TESObjectREFR {
public:
    char pad[0xd0];
    NiPoint3 data;
    virtual BGSScene* GetCurrentScene() const;
};
struct SpeechPtr;

extern BSAudio& BSAudioManager_QInstance();
extern const NiPoint3& BSAudioManager_GetListenerPosition(const BSAudioManager* self);
extern bool PlayerCamera_QCameraEquals(const PlayerCamera* self, unsigned int auiState);

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius_uValue_str;
extern float TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius_uValue_str;
extern unsigned int MenuModeHandler_RadioPauseCounter;
extern bool ESMLoaded;
extern BSSpinLock TESAudio_VoiceCategoryMgmt_SpeechLock;
#ifdef __clang__   // 0x140c93000, by its name: a template on a lambda cannot be defined in another file
void f4_ConditionalRemove(void* apArray, const void* apFunctor, bool abAllowRemove) __asm__("?BSTArray_ConditionalRemove_TESAudio@@YAXPEAV?$BSTArray@V?$BSTSmartPointer@VSpeechEntry@VoiceCategoryMgmt@TESAudio@@UBSTSmartPointerIntrusiveRefCount@@@@VBSTArrayHeapAllocator@@@@AEBVlambda_26f296d4447897fe0edbd042418c4ea5@@_N@Z");
#endif
struct SpeechArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class F> void ForEach_BSTArray_ConditionalRemove_TESAudio(const F& aFunctor, bool abAllowRemove)
#ifdef __clang__
    { f4_ConditionalRemove(this, &aFunctor, abAllowRemove); }
#else
    ;
#endif
};
extern SpeechArray TESAudio_VoiceCategoryMgmt_SpeakingA;

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> class BSTScatterTableScrapAllocator {
public:
    void* pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef A Allocator;
};
template <class Traits> class BSTScatterTableBase : public Traits::Allocator {
protected:
    BSTScatterTableBase(unsigned int auiCount);
    ~BSTScatterTableBase();
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    void* pTable;
    template <class T> friend class BSTScrapHashMap;
public:
    bool GetAt(const BGSScene* const& key, float& value) const;
    void SetAt(const BGSScene* const& key, const float& value);
};
template <class T> class BSTScrapHashMap {
public:
    typedef BSTScatterTableEntry<const BGSScene*, float, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<const BGSScene*, float, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<const BGSScene*>, BSTScatterTableScrapAllocator<Entry>, 8> > Table;
    explicit BSTScrapHashMap(unsigned int auiCount) : table(auiCount) {}
    void* policy;
    Table table;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
class DuckingModeManager {
public:
    void Update(unsigned int aVoiceCount);
    char pad[0x18];
};
}
}
extern TESAudio::VoiceCategoryMgmt::DuckingModeManager TESAudio_VoiceCategoryMgmt_DialogueCtrlr, TESAudio_VoiceCategoryMgmt_InterestingCtrlr, TESAudio_VoiceCategoryMgmt_HighlightCtrlr, TESAudio_VoiceCategoryMgmt_DialogueCamCtrlr;

namespace TESAudio {
// src: PC_PDB_2019 0x140c8c3b0
void UpdateVoiceCategories() {
    if (MenuModeHandler_RadioPauseCounter > 0 || !ESMLoaded)
        return;
    const NiPoint3& listenerFront = BSAudioManager_GetListenerPosition(&BSAudioManager_QInstance());
    float voiceHighlightRadSq = TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius_uValue_str * TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius_uValue_str;
    float sceneHighlightRadSq = TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius_uValue_str * TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius_uValue_str;
    bool isDialogueCamActive = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12);
    unsigned int playerCount = 0;
    unsigned int semiDialogueCount = 0;
    unsigned int interestingCount = 0;
    unsigned int highlightCount = 0;
    BSAutoLock<BSSpinLock> lock(TESAudio_VoiceCategoryMgmt_SpeechLock);
    BSTScrapHashMap<float> sceneDistMap(TESAudio_VoiceCategoryMgmt_SpeakingA.size);
    auto getSceneDistSq = [&sceneDistMap](const BGSScene* apScene) -> float {
        float distSq;
        if (!sceneDistMap.table.GetAt(apScene, distSq)) {
            distSq = apScene->CalcClosestActorDistSq();
            sceneDistMap.table.SetAt(apScene, distSq);
        }
        return distSq;
    };
    auto interestingSceneCloseEnough = [&getSceneDistSq, &listenerFront, &sceneHighlightRadSq](TESObjectREFR* apRef) -> bool {
        const BGSScene* scene = apRef->GetCurrentScene();
        if (scene)
            return getSceneDistSq(scene) <= sceneHighlightRadSq;
        float dx = listenerFront.x - apRef->data.x, dy = listenerFront.y - apRef->data.y, dz = listenerFront.z - apRef->data.z;
        return dx * dx + dy * dy + dz * dz <= sceneHighlightRadSq;
    };
    TESAudio_VoiceCategoryMgmt_SpeakingA.ForEach_BSTArray_ConditionalRemove_TESAudio([&playerCount, &semiDialogueCount, &listenerFront, &voiceHighlightRadSq, &highlightCount,
                         &interestingSceneCloseEnough, &interestingCount, &getSceneDistSq, &isDialogueCamActive](TESObjectREFR* apRef, bool abSemiDialogue) -> int {
        if (abSemiDialogue) {
            ++semiDialogueCount;
            return 1;
        }
        float dx = listenerFront.x - apRef->data.x, dy = listenerFront.y - apRef->data.y, dz = listenerFront.z - apRef->data.z;
        if (dx * dx + dy * dy + dz * dz <= voiceHighlightRadSq)
            ++highlightCount;
        else if (interestingSceneCloseEnough(apRef))
            ++interestingCount;
        else if (getSceneDistSq(apRef->GetCurrentScene()) < 0.0f)
            ++playerCount;
        return isDialogueCamActive ? 1 : 0;
    }, true);
    TESAudio_VoiceCategoryMgmt_DialogueCtrlr.Update(semiDialogueCount);
    TESAudio_VoiceCategoryMgmt_DialogueCamCtrlr.Update(isDialogueCamActive ? 1 : 0);
    TESAudio_VoiceCategoryMgmt_InterestingCtrlr.Update(interestingCount + playerCount);
    TESAudio_VoiceCategoryMgmt_HighlightCtrlr.Update(highlightCount);
}
}
}   // namespace ns_TESAudio_UpdateVoiceCategories

// @f4 0x140c8c6b0  game/audio/TESAudio.cpp:1120
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESAudio_UpdateRegionSounds {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
  virtual void vfunc0();
  virtual void DoResolve();
  virtual void DoMultiResolve();
  virtual bool CanPlay(float afDistance) const;
};

class BGSSoundDescriptorForm {
public:
  char formHeader[0x14];
  unsigned formID;
  char formTail[8];
  BSISoundDescriptor descriptor;
  unsigned GetFormID() const { return formID; }
};

struct TESRegionSound {
  BGSSoundDescriptorForm *sound;
  unsigned flags;
  float chance;
};

class BSSoundHandle {
public:
  unsigned soundID;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
  void *operator new(size_t size);
};

class BSAudioManager {
public:
  char pad[0x20c];
  unsigned char flags;
};

class TESRegionDataList;
class TESRegion {
public:
  char pad[0x20];
  TESRegionDataList *dataList;
};
class BGSAcousticSpace {
public:
  char pad[0x70];
  TESRegion *region;
  TESRegion *QRegion() const { return region; }
};
class TESWeather {
public:
  char pad[0xa77];
  unsigned char flags;
};
class Sky {
public:
  char pad[0x48];
  TESWeather *currentWeather;
};
class TES {
public:
  char pad[0x98];
  Sky *sky;
};

template <class T> class RegionSoundArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~RegionSoundArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *begin() { return static_cast<T *>(data); }
  T *end() { return static_cast<T *>(data) + size; }
};

template <class T> class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~ScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  class iterator : public BSTArrayIteratorBase {
  public:
    T *cur;
    iterator(T *p) : cur(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    iterator &operator++() {
      ++cur;
      return *this;
    }
    T &operator*() const { return *cur; }
  };
  __forceinline iterator begin() {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return iterator(p);
  }
  __forceinline iterator end() {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data) + size;
    return iterator(p);
  }
};

class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();
extern unsigned int BSAudioManager_OutstandingIOTasks();
extern void TESAudio_SetAcousticSpace(BGSAcousticSpace &arSpace);
enum REGION_DATA_ID { kRegionSound = 7 };
extern TESRegionData *TESRegionDataList_Find(TESRegionDataList *self, REGION_DATA_ID aFind);
// The output array uses the heap allocator followed by the element count.
extern void PlayerRegionState_GetRegionSoundsCopy(PlayerRegionState *self, RegionSoundArray<TESRegionSound *> &arOutSounds);
extern unsigned int TESRegionSound_QWeatherFlags(TESRegionSound const *self);
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void *operator_new(unsigned __int64 aSize);
extern void operator_delete_BGSAIWorldLocation(void *apPtr);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, BSSoundHandle &arHandle, BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData *apData);
extern void BSSoundHandle_SetPriority(BSSoundHandle *self, unsigned char aiPriority);
extern unsigned short BSAudioUtil_ClampFadeTimeSeconds(float afSeconds);
extern bool BSSoundHandle_FadeInPlay(BSSoundHandle *self, unsigned short ausMilliseconds);
extern bool BSSoundHandle_IsPlaying(BSSoundHandle const *self);
extern bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle *self, unsigned short ausMilliseconds);
extern float BSRandom_Float0To1();
extern NiPoint3 const &BSAudioManager_GetListenerPosition(BSAudioManager const *self);
extern void RandomizeXZPosition(NiPoint3 &arPosition, float afMinAxisOffset, float afMaxAxisOffset);
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self, NiPoint3 const &arEmitterPosition);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, NiPoint3 const &arPos);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
__forceinline void *BSSoundHandle::operator new(size_t size) { return operator_new(size); }

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 47; }
  ~MemoryContext() { etMemContextS = previous; }
};

enum ForEachResult { kStop, kContinue };

struct SoundHandleEntry {
  unsigned key;
  BSSoundHandle *value;
  SoundHandleEntry *next;
};

// The table calls pass the map address and an opaque previous-value handler.
extern bool BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor(void *self, SoundHandleEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey,
                          BSSoundHandle *const &aValue, void *arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_uint_BSSoundHandle(void *self);

struct CopyValueFunctor {
  BSSoundHandle *&out;
  CopyValueFunctor(BSSoundHandle *&o) : out(o) {}
  void operator()(BSSoundHandle *const &v) const { out = v; }
};

struct SoundHandleMap {
  typedef SoundHandleEntry Entry;
  struct NoOpPreviousValueFunctor {};
  struct iterator {
    Entry *cur;
    Entry *last;
    iterator(Entry *e) : cur(e), last(e) {}
    bool IsFree() const { return cur < last && !cur->next; }
    void Skip() {
      while (IsFree())
        ++cur;
    }
    iterator &operator++() {
      do
        ++cur;
      while (cur < last && !cur->next);
      return *this;
    }
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    Entry *operator->() const { return cur; }
  };

  unsigned pad;
  unsigned uiSize, uiFree, uiLastFree;
  Entry *pTerminator;
  void *allocator;
  Entry *pTable;

  __forceinline iterator begin() {
    Entry *table = pTable;
    iterator it(0);
    if (table) {
      it.cur = table;
      it.last = table + uiSize;
      it.Skip();
    }
    return it;
  }
  __forceinline iterator end() {
    return iterator(pTable ? pTable + uiSize : 0);
  }

  __forceinline const Entry *GetAt(const Entry *table, unsigned hash, const unsigned &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *entry = table + (hash & (uiSize - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != pTerminator);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const unsigned &key, BSSoundHandle *&value) const {
    unsigned raw;
    BSCRC32_GenerateCRC_2(raw, key, 0);
    const Entry *found = GetAt(pTable, raw, key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  __forceinline void SetAt(const unsigned &key, BSSoundHandle *const &value) {
    NoOpPreviousValueFunctor previous;
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    unsigned hash = crc;
    while (!BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor(this, pTable, hash, key, value, &previous))
      BSTScatterTableBase_Rehash_uint_BSSoundHandle(this);
  }
  __forceinline bool RemoveAt(const unsigned &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    if (pTable) {
      Entry *entry = pTable + ((uiSize - 1) & size_t(hash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == pTerminator) {
              if (previous)
                previous->next = pTerminator;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != pTerminator);
      }
    }
    return false;
  }
  __forceinline bool RemoveAt(const unsigned &key, BSSoundHandle *&value) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    if (pTable) {
      Entry *entry = pTable + ((uiSize - 1) & size_t(hash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            CopyValueFunctor functor(value);
            functor(entry->value);
            if (next == pTerminator) {
              if (previous)
                previous->next = pTerminator;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != pTerminator);
      }
    }
    return false;
  }
  template <class Functor> __forceinline void ForEach(Functor &f) {
    iterator it = begin();
    iterator last = end();
    ForEachResult result = kContinue;
    for (; it != last && result == kContinue; ++it)
      result = f(it->key, it->value);
  }
  __forceinline void ReleaseAll() {
    if (uiSize != uiFree) {
      if (pTable) {
        Entry *entry = pTable;
        for (unsigned i = uiSize; i; ++entry) {
          --i;
          if (entry->next) {
            BSSoundHandle *handle = entry->value;
            if (handle) {
              BSSoundHandle_FadeOutAndRelease(handle, 300);
              MemoryManager::Instance().Deallocate(handle, false);
            }
            entry->next = 0;
          }
        }
      } else {
        uiSize = 0;
      }
      uiFree = uiSize;
      uiLastFree = uiSize;
    }
  }
};

struct NotInRegionFinder {
  ScrapArray<unsigned> ids;
  RegionSoundArray<TESRegionSound *> *lookup;
  NotInRegionFinder(RegionSoundArray<TESRegionSound *> *l) : lookup(l) {}
  __forceinline ForEachResult operator()(unsigned auiID, BSSoundHandle *apValue);
};

extern ForEachResult NotInRegionFinder_operator_call(NotInRegionFinder *self, unsigned int auiID, BSSoundHandle *apValue);
__forceinline ForEachResult NotInRegionFinder::operator()(unsigned auiID, BSSoundHandle *apValue) {
  return NotInRegionFinder_operator_call(this, auiID, apValue);
}

struct RegionSoundData {
  char pad[0x18];
  RegionSoundArray<TESRegionSound *> sounds;
};

extern bool bRegionSoundsEnabled_uValue_str;
extern int TESAudio_RegionSoundUpdateDisabler_iDisablerCount;
extern PlayerRegionState *BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern BSSpinLock SpaceLock;
extern BGSAcousticSpace *pCurrentSpace;
extern BGSAcousticSpace *pCurrentCellSpace;
extern unsigned __int64 uiLastRegionUpdate;
extern int uRegionSoundsAllowedPerUpdate_uValue_str;
extern TES *tes_2;
extern float fRegionSoundPlacementBase_uValue_str;
extern float fRegionSoundPlacementRandomOffset_uValue_str;
extern float fRegionSoundPlacementZOffset_uValue_str;
extern float fRegionLoopFadeInTime_uValue_str;
extern float fRegionLoopFadeOutTime_uValue_str;
extern float fRegionUpdateTimeSecC;
extern SoundHandleMap CurrentRegionSounds_at_8;

static inline TESRegion *GetCurrentRegion() {
  if (!pCurrentSpace && pCurrentCellSpace)
    TESAudio_SetAcousticSpace(*pCurrentCellSpace);
  return pCurrentSpace ? pCurrentSpace->QRegion() : 0;
}

struct SoundIter {
  TESRegionSound **p;
  SoundIter(TESRegionSound **q) : p(q) {}
};

namespace TESAudio {
void UpdateRegionSounds();
}

// src: PC_PDB_2019 0x140c8c6b0
void TESAudio::UpdateRegionSounds() {
  MemoryContext context;
  if ((BSAudioManager_QInstance().flags & 1) && bRegionSoundsEnabled_uValue_str && TESAudio_RegionSoundUpdateDisabler_iDisablerCount <= 0 && !BSAudioManager_OutstandingIOTasks() && BSTSingletonSDMBase_pinstanceS_PlayerRegionState) {
    BSSoundHandle *phndle = 0;
    RegionSoundArray<TESRegionSound *> *plookup = 0;
    BSAutoLock<BSSpinLock> lock(SpaceLock);
    TESRegion *region = GetCurrentRegion();
    if (region) {
      TESRegionData *data = TESRegionDataList_Find(region->dataList, kRegionSound);
      if (data)
        plookup = &reinterpret_cast<RegionSoundData *>(data)->sounds;
    }
    RegionSoundArray<TESRegionSound *> playerRegionSounds;
    if (!plookup) {
      PlayerRegionState_GetRegionSoundsCopy(BSTSingletonSDMBase_pinstanceS_PlayerRegionState, playerRegionSounds);
      plookup = &playerRegionSounds;
    }
    unsigned __int64 now = GetTickCount64();
    if (now - uiLastRegionUpdate > 500 && plookup->size) {
      int count = uRegionSoundsAllowedPerUpdate_uValue_str;
      NiPoint3 loc(NiPoint3::ZERO);
      BSSoundHandle hndle;
      Sky *sky = tes_2->sky;
      TESRegionSound **last = plookup->end();
      for (SoundIter it = plookup->begin(); it.p != last; ++it.p) {
        TESRegionSound *regionSound = *it.p;
        if (regionSound && regionSound->sound) {
          BGSSoundDescriptorForm *sound = regionSound->sound;
          bool canPlay = sound->descriptor.CanPlay(fRegionSoundPlacementBase_uValue_str);
          bool looping = !(regionSound->chance < 1.0f);
          if (canPlay && sky && sky->currentWeather) {
            unsigned weather = sky->currentWeather->flags;
            if (!(weather & TESRegionSound_QWeatherFlags(regionSound)))
              canPlay = weather ? false : canPlay;
          }
          bool found = CurrentRegionSounds_at_8.GetAt(sound->GetFormID(), phndle);
          if (looping && !found && canPlay) {
            if (count) {
              BSSoundHandle *pnew = new BSSoundHandle;
              BSSoundHandle *created = pnew;
              BSAudioManager *manager = &BSAudioManager_QInstance();
              BSAudioManager_GetSoundHandle(manager, *created, sound->descriptor, fRegionSoundPlacementBase_uValue_str, 0x80, 0);
              created->assumeSuccess = true;
              CurrentRegionSounds_at_8.SetAt(sound->GetFormID(), pnew);
              BSSoundHandle_SetPriority(created, 0xc0);
              BSSoundHandle_FadeInPlay(created, BSAudioUtil_ClampFadeTimeSeconds(fRegionLoopFadeInTime_uValue_str));
              --count;
            }
          } else if (looping && found && !canPlay && BSSoundHandle_IsPlaying(phndle)) {
            BSSoundHandle_FadeOutAndRelease(phndle, BSAudioUtil_ClampFadeTimeSeconds(fRegionLoopFadeOutTime_uValue_str));
            CurrentRegionSounds_at_8.RemoveAt(sound->GetFormID());
            operator_delete_BGSAIWorldLocation(phndle);
          } else if (count && !looping && canPlay) {
            float chance = fRegionUpdateTimeSecC * regionSound->chance;
            if (!(BSRandom_Float0To1() > chance)) {
              loc = BSAudioManager_GetListenerPosition(&BSAudioManager_QInstance());
              RandomizeXZPosition(loc, fRegionSoundPlacementBase_uValue_str, fRegionSoundPlacementRandomOffset_uValue_str);
              loc.z += fRegionSoundPlacementZOffset_uValue_str;
              float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), loc);
              BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), hndle, sound->descriptor, distance, 0x90, 0);
              BSSoundHandle_SetPriority(&hndle, 0xc0);
              BSSoundHandle_SetPosition(&hndle, loc);
              BSSoundHandle_Play(&hndle);
              --count;
            }
          }
        }
      }
      NotInRegionFinder finder(plookup);
      CurrentRegionSounds_at_8.ForEach(finder);
      for (unsigned key : finder.ids) {
        if (CurrentRegionSounds_at_8.RemoveAt(key, phndle))
          operator_delete_BGSAIWorldLocation(phndle);
      }
      uiLastRegionUpdate = now;
    } else if (!plookup || !plookup->size) {
      CurrentRegionSounds_at_8.ReleaseAll();
    }
  }
}
}   // namespace ns_TESAudio_UpdateRegionSounds
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140c8dcc0  game/audio/TESAudio.cpp:1874
namespace ns_TESAudio_RemoveCategorySnapshot {
class BGSSoundCategorySnapshot;

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* scratch, unsigned int itemSize);
}

struct SnapshotEntry {
    const BGSSoundCategorySnapshot* snapshot;
    float transitionSeconds;
};

class SnapshotEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SnapshotEntry& operator[](unsigned int index) {
        return static_cast<SnapshotEntry*>(data)[index];
    }

    unsigned int BSTBinaryHeap_MoveDown_TESAudio(unsigned int index);

    void Remove(unsigned int index) {
        if (index == size - 1) {
            --size;
        } else {
            SnapshotEntry scratch;
            BSTArrayInternal::SwapElements(&(*this)[index], &(*this)[size - 1], &scratch, sizeof(scratch));
            --size;
            BSTBinaryHeap_MoveDown_TESAudio(index);
        }
    }
};

extern BSSpinLock TESAudio_SnapshotLock;
extern SnapshotEntryArray TESAudio_SnapQueue;

namespace TESAudio {
    // src: PC_PDB_2019 0x140c8dcc0
    void RemoveCategorySnapshot(const BGSSoundCategorySnapshot* apSnapshot) {
        BSAutoLock<BSSpinLock> lock(TESAudio_SnapshotLock);
        for (unsigned int index = 0; index < TESAudio_SnapQueue.size; ++index) {
            if (TESAudio_SnapQueue[index].snapshot == apSnapshot) {
                TESAudio_SnapQueue.Remove(index);
                index = TESAudio_SnapQueue.size;
            }
        }
    }
}
}   // namespace ns_TESAudio_RemoveCategorySnapshot

// @f4 0x140c8ed70  game/audio/TESAudio.cpp:984
namespace ns_TESAudio_PauseUnpauseAllAudio {

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abImmediate, uint16_t aFadeMS);
    void Unpause(bool abImmediate, uint16_t aFadeMS);

    uint32_t handle;
    uint32_t pad;
};

namespace BSAudioUtil { uint16_t ClampFadeTimeMS(uint32_t aFadeMS); }

extern bool ESMLoaded;       // ESMLoaded
extern int AllAudioPauseCount;        // AllAudioPauseCount
extern BSSpinLock AllAudioPauseLock; // AllAudioPauseLock

char* BGSAudio_QMasterSoundCategory() throw();

class TESAudio
{
public:
    static void PauseUnpauseAllAudio(bool abPause, unsigned int aFadeMS);
};

// src: PC_PDB_2019 0x140c8ed70
void TESAudio::PauseUnpauseAllAudio(bool abPause, unsigned int aFadeMS)
{
    uint16_t fade = BSAudioUtil::ClampFadeTimeMS(aFadeMS);
    BSAutoLock<BSSpinLock> guard(&AllAudioPauseLock);
    int oldCount = AllAudioPauseCount;
    AllAudioPauseCount += abPause ? 1 : -1;
    if (ESMLoaded)
    {
        if (oldCount == 1)
        {
            if (AllAudioPauseCount == 0)
            {
                char* owner = BGSAudio_QMasterSoundCategory();
                if (owner)
                {
                    BSISoundCategory* cat = (BSISoundCategory*)(owner + 0x30);
                    if (cat)
                    {
                        BSSoundCategoryHandle h(cat);
                        h.Unpause(false, fade);
                    }
                }
            }
        }
        else if (oldCount == 0 && AllAudioPauseCount == 1)
        {
            char* owner = BGSAudio_QMasterSoundCategory();
            if (owner)
            {
                BSISoundCategory* cat = (BSISoundCategory*)(owner + 0x30);
                if (cat)
                {
                    BSSoundCategoryHandle h(cat);
                    h.Pause(false, fade);
                }
            }
        }
    }
}
}   // namespace ns_TESAudio_PauseUnpauseAllAudio

// @f4 0x140c8f5b0  game/audio/TESAudio.cpp:615
namespace ns_MenuModeHandler_MenuModeCounterListener_ProcessEvent {
// src: PC_PDB_2019 0x140c8f5b0 (function name, parameters aEvt and __formal)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and template argument names, the layouts of
// the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};


// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of ProcessEvent)
struct PauseUICatsVisit
{
    bool bIsRadioPaused;

    BSContainer::ForEachResult operator()(BGSSoundCategory* apCategory) const;
};

// src: PDB 1.10.155 (the set's shim functor: the functor it carries)
template <class TFunctor>
struct SetForEachConstShimFunctor
{
    const TFunctor& rFunctor;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    // BSTScatterTableBase<...>::ForEachImpl over the set's shim functor for PauseUICatsVisit (src: PDB 1.10.155): the one
    // instance this unit calls; the shared map has no name for it.
    void ForEachImpl(const SetForEachConstShimFunctor<PauseUICatsVisit>& arFunctor) const;

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases, GetIsElement and ForEach)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    // src: PC_PDB_2019 0x140bc0830 (the instance for BSFixedString)
    bool GetIsElement(const LookupType& arElem) const;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor)
    {
        SetForEachConstShimFunctor<TFunctor> shim = { arFunctor };
        this->ForEachImpl(shim);
    }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PC_PDB_2019 0x141aee0e0 (the constructor), 0x141aee0f0 (Pause), 0x141aee160 (Unpause); src: PDB 1.10.155 (its member)
class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeTime);
    void Unpause(bool abPause, unsigned short ausFadeTime);

    BSISoundCategory* pCategory;
};



// src: PDB 1.10.155 (the full-name component: its base and its member)
class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString strFullName;
};


namespace BGSAudio
{
    // BGSAudio::QPauseDuringLoadingMenuCategory (src: PDB 1.10.155): the shared map has no name at this address.
    BGSSoundCategory* QPauseDuringLoadingMenuCategory();
    // src: PC_PDB_2019 0x14082fb70
    BGSSoundCategory* QPlayerVoiceSoundCategory();
}

// src: PC_PDB_2019 0x14204b6d0
namespace InterfaceStrings
{
    const BSFixedString& QLoadingMenu();
}

// src: PC_PDB_2019 0x141aca390 (SetAudioThreadSleepTime)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& QInstance();

    void SetAudioThreadSleepTime(unsigned int auiSleepTime);
};

// Globals with no shared-map names, each read through its placeholder (src: PDB 1.10.155 for their names and types).
extern unsigned short MenuModeHandler_MenuFadeInMS;                                     // MenuModeHandler::MenuFadeInMS
extern unsigned short MenuModeHandler_MenuFadeOutMS;                                     // MenuModeHandler::MenuFadeOutMS
extern unsigned int MenuModeHandler_RadioPauseCounter;                                       // MenuModeHandler::RadioPauseCounter
extern unsigned int MenuModeHandler_PlayerPauseCounter;                                       // MenuModeHandler::PlayerPauseCounter
extern unsigned int MenuModeHandler_SFXPauseCounter;                                       // MenuModeHandler::SFXPauseCounter
extern int TESAudio_RegionSoundUpdateDisabler_iDisablerCount;                                                // TESAudio::RegionSoundUpdateDisabler::iDisablerCount
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MenuModeHandler_PausesRadio;  // MenuModeHandler::PausesRadio
extern BSTSet<BGSSoundCategory*, BSTScatterTableDefaultHashPolicy> MenuModeHandler_PausableUICats;  // MenuModeHandler::PausableUICats
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MenuModeHandler_AudioIgnoresMenu;  // MenuModeHandler::AudioIgnoresMenu
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MenuModeHandler_PlayerIgnoresMenu;  // MenuModeHandler::PlayerIgnoresMenu
extern unsigned int uAudioThreadSleepTimeGameMode_uValue_str;                                       // uAudioThreadSleepTimeGameMode's value
extern unsigned int uAudioThreadSleepTimeMenuMode_uValue_str;                                       // uAudioThreadSleepTimeMenuMode's value

namespace TESAudio
{
    // src: PDB 1.10.155 (struct, the count, LockRegionUpdates and ReleaseRegionUpdates): the count is read at its use
    // through its placeholder, because the checker binds only placeholders.
    struct RegionSoundUpdateDisabler
    {
        static void LockRegionUpdates() { _InterlockedIncrement(reinterpret_cast<long*>(&TESAudio_RegionSoundUpdateDisabler_iDisablerCount)); }
        static void ReleaseRegionUpdates() { _InterlockedDecrement(reinterpret_cast<long*>(&TESAudio_RegionSoundUpdateDisabler_iDisablerCount)); }

        static int iDisablerCount;
    };
}


// src: PDB 1.10.155 (members, the constructor)
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) : MenuName(arMenuName), Incrementing(abIncrementing) {}

    BSFixedString MenuName;
    bool Incrementing;
};

namespace
{
    // src: PC_PDB_2019 0x140c8f540
    void PauseUnpauseCategory(bool abPause, BSISoundCategory* apCategory, bool abFade, unsigned short ausFadeTime);

    namespace MenuModeHandler
    {
        // src: PC_PDB_2019 0x140c900d0
        void PauseUnpauseSFXCategories(bool abPause, unsigned short ausFadeTime);

        // src: PDB 1.10.155 (base; the size, 0x8)
        class MenuModeCounterListener : public BSTEventSink<MenuModeCounterChangedEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                      BSTEventSource<MenuModeCounterChangedEvent>* __formal);
        };
    }

    // src: PC_PDB_2019 0x140c8f5b0
    BSEventNotifyControl MenuModeHandler::MenuModeCounterListener::ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                                                BSTEventSource<MenuModeCounterChangedEvent>* __formal)
    {
        AutoMemContext memContext(MC_AUDIO_SOUND, false, __FILE__, __LINE__);

        if (aEvt.MenuName.pData == InterfaceStrings::QLoadingMenu().pData)
        {
            unsigned short ausFadeTime = aEvt.Incrementing ? MenuModeHandler_MenuFadeOutMS : MenuModeHandler_MenuFadeInMS;
            BGSSoundCategory* pCategory = BGSAudio::QPauseDuringLoadingMenuCategory();
            BSISoundCategory* pSoundCategory = pCategory ? pCategory : 0;
            // Q14: the event's incrementing flag, read before the category's null test, kept for the bytes (the PDB lists no such local)
            bool bIncrementing = aEvt.Incrementing;
            if (pSoundCategory)
            {
                BSSoundCategoryHandle categoryHandle(pSoundCategory);
                if (bIncrementing)
                    categoryHandle.Pause(false, ausFadeTime);
                else
                    categoryHandle.Unpause(false, ausFadeTime);
            }
            return Continue;
        }

        int iIncrement = aEvt.Incrementing ? 1 : -1;

        if (MenuModeHandler_PausesRadio.GetIsElement(aEvt.MenuName))
        {
            bool bWasRadioPaused = MenuModeHandler_RadioPauseCounter != 0;
            MenuModeHandler_RadioPauseCounter += iIncrement;
            bool bIsRadioPaused = MenuModeHandler_RadioPauseCounter != 0;
            if (bWasRadioPaused != bIsRadioPaused)
            {
                const PauseUICatsVisit itemVisit = { bIsRadioPaused };
                MenuModeHandler_PausableUICats.ForEach(itemVisit);
            }
        }

        if (MenuModeHandler_AudioIgnoresMenu.GetIsElement(aEvt.MenuName))
        {
            return Continue;
        }

        if (!MenuModeHandler_PlayerIgnoresMenu.GetIsElement(aEvt.MenuName))
        {
            bool bWasPlayerPaused = MenuModeHandler_PlayerPauseCounter != 0;
            MenuModeHandler_PlayerPauseCounter += iIncrement;
            bool bIsPlayerPaused = MenuModeHandler_PlayerPauseCounter != 0;
            if (bWasPlayerPaused != bIsPlayerPaused)
            {
                BGSSoundCategory* pCategory = BGSAudio::QPlayerVoiceSoundCategory();
                PauseUnpauseCategory(bIsPlayerPaused, pCategory ? pCategory : 0, true, 0);
            }
        }

        bool bWasSFXPaused = MenuModeHandler_SFXPauseCounter != 0;
        MenuModeHandler_SFXPauseCounter += iIncrement;
        bool bIsSFXPaused = MenuModeHandler_SFXPauseCounter != 0;
        if (bWasSFXPaused != bIsSFXPaused)
        {
            PauseUnpauseSFXCategories(bIsSFXPaused, aEvt.Incrementing ? MenuModeHandler_MenuFadeOutMS : MenuModeHandler_MenuFadeInMS);
            BSAudioManager::QInstance().SetAudioThreadSleepTime(bIsSFXPaused ? uAudioThreadSleepTimeMenuMode_uValue_str : uAudioThreadSleepTimeGameMode_uValue_str);
            if (bIsSFXPaused)
                TESAudio::RegionSoundUpdateDisabler::LockRegionUpdates();
            else
                TESAudio::RegionSoundUpdateDisabler::ReleaseRegionUpdates();
        }

        return Continue;
    }
}
}   // namespace ns_MenuModeHandler_MenuModeCounterListener_ProcessEvent

// @f4 0x140c8f7f0  game/audio/TESAudio.cpp:497
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MenuModeHandler_InitSDM {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The engine's global deallocation, through its memory manager
// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140c8f7f0 (function name and the local menusToCheck)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and template argument names, the layouts of
// the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x141b41d70, 0x141b41e60 (the copy constructor and the destructor); src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};


// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PC_PDB_2019 0x140c9c910 (the instance for BGSSoundCategory*)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, SetAtImpl, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    // src: PC_PDB_2019 0x140551010 (the instance for BSFixedString)
    bool SetAtImpl(const typename TTraits::LookupType& aKey, const typename TTraits::StoredType& aValue);

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    // src: PC_PDB_2019 0x140541080 (the instance for BSFixedString)
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases, GetIsElement, AddElement and Clear)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    // src: PC_PDB_2019 0x140bc0830 (the instance for BSFixedString)
    bool GetIsElement(const LookupType& arElem) const;

    bool AddElement(const LookupType& arElem) { return this->SetAtImpl(arElem, arElem); }

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// The string sets' instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy,
              abFreeMemory);
}



// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor, the destructor, begin,
// end, operator[], AddUninitialized, Add and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// BSScrapArrayAllocator is the shared header's scrap-heap allocator (BSScrapArray.h).

// src: PDB 1.10.155 (class template BSScrapArray: the base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (members, the constructor)
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) : MenuName(arMenuName), Incrementing(abIncrementing) {}

    BSFixedString MenuName;
    bool Incrementing;
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct TutorialEvent;
struct BGSHotloadCompletedEvent;

// src: PDB 1.10.155 (class template BSTEventSource: the lock, the sink arrays and RegisterSink)
template <class TEvent>
class BSTEventSource
{
public:
    // src: PC_PDB_2019 0x140c9d640 (the instance for MenuModeCounterChangedEvent)
    void RegisterSink(BSTEventSink<TEvent>* apSink);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits; the typedef name is ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base and its private storage-operations base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

class InputEvent;


// src: PC_PDB_2019 0x142042160 (GetMenuOpen); src: PDB 1.10.155 (bases; the size, 0x250)
class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent>
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);

    uint8_t unknown178[0xd8];
};

class TESObjectList;

// src: PDB 1.10.155 (bases, members; the form arrays)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PDB 1.10.155 (member template)
    template <class TFunctor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, TFunctor& arFunc);

    TESObjectList* pObjectList;
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159];
};

namespace SettingHandlerMap
{
    // src: PC_PDB_2019 0x141c91bd0
    void InstallSettingHandler(Setting* apSetting, void (*apHandler)(const Setting& arSetting));
}

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204aad0, 0x14204ab30, 0x14204bc10, 0x14204a830, 0x14204a890, 0x14204ab90, 0x14204b130,
    // 0x14204b670, 0x14204b7f0, 0x14204c2d0, 0x14204c3f0, 0x14204c570, 0x14204c7b0, 0x14204b1f0, 0x14204b970,
    // 0x14204bd90, 0x14204acb0, 0x14204ba90 (the menu name getters)
    const BSFixedString& QConsole();
    const BSFixedString& QConsoleNativeUIMenu();
    const BSFixedString& QPauseMenu();
    const BSFixedString& QBarterMenu();
    const BSFixedString& QBookMenu();
    const BSFixedString& QContainerMenu();
    const BSFixedString& QExamineMenu();
    const BSFixedString& QLevelUpMenu();
    const BSFixedString& QLockpickingMenu();
    const BSFixedString& QSleepWaitMenu();
    const BSFixedString& QSPECIALMenu();
    const BSFixedString& QTerminalMenu();
    const BSFixedString& QTutorialMenu();
    const BSFixedString& QFaderMenu();
    const BSFixedString& QMainMenu();
    const BSFixedString& QPipboyOpeningSequenceMenu();
    const BSFixedString& QCreationClubMenu();
    const BSFixedString& QMessageBoxMenu();
}

// Globals with no shared-map names, each read through its placeholder (src: PDB 1.10.155 for their names and types).
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MenuModeHandler_PausesRadio;  // MenuModeHandler::PausesRadio
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MenuModeHandler_PlayerIgnoresMenu;  // MenuModeHandler::PlayerIgnoresMenu
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> MenuModeHandler_AudioIgnoresMenu;  // MenuModeHandler::AudioIgnoresMenu
extern BSTSet<BGSSoundCategory*, BSTScatterTableDefaultHashPolicy> MenuModeHandler_PausableUICats;  // MenuModeHandler::PausableUICats
extern SettingT<INISettingCollection> fMenuModeFadeOutTime;  // fMenuModeFadeOutTime
extern SettingT<INISettingCollection> fMenuModeFadeInTime;  // fMenuModeFadeInTime
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // TESDataHandler's pinstanceS (src: PDB 1.10.155)
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;              // UI's pinstanceS (src: PDB 1.10.155)


// The lambda of this function, written out as the closure the compiler generates (its constructor and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of InitSDM)
struct SoundCategoryFormVisit
{
    SoundCategoryFormVisit() {}
    BSContainer::ForEachResult TESAudio_lambda_7d06f4ab_operator_call(TESForm* apForm) const;
};

// src: PDB 1.10.155 (TESDataHandler::ForEachFormOfType, the instance for this function's lambda; the game inlines it)
template <>
inline void TESDataHandler::ForEachFormOfType<SoundCategoryFormVisit>(ENUM_FORM_ID aeType, SoundCategoryFormVisit& arFunc)
{
    for (TESForm* pForm : pFormArrayA[aeType])
    {
        if (pForm && arFunc.TESAudio_lambda_7d06f4ab_operator_call(pForm) == BSContainer::Stop)
            break;
    }
}

namespace
{
    namespace MenuModeHandler
    {
        // HandleMenuFadeOutIniChange (src: PDB 1.10.155): the shared map has no name at this address.
        void MenuModeHandler_HandleMenuFadeOutIniChange(const Setting& arSetting);
        // HandleMenuFadeInIniChange (src: PDB 1.10.155): the shared map has no name at this address.
        void MenuModeHandler_HandleMenuFadeInIniChange(const Setting& arSetting);

        // src: PDB 1.10.155 (base; the size, 0x8)
        class MenuModeCounterListener : public BSTEventSink<MenuModeCounterChangedEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                      BSTEventSource<MenuModeCounterChangedEvent>* __formal);
        };

        extern MenuModeCounterListener MenuModeHandler_MenuListener;  // MenuModeHandler::MenuListener

        // src: PC_PDB_2019 0x140c8f7f0
        void InitSDM()
        {
            AutoMemContext memContext(MC_AUDIO_SOUND, false, __FILE__, __LINE__);

            MenuModeHandler_PausesRadio.Clear(false);
            MenuModeHandler_PausesRadio.AddElement(InterfaceStrings::QConsole());
            MenuModeHandler_PausesRadio.AddElement(InterfaceStrings::QConsoleNativeUIMenu());
            MenuModeHandler_PausesRadio.AddElement(InterfaceStrings::QPauseMenu());

            MenuModeHandler_PlayerIgnoresMenu.Clear(false);
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QBarterMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QBookMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QContainerMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QExamineMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QLevelUpMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QLockpickingMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QSleepWaitMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QSPECIALMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QTerminalMenu());
            MenuModeHandler_PlayerIgnoresMenu.AddElement(InterfaceStrings::QTutorialMenu());

            MenuModeHandler_AudioIgnoresMenu.Clear(false);
            MenuModeHandler_AudioIgnoresMenu.AddElement(InterfaceStrings::QFaderMenu());
            MenuModeHandler_AudioIgnoresMenu.AddElement(InterfaceStrings::QMainMenu());
            MenuModeHandler_AudioIgnoresMenu.AddElement(InterfaceStrings::QPipboyOpeningSequenceMenu());
            MenuModeHandler_AudioIgnoresMenu.AddElement(InterfaceStrings::QCreationClubMenu());

            SettingHandlerMap::InstallSettingHandler(&fMenuModeFadeOutTime, &MenuModeHandler_HandleMenuFadeOutIniChange);
            SettingHandlerMap::InstallSettingHandler(&fMenuModeFadeInTime, &MenuModeHandler_HandleMenuFadeInIniChange);

            MenuModeHandler_PausableUICats.Clear(false);

            BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(SNCT_ID, SoundCategoryFormVisit());  // SNCT_ID

            BSScrapArray<BSFixedString> menusToCheck;
            menusToCheck.Add(InterfaceStrings::QConsole());
            menusToCheck.Add(InterfaceStrings::QConsoleNativeUIMenu());
            menusToCheck.Add(InterfaceStrings::QMessageBoxMenu());

            for (BSFixedString& menuName : menusToCheck)
            {
                if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->GetMenuOpen(menuName))
                {
                    MenuModeCounterChangedEvent event(menuName, true);
                    MenuModeHandler_MenuListener.ProcessEvent(event, 0);
                }
            }

            BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->BSTEventSource<MenuModeCounterChangedEvent>::RegisterSink(&MenuModeHandler_MenuListener);
        }
    }
}
}   // namespace ns_MenuModeHandler_InitSDM
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c90be0  game/audio/TESAudio.cpp:1274
namespace ns_RegisterAcousticChildMarker {
// src: PC_PDB_2019 0x140c90be0


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }
    operator unsigned int() const { return handle; }

    unsigned int handle;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

extern char BSTScatterTableKernel_deadbeef_5[];
extern BSSpinLock AcousticChildLock;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel() {}
    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140c95bf0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class T>
class BSTSet;

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_5)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

protected:
    friend class BSTSet<typename Kernel::Key>;
    ~BSTScatterTableBase();
    bool SetAtImpl(const typename Kernel::Key& key, const typename Kernel::Value& value);

private:
    void Rehash();
};

template <class T>
class BSTSet {
public:
    bool Insert(const T& key) { return table.SetAtImpl(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<T>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace {

class ChildMarkerSet : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSet<BSPointerHandle<TESObjectREFR> > markers;
};

}  // namespace

typedef BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> > AcousticChildMapTable;

extern AcousticChildMapTable AcousticChildMarkerMap_at_8;

namespace {

void RegisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef)
{
    BSTSmartPointer<ChildMarkerSet> spset;
    if (aSpaceRef == BSUntypedPointerHandle_21_5_hNull || aMarkerRef == BSUntypedPointerHandle_21_5_hNull)
        return;

    {
        BSAutoLock<BSSpinLock> lock(AcousticChildLock);
        if (!AcousticChildMarkerMap_at_8.GetAtImpl(aSpaceRef, spset)) {
            spset = new ChildMarkerSet();
            AcousticChildMarkerMap_at_8.SetAt(aSpaceRef, spset);
        }
        spset->markers.Insert(aMarkerRef);
    }
}

}  // namespace
}   // namespace ns_RegisterAcousticChildMarker

// @f4 0x140c90e40  game/audio/TESAudio.cpp:1292
namespace ns_UnregisterAcousticChildMarker {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, BSUntypedPointerHandle<21,5>>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed) throw();
}

namespace
{
    // src: PC_PDB_2019 (BSTSet<BSPointerHandle<TESObjectREFR>>: its capacity at 0x4, the free count at 0x8, the entries at 0x20)
    class ChildMarkerHandleSet
    {
    public:
        struct Entry;

        bool Remove(const BSPointerHandle<TESObjectREFR>& akKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            AlwaysMatchFunctor kFunctor;
            return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(pEntries, uiHash, akKey, kFunctor);
        }

        unsigned int size() const { return uiCapacity - uiFree; }

        bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(Entry* apEntries, unsigned int auiHash, const BSPointerHandle<TESObjectREFR>& akKey, AlwaysMatchFunctor& arFunctor) throw();   // ConditionalRemoveAt<AlwaysMatchFunctor>

        unsigned int uiPad00;      // 0x00
        unsigned int uiCapacity;   // 0x04
        unsigned int uiFree;       // 0x08
        unsigned int uiGood;       // 0x0c
        const void* pSentinel;     // 0x10
        unsigned __int64 uiPad18;  // 0x18
        Entry* pEntries;           // 0x20
    };

    // The child markers of one acoustic parent marker: a reference count, then the set of child references.
    class ChildMarkerSet
    {
    public:
        ~ChildMarkerSet() { BSTScatterTableBase_dtor_PipboyMapData(&kChildren); }

        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        static void BSTScatterTableBase_dtor_PipboyMapData(void* apSet) throw();   // ~BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>>>

        volatile long iRefCount;   // 0x00
        char cPad04[0x10 - 0x04];
        ChildMarkerHandleSet kChildren;   // 0x10: BSTSet<BSPointerHandle<TESObjectREFR>>
    };

    // src: PC_PDB_2019 (BSTSmartPointer<ChildMarkerSet, BSTSmartPointerIntrusiveRefCount>)
    class ChildMarkerSetPointer
    {
    public:
        ChildMarkerSetPointer() : pObject(0) {}
        ~ChildMarkerSetPointer()
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }

        ChildMarkerSetPointer& operator=(const ChildMarkerSetPointer& arPointer)
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld != arPointer.pObject)
            {
                ChildMarkerSet* pNew = arPointer.pObject;
                if (pNew)
                    _InterlockedIncrement(&pNew->iRefCount);
                pObject = pNew;
                if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                    delete pOld;
            }
            return *this;
        }

        ChildMarkerSet* pObject;
    };

    // src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>>: its capacity at
    // 0x0c, the end marker at 0x18, the entries at 0x28)
    class ChildMarkerMap
    {
    public:
        struct Entry
        {
            BSPointerHandle<TESObjectREFR> kKey;   // 0x00
            ChildMarkerSetPointer spValue;         // 0x08
            Entry* pNext;                          // 0x10
        };

        // Copies the parent's value out; false when the parent has none.
        bool GetAt(const BSPointerHandle<TESObjectREFR>& akKey, ChildMarkerSetPointer& arValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            const Entry* pEntry = Find(akKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arValue = pEntry->spValue;
            return bFound;
        }

        bool Remove(const BSPointerHandle<TESObjectREFR>& akKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            AlwaysMatchFunctor kFunctor;
            return kTable.BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(kTable.pEntries, uiHash, akKey, kFunctor);
        }

    private:
        const Entry* Find(const BSPointerHandle<TESObjectREFR>& akKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (kTable.pEntries)
            {
                const Entry* pEntry = &kTable.pEntries[auiHash & (kTable.uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey.iBits == akKey.iBits)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != kTable.pEndMarker);
                }
            }
            return pFound;
        }

        // src: PC_PDB_2019 (BSTScatterTableKernel: its capacity at 0x4, the end marker at 0x10, the entries at 0x20)
        class Kernel
        {
        public:
            bool BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(Entry* apEntries, unsigned int auiHash, const BSPointerHandle<TESObjectREFR>& akKey, AlwaysMatchFunctor& arFunctor) throw();   // ConditionalRemoveAt<AlwaysMatchFunctor>

            unsigned int uiPad00;      // 0x00
            unsigned int uiCapacity;   // 0x04
            unsigned int uiFree;       // 0x08
            unsigned int uiGood;       // 0x0c
            Entry* pEndMarker;         // 0x10
            unsigned __int64 uiPad18;  // 0x18
            Entry* pEntries;           // 0x20
        };

        void* pUnknown00;
        Kernel kTable;   // 0x08
    };
}

extern BSSpinLock AcousticChildLock;        // AcousticChildLock
extern ChildMarkerMap AcousticChildMarkerMap;    // the child markers of each acoustic parent marker

namespace
{
    // Unregisters a child marker from its acoustic parent marker, and forgets the parent once it has none left.
    // src: PC_PDB_2019 0x140c90e40
    void UnregisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef)
    {
        ChildMarkerSetPointer spChildren;
        BSAutoLock<BSSpinLock> kLock(AcousticChildLock);
        if (AcousticChildMarkerMap.GetAt(aSpaceRef, spChildren))
        {
            spChildren.pObject->kChildren.Remove(aMarkerRef);
            if (spChildren.pObject->kChildren.size() == 0)
                AcousticChildMarkerMap.Remove(aSpaceRef);
        }
    }
}
}   // namespace ns_UnregisterAcousticChildMarker

// @f4 0x140c90ff0  game/audio/TESAudio.cpp:1309
namespace ns_UpdateAcousticChildMarkers {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, BSUntypedPointerHandle<21,5>>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed) throw();
}

namespace
{
    // The child markers of one acoustic parent marker: a reference count, then the set of child references.
    class ChildMarkerSet
    {
    public:
        ~ChildMarkerSet() { BSTScatterTableBase_dtor_PipboyMapData(&kChildren); }

        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        static void BSTScatterTableBase_dtor_PipboyMapData(void* apSet) throw();   // ~BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>>>

        volatile long iRefCount;   // 0x00
        char cPad04[0x10 - 0x04];
        char kChildren[0x30];      // 0x10: BSTSet<BSPointerHandle<TESObjectREFR>>
    };

    // The lambda that turns each child marker on or off: it captures the flag by reference.
    struct ActivateChildMarker
    {
        bool* pbActivate;
    };

    // src: PC_PDB_2019 (BSTSetBase<...>::SetForEachConstShimFunctor<lambda>: holds the lambda by pointer)
    struct SetForEachConstShimFunctor
    {
        ActivateChildMarker* pFunctor;
    };

    // BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>> traits>::ForEachImpl<SetForEachConstShimFunctor<lambda>>
    void BSTScatterTableBase_ForEachImpl_lambda_34daa4db(void* apSet, const SetForEachConstShimFunctor& arFunctor) throw();

    // src: PC_PDB_2019 (BSTSmartPointer<ChildMarkerSet, BSTSmartPointerIntrusiveRefCount>)
    class ChildMarkerSetPointer
    {
    public:
        ChildMarkerSetPointer() : pObject(0) {}
        ~ChildMarkerSetPointer()
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }

        ChildMarkerSetPointer& operator=(const ChildMarkerSetPointer& arPointer)
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld != arPointer.pObject)
            {
                ChildMarkerSet* pNew = arPointer.pObject;
                if (pNew)
                    _InterlockedIncrement(&pNew->iRefCount);
                pObject = pNew;
                if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                    delete pOld;
            }
            return *this;
        }

        ChildMarkerSet* pObject;
    };

    // src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>>: its capacity at
    // 0x0c, the end marker at 0x18, the entries at 0x28)
    class ChildMarkerMap
    {
    public:
        struct Entry
        {
            BSPointerHandle<TESObjectREFR> kKey;   // 0x00
            ChildMarkerSetPointer spValue;         // 0x08
            Entry* pNext;                          // 0x10
        };

        // Copies the parent's value out; false when the parent has none.
        bool GetAt(const BSPointerHandle<TESObjectREFR>& akKey, ChildMarkerSetPointer& arValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            const Entry* pEntry = Find(akKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arValue = pEntry->spValue;
            return bFound;
        }

    private:
        const Entry* Find(const BSPointerHandle<TESObjectREFR>& akKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey.iBits == akKey.iBits)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
                }
            }
            return pFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };
}

extern BSSpinLock AcousticChildLock;        // AcousticChildLock
extern ChildMarkerMap AcousticChildMarkerMap;    // the child markers of each acoustic parent marker

namespace
{
    // Turns the child markers of an acoustic parent marker on or off.
    // src: PC_PDB_2019 0x140c90ff0
    void UpdateAcousticChildMarkers(BSPointerHandle<TESObjectREFR> aSpaceRef, bool aActivate)
    {
        ChildMarkerSetPointer spChildren;
        BSAutoLock<BSSpinLock> kLock(AcousticChildLock);
        if (AcousticChildMarkerMap.GetAt(aSpaceRef, spChildren))
        {
            ActivateChildMarker kActivate = { &aActivate };
            SetForEachConstShimFunctor kShim = { &kActivate };
            BSTScatterTableBase_ForEachImpl_lambda_34daa4db(spChildren.pObject->kChildren, kShim);
        }
    }
}
}   // namespace ns_UpdateAcousticChildMarkers

// @f4 0x140c93c50  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_ea1aad2f {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

private:
    const char* data;
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& name);
};

struct MenuModeCounterChangedEvent {
    explicit MenuModeCounterChangedEvent(const BSFixedString& name) : menuName(name), entering(true) {}

    BSFixedString menuName;
    bool entering;
};

class MenuModeEventSource;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuModeEventSource MenuModeHandler_MenuListener;

void MenuModeHandler_MenuModeCounterListener_ProcessEvent(MenuModeEventSource* source, const MenuModeCounterChangedEvent& message, bool defer);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const {
        T const* first = 0;
        if (size)
            first = static_cast<T const*>(data);
        return first;
    }

    T const* end() const {
        T const* last = 0;
        if (size)
            last = static_cast<T const*>(data) + size;
        return last;
    }
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct NotifyOpenMenu {
    BSContainer::ForEachResult operator()(const BSFixedString& menu) const {
        if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->GetMenuOpen(menu)) {
            MenuModeCounterChangedEvent message(menu);
            MenuModeHandler_MenuModeCounterListener_ProcessEvent(&MenuModeHandler_MenuListener, message, false);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c93c50
template <> template <>
BSContainer::ForEachResult BSTArray<BSFixedString, BSScrapArrayAllocator>::ForEach(const NotifyOpenMenu& functor)
{
    const BSFixedString* current = begin();
    const BSFixedString* last = end();
    for (; current != last; ++current) {
        if (functor(*current) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_ea1aad2f

// @f4 0x140c99490  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5856d309_operator_call {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a stale handle is cleared and gives nothing.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// src: f4decomp_symbols.json (RefrAudioUtils::ControlParentedMarkers)
namespace RefrAudioUtils {
void ControlParentedMarkers(TESObjectREFR& arRef, bool abP1, bool abP2);
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Unknown_Handle;

// The lambda that updates the markers parented to each reference of the set.  src: PC_PDB_2019 0x140c91380
struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(Unknown_Handle aMarkerRef) const
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aMarkerRef, spref);
        if (spref.m_pObject) {
            RefrAudioUtils::ControlParentedMarkers(*spref.m_pObject, false, true);
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }
};

// BSTSetBase<...>::SetForEachConstShimFunctor<lambda>: hands each key of the set to the lambda.
struct Unknown_Shim {
    BSContainer::ForEachResult BSTSetBase_SetForEachConstShimFunctor_lambda_5856d309_operator_call(const Unknown_Handle& akKey, const Unknown_Handle&) const;

    const Unknown_Lambda& functor;
};

// src: PC_PDB_2019 0x140c99490
BSContainer::ForEachResult Unknown_Shim::BSTSetBase_SetForEachConstShimFunctor_lambda_5856d309_operator_call(const Unknown_Handle& akKey, const Unknown_Handle&) const
{
    return functor(akKey);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5856d309_operator_call

// @f4 0x140c9bed0  game/audio/TESAudio.cpp:2414
namespace ns_TESAudio_DuckingMgmt_InstancedIni_HandleINIChange {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry {
    bool IsOccupied() const { return pNext != 0; }

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    bool GetValue(const K& akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->IsOccupied()) {
                do {
                    if (pEntry->key == akKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            arValue = pResult->value;
        return bFound;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiCapacity;   // +0x0C
    uint32_t uiFree;       // +0x10
    uint32_t uiGood;       // +0x14
    Entry* pSentinel;      // +0x18
    uint64_t uiPad20;
    Entry* pEntries;       // +0x28
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni {
public:
    virtual void Unknown00(const Setting& arSetting) = 0;  // the only slot; pure in this class

    static void HandleINIChange(const Setting& arSetting);
};
}
}

extern BSTHashMap<const Setting*, TESAudio::DuckingMgmt::InstancedIni*> TESAudio_DuckingMgmt_InstancedIni_IILookupMap;  // instance for each setting
extern BSSpinLock TESAudio_DuckingMgmt_InstancedIni_IILookupLock;  // guards TESAudio_DuckingMgmt_InstancedIni_IILookupMap

// src: PC_PDB_2019 0x140c9bed0
void TESAudio::DuckingMgmt::InstancedIni::HandleINIChange(const Setting& arSetting)
{
    BSAutoLock<BSSpinLock> kAutoLock(TESAudio_DuckingMgmt_InstancedIni_IILookupLock);
    InstancedIni* pIni = 0;
    if (TESAudio_DuckingMgmt_InstancedIni_IILookupMap.GetValue(&arSetting, pIni) && pIni)
        pIni->Unknown00(arSetting);
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_HandleINIChange

// @f4 0x140c9cb80  game/audio/TESAudio.cpp:868
namespace ns_TESAudioInitialLoadListener_ProcessEvent {
// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // Frees the buffer and empties the array.
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};




// src: PC_PDB_2019 (BGSReverbParameters: its BSIReverbType at 0x20)
class BGSReverbParameters
{
public:
    char cFormData[0x20];
    BSIReverbType kReverbType;   // 0x20
};

// src: PC_PDB_2019 (BGSSoundCategory: its BSISoundCategory at 0x30)
class BGSSoundCategory
{
public:
    char cFormData[0x30];
    BSISoundCategory kSoundCategory;   // 0x30
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    void SetSpeedOfSound(float afSpeed);
    void ApplyReverbType(unsigned char aeType, const BSIReverbType* apReverb, unsigned __int64 auiFadeTime);
};

// src: PC_PDB_2019 (BSSoundCategoryHandle)
class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeTime);

    BSISoundCategory* pCategory;
};

// Not in the shared symbol map under their own names: BSAudioManager::QPlatformInstance,
// BGSAudio::QNonDialogVoiceSoundCategory and BGSAudio::QMasterSoundCategory.
BSAudioManager* BSAudioManager_QInstance();
BGSSoundCategory* BGSAudio_QNonDialogVoiceSoundCategory();
BGSSoundCategory* BGSAudio_QMasterSoundCategory();

namespace BGSAudio
{
    float QPipboyRadioMinFrequency();
    BGSReverbParameters* QPlayerVoiceHelmetReverb();
    void RegisterAllKeywordMappings();
}

namespace TESAudio
{
    class ScriptedMusicState;

    void ApplyAllCategoryPrefSettings();
}

// TESObjectREFR_Events::UnregisterForLoadGame (not in the shared symbol map under its own name).
void TESObjectREFR_Events_RegisterForLoadGame(TESAudio::ScriptedMusicState* apListener);

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1,
};

template <class Event>
class BSTEventSource;


template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct BGSHotloadCompletedEvent;

namespace MainStatus
{
    // src: PC_PDB_2019 (MainStatus::StageEvent)
    struct StageEvent
    {
        enum Stage
        {
            STAGE_DATA_LOADED = 2,
        };

        Stage eStage;
    };
}

// The lambda in TESAudio.cpp that handles each sound output model form.
class lambda_4d88665955b24f4419cc9141728c4f9c
{
};

// src: PC_PDB_2019 (TESDataHandler: the hotload event source)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>
{
public:
    // ForEachFormOfType<lambda_4d88665955b24f4419cc9141728c4f9c> (not in the shared symbol map under its own name).
    void ForEachFormOfType(unsigned int auiFormType, lambda_4d88665955b24f4419cc9141728c4f9c& arFunctor);
};

extern bool ESMLoaded;                                          // ESMLoaded
extern BSISoundCategory* NonDialogSubCategory_pNonDialogVoiceCategory;                             // NonDialogSubCategory::pNonDialogVoiceCategory
extern BSTArray<BSISoundOutputModel*> PlayerOPMMgr_OPMArray;                // PlayerOPMMgr::OPMArray
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;                               // TESDataHandler::pinstanceS
extern BSTEventSink<BGSHotloadCompletedEvent> PlayerOPMMgr_TheHotloadRefresher;        // PlayerOPMMgr::TheHotloadRefresher
extern BSSpinLock AllAudioPauseLock;                                    // AllAudioPauseLock
extern int AllAudioPauseCount;                                           // AllAudioPauseCount
extern TESAudio::ScriptedMusicState* BSTSingletonSDMBase_pinstanceS_TESAudio;                 // TESAudio::ScriptedMusicState::pinstanceS
extern void* pNoActivationSound;                                         // pNoActivationSound

namespace
{
    void ScrubSettings();

    namespace MenuModeHandler
    {
        void InitSDM();
    }

    // src: PC_PDB_2019 (TESAudioInitialLoadListener)
    class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent& akEvent, BSTEventSource<MainStatus::StageEvent>* apSource);
    };

    // Once the data files are loaded: sets up the audio from the default objects (radio speed, helmet reverb, keyword
    // mappings, category settings), gathers the output models, listens for hotloads, unpauses the master category if
    // the audio is paused and drops the music state's load-game registration.
    // src: PC_PDB_2019 0x140c9cb80
    BSEventNotifyControl TESAudioInitialLoadListener::ProcessEvent(const MainStatus::StageEvent& akEvent,
                                                                    BSTEventSource<MainStatus::StageEvent>* apSource)
    {
        ScopedMemoryContext kContext(0x2f);
        if (akEvent.eStage == MainStatus::StageEvent::STAGE_DATA_LOADED)
        {
            ESMLoaded = true;
            BSAudioManager_QInstance()->SetSpeedOfSound(BGSAudio::QPipboyRadioMinFrequency());
            BGSSoundCategory* pNonDialog = BGSAudio_QNonDialogVoiceSoundCategory();
            NonDialogSubCategory_pNonDialogVoiceCategory = pNonDialog ? &pNonDialog->kSoundCategory : 0;
            BGSReverbParameters* pReverb = BGSAudio::QPlayerVoiceHelmetReverb();
            BSAudioManager_QInstance()->ApplyReverbType(1, pReverb ? &pReverb->kReverbType : 0, 0);
            BGSAudio::RegisterAllKeywordMappings();
            ScrubSettings();
            TESAudio::ApplyAllCategoryPrefSettings();
            MenuModeHandler::InitSDM();
            PlayerOPMMgr_OPMArray.Clear();
            lambda_4d88665955b24f4419cc9141728c4f9c kAddOutputModel;
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(SOPM_ID, kAddOutputModel);
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->RegisterSink(&PlayerOPMMgr_TheHotloadRefresher);
            {
                BSAutoLock<BSSpinLock> kLock(AllAudioPauseLock);
                if (AllAudioPauseCount > 0)
                {
                    BGSSoundCategory* pMaster = BGSAudio_QMasterSoundCategory();
                    if (pMaster)
                    {
                        BSISoundCategory* pMasterCategory = &pMaster->kSoundCategory;
                        if (pMasterCategory)
                        {
                            BSSoundCategoryHandle kHandle(pMasterCategory);
                            kHandle.Pause(false, 0);
                        }
                    }
                }
            }
            TESObjectREFR_Events_RegisterForLoadGame(BSTSingletonSDMBase_pinstanceS_TESAudio);
            pNoActivationSound = 0;
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace ns_TESAudioInitialLoadListener_ProcessEvent

// @f4 0x140c9d3b0  game/audio/TESAudio.cpp:2406
namespace ns_TESAudio_DuckingMgmt_InstancedIni_RegisterII {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}



template <class K>
struct BSTScatterTableDefaultHashPolicy;


template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;
    typedef typename Traits::entry_type Entry;

    struct NoOpPreviousValueFunctor {
    };

    template <class F>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const K& akKey, const V& akValue, F& arFunctor);

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad18;
    Entry* pEntries;
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni;
}
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;

    static unsigned int CalculateHash(const K& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        return uiHash;
    }

private:
    friend class TESAudio::DuckingMgmt::InstancedIni;
    void Rehash();
};

typedef BSTScatterTableTraits<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const Setting*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTScatterTableDefaultKVStorage> >, 8>
    IniMapTraits;

class IniMap {
public:
    uint64_t uiPad00;
    BSTScatterTableBase<IniMapTraits> kTable;
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni {
public:
    virtual void Unknown00(const Setting& arSetting) = 0;

protected:
    static void RegisterII(const Setting* apINI, InstancedIni* apInstance);
};
}
}

extern IniMap TESAudio_DuckingMgmt_InstancedIni_IILookupMap;      // instance for each setting
extern BSSpinLock TESAudio_DuckingMgmt_InstancedIni_IILookupLock;  // guards TESAudio_DuckingMgmt_InstancedIni_IILookupMap

// src: PC_PDB_2019 0x140c9d3b0
void TESAudio::DuckingMgmt::InstancedIni::RegisterII(const Setting* apINI, InstancedIni* apInstance)
{
    const Setting* pKey = apINI;
    BSAutoLock<BSSpinLock> kAutoLock(TESAudio_DuckingMgmt_InstancedIni_IILookupLock);
    unsigned int uiHash = BSTScatterTableBase<IniMapTraits>::CalculateHash(pKey);
    BSTScatterTableKernel<IniMapTraits>::NoOpPreviousValueFunctor kFunctor;
    while (!TESAudio_DuckingMgmt_InstancedIni_IILookupMap.kTable.SetAt(TESAudio_DuckingMgmt_InstancedIni_IILookupMap.kTable.pEntries, uiHash, apINI, apInstance, kFunctor))
        TESAudio_DuckingMgmt_InstancedIni_IILookupMap.kTable.Rehash();
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_RegisterII
