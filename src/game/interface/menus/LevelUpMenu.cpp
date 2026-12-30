// Functions of game/interface/menus/LevelUpMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <stddef.h>
#include <type_traits>
#include <cstdint>
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AllocatorStub.h"
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/Task.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "types/IUIMessageData.h"
#include "types/ControlMap.h"
#include "types/HUDModeType.h"
#include "types/BGSPerk.h"
#include "types/IPromptMenuRequest.h"
#include "types/BSInputEnableManager.h"
#include "types/PerkAccumulatorFunc.h"
#include "types/BSInputEnableLayer.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "shared/BGSSaveLoadManager.h"

// @f4 0x140b37fc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LevelUpMenu_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LevelUpMenu_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_LevelUpMenu_lambda_3917b636_operator_call

// @f4 0x140b38010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LevelUpMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_LevelUpMenu_lambda_4b841932_operator_call

// @f4 0x140b38350  game/interface/menus/LevelUpMenu.cpp:185
namespace ns_LevelUpMenu_dtor {
struct LevelUpMenu;
struct Object2;
struct BSGFxShaderFXTarget;
struct Object4;
struct Object5;
struct Object6;

struct LevelUpMenu
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0xc8];
    void* me0;
    unsigned char me8;
    uint8_t pade9[0x1f];
    Object5* pInfoCard_mc__Myptr;
    Object4* pSelectionRect_mc__Myptr;
    BSGFxShaderFXTarget* pXPMeter_mc__Myptr;
    unsigned char m120;
    uint8_t pad121[0x17];
    unsigned char m138;
    uint8_t pad139[0x17];
    unsigned char m150;
    uint8_t pad151[0x17];
    unsigned char m168;
    uint8_t pad169[0x20];
    unsigned char bFromPipboy;
    unsigned char bPerkAdded;
};

struct Object2
{
    uint8_t pad0[0x1e1];
    unsigned char m1e1;
};

struct BSGFxShaderFXTarget
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern Object2* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern unsigned char BSTEventSink_PerkAdded_Event_vftable[];
extern unsigned char LevelUpMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char LevelUpMenu_vftable_BSInputEventUser[];
extern unsigned char LevelUpMenu_vftable[];
extern void* pSaveLoadManager;
extern void* pPlayer_2;
void* PerkAdded_UnregisterSink(void*);
void GameMenuBase_dtor(LevelUpMenu*);
void* BGSSaveLoadManager_QueueSaveLoadTask(void*, int);
int PlayerCharacter_GetDifficultyLevel(void*);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Object6*, void*);
void* BSScaleformExternalTexture_dtor(void*);
void* BSScaleformExternalTexture_ReleaseTexture(void*);

void LevelUpMenu_dtor(LevelUpMenu* apThis)
{
    apThis->m0 = LevelUpMenu_vftable_SWFToCodeFunctionHandler;
    apThis->m10 = LevelUpMenu_vftable_BSInputEventUser;
    apThis->me0 = LevelUpMenu_vftable;
    if (apThis->bPerkAdded != 0)
    {
        int result = PlayerCharacter_GetDifficultyLevel(pPlayer_2);
        if (result != 6)
        {
            if (apThis->bFromPipboy != 0)
            {
                BSTSingletonSDMBase_pinstanceS_PipboyManager->m1e1 = 1;
            }
            else
            {
                BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, BGSSaveLoadManager::QUEUED_AUTO_SAVE);
            }
        }
    }
    PerkAdded_UnregisterSink(&apThis->me0);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m120);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m138);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m150);
    BSScaleformExternalTexture_ReleaseTexture(&apThis->m168);
    BSScaleformExternalTexture_dtor(&apThis->m168);
    BSScaleformExternalTexture_dtor(&apThis->m150);
    BSScaleformExternalTexture_dtor(&apThis->m138);
    BSScaleformExternalTexture_dtor(&apThis->m120);
    if (apThis->pXPMeter_mc__Myptr != 0)
    {
        apThis->pXPMeter_mc__Myptr->vf0(1);
    }
    if (apThis->pSelectionRect_mc__Myptr != 0)
    {
        apThis->pSelectionRect_mc__Myptr->vf0(1);
    }
    if (apThis->pInfoCard_mc__Myptr != 0)
    {
        apThis->pInfoCard_mc__Myptr->vf0(1);
    }
    Object6* sub = (Object6*)&apThis->me8;
    uint8_t flags = (uint8_t)(sub->m8 >> 6);
    if (flags & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    apThis->me0 = BSTEventSink_PerkAdded_Event_vftable;
    GameMenuBase_dtor(apThis);
}
}   // namespace ns_LevelUpMenu_dtor

// @f4 0x140b384e0  game/interface/menus/LevelUpMenu.cpp:284
namespace ns_LevelUpMenu_ProcessMessage {
enum UI_MESSAGE_TYPE { kUpdate, kShow, kReshow, kHide };
enum UI_MESSAGE_RESULTS { kHandled, kIgnore, kPassOn };
class UIMessage {
public:
  virtual ~UIMessage();
  virtual IUIMessageData *QData();
  virtual const IUIMessageData *QData() const;
  BSFixedString menu;
  UI_MESSAGE_TYPE type;
};
class BSUIMessageData : public IUIMessageData {
public:
  void *string;
  BSFixedString fixedString;
  union {
    unsigned u;
    void *p;
    float f;
    bool b;
  } data;
};
class UIMessageQueue {
public:
  void AddMessage(const BSFixedString &, UI_MESSAGE_TYPE);
};
namespace InterfaceStrings {
const BSFixedString &QVignetteMenu();
const BSFixedString &QClosingAllMenus();
const BSFixedString &QLevelUpMenu();
const BSFixedString &QRefreshMenu();
} // namespace InterfaceStrings
namespace UserEvents {
enum INPUT_CONTEXT_ID { kBasicMenuNav = 1, kThumbNav = 2, kLevelupMenu = 22, kLevelupMenuPrevNext = 23 };
}
namespace HUDMode {
const HUDModeType &QSpecialMode();
}
extern void SendHUDMessage_PopHudMode(const HUDModeType &);
extern void SendHUDMessage_PushHudMode(const HUDModeType &);
extern bool BSSoundHandle_Stop(BSSoundHandle *);
class PipboyManager {
public:
  void RaisePipboy();
};
namespace UIUtils {
void PlayMenuSound(const char *);
}
class BGSSaveLoadManager {
public:
  void BufferSceneScreenShot();
};
extern BGSSaveLoadManager *pSaveLoadManager;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_PipboyManager;
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    bool Invoke(void *, Value *, const char *, const Value *, size_t, bool);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *pData;
  size_t DataAux;
  void Invoke(const char *method) {
    pObjectInterface->Invoke(pData, 0, method, 0, 0, (Type & 0x8f) == 10);
  }
};
} // namespace GFx
} // namespace Scaleform
class IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &);
  char inputState[0x18];
  Scaleform::GFx::Value menuObj;
  char movieState[0x18];
  enum { kAlwaysOpen = 1u << 1 };
  unsigned menuFlags;
};
class LevelUpMenu : public IMenu {
public:
  char displayAndTextureState[0x180 - sizeof(IMenu)];
  BSSoundHandle hPerkSound;
  bool bTexturesRegistered, bFromPipboy;
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &);
};
// src: PC_PDB_2019 0x140b384e0
UI_MESSAGE_RESULTS LevelUpMenu::ProcessMessage(UIMessage &arMessage) {
  using namespace UserEvents;
  UI_MESSAGE_RESULTS result = kPassOn;
  switch (arMessage.type) {
  case kUpdate:
    if (arMessage.menu.pData == InterfaceStrings::QLevelUpMenu().pData &&
        static_cast<BSUIMessageData *>(arMessage.QData())->fixedString.pData ==
            InterfaceStrings::QRefreshMenu().pData)
      menuObj.Invoke("InvalidateGrid");
    break;
  case kShow:
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(kBasicMenuNav);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(kThumbNav);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(kLevelupMenu);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(kLevelupMenuPrevNext);
    SendHUDMessage_PushHudMode(HUDMode::QSpecialMode());
    if (arMessage.QData())
      bFromPipboy = static_cast<BSUIMessageData *>(arMessage.QData())->data.b;
    if (bFromPipboy)
      menuFlags |= kAlwaysOpen;
    else
      pSaveLoadManager->BufferSceneScreenShot();
    UIUtils::PlayMenuSound("UIPerkMenuEnter");
    break;
  case kHide: {
    UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QVignetteMenu(), kHide);
    BSSoundHandle_Stop(&hPerkSound);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(kBasicMenuNav);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(kThumbNav);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(kLevelupMenu);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(kLevelupMenuPrevNext);
    SendHUDMessage_PopHudMode(HUDMode::QSpecialMode());
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager)
      BSTSingletonSDMBase_pinstanceS_PipboyManager->RaisePipboy();
    if (arMessage.QData() && (static_cast<BSUIMessageData *>(arMessage.QData())->data.b ||
                              static_cast<BSUIMessageData *>(arMessage.QData())->fixedString.pData !=
                                  InterfaceStrings::QClosingAllMenus().pData))
      menuFlags &= ~kAlwaysOpen;
    else
      UIUtils::PlayMenuSound("UIPerkMenuExit");
    break;
  }
  default:
    result = IMenu::ProcessMessage(arMessage);
  }
  return result;
}
}   // namespace ns_LevelUpMenu_ProcessMessage

