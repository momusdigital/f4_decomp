// Functions of game/interface/menus/ScopeMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "Setting.h"
#include "shared/AllocatorStub.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefObject.h"
#include "BSFixedString.h"
#include "shared/BGSEquipIndex.h"
#include "NiAVObject.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "fields/ScopeMenu.h"
#include "types/BSInputDeviceManager.h"
#include "types/HUDModeType.h"
#include "types/BSInputEnableLayer.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSDefaultObject.h"
#include "types/UIMessageQueue.h"
#include "types/UIMessage.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140bb6d50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ScopeMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ScopeMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ScopeMenu_lambda_3917b636_operator_call

// @f4 0x140bb6da0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScopeMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ScopeMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_ScopeMenu_lambda_4b841932_operator_call

// @f4 0x140bb7160  game/interface/menus/ScopeMenu.cpp:257
namespace ns_ScopeMenu_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

char* Interface3D_Renderer_GetByName(char*);
void Interface3D_Renderer_Disable(char*);
void Interface3D_Renderer_Release(char*);
void ImageSpaceModifierInstance_Stop(char*);
uint32_t BSInputEnableLayer_DecRef(char*);
void GameMenuBase_dtor(char*);
extern char ScopeMenu_vftable_SWFToCodeFunctionHandler[];
extern char ScopeMenu_vftable_BSInputEventUser[];
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScopeMenu_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x48) - 0x48)) = ScopeMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>(((self + 0x48) - 0x38)) = ScopeMenu_vftable_BSInputEventUser;
    char* value1 = pPlayer_2;
    *((value1 + 0xE01)) &= 0xF7;
    char* result2 = Interface3D_Renderer_GetByName((self + 0x48));
    if (result2 != 0) {
        Interface3D_Renderer_Disable(result2);
        Interface3D_Renderer_Release(result2);
    }
    char* value6 = *reinterpret_cast<char**>((self + 0xF0));
    if (value6 != 0) {
        ImageSpaceModifierInstance_Stop(value6);
        char* value8 = *reinterpret_cast<char**>((self + 0xF0));
        if (value8 != 0) {
            *reinterpret_cast<char**>((self + 0xF0)) = 0;
            long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value8 + 0x8)));
            if (interlockedDecrement == 0) {
                char* value10 = *reinterpret_cast<char**>(value8);
                (*reinterpret_cast<void (***)(char*)>(value8))[1](value8);
            }
        }
    }
    char* value15 = *reinterpret_cast<char**>((self + 0xF0));
    if (value15 != 0) {
        long interlockedDecrement2 = _InterlockedDecrement(reinterpret_cast<long*>((value15 + 0x8)));
        if (interlockedDecrement2 == 0) {
            char* value17 = *reinterpret_cast<char**>(value15);
            (*reinterpret_cast<void (***)(char*)>(value15))[1](value15);
        }
    }
    char* value21 = *reinterpret_cast<char**>((self + 0xE8));
    if (value21 != 0) {
        uint32_t result22 = BSInputEnableLayer_DecRef(value21);
        if (result22 == 0) {
            int value23 = MemoryManager_Instance_uiinitFence;
            if (value23 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value21, false);
        }
    }
    char* value29 = *reinterpret_cast<char**>((self + 0xE0));
    if (value29 != 0) {
        long interlockedDecrement3 = _InterlockedDecrement(reinterpret_cast<long*>((value29 + 0x8)));
        if (interlockedDecrement3 == 0) {
            char* value31 = *reinterpret_cast<char**>(value29);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value29))[0](value29, 1);
        }
    }
    GameMenuBase_dtor(self);
}
}   // namespace ns_ScopeMenu_dtor

// @f4 0x140bb7290  game/interface/menus/ScopeMenu.cpp:278
namespace ns_ScopeMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, size_t argCount,
                   bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_UInt = 4,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    unsigned UValue;
    bool BValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  explicit Value(bool b) : pObjectInterface(0), Type(VT_Boolean) {
    mValue.BValue = b;
  }
  explicit Value(unsigned u) : pObjectInterface(0), Type(VT_UInt) {
    mValue.UValue = u;
  }
  ~Value() throw() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              size_t argCount) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args,
                         argCount, IsDisplayObject());
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class BSKeyboardDevice;
class IFadeDoneCallback;
class IMenu;
class ImageSpaceModifierInstance;
class ImageSpaceModifierInstanceForm;
class ScopeMenu;
namespace ScopeMenuUtil {
class FadeCallback;
}
class TESImageSpaceModifier;
class TESObjectWEAP;
class UI;

extern class BSFixedString const &InterfaceStrings_QScopeMenu();
extern void IMenu_SetMenuCanBeVisible(IMenu *self, bool abMenuCanBeVisible) throw();
extern class ImageSpaceModifierInstanceForm *
ImageSpaceModifierInstanceForm_Trigger(class TESImageSpaceModifier *apMod, float afStrength,
              class NiAVObject *apTarget) throw();
extern void *NiPointer_ImageSpaceModifierInstance_operator_assign(void *self,
                           class ImageSpaceModifierInstance *apObject) throw();
extern bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager const *self) throw();
extern class BSKeyboardDevice *
BSInputDeviceManager_QGamepad(BSInputDeviceManager *self) throw();
extern class BSFixedString const &InterfaceStrings_QVATSMenu();
class UI {
public:
  bool UI_GetMenuOpen_BSFixedString(const BSFixedString &) throw();
};
extern void *operator_new(unsigned __int64 aSize) throw();
extern void *BSTSmartPointer_operator_assign_ScopeMenuUtil(void *self,
                           ScopeMenuUtil::FadeCallback *psrc) throw();
