#include "BSSoundHandle.h"
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "Scaleform_GFx_Value.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BSAudioManager.h"
#include "shared/BSAudio.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BGSKeyword.h"
#include "types/TESContainer.h"
#include "types/IUIMessageData.h"
#include "enums/Interface3D.h"
#include "enums/UI_DEPTH_PRIORITY.h"
#include "enums/UI_MESSAGE_TYPE.h"
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESBoundObject : public TESForm {};
class TESFurniture : public TESBoundObject {};
class BGSTerminal : public TESFurniture {
public:
  struct MenuItem {
    BGSLocalizedString displayText;
  };
};
namespace Interface3D {
class Renderer;
}
using Interface3D::Renderer;
template <class T> struct NiRect;
template <> class NiPointer<TESObjectREFR> {
public:
  TESObjectREFR *m_pObject;
  TESObjectREFR *get() const { return m_pObject; }
  operator bool() const { return m_pObject != 0; }
};
class BGSNote;
class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
  virtual ~BSISoundDescriptor();
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class PipboyManager;
class TerminalMenu;
extern BGSSoundDescriptorForm *BGSAudio_GetSoundDescriptor_char(char const *apFormName);
extern BSAudio &BSAudioManager_QInstance();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, BSSoundHandle &arHandle,
                          BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          BSISoundDescriptor::ExtraResolutionData *apData);
extern unsigned int BSSoundHandle_IsValid(BSSoundHandle const *self);

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle,
                          NiPointer<TESObjectREFR> &spSmartPointerOut);
extern BGSTerminal *BGSNote_GetNoteTerminal(BGSNote const *self);
extern TESContainer *TESFurniture_GetContainer(TESFurniture *self);
extern BGSNote *TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(RefHandle &arhHolotapeOriginalRef,
                              unsigned int &aruiCurrentHolotapeBaseID,
                              unsigned short &arusCurrentHolotapeRefID);
extern void BGSTerminal_MenuItem_SetDisplayResult(BGSTerminal::MenuItem *self, BGSNote *apHolotape);
// Message types and render modes pass as integer codes in the argument
// registers.
extern void BSUIMessageData_SendUIStringMessage(BSFixedString const &arMenuName, int aeType,
                          BSFixedString const &arFixedString);
extern void BGSLocalizedString_SetString(BGSLocalizedString *self, char const *apData);
extern BSFixedString const &InterfaceStrings_QTerminalMenu();
extern BSFixedString const &PipboyManager_Get3DRendererName(PipboyManager const *self);
extern Renderer *Interface3D_Renderer_GetByName(BSFixedString const &astrName);
extern Renderer *Interface3D_Renderer_Create(BSFixedString const &astrName, int aeDepth,
                               float aFOV, bool aAlwaysRenderWhenEnabled);
extern void Interface3D_Renderer_Offscreen_SetRenderTargetSize(Renderer *self, int aeSize);
extern void Interface3D_Renderer_Offscreen_SetPostEffect(Renderer *self, int aeEffect);
extern void Interface3D_Renderer_MainScreen_SetBackgroundMode(Renderer *self, int aeMode);
extern void Interface3D_Renderer_Offscreen_SetDisplayMode(Renderer *self, int aeMode,
                          char const *apScreenGeomName,
                          char const *apScreenMaterialName);
extern void Interface3D_Renderer_MainScreen_SetWorldAttached3D(Renderer *self, NiAVObject *apRoot3D);
extern void Interface3D_Renderer_Enable(Renderer *self, bool aUnhideGeometries);
extern bool PowerArmor_QActorInPowerArmor(Actor const &arActor);
extern BSFixedString const &InterfaceStrings_QTerminalRenderOverride();
extern BSFixedString const &InterfaceStrings_QPipboyMenu();
extern void BSUIMessageData_SendUIStringBoolMessage(BSFixedString const &arMenuName, int aeType,
                          BSFixedString const &arFixedString, bool abBoolData);
extern void Interface3D_Renderer_SetViewport(Renderer *self, Movie &arUI,
                          const NiRect<float> &arRenderArea);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(Value::ObjectInterface *self, void *pdata,
                          Value *presult, char const *name, const Value *pargs,
                          unsigned __int64 nargs, bool isdobj);
// SetMode takes the integer mode code in the second argument.
extern void TerminalMenu_SetMode(TerminalMenu *self, int aeNewMode);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface *self, Value *val, void *pobj);