// @f4 0x140b38720  game/interface/menus/LevelUpMenu.cpp:357
void LevelUpMenu_InitTextures();

void LevelUpMenu_PreDisplay(void)
{
    LevelUpMenu_InitTextures();
    return;
}

// @f4 0x140b38730  game/interface/menus/LevelUpMenu.cpp:427
namespace ns_LevelUpMenu_AdvanceMovie {
void IMenu_AdvanceMovie();
char* BSScaleformExternalTexture_QGamebryoTexture(char*);
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LevelUpMenu_AdvanceMovie(char* self)
{
    IMenu_AdvanceMovie();
    uint8_t value2 = *((self + 0x188));
    if (value2 == 0) {
        uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0xF0));
        uint32_t value4 = value3 & 0x8f;
        if (value4 == 0xA) {
            char* result5 = BSScaleformExternalTexture_QGamebryoTexture((self + 0x120));
            if (result5 != 0) {
                char* result6 = BSScaleformExternalTexture_QGamebryoTexture((self + 0x138));
                if (result6 != 0) {
                    char* result7 = BSScaleformExternalTexture_QGamebryoTexture((self + 0x150));
                    if (result7 != 0) {
                        char* result8 = BSScaleformExternalTexture_QGamebryoTexture((self + 0x168));
                        if (result8 != 0) {
                            uint32_t value9 = *reinterpret_cast<uint32_t*>((self + 0xF0));
                            char* value10 = *reinterpret_cast<char**>((self + 0xF8));
                            char* value11 = *reinterpret_cast<char**>((self + 0xE8));
                            uint32_t value12 = value9 & 0x8f;
                            bool value13 = value12 == 0xA;
                            Scaleform_GFx_Value_ObjectInterface_Invoke(value11, value10, 0, "onTexturesRegistered", 0, 0, value13);
                            *((self + 0x188)) = 1;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_LevelUpMenu_AdvanceMovie

// @f4 0x140b38800  game/interface/menus/LevelUpMenu.cpp:211
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LevelUpMenu_MapCodeObjectFunctions(char* self)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "RegisterPerkGridComponents", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "PlaySound", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "PlayZoomSound", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "PlayPerkSound", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "StopPerkSound", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "GetPerkInfoByRank", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "GetXPInfo", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "SelectPerk", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "onGridAddedToStage", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "CloseMenu", 9);
}

// @f4 0x140b38c40  game/interface/menus/LevelUpMenu.cpp:497
struct TargetStruct
{
    uint8_t unk00[0xe0];
    uint32_t unkE0;
    uint8_t unkE4[0x94];
    uint8_t unk178;
};

extern "C" bool LevelUpMenu_ShouldHandleEvent(TargetStruct* self)
{
    if ((self->unkE0 & 0x8F) == 0xA)
    {
        if (self->unk178 != 0)
        {
            return true;
        }
    }

    return false;
}

// @f4 0x140b38c70  game/interface/menus/LevelUpMenu.cpp:505
struct InputEvent {
    std::aligned_storage<0x24, 4>::type eventState;
    uint32_t response;
    uint32_t device;
    uint32_t code;
    uint32_t type;
    uint32_t control;
    float x;
    float y;
};

struct InputReceiver {
    void LevelUpMenu_HandleEvent(InputEvent* event);
};

struct InputController {
    std::aligned_storage<0x10, 8>::type controllerState;
    InputReceiver receiver;
};

void LevelUpMenu_ZoomGrid(InputController* controller, float value);
void LevelUpMenu_OnLeftStickInput(InputController* controller, float x, float y);

inline InputController* GetController(InputReceiver* receiver)
{
    return reinterpret_cast<InputController*>(
        receiver - offsetof(InputController, receiver));
}

void InputReceiver::LevelUpMenu_HandleEvent(InputEvent* event)
{
    if (event->type == 12)
        LevelUpMenu_ZoomGrid(GetController(this), event->y);
    if (event->type == 11)
        LevelUpMenu_OnLeftStickInput(GetController(this), event->x, event->y);
    event->response = 2;
}

// @f4 0x140b38f50  game/interface/menus/LevelUpMenu.cpp:553
namespace ns_LevelUpMenu_ProcessEvent {
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* TESObjectREFR_pPlayerRefr;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t LevelUpMenu_ProcessEvent(char* self, char* arEvt)
{
    char* value1 = *reinterpret_cast<char**>(arEvt);
    if (value1 != 0) {
        char* value2 = TESObjectREFR_pPlayerRefr;
        if (value1 == value2) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((self - 0xB8));
            char* value4 = *reinterpret_cast<char**>((self - 0xB0));
            char* value5 = *reinterpret_cast<char**>((self - 0xC0));
            uint32_t value6 = value3 & 0x8f;
            bool value7 = value6 == 0xA;
            Scaleform_GFx_Value_ObjectInterface_Invoke(value5, value4, 0, "InvalidateGrid", 0, 0, value7);
        }
    }
    return Continue;
}
}   // namespace ns_LevelUpMenu_ProcessEvent

// @f4 0x140b395a0  game/interface/menus/LevelUpMenu.cpp:489
namespace ns_LevelUpMenu_SelectPerk {
// The UI manager singleton and its per-frame byte.  src: reasoned name
extern "C" void* pPlayer_2;

// String constants addressed by their image addresses.  src: the executable's literals
extern "C" char str_perkCount[];
extern "C" char str_UIPerkMenuChoosePerkFirstRank[];
extern "C" char str_UIPerkMenuChoosePerk[];

// Per-frame UI bookkeeping.  src: traced callee
extern "C" void PlayerCharacter_SelectPerk(void* ui);

// Reads a named value into the out slot.  src: traced callee
union PerkPayload {
    uint32_t value32;  // +0x10
    uint64_t value64;  // +0x10
    void* object;      // +0x10
};

struct PerkValue {
    void* first;       // +0x00
    int32_t type;      // +0x08
    int32_t pad0c;     // +0x0c
    PerkPayload payload;  // +0x10
};

extern "C" void Scaleform_GFx_Value_ObjectInterface_SetMember(void* manager, void* table, const char* name,
                              PerkValue* value, bool firstRank);

// Releases the value's payload when it owns one.  src: traced callee
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* owner, PerkValue* value, uint64_t payload);

// Pushes a menu name to the UI.  src: traced callee
extern "C" void UIUtils_PlayMenuSound_char(const char* menu);

// The perk-selection menu state.  src: reasoned name
struct LevelUpMenu {
    char pad000[0x20];
    void* MenuObj_pObjectInterface;      // +0x20
    uint32_t MenuObj_Type;   // +0x28
    char pad2c[4];
    void* MenuObj_mValue;      // +0x30
    char pad038[0x152];
    uint8_t bPerkAdded;   // +0x18a
    void SelectPerk(void* unused, unsigned int firstRank);
};

// Selects the perk menu screen and publishes the perk count to it.
// src: reasoned name ("perkCount", "UIPerkMenuChoosePerk")
void LevelUpMenu::SelectPerk(void* auiPerkID, unsigned int auiRank)
{
    PlayerCharacter_SelectPerk(pPlayer_2);

    void* ui = pPlayer_2;
    uint8_t count = *(static_cast<char*>(ui) + 0xcf1);
    bool first = (MenuObj_Type & 0x8f) == 0xa;

    PerkValue value;
    value.first = NULL;
    value.type = 4;
    value.payload.value32 = count;

    Scaleform_GFx_Value_ObjectInterface_SetMember(MenuObj_pObjectInterface, MenuObj_mValue, str_perkCount, &value, first);

    uint8_t flags = static_cast<uint8_t>(static_cast<uint32_t>(value.type) >> 6);
    if ((flags & 1) != 0)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.first, &value, value.payload.value64);

    const char* menu = auiRank == 0 ? str_UIPerkMenuChoosePerkFirstRank : str_UIPerkMenuChoosePerk;
    UIUtils_PlayMenuSound_char(menu);

    bPerkAdded = 1;
}
}   // namespace ns_LevelUpMenu_SelectPerk

// @f4 0x140b398d0  game/interface/menus/LevelUpMenu.cpp:562
namespace ns_LevelUpMenu_PlayPerkSound {
// Stops the object's sound handle (+0x180) and, when the form id names a form of type 0x5f, rebuilds the handle from
// that form's sound data (+0x88 -> +0x20) through the audio manager and plays it. Real names unknown.

struct LocalTESForm
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
    char unk1b[0x88 - 0x1b];
    struct SoundData* sound;   // 88
};

struct SoundData
{
    char unk00[0x20];
    char descriptor[0x10];   // 20
};

LocalTESForm* TESForm_GetFormByNumericID(uint32_t formID);   // LookupFormByID

struct BSSoundHandle
{
    void BSSoundHandle_Stop();   // stop
    void BSSoundHandle_Play();   // play
};

struct AudioManager
{
    void BSAudioManager_GetSoundHandle(BSSoundHandle* handle, void* descriptor, float volume, uint32_t flags, void* extra);
};
AudioManager* BSAudioManager_QInstance();

struct LevelUpMenu
{
    void LevelUpMenu_PlayPerkSound(uint32_t formID);