extern void ScopeMenuUtil_FadeCallback_Transition(void *self, int aeTargetState) throw();
extern void ScopeMenu_OnExitingFade(ScopeMenu *self) throw();
extern void Scaleform_RefCountImpl_Release(void *self) throw();
extern class HUDModeType const &HUDMode_QScopeMenu();
extern void SendHUDMessage_PopHudMode(class HUDModeType const &arHUDMode) throw();
extern void SendUIMessage_ShowFaderMenu(bool abFadeOut, bool abBlackFade,
                          float afFadeDuration, bool abRemainVisible,
                          float afMinSeconds,
                          class IFadeDoneCallback *apCallback,
                          bool abBlockPlayerInput,
                          unsigned int aeDataFlags) throw();
extern void ImageSpaceModifierInstance_Stop(class ImageSpaceModifierInstance *apInstance) throw();
enum UI_MESSAGE_RESULTS { kHandled, kIgnore, kPassOn };
enum UI_MESSAGE_TYPE { kUpdate, kShow, kHide = 3 };
struct ScopeMessageData {
  char messageData[0x28];
  int action;
};
class UIMessage {
public:
  virtual ~UIMessage();
  virtual void Visit();
  virtual ScopeMessageData *GetData() throw();
  BSFixedString menu;
  UI_MESSAGE_TYPE type;
};
struct BGSZoomData {
  char cameraData[0x24];
  unsigned ZoomData_uiOverlay;
  char scopeData[16];
  TESImageSpaceModifier *pISMod;
};
struct InstanceData {
  virtual ~InstanceData();
  long refs;
  char fields[0x84];
  BGSZoomData *zoom;
};
class TESObjectWEAP {
public:
  char baseAndInstanceData[0x228];
  BGSZoomData *zoom;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  InstanceData *instanceData;
  ~BGSObjectInstanceT() throw() {
    InstanceData *data = instanceData;
    if (data) {
      unsigned remaining = _InterlockedDecrement(&data->refs);
      if (remaining == 0)
        delete data;
    }
  }
};
class Actor {
  struct Methods {
    void *beforeView[142];
    bool (*IsThirdPerson)(Actor *);
  };

public:
  Methods *methods;
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetCurrentWeapon(BGSEquipIndex) const throw();
};
class BSKeyboardDevice {
  struct Methods {
    void *deviceMethods[11];
    bool (*IsVita)(BSKeyboardDevice *) throw();
  };

public:
  Methods *methods;
  bool IsVita() { return methods->IsVita(this); }
};
class ImageSpaceModifierInstance {
public:
  virtual ~ImageSpaceModifierInstance();
  virtual void DeleteThis();
  long refs;
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {};
class IFadeDoneCallback {
public:
  virtual ~IFadeDoneCallback();
  long refs;
};
namespace ScopeMenuUtil {
class FadeCallback : public IFadeDoneCallback {
public:
  int state;
  ScopeMenu *menu;
  bool interrupted;
  char fadeData[7];
  static void *operator new(size_t size) { return operator_new(size); }
  explicit FadeCallback(void *) throw();
};
} // namespace ScopeMenuUtil
using ScopeMenuUtil::FadeCallback;
extern void ScopeMenuUtil_FadeCallback_Disable(FadeCallback *) throw();
extern Actor *pPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern bool BSFadeNode_bMeshLODEnabled;
extern float fScopeExitingFadeOutSec_uValue_str;
struct CameraState {
  char camera[0x40];
  unsigned state;
};
extern CameraState *BSTSingletonSDMBase_pinstanceS_VATS;
static inline bool IsVATSOpen() {
  UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
  return ui->UI_GetMenuOpen_BSFixedString(InterfaceStrings_QVATSMenu());
}
class IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &) throw();
  char menuData[0x18];
  Value menuObj;
  char gameMenuData[0xa0];
};
class ScopeMenu : public IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &) throw();
  FadeCallback *spFadeCallback;
  BSInputEnableLayer* spInputLayer;
  ImageSpaceModifierInstance *spImageSpaceMod;
  bool bWasIn3rdPerson;
};