class RefHandleUIData : public IUIMessageData {
public:
  RefHandle handle;
};
class TESFormUIData : public IUIMessageData {
public:
  TESForm *form;
};
// The keyword query is the second virtual on the keyword base.
class KeywordSource {
public:
  virtual ~KeywordSource();
  virtual bool HasKeyword(BGSKeyword *, unsigned);
};
// The keyword base is accessed directly, without a nullable base conversion.
struct ReferenceKeywords {
  char referencePrefix[0x50];
  KeywordSource keywords;
};
static inline KeywordSource &Keywords(TESObjectREFR *ref) {
  return reinterpret_cast<ReferenceKeywords *>(ref)->keywords;
}
static inline BGSTerminal *GetBaseObject(TESObjectREFR *ref) {
  return static_cast<BGSTerminal *>(ref->data.pObjectReference);
}
// Get3D dispatches through slot 140 of the primary virtual table.
static inline NiAVObject *Get3D(TESObjectREFR *ref) {
  typedef NiAVObject *(*Get3DFunction)(TESObjectREFR *);
  return (*reinterpret_cast<Get3DFunction **>(ref))[140](ref);
}
class PlayerCharacter : public Actor {
public:
  char playerState[0xa40 - sizeof(Actor)];
  BGSNote *holotape;
};
extern PlayerCharacter *pPlayer_2;
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;
extern BGSTerminal *TerminalMenuUtils_pDefaultTerminalObj;
extern BGSTerminal *TerminalMenuUtils_pTerminalObj;
extern bool TerminalMenuUtils_bHolotapeButtonEnabled, TerminalMenuUtils_bHolotapeButtonVisible;
extern BGSTerminal::MenuItem TerminalMenuUtils_holotapeMenuItemHandler;
extern const char *sPlayTape_uValue_str;
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern BGSKeyword *IsCircularTerminal_DO_pForm;
extern BGSKeyword *AutoLoadHolotape_DO_pForm;
template <class T> struct NiRect {
  T left, right, top, bottom;
  NiRect(T l, T r, T t, T b) : left(l), right(r), top(t), bottom(b) {}
  __forceinline void Set(bool inset) {
    if (inset) {
      *this = NiRect(0.1f, 0.9f, 0.1f, 0.9f);
    } else {
      *this = NiRect(0.0f, 1.0f, 0.0f, 1.0f);
    }
  }
};
extern NiRect<float> TerminalMenuUtils_RenderArea;
// The screen visitor receives the menu and the address of the output pointer.
struct ScreenSearch {
  TerminalMenu *menu;
  NiAVObject *&screen;
};
extern void BSVisit_TraverseScenegraphAVObjects_lambda_a6a7630a(NiAVObject *, const ScreenSearch &);
struct MenuValue : Value {
  MenuValue(bool value) {
    pObjectInterface = 0;
    Type = VT_Boolean;
    mValue.BValue = value;
  }
  bool IsManaged() const { return (Type & VTC_ManagedBit) != 0; }
  ~MenuValue() {
    if (IsManaged())
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
  }
};

class TerminalMenu {
public:
  char menuBase[0x20];
  struct MenuRoot : Value {
    bool Invoke(const char *name, const Value *args, unsigned count) {
      return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, 0, name, args, count,
                           (Type & VTC_TypeMask) == VT_DisplayObject);
    }
  };
  MenuRoot root;
  Movie *movie;
  BSFixedString rendererName;
  char menuState[0x1e8];
  BSSoundHandle hCharScrollLoop;
  unsigned eMode;
  unsigned __int64 uiSoundMark;
  unsigned __int64 uiResponseTextTimeout;
  unsigned __int64 uiLoginTextTimeout;
  bool bAutoEjectHolotapeOnExit;
  bool CancelPressRegistered;
  bool AutoLoadHolotape;
  void InitMenu(IUIMessageData *);
};

static inline BGSNote *CurrentHolotape() {
  RefHandle handle;
  unsigned baseId;
  unsigned short refId;
  return TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(handle, baseId, refId);
}

static __forceinline void SetHolotape(BGSNote *note) {
  BGSTerminal_MenuItem_SetDisplayResult(&TerminalMenuUtils_holotapeMenuItemHandler, note);
  BSUIMessageData_SendUIStringMessage(BSFixedString("TerminalMenuButtons"), UIMT_USER_EVENT,
                BSFixedString("SetHolotapeButtonText"));
}