    char unk000[0x180];
    BSSoundHandle handle;   // 180
};

void LevelUpMenu::LevelUpMenu_PlayPerkSound(uint32_t auiFormID)
{
    SoundData* sound = 0;
    LocalTESForm* form = TESForm_GetFormByNumericID(auiFormID);
    if (form && form->formType == 0x5f)
        sound = form->sound;
    handle.BSSoundHandle_Stop();
    if (sound) {
        BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, sound->descriptor, 0.0f, 0x10, 0);
        handle.BSSoundHandle_Play();
    }
}
}   // namespace ns_LevelUpMenu_PlayPerkSound

// @f4 0x140b39ae0  game/interface/menus/LevelUpMenu.cpp:618
namespace ns_PerkAccumulatorFunc_ctor {
struct PerkAccumulatorFunc
{
    void* rPerkObjArray;
    Task task;
};

void BSTArrayHeapAllocator_ctor(Task* task);
void BSTArrayBase_ctor(uint64_t* state);

PerkAccumulatorFunc* PerkAccumulatorFunc_ctor(PerkAccumulatorFunc* object, void* arPerkArray)
{
    Task* task = &object->task;
    object->rPerkObjArray = arPerkArray;
    BSTArrayHeapAllocator_ctor(task);
    BSTArrayBase_ctor(&task->state);
    return object;
}
}   // namespace ns_PerkAccumulatorFunc_ctor

// @f4 0x140b39b20  game/interface/menus/LevelUpMenu.cpp:622
namespace ns_PerkAccumulatorFunc_operator_call {


class BGSPerk {
public:
    uint8_t pad00[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x06];
    uint8_t formType;
    uint8_t pad1b[0x41];
    uint8_t Data_bHidden;