// src: PC_PDB_2019 0x140bb7290
UI_MESSAGE_RESULTS ScopeMenu::ProcessMessage(UIMessage &arMessage) throw() {
  UI_MESSAGE_RESULTS result = kPassOn;
  if (arMessage.menu.pData == InterfaceStrings_QScopeMenu().pData) {
    ScopeMessageData *data = arMessage.GetData() ? arMessage.GetData() : 0;
    switch (arMessage.type) {
    case kUpdate:
      if (!data)
        break;
      if (data->action == 0 && !IsVATSOpen()) {
        if (spFadeCallback)
          ScopeMenuUtil_FadeCallback_Disable(spFadeCallback);
        BSTSmartPointer_operator_assign_ScopeMenuUtil(&spFadeCallback, new FadeCallback(this));
        ScopeMenuUtil_FadeCallback_Transition(spFadeCallback, 1);
      } else if (data->action == 1 && spFadeCallback) {
        FadeCallback *callback = spFadeCallback;
        int previous = callback->state;
        callback->state = 4;
        if (previous != 4) {
          if (previous != 3)
            callback->interrupted = true;
          if (callback->menu)
            ScopeMenu_OnExitingFade(callback->menu);
          if (callback->menu)
            Scaleform_RefCountImpl_Release(callback->menu);
          callback->menu = 0;
          SendHUDMessage_PopHudMode(HUDMode_QScopeMenu());
          SendUIMessage_ShowFaderMenu(false, true, fScopeExitingFadeOutSec_uValue_str, false, 0.0f, callback,
                        false, 1);
          BSFadeNode_bMeshLODEnabled = true;
        }
      } else if (!spFadeCallback && data->action == 1 &&
                 !BSTSingletonSDMBase_pinstanceS_VATS->state) {
        UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings_QScopeMenu(), kHide);
        if (spImageSpaceMod) {
          ImageSpaceModifierInstance_Stop(spImageSpaceMod);
          ImageSpaceModifierInstance *old = spImageSpaceMod;
          if (old) {
            spImageSpaceMod = 0;
            unsigned remaining = _InterlockedDecrement(&old->refs);
            if (remaining == 0)
              old->DeleteThis();
          }
        }
      }
      break;
    case kShow:
      if (data) {
        bWasIn3rdPerson = pPlayer_2->methods->IsThirdPerson(pPlayer_2);
        BGSObjectInstanceT<TESObjectWEAP> weapon =
            pPlayer_2->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        BGSZoomData *zoom = weapon.object
                             ? (weapon.instanceData ? weapon.instanceData->zoom
                                                    : weapon.object->zoom)
                             : 0;
        unsigned objectType = menuObj.Type & Value::VTC_TypeMask;
        if (objectType - 8 <= 3) {
          Value overlayFrame(zoom ? zoom->ZoomData_uiOverlay : 0u);
          Scaleform::GFx::Scaleform_GFx_Value_ObjectInterface_Invoke(
              menuObj.pObjectInterface, menuObj.mValue.pData, 0, "SetOverlay",
              &overlayFrame, 1, objectType == Value::VT_DisplayObject);
        }
        if (data->action == 2) {
          IMenu_SetMenuCanBeVisible(this, true);
          if (!spImageSpaceMod && zoom && zoom->pISMod)
            NiPointer_ImageSpaceModifierInstance_operator_assign(&spImageSpaceMod,
                          ImageSpaceModifierInstanceForm_Trigger(zoom->pISMod, 1.0f, 0));
        }
        Value bIsVita(BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) &&
                      BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) &&
                      BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->IsVita());
        menuObj.Invoke("SetIsVita", 0, &bIsVita, 1);
      }
      break;
    case kHide:
      if (data && data->action == 3)
        result = kHandled;
      else if (spFadeCallback) {
        if (spFadeCallback->state == 5) {
          FadeCallback *callback = spFadeCallback;
          spFadeCallback = 0;
          if (callback) {
            unsigned remaining = _InterlockedDecrement(&callback->refs);
            if (remaining == 0)
              delete callback;
          }
        } else
          result = kIgnore;
      }
      break;
    }
  }
  return result;
}
}   // namespace ns_ScopeMenu_ProcessMessage

// @f4 0x140bb78a0  game/interface/menus/ScopeMenu.cpp:412
namespace ns_ScopeMenu_OnEnteringFade {
struct ScopeMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct ImageSpaceModifierInstance;
struct Object7;

struct ScopeMenu
{
    uint8_t pad0[0xf0];
    ImageSpaceModifierInstance* spImageSpaceMod_m_pObject;
    unsigned char bWasIn3rdPerson;
    void OnEnteringFade();
};

struct Object2
{
    virtual void vf0(int);
    virtual void* vf1();
    int m8;
    uint8_t padc[0x84];
    void* m90;
};

struct Object3
{
    uint8_t pad0[0x228];
    void* m228;
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38;
};

struct Object5
{
    virtual void vf0(int);
    virtual void* vf1();
    int m8;
};

struct ImageSpaceModifierInstance
{
    virtual void vf0(int);
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    uint8_t pad0[0xe01];
    unsigned char me01;
};

struct StackObj20
{
    Object3* m0;
    Object2* m8;
};

extern "C" void* IMenu_SetMenuCanBeVisible(void*, unsigned char);
extern "C" void* PlayerCamera_Force1stPerson(void*);
extern "C" void* TaskQueueInterface_QueueCullPlayerGeometry(void*, unsigned char, unsigned char);
extern "C" void* Actor_GetCurrentWeapon(void*, void*, int);
extern "C" void* ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(void*);
extern "C" void* ImageSpaceModifierInstanceForm_Trigger(void*, float, void*);

extern "C" void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern "C" void* TaskQueueInterface_pInstance;
extern "C" int BGSEquipIndex_DEFAULT;
extern "C" Object7* pPlayer_2;
extern "C" float real_3f800000;

void ScopeMenu::OnEnteringFade()
{
    StackObj20 weapon;
    Object4* value6;
    ImageSpaceModifierInstance* value10;
    void* value5;
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    result = IMenu_SetMenuCanBeVisible(this, true);
    if (0 != bWasIn3rdPerson)
    {
        result2 = PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
    }
    result3 = TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
    result4 = Actor_GetCurrentWeapon(pPlayer_2, &weapon, BGSEquipIndex_DEFAULT);
    if (weapon.m0 != 0)
    {
        if (weapon.m8 != 0)
        {
            value6 = (Object4*)weapon.m8->m90;
            goto L_82;
        }
        value5 = weapon.m0->m228;
    }
    else
    {
        value5 = 0;
    }
    value6 = (Object4*)value5;
L_82:
    if ((spImageSpaceMod_m_pObject == 0 && value6 != 0) && value6->m38 != 0)
    {
        result5 = ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(value6->m38);
        result6 = ImageSpaceModifierInstanceForm_Trigger(value6->m38, real_3f800000, 0);
        if (spImageSpaceMod_m_pObject != result6)
        {
            value10 = spImageSpaceMod_m_pObject;
            if (result6 != 0)
            {
                void* value9 = spImageSpaceMod_m_pObject;
                _InterlockedIncrement((long*)((uint8_t*)result6 + 8));
                value10 = (ImageSpaceModifierInstance*)value9;
            }
            spImageSpaceMod_m_pObject = (ImageSpaceModifierInstance*)result6;
            if (value10 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value10->m_uiRefCount);
                if (count0 == 0)
                {
                    result7 = value10->DeleteThis();
                }
            }
        }
    }
    pPlayer_2->me01 |= 4;
    if (weapon.m8 != 0)
    {
        Object2* value12 = weapon.m8;
        if (_InterlockedDecrement((long*)&weapon.m8->m8) == 0)
        {
            value12->vf0(1);
        }
    }
}
}   // namespace ns_ScopeMenu_OnEnteringFade