// src: PC_PDB_2019 0x140bc8ea0
void TerminalMenu::InitMenu(IUIMessageData *apShowMessageData) {
  if (eMode != 0)
    return;
  BGSSoundDescriptorForm *form = BGSAudio_GetSoundDescriptor_char("UITerminalCharScrollLP");
  if (form) {
    BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), hCharScrollLoop, *form, 0, 0, 0);
  }
  BSSoundHandle_IsValid(&hCharScrollLoop);
  if (RefHandleUIData *ref =
          dynamic_cast<RefHandleUIData *>(apShowMessageData)) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ref->handle, TerminalMenuUtils_spTerminalRef);
  } else if (TESFormUIData *data =
                 dynamic_cast<TESFormUIData *>(apShowMessageData)) {
    if (data->form && data->form->cFormType == 0x37)
      TerminalMenuUtils_pDefaultTerminalObj = static_cast<BGSTerminal *>(data->form);
  }
  BGSTerminal *terminal = 0;
  if (TerminalMenuUtils_spTerminalRef)
    terminal = GetBaseObject(TerminalMenuUtils_spTerminalRef.get());
  else if (TerminalMenuUtils_pDefaultTerminalObj)
    terminal = TerminalMenuUtils_pDefaultTerminalObj;
  else if (pPlayer_2->holotape)
    terminal = BGSNote_GetNoteTerminal(pPlayer_2->holotape);
  TerminalMenuUtils_pTerminalObj = terminal;
  TerminalMenuUtils_bHolotapeButtonEnabled = false;
  TerminalMenuUtils_bHolotapeButtonVisible = false;
  if (TerminalMenuUtils_spTerminalRef && TESFurniture_GetContainer(GetBaseObject(TerminalMenuUtils_spTerminalRef.get()))) {
    SetHolotape(CurrentHolotape());
    BGSLocalizedString_SetString(&TerminalMenuUtils_holotapeMenuItemHandler.displayText, sPlayTape_uValue_str);
  } else
    SetHolotape(0);
  rendererName = TerminalMenuUtils_spTerminalRef ? InterfaceStrings_QTerminalMenu() : PipboyManager_Get3DRendererName(BSTSingletonSDMBase_pinstanceS_PipboyManager);
  Renderer *renderer = Interface3D_Renderer_GetByName(rendererName);
  if (!renderer) {
    renderer = Interface3D_Renderer_Create(rendererName, UIDP_STANDARD, 0, false);
    if (renderer) {
      Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, Interface3D::OM_PIPBOY);
      Interface3D_Renderer_Offscreen_SetPostEffect(renderer, Interface3D::PE_PIPBOY);
      Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, Interface3D::BG_LIVE);
    }
  }
  if (renderer) {
    if (TerminalMenuUtils_spTerminalRef) {
      NiAVObject *pscreen = 0;
      ScreenSearch search = {this, pscreen};
      BSVisit_TraverseScenegraphAVObjects_lambda_a6a7630a(Get3D(TerminalMenuUtils_spTerminalRef.get()), search);
      Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, 1, "Screen:0", 0);
      Interface3D_Renderer_MainScreen_SetWorldAttached3D(renderer, pscreen);
      TerminalMenuUtils_RenderArea.Set(
          Keywords(TerminalMenuUtils_spTerminalRef.get()).HasKeyword(IsCircularTerminal_DO_pForm, 0));
      Interface3D_Renderer_Enable(renderer, false);
    } else {
      TerminalMenuUtils_RenderArea.Set(PowerArmor_QActorInPowerArmor(*pPlayer_2));
      BSUIMessageData_SendUIStringBoolMessage(InterfaceStrings_QPipboyMenu(), UIMT_UPDATE, InterfaceStrings_QTerminalRenderOverride(), true);
    }
    Interface3D_Renderer_SetViewport(renderer, *movie, TerminalMenuUtils_RenderArea);
  }
  AutoLoadHolotape =
      TerminalMenuUtils_spTerminalRef &&
      Keywords(TerminalMenuUtils_spTerminalRef.get()).HasKeyword(AutoLoadHolotape_DO_pForm, 0) &&
      CurrentHolotape();
  MenuValue intro(AutoLoadHolotape);
  root.Invoke("RegisterTerminalElements", &intro, 1);
  if (AutoLoadHolotape)
    TerminalMenu_SetMode(this, 6);
}