    bool IsDeleted() const { return (formFlags & 0x20) != 0; }
    bool IsPerkAttainable(TESObjectREFR* refr) const;
    bool GetIsPlayable() const;
};

extern "C" TESObjectREFR* pPlayer_2;

template <class T, class Alloc>
uint32_t SortedFind(const BSTArray<T, Alloc>& arr, const T& val);

class PipboyPerksData {
public:
    static void GetPerkRankInfo(const BGSPerk* perk, const BGSPerk*& outPerk, uint32_t& curRank, uint32_t& maxRank);
};

class PerkAccumulatorFunc {
public:
    uint8_t pad00[0x08];
    BSTArray<const BGSPerk*, BSTArrayHeapAllocator> processed;

protected:
    void CreatePerkObject(const BGSPerk* perk, uint32_t curRank, uint32_t maxRank, bool hasRank);
    void MarkPerkChainProcessed(const BGSPerk* perk);

public:
    uint32_t Visit(const BGSPerk* perk);
};

uint32_t PerkAccumulatorFunc::Visit(const BGSPerk* form) {
    if (!form->IsDeleted() && form->formType == 0x5f) {
        bool shouldAdd;
        {
            const BGSPerk* key = form;
            shouldAdd = form->IsPerkAttainable(pPlayer_2) &&
                        form->Data_bHidden == 0 &&
                        SortedFind(this->processed, key) == static_cast<uint32_t>(-1);
        }
        if (shouldAdd) {
            uint32_t curRank = 0;
            uint32_t uimaxPerkRank = 0;
            const BGSPerk* plowestPerkInChain = nullptr;
            PipboyPerksData::GetPerkRankInfo(form, plowestPerkInChain, curRank, uimaxPerkRank);
            bool hasRank = (curRank != 0);
            if (plowestPerkInChain->GetIsPlayable()) {
                CreatePerkObject(plowestPerkInChain, curRank, uimaxPerkRank, hasRank);
            }
            MarkPerkChainProcessed(plowestPerkInChain);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PerkAccumulatorFunc_operator_call

// @f4 0x140b39c00  game/interface/menus/LevelUpMenu.cpp:656
namespace ns_PerkAccumulatorFunc_CreatePerkObject {
class ActorValueInfo;
class BGSPerk : public TESForm {
public:
  char formComponents[0x38];
  struct PerkData {
    bool trait;
    signed char level, numRanks;
    bool playable, hidden;
  } Data;
  void GetSPECIALForPerk(ActorValueInfo *&, unsigned &) const;
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
};
class PlayerCharacter {
public:
  char referenceBases[0x58];
  ActorValueOwner values;
};
extern PlayerCharacter *pPlayer_2;
extern bool bTEMPGridRowsByLevel_uValue_str;
namespace UIUtils {
unsigned GetSPECIALIndex(const ActorValueInfo *);
}
namespace Scaleform {
class RefCountVImpl {
public:
  void AddRef();
};
namespace GFx {
class Movie;
class Value {
public:
  class ObjectInterface {
  public:
    virtual ~ObjectInterface();
    Movie *movieRoot;
    void ObjectRelease(Value *, void *);
    bool GetElement(void *, unsigned, Value *) const;
    bool SetElement(void *, unsigned, const Value &);
    bool SetMember(void *, const char *, const Value &, bool);
  };
  enum { Undefined = 0, Null = 1, Boolean = 2, Int = 3, Array = 9, DisplayObject = 10, TypeMask = 0x8f };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  union {
    int integer;
    bool boolean;
    void *object;
  } mValue;
  size_t DataAux;
  Value() : pObjectInterface(0), Type(Undefined) {}
  Value(int n) : pObjectInterface(0), Type(Int) { mValue.integer = n; }
  Value(bool b) : pObjectInterface(0), Type(Boolean) { mValue.boolean = b; }
  bool IsManaged(unsigned bit) const { return ((Type >> bit) & 1) != 0; }
  void SetUndefined() {
    if (IsManaged(6)) {
      pObjectInterface->ObjectRelease(this, mValue.object);
      pObjectInterface = 0;
    }
    Type = Undefined;
  }
  ~Value() { SetUndefined(); }
  unsigned GetType() const { return Type & TypeMask; }
  bool SetMember(const char *name, const Value &value) {
    return pObjectInterface->SetMember(mValue.object, name, value, GetType() == DisplayObject);
  }
  void GetElement(unsigned index, Value &result) const {
    pObjectInterface->GetElement(mValue.object, index, &result);
  }
  void SetElement(unsigned index, const Value &value) {
    pObjectInterface->SetElement(mValue.object, index, value);
  }
};
class Movie : public RefCountVImpl {
public:
  void CreateArray(Value *);
  void Release();
};
} // namespace GFx
template <class T> class Ptr {
public:
  T *ptr;
  Ptr(T *p) : ptr(p) {
    if (p)
      p->AddRef();
  }
  ~Ptr() {
    if (ptr)
      ptr->Release();
  }
};
} // namespace Scaleform
typedef Scaleform::GFx::Value Value;
typedef Scaleform::GFx::Movie Movie;
extern void Scaleform_GFx_Movie_CreateObject(Movie *, Value *, const char *, const Value *, unsigned);
class PerkAccumulatorFunc {
  Value &rPerkObjArray;
  struct PerkArray : BSTArrayHeapAllocator, BSTArrayBase {
  } ProcessedPerksA;

protected:
  void PopulateItem(Movie &, Value &, const BGSPerk *, unsigned, unsigned, bool);
  void CreatePerkObject(const BGSPerk *, unsigned, unsigned, bool) throw();
};
// src: PC_PDB_2019 0x140b39c00
void PerkAccumulatorFunc::CreatePerkObject(const BGSPerk *apPerk, unsigned auiCurrRank, unsigned auiMaxRank,
                                           bool abPlayerOwned) throw() {
  if (!apPerk)
    return;
  ActorValueInfo *pSPECIALInfo = 0;
  unsigned specialValue = 0;
  Value newItemObj;
  Scaleform::Ptr<Movie> movie(rPerkObjArray.pObjectInterface->movieRoot);
  apPerk->GetSPECIALForPerk(pSPECIALInfo, specialValue);
  Scaleform_GFx_Movie_CreateObject(movie.ptr, &newItemObj, 0, 0, 0);
  Value arrayElem;
  if (pSPECIALInfo) {
    PopulateItem(*movie.ptr, newItemObj, apPerk, auiCurrRank, auiMaxRank, abPlayerOwned);
    unsigned row = bTEMPGridRowsByLevel_uValue_str ? apPerk->Data.level : specialValue;
    rPerkObjArray.GetElement(row, arrayElem);
    if (arrayElem.GetType() <= Value::Null) {
      movie.ptr->CreateArray(&arrayElem);
      rPerkObjArray.SetElement(row, arrayElem);
    }
    if (arrayElem.GetType() == Value::Array) {
      unsigned SPECIALColumn = UIUtils::GetSPECIALIndex(pSPECIALInfo);
      if (SPECIALColumn != ~0u) {
        if (!row) {
          const int displayRank = static_cast<int>(pPlayer_2->values.GetBaseActorValue(*pSPECIALInfo));
          newItemObj.SetMember("displayRank", displayRank);
          newItemObj.SetMember("displayMaxRank", Value(10));
          newItemObj.SetMember("owned", true);
        }
        arrayElem.SetElement(SPECIALColumn, newItemObj);
      } else
        newItemObj.SetUndefined();
    }
  }
}
}   // namespace ns_PerkAccumulatorFunc_CreatePerkObject

// @f4 0x140b39f00  game/interface/menus/LevelUpMenu.cpp:709
namespace ns_PerkAccumulatorFunc_PopulateItem {
struct Object { const char* text; };
struct ObjectInterface {void* methods; void* movie;};
struct Value;
void Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, Value*, void*);
struct Value {
    ObjectInterface* objectInterface;
    enum Type { Int = 3, Undefined = 0, Boolean = 2, String = 6, Array = 9, UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; } data;
    void* DataAux;
    Value() : objectInterface(0), type(Undefined) {}
    explicit Value(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit Value(const char* v) : objectInterface(0), type(String) { data.text = v; }
    explicit Value(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit Value(int32_t v) : objectInterface(0), type(Int) { data.integer = v; }
    explicit Value(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Set(const char* name, Value& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};


struct Object2;
struct Player { unsigned char actorState[0xcf1]; bool previewNextRank; };
extern Player* pPlayer_2;
struct BGSPerk;
struct PerkMethods { void* formMethods[58]; const char* (*unk1d0)(BGSPerk*); };
struct FullName;
struct NameMethods { void* methods[8]; const char* (*unk40)(FullName*); };
struct FullName { NameMethods* methods; Object name; };
struct TESCondition { void* head; };
class TESFileArray;
struct BGSPerk {
    PerkMethods* methods;
    TESFileArray* SourceFiles;
    uint32_t flags, formID;
    uint64_t recordType;
    FullName name;
    char perkComponents[0x29];
    int8_t Data_cLevel;
    char perkFlags[6];
    TESCondition PerkConditions;
    char perkEntries[0x18];
    BGSPerk* pNextPerk;
};
struct LocalString {
    char* data;
    uint16_t length, capacity;
    LocalString() : data(0), length(0), capacity(0) {}
    uint32_t Size() const { return length == 0xffff ? static_cast<uint32_t>(strlen(data)) : length; }
};
bool TESCondition_IsTrue_TESObjectREFR(TESCondition*, Player*, void*);
uint16_t Actor_GetLevel(Player*);
void BGSPerk_BuildDescriptionString(BGSPerk*, LocalString*);
void UIUtils_CreateManagedString(Object2*, Value*, const char*);

struct Heap;
extern Heap MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(Heap*,uint32_t*);
void MemoryManager_Deallocate(Heap*,void*,bool);
template<class T> inline void SetProperty(Value& object, const char* name, T input) {
    Value value(input);
    object.Set(name, value);
    value.Release();
}
inline void FreeText(char* data) {
    if (data) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
    }
}

void PerkAccumulatorFunc_PopulateItem(PerkAccumulatorFunc* menu, Object2* arMovie, Value* arItemObj, BGSPerk* apBasePerk, uint32_t auiCurrRank, uint32_t auiMaxRank, bool abPlayerOwned) {
    if (!apBasePerk) return;
    BGSPerk* shown = apBasePerk;
    uint32_t displayRank = auiCurrRank;
    if (auiCurrRank != auiMaxRank && (!auiCurrRank || pPlayer_2->previewNextRank)) ++displayRank;
    for (uint32_t i=0; auiCurrRank; ++i) {
        BGSPerk* next = shown->pNextPerk;
        if (!next || next == apBasePerk || i >= displayRank - 1) break;
        shown = next;
    }
    SetProperty(*arItemObj, "clipName", apBasePerk->formID);
    SetProperty(*arItemObj, "level", static_cast<uint32_t>(apBasePerk->Data_cLevel));
    SetProperty(*arItemObj, "hasRequirements", shown->PerkConditions.head != 0);
    bool available;
    if (!TESCondition_IsTrue_TESObjectREFR(&shown->PerkConditions, pPlayer_2, 0)) available = false;
    else {
        int8_t required = shown->Data_cLevel;
        available = required <= Actor_GetLevel(pPlayer_2) && auiCurrRank < auiMaxRank;
    }
    SetProperty(*arItemObj, "available", available);
    LocalString tmp;
    BGSPerk_BuildDescriptionString(shown, &tmp);
    if (tmp.Size()) {
        Value tempVal;
        UIUtils_CreateManagedString(arMovie, &tempVal, tmp.data ? tmp.data : "");
        arItemObj->Set("description", tempVal);
        tempVal.Release();
    }
    const char* name = shown->name.methods->unk40(&shown->name);
    if (!name || !*name) name = shown->methods->unk1d0(shown);
    SetProperty(*arItemObj, "text", name);
    SetProperty(*arItemObj, "rank", static_cast<int32_t>(auiCurrRank));
    SetProperty(*arItemObj, "maxRank", static_cast<int32_t>(auiMaxRank));
    SetProperty(*arItemObj, "displayRank", static_cast<int32_t>(auiCurrRank));
    SetProperty(*arItemObj, "displayMaxRank", static_cast<int32_t>(auiMaxRank));
    SetProperty(*arItemObj, "owned", abPlayerOwned);
    FreeText(tmp.data);
}
}   // namespace ns_PerkAccumulatorFunc_PopulateItem

// @f4 0x140b3a440  game/interface/menus/LevelUpMenu.cpp:754
namespace ns_PerkAccumulatorFunc_MarkPerkChainProcessed {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& base, const Unknown_Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);


// A sorted BSTArray<const BGSPerk*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Orders two perks by address: 1, -1 or 0.
    static int32_t Compare(const BGSPerk* a, const BGSPerk* b)
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }

    // The index of item, or the index it would be inserted at.
    uint32_t GetSortedIndex(const BGSPerk* item) const
    {
        uint32_t index = 0xffffffff;
        if (size == 0) {
            index = 0;
        } else {
            int32_t low = 0;
            int32_t high = size - 1;
            while (low <= high && index == 0xffffffff) {
                uint32_t mid = low + ((high - low) >> 1);
                const BGSPerk* midItem = static_cast<const BGSPerk* const*>(data)[mid];
                int32_t result = Compare(item, midItem);
                if (result < 0) {
                    high = mid - 1;
                } else if (result > 0) {
                    low = mid + 1;
                } else {
                    index = mid;
                }
            }
            if (index == 0xffffffff) {
                index = low;
            }
        }
        return index;
    }

    void InsertSorted(const BGSPerk* const& item)
    {
        uint32_t index = GetSortedIndex(item);
        if (index != 0xffffffff) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            bool inserted = BSTArrayBase_InsertUninitialized(*this, functor, data, capacity, index, sizeof(const BGSPerk*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (inserted) {
                new (static_cast<const BGSPerk**>(data) + index) const BGSPerk*(item);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
class Value;
}
}

// Collects the perks for the level-up menu.  src: PC_PDB_2019 0x140b3a440 (class layout)
class PerkAccumulatorFunc {
protected:
    void MarkPerkChainProcessed(const BGSPerk* apPerk);

    Scaleform::GFx::Value& rPerkObjArray;
    Unknown_Array ProcessedPerksA;
};

// src: PC_PDB_2019 0x140b3a440
void PerkAccumulatorFunc::MarkPerkChainProcessed(const BGSPerk* apPerk)
{
    const BGSPerk* pPerk = apPerk;
    do {
        if (!pPerk) {
            break;
        }
        ProcessedPerksA.InsertSorted(pPerk);
        pPerk = pPerk->pNextPerk;
    } while (pPerk && pPerk != apPerk);
}
}   // namespace ns_PerkAccumulatorFunc_MarkPerkChainProcessed

// @f4 0x140b3a600  game/interface/menus/LevelUpMenu.cpp:83
namespace ns_nsLevelUpMenu_TriggerLevelUpSound {
extern unsigned char nsLevelUpMenu_ShouldPlayLevelUpSound;

void nsLevelUpMenu_TriggerLevelUpSound()
{
    nsLevelUpMenu_ShouldPlayLevelUpSound = 1;
}
}   // namespace ns_nsLevelUpMenu_TriggerLevelUpSound

// @f4 0x140b3a610  game/interface/menus/LevelUpMenu.cpp:88
namespace ns_nsLevelUpMenu_ShowMenu {
extern "C" void* InterfaceStrings_QWorkshopMenu();
extern "C" bool UI_GetMenuOpen_BSFixedString(void* self, void* arg);
extern "C" void* InterfaceStrings_QVignetteMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, uint32_t flag);
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" void BSUIMessageData_SendUIBoolMessage(void* self, uint32_t a, uint32_t b);
extern "C" void UIUtils_PlayMenuSound_char(const char* name);
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" uint8_t nsLevelUpMenu_ShouldPlayLevelUpSound;
extern "C" uint8_t nsLevelUpMenu_LevelUpReminderTimer_IsActive;

extern "C" void nsLevelUpMenu_ShowMenu(bool abFromPipboy)
{
    if (abFromPipboy == 0) {
        void* rbx = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x1e0) > 0) {
            return;
        }
        void* rax = BSTSingletonSDMBase_pinstanceS_VATS;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x40) != 0) {
            return;
        }
        void* r = InterfaceStrings_QWorkshopMenu();
        if (UI_GetMenuOpen_BSFixedString(rbx, r)) {
            return;
        }
    }
    void* rbx2 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* vignetteMenu = InterfaceStrings_QVignetteMenu();
    UIMessageQueue_AddMessage(rbx2, vignetteMenu, UIMT_SHOW);
    void* levelUpMenu = InterfaceStrings_QLevelUpMenu();
    BSUIMessageData_SendUIBoolMessage(levelUpMenu, UIMT_SHOW, abFromPipboy);
    if (nsLevelUpMenu_ShouldPlayLevelUpSound != 0) {
        UIUtils_PlayMenuSound_char("MUSSpecialSuccess");
        nsLevelUpMenu_ShouldPlayLevelUpSound = 0;
    }
    nsLevelUpMenu_LevelUpReminderTimer_IsActive = 0;
}
}   // namespace ns_nsLevelUpMenu_ShowMenu

// @f4 0x140b3a6c0  game/interface/menus/LevelUpMenu.cpp:138
namespace ns_nsLevelUpMenu_OnLevelUpMessageDisplayed {

namespace InterfaceStrings
{
    const BSFixedString& QWorkshopMenu() throw();
    const BSFixedString& QExamineMenu() throw();
    const BSFixedString& QDialogueMenu() throw();
    const BSFixedString& QPowerArmorModMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();