// @f4 0x140bb79c0  game/interface/menus/ScopeMenu.cpp:436
namespace ns_ScopeMenu_OnExitingFade {
// src: PC_PDB_2019 0x140bb79c0 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern uint64_t BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern uint64_t pPlayer_2;
extern uint64_t TaskQueueInterface_pInstance;
bool PlayerCamera_QCameraEquals(uint8_t*, uint32_t);
bool UI_GetMenuOpen_BSFixedString(uint8_t*, uint8_t*);
uint8_t* InterfaceStrings_QVATSMenu();
void ImageSpaceModifierInstance_Stop(uint8_t*);
void TaskQueueInterface_QueueCullPlayerGeometry(uint8_t*, bool, bool);
void PlayerCamera_Force3rdPerson(uint8_t*);
void IMenu_SetMenuCanBeVisible(uint8_t*, bool);

void ScopeMenu_OnExitingFade(uint8_t* self)
{
    uint64_t t0;
    bool cameraEquals;
    uint64_t t2;
    uint8_t* vATSMenu;
    bool bSFixedString;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    int32_t interlockedDecrement;
    IMenu_SetMenuCanBeVisible(self, false);
    t0 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    cameraEquals = PlayerCamera_QCameraEquals((uint8_t*)t0, 0xc);
    if (((uint8_t)cameraEquals == (uint8_t)0x0)) {
        t2 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        vATSMenu = InterfaceStrings_QVATSMenu();
        bSFixedString = UI_GetMenuOpen_BSFixedString((uint8_t*)t2, vATSMenu);
        if (((uint8_t)bSFixedString == (uint8_t)0x0)) {
            t5 = pPlayer_2;
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5);
            r7 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x600))(t5, 0);
            if (((uint8_t)r7 == (uint8_t)0x0)) {
                if ((*(uint8_t *)&((fields::ScopeMenu *)self)->bWasIn3rdPerson != (uint8_t)0x0)) {
                    PlayerCamera_Force3rdPerson((uint8_t*)BSTSingletonSDMBase_pinstanceS_PlayerCamera);
                } else {
                    TaskQueueInterface_QueueCullPlayerGeometry((uint8_t*)TaskQueueInterface_pInstance, true, false);
                }
            }
        }
    }
    if ((*(uint64_t *)&((fields::ScopeMenu *)self)->spImageSpaceMod_m_pObject != (uint64_t)0)) {
        ImageSpaceModifierInstance_Stop((uint8_t*)*(uint64_t *)&((fields::ScopeMenu *)self)->spImageSpaceMod_m_pObject);
        t8 = *(uint64_t *)&((fields::ScopeMenu *)self)->spImageSpaceMod_m_pObject;
        if ((t8 != (uint64_t)0)) {
            *(uint64_t *)&((fields::ScopeMenu *)self)->spImageSpaceMod_m_pObject = (uint64_t)0;
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t8 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t8) + 0x8))();
            }
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)pPlayer_2 + 0xe01) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)pPlayer_2 + 0xe01) & (uint8_t)0xfb);
}
}   // namespace ns_ScopeMenu_OnExitingFade

// @f4 0x140bb7aa0  game/interface/menus/ScopeMenu.cpp:461
namespace ns_ScopeMenu_PlayIronSightsSound {


// src: Fallout 4 RTTI (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESObjectWEAP
{
public:
    const IKeywordFormBase& AsKeywordFormBase() const { return KeywordFormBase; }

    void* vtable;                        // 000
    char TESBoundObject_[0x158 - 0x8];   // 008
    IKeywordFormBase KeywordFormBase;    // 158
};

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abPlayIfMenusOpen);
}

class ScopeMenu
{
public:
    enum ScopeReason
    {
        kReason_Enter = 0,
        kReason_Exit = 1
    };

    static void PlayIronSightsSound(const TESObjectWEAP& arWeapon, ScopeReason aeReason);
};

// Scope sound pairs per weapon keyword
struct IronSightsSoundEntry
{
    BGSDefaultObject* pKeyword;     // 00
    BGSDefaultObject* pEnterSound;  // 08
    BGSDefaultObject* pExitSound;   // 10
};
extern const IronSightsSoundEntry IronSightsSoundData[6];
extern BGSDefaultObject IronSightsSoundDefaultIn;   // default scope enter sound
extern BGSDefaultObject IronSightsSoundDefaultOut;   // default scope exit sound

