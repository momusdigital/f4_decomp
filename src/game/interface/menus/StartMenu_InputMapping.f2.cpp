// Functions of game/interface/menus/StartMenu_InputMapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BSInputDeviceManager.h"
#include "types/ControlMap.h"
#include "enums/INPUT_DEVICE.h"
#include "enums/INPUT_EVENT_TYPE.h"

// @f4 0x140bc0bf0  game/interface/menus/StartMenu_InputMapping.cpp:135
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
class Movie;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, unsigned __int64 argCount,
                   bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(ObjectInterface *self, void *data, unsigned int idx, int count) throw();

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    bool BValue;
    void *pData;
  };

  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  ~Value() throw() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<unsigned int>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  __forceinline void SetBoolean(bool b) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              unsigned __int64 argCount) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args,
                         argCount, IsDisplayObject());
  }
  bool RemoveElements(unsigned int idx, int count) {
    return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, mValue.pData, idx, count);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};

template <class T> class Ptr {
public:
  T *pObject;
  operator T *() const { return pObject; }
  T &operator*() const { return *pObject; }
};
} // namespace GFx
} // namespace Scaleform

class BSFixedString {
public:
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
  const char *pString;
};

class InputEvent {
public:
  void *vtable;
  int eDeviceType;
  int pad0c;
  int eEventType;
  int pad14;
  InputEvent *pNext;
};

class ButtonEvent : public InputEvent {
public:
  unsigned char idData[0x30 - 0x20];
  int iIDCode;
  int pad34;
  float fValue;
  float fHeldDownSecs;
};

extern bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager const *self) throw();
extern bool ControlMap_RemapButton(ControlMap *self, BSFixedString const &aEventID, int aeDevice, int aiButtonID) throw();

class ControlsRemappedEvent {
public:
  ControlsRemappedEvent(bool abValue) : bValue(abValue), bEngaged(true) {}
  ~ControlsRemappedEvent() throw() { bEngaged = false; }
  bool bValue;
  bool bEngaged;
};

class BSTEventSource_ControlsRemappedEvent;
extern void BSTEventSource_ControlsRemappedEvent_Notify(BSTEventSource_ControlsRemappedEvent *self, ControlsRemappedEvent const &arEvent) throw();

extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern char *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char *BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent[];
extern char *BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(void *self, void *apKillSDMEventSource) throw();

__forceinline BSTEventSource_ControlsRemappedEvent *GetControlsRemappedEventSource() {
  if (!BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent)
    BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
  return (BSTEventSource_ControlsRemappedEvent *)(BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent + 16);
}

namespace nsStartMenu_InputMapping {
void DoSendInputMappings(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arEntryList) throw();

class BSInputEventReceiver {
public:
  virtual void PerformInputProcessing(const InputEvent *apQueueHead);
  unsigned int uiCurrInputTimeCount;
};

class RemapHandler : public BSInputEventReceiver {
public:
  Scaleform::GFx::Ptr<Scaleform::GFx::Movie> spMoviePtr;
  const char *strRemapEventName;
  Scaleform::GFx::Value EntryList;
  Scaleform::GFx::Value MenuObj;

  virtual void PerformInputProcessing(const InputEvent *apQueueHead);
  void StopRemapMode() throw();
};

// src: PC_PDB_2019 0x140bc0bf0
void RemapHandler::PerformInputProcessing(const InputEvent *apQueueHead) {
  const InputEvent *pEvent = apQueueHead;
  while (spMoviePtr && pEvent) {
    if (pEvent->eEventType == IET_BUTTON) {
      const ButtonEvent *pButton = static_cast<const ButtonEvent *>(pEvent);
      if (((BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && pButton->eDeviceType == ID_GAMEPAD) ||
           (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && (unsigned int)pButton->eDeviceType <= ID_MOUSE)) &&
          pButton->fValue == 0.0f && pButton->fHeldDownSecs >= 0.0f) {
        BSFixedString remapEventName(strRemapEventName);
        bool bRemapped = false;
        if (ControlMap_RemapButton(BSTSingletonSDMBase_pinstanceS_ControlMap, remapEventName, pButton->eDeviceType, pButton->iIDCode)) {
          bRemapped = true;
          EntryList.RemoveElements(0, -1);
          DoSendInputMappings(*spMoviePtr, EntryList);
          BSTEventSource_ControlsRemappedEvent_Notify(GetControlsRemappedEventSource(), ControlsRemappedEvent(true));
        }
        Scaleform::GFx::Value successParam(bRemapped);
        MenuObj.Invoke("onFinishRemapMode", 0, &successParam, 1);
        StopRemapMode();
      }
    }
    pEvent = pEvent->pNext;
  }
}
} // namespace nsStartMenu_InputMapping