    char pad00[0x1e0];
    uint32_t modalCount;        // 0x1e0
};



namespace nsLevelUpMenu
{
    class LevelUpPromptRequest : public IPromptMenuRequest
    {
    public:
        LevelUpPromptRequest() throw();
        char data[0x28];
    };
}

namespace nsPromptMenu
{
    void ShowMenu(IPromptMenuRequest* request) throw();
}

void* AllocateDefaultAlignedBytes(size_t size) throw();

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern uint32_t iLevelUpReminder_uValue_str;
extern bool nsLevelUpMenu_LevelUpReminderTimer_IsActive;
extern float nsLevelUpMenu_LevelUpReminderTimer;
extern float nsLevelUpMenu_LevelUpReminderTimer_CountdownDuration;
extern const float real_3a83126f;

void nsLevelUpMenu_OnLevelUpMessageDisplayed()
{
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui->modalCount > 0)
        return;
    if (ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        return;
    ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui->GetMenuOpen(InterfaceStrings::QExamineMenu()))
        return;
    ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui->GetMenuOpen(InterfaceStrings::QDialogueMenu()))
        return;
    ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui->GetMenuOpen(InterfaceStrings::QPowerArmorModMenu()))
        return;
    if (!BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(0x100))
        return;
    void* memory = AllocateDefaultAlignedBytes(0x30);
    nsLevelUpMenu::LevelUpPromptRequest* request = memory ? new (memory) nsLevelUpMenu::LevelUpPromptRequest() : 0;
    nsPromptMenu::ShowMenu(request);
    nsLevelUpMenu_LevelUpReminderTimer_IsActive = true;
    float value = (float)iLevelUpReminder_uValue_str * real_3a83126f;
    nsLevelUpMenu_LevelUpReminderTimer = value;
    nsLevelUpMenu_LevelUpReminderTimer_CountdownDuration = value;
}
}   // namespace ns_nsLevelUpMenu_OnLevelUpMessageDisplayed

// @f4 0x140b3a7d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LevelUpMenu_lambda_a330234b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LevelUpMenu_lambda_a330234b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_LevelUpMenu_lambda_a330234b_operator_call

// @f4 0x140b3a850  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LevelUpMenu_lambda_161bd323_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LevelUpMenu_lambda_161bd323_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_LevelUpMenu_lambda_161bd323_operator_call