// src: PC_PDB_2019 0x140bb7aa0 (Game/Interface/Menus/ScopeMenu.cpp)
void ScopeMenu::PlayIronSightsSound(const TESObjectWEAP& arWeapon, ScopeReason aeReason)
{
    BGSDefaultObject* pSound = 0;
    for (unsigned int i = 0; i < 6 && !pSound; ++i)
    {
        const BGSKeyword* pKeyword = (const BGSKeyword*)IronSightsSoundData[i].pKeyword->pForm;
        if (arWeapon.AsKeywordFormBase().HasKeyword(pKeyword, 0))
        {
            if (aeReason == kReason_Enter)
                pSound = IronSightsSoundData[i].pEnterSound;
            else
                pSound = IronSightsSoundData[i].pExitSound;
        }
    }
    if (!pSound)
        pSound = aeReason == kReason_Enter ? &IronSightsSoundDefaultIn : &IronSightsSoundDefaultOut;
    const BGSSoundDescriptorForm* pDescriptor = (const BGSSoundDescriptorForm*)pSound->pForm;
    if (pDescriptor)
        UIUtils::PlayMenuSound(pDescriptor, true);
}
}   // namespace ns_ScopeMenu_PlayIronSightsSound

// @f4 0x140bb7b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ScopeMenu_lambda_6e1e5978_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ScopeMenu_lambda_6e1e5978_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ScopeMenu_lambda_6e1e5978_operator_call

// @f4 0x140bb7bf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ScopeMenu_lambda_ec016271_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ScopeMenu_lambda_ec016271_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ScopeMenu_lambda_ec016271_operator_call

// @f4 0x140bb7c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScopeMenu_lambda_58a4c6b5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScopeMenu_lambda_58a4c6b5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ScopeMenu_lambda_58a4c6b5_operator_call

// @f4 0x140bb7cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScopeMenu_lambda_58a4c6b5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScopeMenu_lambda_58a4c6b5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ScopeMenu_lambda_58a4c6b5_helper_func_cdecl

// @f4 0x140bb7d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScopeMenu_lambda_7082840b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ScopeMenu_lambda_7082840b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ScopeMenu_lambda_7082840b_operator_call

// @f4 0x140bb7d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScopeMenu_lambda_7082840b_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ScopeMenu_lambda_7082840b_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ScopeMenu_lambda_7082840b_helper_func_cdecl

// @f4 0x140bb7dc0  Scaleform/src/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_ScopeMenu_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ScopeMenu_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ScopeMenu_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_ScopeMenu_ctor

// @f4 0x140bb7e00  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_ScopeMenu_g_pScopeMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_ScopeMenu_g_pScopeMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ScopeMenu creator with the UI, creating the UI on first use.  src: STRING "ScopeMenu"
Registration* TMenuFactory_ScopeMenu_g_pScopeMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "ScopeMenu", TMenuFactory_ScopeMenu_g_pScopeMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_ScopeMenu_g_pScopeMenuNameA_ctor

// @f4 0x140bb7e60  game/interface/menus/ScopeMenu.cpp:78
namespace ns_ScopeMenuUtil_FadeCallback_ctor {
extern "C" void Scaleform_RefCountImpl_AddRef(void* object);

struct FadeCallbackBase
{
    uint32_t field8;
    uint32_t pad0c;
    FadeCallbackBase() : field8(0) {}
};

namespace ScopeMenuUtil
{
    class FadeCallback : public FadeCallbackBase
    {
    public:
        virtual void Callback();
        uint32_t field10;
        uint32_t pad14;
        void* object;
        uint8_t field20;
        FadeCallback(void* object);
        __forceinline void ClearFlag() { field20 = 0; }
    };
}

ScopeMenuUtil::FadeCallback::FadeCallback(void* arMenu)
{
    field10 = 0;
    if (arMenu != 0)
        Scaleform_RefCountImpl_AddRef(arMenu);
    this->object = arMenu;
    uint8_t* flag = &field20;
    *flag = 0;
}
}   // namespace ns_ScopeMenuUtil_FadeCallback_ctor

// @f4 0x140bb7ee0
namespace ns_ScopeMenuUtil_FadeCallback_dtor {
void Scaleform_RefCountImpl_Release(char*);
extern char IFadeDoneCallback_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScopeMenuUtil_FadeCallback_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x18));
    if (value1 != 0) {
        Scaleform_RefCountImpl_Release(value1);
    }
    *reinterpret_cast<char**>(self) = IFadeDoneCallback_vftable;
}
}   // namespace ns_ScopeMenuUtil_FadeCallback_dtor

// @f4 0x140bb7f10  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_ScopeMenuUtil {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_ScopeMenuUtil(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_ScopeMenuUtil(RefObject* apRhs)
{
    RefObject* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ScopeMenuUtil

// @f4 0x140bb7f50  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_ScopeMenu_operator_assign {
struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_RefCountImpl_AddRef(void* value);
void Scaleform_RefCountImpl_Release(void* value);

ReferenceHolder* Scaleform_Ptr_ScopeMenu_operator_assign(ReferenceHolder* object, void* psrc)
{
    if (psrc != NULL)
        Scaleform_RefCountImpl_AddRef(psrc);
    void* previousValue = object->unknown000;
    if (previousValue != NULL)
        Scaleform_RefCountImpl_Release(previousValue);
    object->unknown000 = psrc;
    return object;
}
}   // namespace ns_Scaleform_Ptr_ScopeMenu_operator_assign

