#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "NiAVObject.h"
#include "AIProcess.h"
#include "types/BSInputEnableManager.h"

class ExtraDataList;
class UI;
struct ObjectRefHandle {
  unsigned int value;
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    unsigned int count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class BSFixedStringCS {
public:
  const char *pData;
  BSFixedStringCS(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  ~BSFixedStringCS() throw();
};
class BGSLocalizedString {
public:
  BGSLocalizedString() throw();
  BSFixedStringCS StringData;
};
class TESObjectDOOR : public TESForm {
public:
  char components[0x110];
  unsigned char cFlags;
  static void AutoDoorCallback(NiAVObject *, unsigned, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xb0];
  TESObjectDOOR *pObjectReference;
  char loadedData[0x18];
  ExtraDataList *spExtraList;
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *) throw();
  bool GetInaccessible() const throw();
  void DisableInputForPlayer(const char *, unsigned) throw();
};
class PlayerCharacter : public TESObjectREFR {
public:
  char actorData[0x1f8];
  AIProcess *pCurrentProcess;
  void SetBusyActivatingTeleportDoor() throw();
};
class TESObjectCELL;
class DoorTeleportData {
public:
  TESObjectCELL* pTransitionCell;
  ObjectRefHandle hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
};
struct BSIntrusiveRefCounted {
  unsigned uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class __declspec(novtable) IFadeDoneCallback : public BSIntrusiveRefCounted {
public:
  virtual ~IFadeDoneCallback() {}
  virtual void OnFadeComplete() = 0;
};
namespace {
class AutoDoorFadeCallback : public IFadeDoneCallback {
public:
  ObjectRefHandle href;
  explicit AutoDoorFadeCallback(const ObjectRefHandle &handle) : href(handle) {}
  virtual void OnFadeComplete();
};
} // namespace
struct RolloverData {
  ObjectRefHandle href;
  BSFixedStringCS teleName;
};
struct AutoLoadDoorRolloverEvent {
  __declspec(align(8)) unsigned char storage[sizeof(RolloverData)];
  bool engaged;
  AutoLoadDoorRolloverEvent() : engaged(false) {}
  AutoLoadDoorRolloverEvent(const RolloverData &rhs) : engaged(false) {
    new (storage) RolloverData(rhs);
    engaged = true;
  }
  ~AutoLoadDoorRolloverEvent() {
    if (engaged)
      reinterpret_cast<RolloverData *>(storage)->~RolloverData();
  }
};
struct GlobalEvents {
  char header[16];
  char sources;
};
struct RolloverSource {
  char header[16];
  char source;
};
extern RolloverSource *BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
extern RolloverSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent;
extern GlobalEvents *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern PlayerCharacter *pPlayer_2;
extern const char *sNotAllowedToUseAutoDoorsWhileonHorse_uValue_str;
extern float fAutoDoorFadeSecs_uValue_str;
extern bool Actor_IsOnMount(const PlayerCharacter *) throw();
extern void SendHUDMessage_ShowHUDMessage(const char *, const char *, bool, bool) throw();
extern int AIProcess_GetFadeState(const AIProcess *) throw();
extern bool BSInputEnableManager_OtherEventEnabled(const BSInputEnableManager *, unsigned) throw();
extern bool BSInputEnableManager_UserEventEnabled(const BSInputEnableManager *, unsigned) throw();
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *) throw();
extern ObjectRefHandle &TESObjectREFR_GetHandle(TESObjectREFR *,
                                      ObjectRefHandle *) throw();
extern void AutoDoorFadeCallback_OnFadeComplete(AutoDoorFadeCallback *) throw();
extern void UI_CloseAllMenus(UI *) throw();
extern void SendUIMessage_StartLoadingScreenFade(bool, float, IFadeDoneCallback *, float) throw();
extern const BGSLocalizedString &ExtraDataList_GetTeleportName(const ExtraDataList *) throw();
extern unsigned BGSLocalizedString_QLength(const BGSLocalizedString *) throw();
extern const BGSLocalizedString &
DoorTeleportData_GetTeleportCellMapName(const DoorTeleportData *) throw();
extern RolloverSource *BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(RolloverSource *, void *) throw();
extern void BSTEventSource_AutoLoadDoorRolloverEvent_Notify(void *, const AutoLoadDoorRolloverEvent &) throw();

// src: PC_PDB_2019 0x14033dfc0
void TESObjectDOOR::AutoDoorCallback(NiAVObject *apDoor3D,
                                     unsigned auiThreshold,
                                     bool abThresholdEntered) {
  TESObjectREFR *door = TESObjectREFR::FindReferenceFor3D(apDoor3D);
  if (!door)
    return;
  door->IncRefCount();
  if (door->pObjectReference->cFormType == 32 && !(door->TestFlag(23)) &&
      !door->GetInaccessible()) {
    if (abThresholdEntered && Actor_IsOnMount(pPlayer_2)) {
      SendHUDMessage_ShowHUDMessage(sNotAllowedToUseAutoDoorsWhileonHorse_uValue_str, 0, true, true);
    } else if (pPlayer_2->pCurrentProcess &&
               AIProcess_GetFadeState(pPlayer_2->pCurrentProcess) != 4 &&
               (BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 2) ||
                !BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0x40))) {
      bool showRollover = false;
      DoorTeleportData *teleport = TESObjectREFR_GetTeleport(door);
      if (!auiThreshold) {
        if (abThresholdEntered)
          showRollover = !(door->pObjectReference->cFlags & 0x40);
      } else if (abThresholdEntered && auiThreshold == 1) {
        ObjectRefHandle href;
        TESObjectREFR_GetHandle(door, &href);
        pPlayer_2->SetBusyActivatingTeleportDoor();
        pPlayer_2->DisableInputForPlayer("BusyActivatingTeleportAutoDoor",
                                             0x924);
        if (teleport && ((teleport->cFlags & 4) || (teleport->cFlags & 2))) {
          AutoDoorFadeCallback localcall(href);
          AutoDoorFadeCallback_OnFadeComplete(&localcall);
        } else {
          UI_CloseAllMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
          AutoDoorFadeCallback *callback = static_cast<AutoDoorFadeCallback *>(
              ::operator new(sizeof(AutoDoorFadeCallback)));
          if (callback)
            new (callback) AutoDoorFadeCallback(href);
          SendUIMessage_StartLoadingScreenFade(true, fAutoDoorFadeSecs_uValue_str, callback, 0.0f);
        }
      }
      BGSLocalizedString teleName;
      if (showRollover) {
        if (teleport) {
          teleName = ExtraDataList_GetTeleportName(door->spExtraList);
          if (!BGSLocalizedString_QLength(&teleName))
            teleName = DoorTeleportData_GetTeleportCellMapName(teleport);
        }
        ObjectRefHandle handle;
        RolloverData rolloverData = {TESObjectREFR_GetHandle(door, &handle),
                                     teleName.StringData};
        AutoLoadDoorRolloverEvent event(rolloverData);
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent)
          BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent =
              BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->sources);
        BSTEventSource_AutoLoadDoorRolloverEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent->source, event);
      } else {
        AutoLoadDoorRolloverEvent event;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent)
          BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent =
              BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->sources);
        BSTEventSource_AutoLoadDoorRolloverEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent->source, event);
      }
    }
  }
  door->Release();
}