// @f4 0x140b3a8d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LevelUpMenu_lambda_fc6a6f84_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LevelUpMenu_lambda_fc6a6f84_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_LevelUpMenu_lambda_fc6a6f84_operator_call

// @f4 0x140b3a950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LevelUpMenu_lambda_285d0edc_operator_call {
// Visitor: passes each non-null object with the stored value to the manager's list at +200; returns false.

struct ObjectList
{
	void BSResource_Streamer_RescheduleEntry_NiTexture(void* a_object, uint32_t a_value);
};

struct ListManager
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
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
	ObjectList list;  // 200
};

extern ListManager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct ValueVisitor
{
	bool LevelUpMenu_lambda_285d0edc_operator_call(void** a_object);

	uint32_t value;  // 00
};

bool ValueVisitor::LevelUpMenu_lambda_285d0edc_operator_call(void** aHandle)
{
	void* object = *aHandle;
	if (object)
		BSTSingletonSDMBase_pinstanceS_BSTextureDB->list.BSResource_Streamer_RescheduleEntry_NiTexture(object, value);
	return false;
}
}   // namespace ns_LevelUpMenu_lambda_285d0edc_operator_call

// @f4 0x140b3a9d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LevelUpMenu_lambda_efbc73cf_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LevelUpMenu_lambda_efbc73cf_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_LevelUpMenu_lambda_efbc73cf_operator_call

// @f4 0x140b3aa60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_dbae1818_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LevelUpMenu_lambda_dbae1818_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_LevelUpMenu_lambda_dbae1818_operator_call

// @f4 0x140b3aab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_dbae1818_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LevelUpMenu_lambda_dbae1818_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_LevelUpMenu_lambda_dbae1818_helper_func_cdecl

// @f4 0x140b3ab30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_52eb583a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LevelUpMenu_lambda_52eb583a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LevelUpMenu_lambda_52eb583a_operator_call

// @f4 0x140b3ab50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_52eb583a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool LevelUpMenu_lambda_52eb583a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LevelUpMenu_lambda_52eb583a_helper_func_cdecl

// @f4 0x140b3ab80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_f0d8dbac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LevelUpMenu_lambda_f0d8dbac_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_LevelUpMenu_lambda_f0d8dbac_operator_call

// @f4 0x140b3abd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_f0d8dbac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LevelUpMenu_lambda_f0d8dbac_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_LevelUpMenu_lambda_f0d8dbac_helper_func_cdecl

// @f4 0x140b3ac30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_70654efe_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool LevelUpMenu_lambda_70654efe_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_LevelUpMenu_lambda_70654efe_operator_call

// @f4 0x140b3ac50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_70654efe_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool LevelUpMenu_lambda_70654efe_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_LevelUpMenu_lambda_70654efe_helper_func_cdecl

// @f4 0x140b3ac80  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool LevelUpMenu_lambda_318ec58a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}

// @f4 0x140b3aca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LevelUpMenu_lambda_318ec58a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool LevelUpMenu_lambda_318ec58a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_LevelUpMenu_lambda_318ec58a_helper_func_cdecl

// @f4 0x140b3ad10  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BGSPerk {
// src: modding community (Buffout 4 PDB)


// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
template <>
class BSTArray<BGSPerk*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BGSPerk*, ArrayQuickSortFunctor<BGSPerk*>, BSTArrayHeapAllocator, BGSPerk*>(BSTArray<BGSPerk*, BSTArrayHeapAllocator>& array, BGSPerk*& key, ArrayQuickSortFunctor<BGSPerk*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BGSPerk*& item = static_cast<BGSPerk**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSPerk

// @f4 0x140b3ad90  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BGSPerk_ArrayQuickSortFunctor_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140b3ad90
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

class BGSPerk;
typedef const BGSPerk* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);

}   // namespace ns_FindFirstGreaterEqualSorted_BGSPerk_ArrayQuickSortFunctor_bool

// @f4 0x140b3ae30  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_PerkAccumulatorFunc {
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

int PerkAccumulatorFunc_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && PerkAccumulatorFunc_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_PerkAccumulatorFunc

// @f4 0x140b3aea0  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_BGSPerk {
// src: PC_PDB_2019 0x140b3aea0
// SortedFind<BGSPerk const*,ArrayQuickSortFunctor<BGSPerk const*>,BSTArrayHeapAllocator,BGSPerk const*>
// (Game/Interface/Menus/LevelUpMenu.cpp)

class BGSPerk;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return Allocator::data[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Functor, class Allocator, class V>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const BGSPerk*, ArrayQuickSortFunctor<const BGSPerk*>, BSTArrayHeapAllocator, const BGSPerk*>(const BSTArray<const BGSPerk*, BSTArrayHeapAllocator>&, const BGSPerk* const&, const ArrayQuickSortFunctor<const BGSPerk*>&);
}   // namespace ns_SortedFind_BGSPerk

// @f4 0x140b3af40  bscore/bstarrayalg.inl:381
namespace ns_SortedFind_BGSPerk_BSTArrayHeapAllocator {
// src: PC_PDB_2019 0x140b01e70
// SortedFind<BGSPerk const*,ArrayQuickSortFunctor<BGSPerk const*>,BSTArrayHeapAllocator,BGSPerk const*>
// (Game/Interface/Menus/BarterMenu.cpp)

class BGSPerk;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return Allocator::data[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    ArrayQuickSortFunctor<T> functor;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, functor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const BGSPerk*, BSTArrayHeapAllocator>(const BSTArray<const BGSPerk*, BSTArrayHeapAllocator>&, const BGSPerk* const&);
}   // namespace ns_SortedFind_BGSPerk_BSTArrayHeapAllocator

// @f4 0x140b3afe0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BGSPerk_ArrayQuickSortFunctor_BGSPerk_BSTArrayHeapAllocator {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_BGSPerk(const SortedArray* entries, const uint64_t& entry);
extern void BSTArray_BGSPerk_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t SortedInsert_BGSPerk_ArrayQuickSortFunctor_BGSPerk_BSTArrayHeapAllocator(SortedArray* arArray, const uint64_t& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_BGSPerk(arArray, arValue);
    if (index != -1)
        BSTArray_BGSPerk_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BGSPerk_ArrayQuickSortFunctor_BGSPerk_BSTArrayHeapAllocator

// @f4 0x140b3b020  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_BGSPerk_BSTArrayHeapAllocator {
class BGSPerk;
typedef const BGSPerk* PerkPointer;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_BGSPerk_BSTArrayHeapAllocator_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140b3b020
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_BGSPerk_BSTArrayHeapAllocator_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<PerkPointer, BSTArrayHeapAllocator>&, const PerkPointer&);
}   // namespace ns_SortedInsert_BGSPerk_BSTArrayHeapAllocator

// @f4 0x140b3b0c0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Movie_26 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Movie(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Movie_26(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Movie(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Movie_26

// @f4 0x140b3b180  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Movie_31 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Movie(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Movie_31(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Movie(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Movie_31

// @f4 0x140b3b240  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Movie_43 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Movie(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Movie_43(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Movie(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Movie_43

// @f4 0x140b3b300  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Movie_14 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Movie(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Movie_14(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Movie(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Movie_14

// @f4 0x140b3b3c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_LevelUpMenu {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_LevelUpMenu(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_LevelUpMenu

// @f4 0x140b3b3f0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LevelUpMenu creator with the UI, creating the UI on first use.  src: STRING "LevelUpMenu"
Registration* TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "LevelUpMenu", TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_ctor

// @f4 0x140b3b450  game/interface/menus/LevelUpMenu.cpp:119
namespace ns_nsLevelUpMenu_LevelUpPromptRequest_ctor {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};


struct LevelUpPromptRequest {
    void** vtable;
    uint8_t base[8];
    BSFixedString strPromptInput;
    uint8_t value[12];
    uint8_t bUseHeldInput;
    uint8_t pad[3];
    BSInputEnableLayer* spInputLayer;
};