// @f4 0x140bb7fe4


// src: RTTI ScopeMenu
// The two virtual destructors require an adjustment through BSInputEventUser.
class ScopeMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    explicit ScopeMenu(const UIMessage&);
    virtual ~ScopeMenu();
};

// src: PC_PDB_2019 0x140bb6df0
// Establish the virtual tables that reference the secondary destructor thunk.
ScopeMenu::ScopeMenu(const UIMessage&)
{
}

// @f4 0x140bb7ff0
namespace ns_ScopeMenuUtil_FadeCallback_scalar_deleting_dtor {
// ScopeMenuUtil::FadeCallback, virtual function slot 0.  src: RTTI (??_7IFadeDoneCallback@@6B@) and pack owner.
// Releases the owned object, installs the IFadeDoneCallback vtable, and optionally re-registers the callback.

extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" void MemoryManager_UpdateInitState(char*, int32_t*);
extern "C" void MemoryManager_Deallocate(char*, void*, int);
extern "C" char  MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" char  IFadeDoneCallback_vftable[];   // ??_7IFadeDoneCallback@@6B@

struct FadeCallback {
    void*    vtable;   // 0x00
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    void*    unk18;    // 0x18
};

FadeCallback* ScopeMenuUtil_FadeCallback_scalar_deleting_dtor(FadeCallback* self, int flag)
{
    void* owned = self->unk18;
    if (owned)
        Scaleform_RefCountImpl_Release(owned);
    self->vtable = IFadeDoneCallback_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ScopeMenuUtil_FadeCallback_scalar_deleting_dtor

// @f4 0x140bb8060
namespace ns_ScopeMenu_scalar_deleting_dtor {
extern "C" void ScopeMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ScopeMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ScopeMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ScopeMenu::ScopeMenu_scalar_deleting_dtor(unsigned int flag)
{
    ScopeMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_ScopeMenu_scalar_deleting_dtor

// @f4 0x140bb8130  game/interface/menus/ScopeMenu.cpp:81
namespace ns_ScopeMenuUtil_FadeCallback_Disable {
// Releases the held object.  src: reasoned name
extern "C" void Scaleform_RefCountImpl_Release(void* aObject);

// The object being reset.  src: reasoned name
struct FadeCallback
{
    char pad000[0x10];
    unsigned int m_u10;  // 0x10
    char pad014[0x04];
    void* m_p18;         // 0x18
    void Disable();
};

// Releases the held object and clears the state.
// src: reasoned name
void FadeCallback::Disable()
{
    if (m_p18 != NULL)
        Scaleform_RefCountImpl_Release(m_p18);
    void** pObject = &m_p18;
    *pObject = NULL;
    m_u10 = 6;
}
}   // namespace ns_ScopeMenuUtil_FadeCallback_Disable

// @f4 0x140bb8190  game/interface/menus/ScopeMenu.cpp:145
namespace ns_ScopeMenuUtil_FadeCallback_OnFadeComplete {
struct FadeTarget_140bb78a0;
void ScopeMenu_OnEnteringFade(void* p);
void SendUIMessage_ShowFaderMenu(void* a, bool b, float c, int d, float e, void* cb, bool f, int g);
void* HUDMode_QScopeMenu();
void SendHUDMessage_PushHudMode(void* p);
void* InterfaceStrings_QScopeMenu();
void UIMessageQueue_AddMessage(void* a, void* b, int c);
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern float fScopeEnteringFadeOutSec_uValue_str;

namespace ScopeMenuUtil {
class FadeCallback {
public:
    virtual void Dummy0();
    virtual void ScopeMenuUtil_FadeCallback_OnFadeComplete();
    void* pad08;
    int state;
    void* target;
    bool skip;
};

void FadeCallback::Dummy0() {}

void FadeCallback::ScopeMenuUtil_FadeCallback_OnFadeComplete()
{
    if (skip) {
        skip = false;
        return;
    }
    switch (state) {
    case 1:
        state = 2;
        if (target)
            ns_ScopeMenuUtil_FadeCallback_OnFadeComplete::ScopeMenu_OnEnteringFade(target);
        ns_ScopeMenuUtil_FadeCallback_OnFadeComplete::SendUIMessage_ShowFaderMenu(0, true, fScopeEnteringFadeOutSec_uValue_str, 0, 0.0f, this, false, 1);
        ns_ScopeMenuUtil_FadeCallback_OnFadeComplete::SendHUDMessage_PushHudMode(ns_ScopeMenuUtil_FadeCallback_OnFadeComplete::HUDMode_QScopeMenu());
        break;
    case 2:
        state = 3;
        break;
    case 4:
        state = 5;
        void* d = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        ns_ScopeMenuUtil_FadeCallback_OnFadeComplete::UIMessageQueue_AddMessage(d, ns_ScopeMenuUtil_FadeCallback_OnFadeComplete::InterfaceStrings_QScopeMenu(), UIMT_HIDE);
        break;
    }
}
}
}   // namespace ns_ScopeMenuUtil_FadeCallback_OnFadeComplete

// @f4 0x140bb8260  bsdevices/UserEventDefines.h:206
namespace ns_UserEvents_QSteady {
extern int UserEvents_QSteady_local_static_guard;
extern unsigned char UserEvents_QSteady_SteadyStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QSteady_SteadyStr();

void* UserEvents_QSteady()
{
    if ((UserEvents_QSteady_local_static_guard & 1) == 0)
    {
        UserEvents_QSteady_local_static_guard = UserEvents_QSteady_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSteady_SteadyStr, "Steady");
        atexit_atonexit(atexit_UserEvents_QSteady_SteadyStr);
    }
    return UserEvents_QSteady_SteadyStr;
}
}   // namespace ns_UserEvents_QSteady

// @f4 0x140bb8340  game/interface/menus/ScopeMenu.cpp:85
namespace ns_ScopeMenuUtil_FadeCallback_Transition {
struct Object1_140bb8340;
struct Object2_140bb8340;
struct Object3_140bb8340;
struct Object4_140bb8340;
struct Object5_140bb8340;
struct EffectData_140bb8340;

struct FadeCallback
{
    int64_t unk00;
    int64_t unk08;
    int32_t eState;
    int32_t unk14;
    Object1_140bb8340* spMenu;
    int8_t bFadeInterrupted;
    void Transition(int32_t nextState);
};

struct EffectData_140bb8340
{
    int8_t unk00[0x20];
    float speed;
};

struct WeaponInstance_140bb8340
{
    int8_t unk00[0x230];
    EffectData_140bb8340* effect;
};

struct WeaponObject_140bb8340
{
    virtual void unk00(int32_t flags) = 0;
    long refCount;
    int8_t unk0c[0x8c];
    EffectData_140bb8340* effect;
};

struct WeaponResult_140bb8340
{
    WeaponInstance_140bb8340* instance;
    WeaponObject_140bb8340* weapon;
};

extern "C" {
extern int8_t BSFadeNode_bMeshLODEnabled;
extern int32_t BGSEquipIndex_DEFAULT;
extern Object2_140bb8340* pPlayer_2;
extern Object3_140bb8340* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern float fScopeExitingFadeOutSec_uValue_str;
extern float fScopeEnteringFadeOutSec_uValue_str;
extern float TESObjectWEAP_fDefaultSightedTransitionSeconds;
extern float real_3dcccccd;
extern float fScopeEnteringFadeInSec_uValue_str;
}

extern "C" const Object4_140bb8340& InterfaceStrings_QScopeMenu();
extern "C" void UIMessageQueue_AddMessage(Object3_140bb8340* queue, const Object4_140bb8340& text, int32_t messageType);
extern "C" void ScopeMenu_OnExitingFade(Object1_140bb8340* menu);
extern "C" void ScopeMenu_OnEnteringFade(Object1_140bb8340* menu);
extern "C" void Scaleform_RefCountImpl_Release(Object1_140bb8340* menu);
extern "C" const Object5_140bb8340& HUDMode_QScopeMenu();
extern "C" void SendHUDMessage_PopHudMode(const Object5_140bb8340& mode);
extern "C" void SendHUDMessage_PushHudMode(const Object5_140bb8340& mode);
extern "C" void SendUIMessage_ShowFaderMenu(bool first, bool second, float duration, bool fourth, float fifth, FadeCallback* callback, bool seventh, int32_t eighth);
extern "C" void Actor_GetCurrentWeapon(Object2_140bb8340* actor,WeaponResult_140bb8340* result, int32_t equipIndex);

static inline void BSScript_NativeFunction0_Actor_int_HasStub_helper_140bb8340(WeaponObject_140bb8340* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

// src: PC_PDB_2019 0x140bb8340
void FadeCallback::Transition(int32_t aeTargetState)
{
    int32_t previousState = eState;
    eState = aeTargetState;

    switch (aeTargetState)
    {
    case 1:
        if (previousState != 0)
            bFadeInterrupted = 1;
        {
            WeaponResult_140bb8340 weap;
            Actor_GetCurrentWeapon(pPlayer_2, &weap, BGSEquipIndex_DEFAULT);
            float fade;
            if (weap.instance != 0)
            {
                float speed;
                if (weap.weapon != 0 && weap.weapon->effect != 0)
                    speed = weap.weapon->effect->speed;
                else if (weap.instance->effect != 0)
                    speed = weap.instance->effect->speed;
                else
                    speed = TESObjectWEAP_fDefaultSightedTransitionSeconds;
                fade = speed - real_3dcccccd;
                if (!(fade > real_3dcccccd))
                    fade = real_3dcccccd;
            }
            else
            {
                fade = fScopeEnteringFadeInSec_uValue_str;
            }
            SendUIMessage_ShowFaderMenu(true, true, fade, true, 0.0f, this, false, 1u);
            BSFadeNode_bMeshLODEnabled = 0;
            if (weap.weapon != 0)
                BSScript_NativeFunction0_Actor_int_HasStub_helper_140bb8340(weap.weapon);
        }
        break;

    case 2:
        if (spMenu != 0)
            ScopeMenu_OnEnteringFade(spMenu);
        SendUIMessage_ShowFaderMenu(false, true, fScopeEnteringFadeOutSec_uValue_str, false, 0.0f, this, false, 1u);
        return SendHUDMessage_PushHudMode(HUDMode_QScopeMenu());

    case 4:
        if (previousState == 4)
            break;
        if (previousState != 3)
            bFadeInterrupted = 1;
        if (spMenu != 0)
            ScopeMenu_OnExitingFade(spMenu);
        if (spMenu != 0)
            Scaleform_RefCountImpl_Release(spMenu);
        spMenu = 0;
        SendHUDMessage_PopHudMode(HUDMode_QScopeMenu());
        SendUIMessage_ShowFaderMenu(false, true, fScopeExitingFadeOutSec_uValue_str, false, 0.0f, this, false, 1u);
        BSFadeNode_bMeshLODEnabled = 1;
        break;

    case 5:
        {
            Object3_140bb8340* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            const Object4_140bb8340& text = InterfaceStrings_QScopeMenu();
            return UIMessageQueue_AddMessage(queue, text, UIMT_HIDE);
        }
    }
}
}   // namespace ns_ScopeMenuUtil_FadeCallback_Transition

// @f4 0x142a8a570  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScopeMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScopeMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScopeMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScopeMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScopeMenu

// @f4 0x142a8a5a0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ScopeMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8a5b0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8a600  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScopeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScopeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScopeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScopeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScopeMenu

// @f4 0x142a8a610  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu

// @f4 0x142a8a620  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu

// @f4 0x142a8a630  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ScopeMenu {
extern float DEG_1_ScopeMenu;
extern float DEG_15_ScopeMenu;

// Derives one global setting from another at startup.
void init_DEG_15_ScopeMenu()
{
    DEG_15_ScopeMenu = DEG_1_ScopeMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_ScopeMenu

// @f4 0x142a8a650  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ScopeMenu {
extern float DEG_TO_RAD_ScopeMenu;
extern float DEG_1_ScopeMenu;

void init_DEG_1_ScopeMenu()
{
    DEG_1_ScopeMenu = DEG_TO_RAD_ScopeMenu;
}
}   // namespace ns_init_DEG_1_ScopeMenu

// @f4 0x142a8a670  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ScopeMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ScopeMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ScopeMenu, 0);
}

// @f4 0x142a8a680  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ScopeMenu;
extern float fBS2HkScaleSC_ScopeMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ScopeMenu()
{
    fBS2HkScaleSC_ScopeMenu = 1.0f / fHk2BSScaleSC_ScopeMenu;
}

// @f4 0x142a8a6a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ScopeMenu {
extern float DEG_15_ScopeMenu;
extern float fMaxAngleToConsiderForwardC_ScopeMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ScopeMenu()
{
    fMaxAngleToConsiderForwardC_ScopeMenu = DEG_15_ScopeMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ScopeMenu

// @f4 0x142a8a6c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ScopeMenu {
extern float DEG_1_ScopeMenu;
extern float fSmallAngleS_ScopeMenu;

void init_Movement_Constants_fSmallAngleS_ScopeMenu()
{
    fSmallAngleS_ScopeMenu = DEG_1_ScopeMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ScopeMenu

// @f4 0x142a8a6e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ScopeMenu {
extern float DEG_1_ScopeMenu;
extern float fSmallAngleSpeedS_ScopeMenu;

void init_Movement_Constants_fSmallAngleSpeedS_ScopeMenu()
{
    fSmallAngleSpeedS_ScopeMenu = DEG_1_ScopeMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ScopeMenu

// @f4 0x142a8a700  game/interface/menus/ScopeMenu.cpp:59
namespace ns_init_g_ScopeMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_ScopeMenu_g_pScopeMenuNameA_CreateMenu();

uint64_t init_g_ScopeMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "ScopeMenu", (void*)&TMenuFactory_ScopeMenu_g_pScopeMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_ScopeMenuFactory

// @f4 0x142a8a740  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ScopeMenu {
extern float fBS2HkScaleSC_ScopeMenu;
extern float vBS2HkScaleSC_ScopeMenu;
extern float vBS2HkScaleSC_m128_f32_1_ScopeMenu;
extern float vBS2HkScaleSC_m128_f32_2_ScopeMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ScopeMenu()
{
    vBS2HkScaleSC_ScopeMenu = fBS2HkScaleSC_ScopeMenu;
    vBS2HkScaleSC_m128_f32_1_ScopeMenu = fBS2HkScaleSC_ScopeMenu;
    vBS2HkScaleSC_m128_f32_2_ScopeMenu = fBS2HkScaleSC_ScopeMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ScopeMenu

// @f4 0x142a8a770  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ScopeMenu {
extern float fHk2BSScaleSC_ScopeMenu;
extern float vHk2BSScaleSC_ScopeMenu;
extern float vHk2BSScaleSC_m128_f32_1_ScopeMenu;
extern float vHk2BSScaleSC_m128_f32_2_ScopeMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ScopeMenu()
{
    vHk2BSScaleSC_ScopeMenu = fHk2BSScaleSC_ScopeMenu;
    vHk2BSScaleSC_m128_f32_1_ScopeMenu = fHk2BSScaleSC_ScopeMenu;
    vHk2BSScaleSC_m128_f32_2_ScopeMenu = fHk2BSScaleSC_ScopeMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ScopeMenu

// @f4 0x142bcfe10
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

// @f4 0x142bcfe70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScopeMenu()
{
}

// @f4 0x142bcfe80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScopeMenu

// @f4 0x142bcfe90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScopeMenu

// @f4 0x142bcfea0
namespace ns_atexit_UserEvents_QSteady_SteadyStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QSteady_SteadyStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QSteady_SteadyStr() { BSFixedString_dtor(&UserEvents_QSteady_SteadyStr); }
}   // namespace ns_atexit_UserEvents_QSteady_SteadyStr