void IPromptMenuRequest_ctor(LevelUpPromptRequest* object);
void BSFixedString_operator_assign(BSFixedString* destination, BSFixedString* source);
void BSFixedStringCS_operator_shl(void* destination, void* source);
void BSInputEnableManager_AllocateNewLayer(void* manager, BSInputEnableLayer** layer, const char* name);
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t layer, int first, int second, int third);
int atexit_atonexit(void (*handler)()) throw();
void atexit_UserEvents_QPipboy_PipboyStr();

extern void* nsLevelUpMenu_LevelUpPromptRequest_vftable[];
extern BSFixedString UserEvents_QPipboy_PipboyStr;
extern uint32_t UserEvents_QPipboy_local_static_guard;
extern void* sLevelUpPromptText_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// Constructor of the level-up prompt request: sets the menu name and input layer used while the prompt is shown.
LevelUpPromptRequest* nsLevelUpMenu_LevelUpPromptRequest_ctor(LevelUpPromptRequest* object)
{
    IPromptMenuRequest_ctor(object);
    object->vtable = nsLevelUpMenu_LevelUpPromptRequest_vftable;
    object->spInputLayer = 0;
    if (!(UserEvents_QPipboy_local_static_guard & 1)) {
        UserEvents_QPipboy_local_static_guard |= 1;
        new (&UserEvents_QPipboy_PipboyStr) BSFixedString("Pipboy");
        atexit_atonexit(atexit_UserEvents_QPipboy_PipboyStr);
    }
    BSFixedString_operator_assign(&object->strPromptInput, &UserEvents_QPipboy_PipboyStr);
    BSFixedStringCS_operator_shl(object->value, sLevelUpPromptText_uValue_str);
    object->bUseHeldInput = 1;
    BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &object->spInputLayer, "LevelUp Prompt Input Layer");
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, object->spInputLayer->uiLayerID, 0x40, 0, 2);
    return object;
}
}   // namespace ns_nsLevelUpMenu_LevelUpPromptRequest_ctor

// @f4 0x140b3b510  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_dtor_LevelUpMenu {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BGSPerk_BSTArrayHeapAllocator_dtor_LevelUpMenu(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_dtor_LevelUpMenu

// @f4 0x140b3b560
namespace ns_nsLevelUpMenu_LevelUpPromptRequest_dtor {
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct BSInputEnableLayer;

// BSInputEnableLayer::DecRef  // src: PDB 1.10.155
extern int BSInputEnableLayer_DecRef(BSInputEnableLayer* layer);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool release);
// IPromptMenuRequest::~IPromptMenuRequest  // src: PDB 1.10.155
extern void IPromptMenuRequest_dtor(void* self);

// Smart pointer member layout used by LevelUpPromptRequest::spInputLayer.  // src: PDB 1.10.155
struct InputLayerRef {
    BSInputEnableLayer* pPtr;
};

// nsLevelUpMenu::LevelUpPromptRequest  // src: PDB 1.10.155
struct LevelUpPromptRequest {
    char pad0[0x28];
    InputLayerRef spInputLayer;
};

// nsLevelUpMenu::LevelUpPromptRequest::~LevelUpPromptRequest  // src: PDB 1.10.155
void nsLevelUpMenu_LevelUpPromptRequest_dtor(LevelUpPromptRequest* self)
{
    BSInputEnableLayer* layer = self->spInputLayer.pPtr;
    if (layer != nullptr && BSInputEnableLayer_DecRef(layer) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, layer, false);
    }
    IPromptMenuRequest_dtor(self);
}
}   // namespace ns_nsLevelUpMenu_LevelUpPromptRequest_dtor

// @f4 0x140b3b5d0
namespace ns_PerkAccumulatorFunc_dtor {
// The heap allocator and the element count are grouped in one subobject; the
// enclosing object carries an unrelated pointer ahead of them.
struct ArrayState {
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

struct ArrayOwner {
    void* ownerData;
    ArrayState state;
};

extern "C" void BSTArrayBase_dtor(void* obj);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: reasoned name; releases the allocator's buffer and resets the count.
void releaseArrayBuffer(ArrayOwner* self)
{
    ArrayState* state = &self->state;
    if (state->allocator.data != nullptr) {
        state->allocator.Deallocate();
        state->count = 0;
    }
    BSTArrayBase_dtor(&state->count);
    BSTArrayHeapAllocator_dtor(&state->allocator);
}
}   // namespace ns_PerkAccumulatorFunc_dtor

// @f4 0x140b3b660
namespace ns_BSTEventSink_PerkAdded_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PerkAdded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PerkAdded@@@@)
template <>
class BSTEventSink<PerkAdded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkAdded::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkAdded::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PerkAdded::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PerkAdded_Event_scalar_deleting_dtor

// @f4 0x140b3b6b0
namespace ns_LevelUpMenu_scalar_deleting_dtor {
extern "C" void LevelUpMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct LevelUpMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LevelUpMenu_scalar_deleting_dtor(unsigned int flag);
};

void *LevelUpMenu::LevelUpMenu_scalar_deleting_dtor(unsigned int flag)
{
    LevelUpMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_LevelUpMenu_scalar_deleting_dtor

// @f4 0x140b3b6f0
namespace ns_nsLevelUpMenu_LevelUpPromptRequest_scalar_deleting_dtor {
struct LevelUpPromptRequest;

struct LevelUpPromptRequest
{
    uint8_t pad0[0x28];
    void* spInputLayer; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* IPromptMenuRequest_dtor(LevelUpPromptRequest*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

LevelUpPromptRequest* nsLevelUpMenu_LevelUpPromptRequest_scalar_deleting_dtor(LevelUpPromptRequest* apArg1, int apArg2)
{
    void* value5 = apArg1->spInputLayer;
    if (apArg1->spInputLayer != 0)
    {
        void* value = apArg1->spInputLayer;
        int result = BSInputEnableLayer_DecRef(apArg1->spInputLayer, apArg2);
        if (result == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value5 = value;
    }
    IPromptMenuRequest_dtor(apArg1);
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
}   // namespace ns_nsLevelUpMenu_LevelUpPromptRequest_scalar_deleting_dtor

// @f4 0x140b3b7b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Clear_LevelUpMenu {
struct BGSPerk;

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array (its items need no destructor); frees the block too when
// freeMemory is set.
void BSTArray_BGSPerk_BSTArrayHeapAllocator_Clear(BGSPerkPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Clear_LevelUpMenu

// @f4 0x140b3b880  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSPerk_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Insert

// @f4 0x140b3b8f0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSPerk_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BGSPerk_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140b3b970  bsdevices/UserEventDefines.h:152
namespace ns_UserEvents_QPipboy {
extern int UserEvents_QPipboy_local_static_guard;
extern unsigned char UserEvents_QPipboy_PipboyStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPipboy_PipboyStr();

void* UserEvents_QPipboy()
{
    if ((UserEvents_QPipboy_local_static_guard & 1) == 0)
    {
        UserEvents_QPipboy_local_static_guard = UserEvents_QPipboy_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPipboy_PipboyStr, "Pipboy");
        atexit_atonexit(atexit_UserEvents_QPipboy_PipboyStr);
    }
    return UserEvents_QPipboy_PipboyStr;
}
}   // namespace ns_UserEvents_QPipboy

// @f4 0x140b3b9e0  bsdevices/UserEventDefines.h:216
namespace ns_UserEvents_QZoomIn {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

int atexit_atonexit(void (*handler)()) throw();
void atexit_UserEvents_QZoomIn_ZoomInStr();

extern BSFixedString UserEvents_QZoomIn_ZoomInStr;
extern uint32_t UserEvents_QZoomIn_local_static_guard;

// Returns the shared "ZoomIn" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* UserEvents_QZoomIn()
{
    if (!(UserEvents_QZoomIn_local_static_guard & 1)) {
        UserEvents_QZoomIn_local_static_guard |= 1;
        new (&UserEvents_QZoomIn_ZoomInStr) BSFixedString("ZoomIn");
        atexit_atonexit(atexit_UserEvents_QZoomIn_ZoomInStr);
    }
    return &UserEvents_QZoomIn_ZoomInStr;
}
}   // namespace ns_UserEvents_QZoomIn

// @f4 0x140b3ba40  bsdevices/UserEventDefines.h:217
namespace ns_UserEvents_QZoomOut {
extern int UserEvents_QZoomOut_local_static_guard;
extern unsigned char UserEvents_QZoomOut_ZoomOutStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QZoomOut_ZoomOutStr();

void* UserEvents_QZoomOut()
{
    if ((UserEvents_QZoomOut_local_static_guard & 1) == 0)
    {
        UserEvents_QZoomOut_local_static_guard = UserEvents_QZoomOut_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QZoomOut_ZoomOutStr, "ZoomOut");
        atexit_atonexit(atexit_UserEvents_QZoomOut_ZoomOutStr);
    }
    return UserEvents_QZoomOut_ZoomOutStr;
}
}   // namespace ns_UserEvents_QZoomOut

// @f4 0x140b3baa0  game/interface/menus/LevelUpMenu.cpp:130
namespace ns_nsLevelUpMenu_LevelUpPromptRequest_onPromptPressed {
extern void nsLevelUpMenu_ShowMenu(unsigned int value);
void nsLevelUpMenu_LevelUpPromptRequest_onPromptPressed()
{
    nsLevelUpMenu_ShowMenu(0);
}
}   // namespace ns_nsLevelUpMenu_LevelUpPromptRequest_onPromptPressed

// @f4 0x142a84830  bscore/bscoremath.h:47
namespace ns_init_DEG_15_LevelUpMenu {
extern float DEG_1_LevelUpMenu;
extern float DEG_15_LevelUpMenu;

// Derives one global setting from another at startup.
void init_DEG_15_LevelUpMenu()
{
    DEG_15_LevelUpMenu = DEG_1_LevelUpMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_LevelUpMenu

// @f4 0x142a84850  bscore/bscoremath.h:44
extern float DEG_TO_RAD_LevelUpMenu;
extern float DEG_1_LevelUpMenu;

void init_DEG_1_LevelUpMenu()
{
    DEG_1_LevelUpMenu = DEG_TO_RAD_LevelUpMenu;
}

// @f4 0x142a84870  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_LevelUpMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LevelUpMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LevelUpMenu, 0);
}

// @f4 0x142a848e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_LevelUpMenu {
extern float fHk2BSScaleSC_LevelUpMenu;
extern float fBS2HkScaleSC_LevelUpMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_LevelUpMenu()
{
    fBS2HkScaleSC_LevelUpMenu = 1.0f / fHk2BSScaleSC_LevelUpMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LevelUpMenu

// @f4 0x142a84900  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LevelUpMenu {
extern float DEG_15_LevelUpMenu;
extern float fMaxAngleToConsiderForwardC_LevelUpMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LevelUpMenu()
{
    fMaxAngleToConsiderForwardC_LevelUpMenu = DEG_15_LevelUpMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LevelUpMenu

// @f4 0x142a84a70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_LevelUpMenu {
extern float DEG_1_LevelUpMenu;
extern float fSmallAngleS_LevelUpMenu;

void init_Movement_Constants_fSmallAngleS_LevelUpMenu()
{
    fSmallAngleS_LevelUpMenu = DEG_1_LevelUpMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LevelUpMenu

// @f4 0x142a84a90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LevelUpMenu {
extern float DEG_1_LevelUpMenu;
extern float fSmallAngleSpeedS_LevelUpMenu;

void init_Movement_Constants_fSmallAngleSpeedS_LevelUpMenu()
{
    fSmallAngleSpeedS_LevelUpMenu = DEG_1_LevelUpMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LevelUpMenu

// @f4 0x142a84ab0  game/interface/menus/LevelUpMenu.cpp:48
namespace ns_init_g_LevelUpMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_CreateMenu();

void init_g_LevelUpMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "LevelUpMenu", TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_LevelUpMenuFactory

// @f4 0x142a84af0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_LevelUpMenu {
extern float fBS2HkScaleSC_LevelUpMenu;
extern float vBS2HkScaleSC_LevelUpMenu;
extern float vBS2HkScaleSC_m128_f32_1_LevelUpMenu;
extern float vBS2HkScaleSC_m128_f32_2_LevelUpMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_LevelUpMenu()
{
    vBS2HkScaleSC_LevelUpMenu = fBS2HkScaleSC_LevelUpMenu;
    vBS2HkScaleSC_m128_f32_1_LevelUpMenu = fBS2HkScaleSC_LevelUpMenu;
    vBS2HkScaleSC_m128_f32_2_LevelUpMenu = fBS2HkScaleSC_LevelUpMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LevelUpMenu

// @f4 0x142a84b20  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_LevelUpMenu;
extern float vHk2BSScaleSC_LevelUpMenu;
extern float vHk2BSScaleSC_m128_f32_1_LevelUpMenu;
extern float vHk2BSScaleSC_m128_f32_2_LevelUpMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_LevelUpMenu()
{
    vHk2BSScaleSC_LevelUpMenu = fHk2BSScaleSC_LevelUpMenu;
    vHk2BSScaleSC_m128_f32_1_LevelUpMenu = fHk2BSScaleSC_LevelUpMenu;
    vHk2BSScaleSC_m128_f32_2_LevelUpMenu = fHk2BSScaleSC_LevelUpMenu;
}

// @f4 0x142bcc730
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LevelUpMenu()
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

// @f4 0x142bcc7e0
namespace ns_atexit_UserEvents_QPipboy_PipboyStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPipboy_PipboyStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPipboy_PipboyStr() { BSFixedString_dtor(&UserEvents_QPipboy_PipboyStr); }
}   // namespace ns_atexit_UserEvents_QPipboy_PipboyStr

// @f4 0x142bcc7f0
namespace ns_atexit_UserEvents_QZoomIn_ZoomInStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QZoomIn_ZoomInStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QZoomIn_ZoomInStr() { BSFixedString_dtor(&UserEvents_QZoomIn_ZoomInStr); }
}   // namespace ns_atexit_UserEvents_QZoomIn_ZoomInStr

// @f4 0x142bcc800
namespace ns_atexit_UserEvents_QZoomOut_ZoomOutStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QZoomOut_ZoomOutStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QZoomOut_ZoomOutStr() { BSFixedString_dtor(&UserEvents_QZoomOut_ZoomOutStr); }
}   // namespace ns_atexit_UserEvents_QZoomOut_ZoomOutStr

// @f4 0x142bcc850
namespace ns_atexit_LevelUpMenu_InitTextures_bottomTextureID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bottomTextureID;
void BSFixedString_dtor(void *object);

void atexit_LevelUpMenu_InitTextures_bottomTextureID() { BSFixedString_dtor(&bottomTextureID); }
}   // namespace ns_atexit_LevelUpMenu_InitTextures_bottomTextureID

// @f4 0x142bcc920
namespace ns_atexit_LevelUpMenu_InitTextures_overlayBottomTextureID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char overlayBottomTextureID;
void BSFixedString_dtor(void *object);

void atexit_LevelUpMenu_InitTextures_overlayBottomTextureID() { BSFixedString_dtor(&overlayBottomTextureID); }
}   // namespace ns_atexit_LevelUpMenu_InitTextures_overlayBottomTextureID

// @f4 0x142bcc930
namespace ns_atexit_LevelUpMenu_InitTextures_overlayTopTextureID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char overlayTopTextureID;
void BSFixedString_dtor(void *object);

void atexit_LevelUpMenu_InitTextures_overlayTopTextureID() { BSFixedString_dtor(&overlayTopTextureID); }
}   // namespace ns_atexit_LevelUpMenu_InitTextures_overlayTopTextureID

// @f4 0x142bcc940
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCurrZoomDirection;
void BSFixedString_dtor(void *object);

void atexit_LevelUpMenu_HandleEvent_strCurrZoomDirection() { BSFixedString_dtor(&strCurrZoomDirection); }

// @f4 0x142bcc950
namespace ns_atexit_LevelUpMenu_InitTextures_topTextureID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char topTextureID;
void BSFixedString_dtor(void *object);

void atexit_LevelUpMenu_InitTextures_topTextureID() { BSFixedString_dtor(&topTextureID); }
}   // namespace ns_atexit_LevelUpMenu_InitTextures_topTextureID
