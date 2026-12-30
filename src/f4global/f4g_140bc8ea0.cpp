#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSSoundHandle.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "Scaleform_GFx_Value.h"
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BGSLocalizedString {
public:
  BSFixedString text;
};
class BGSKeyword;
class TESBoundObject : public TESForm {};
class TESFurniture : public TESBoundObject {};
class BGSTerminal : public TESFurniture {
public:
  struct MenuItem {
    BGSLocalizedString displayText;
  };
};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
namespace Interface3D {
class Renderer;
}
using Interface3D::Renderer;
template <class T> struct NiRect;
template <class T> class NiPointer;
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
class NiAVObject;
class PipboyManager;
class TESContainer;
class TerminalMenu;
extern BGSSoundDescriptorForm *FUN_14082f700(char const *apFormName);
extern BSAudio &FUN_141ac9a70();
extern bool FUN_141aca5d0(BSAudioManager *self, BSSoundHandle &arHandle,
                          BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          BSISoundDescriptor::ExtraResolutionData *apData);
extern unsigned int FUN_141ac81f0(BSSoundHandle const *self);

extern bool FUN_14000ab60(RefHandle &aHandle,
                          NiPointer<TESObjectREFR> &spSmartPointerOut);
extern BGSTerminal *FUN_14056eb10(BGSNote const *self);
extern TESContainer *FUN_140315260(TESFurniture *self);
extern BGSNote *FUN_140bcb820(RefHandle &arhHolotapeOriginalRef,
                              unsigned int &aruiCurrentHolotapeBaseID,
                              unsigned short &arusCurrentHolotapeRefID);
extern void FUN_1403072c0(BGSTerminal::MenuItem *self, BGSNote *apHolotape);
// Message types and render modes pass as integer codes in the argument
// registers.
extern void FUN_14204f6a0(BSFixedString const &arMenuName, int aeType,
                          BSFixedString const &arFixedString);
extern void FUN_1401b2e60(BGSLocalizedString *self, char const *apData);
extern BSFixedString const &FUN_14204c570();
extern BSFixedString const &FUN_140c20120(PipboyManager const *self);
extern Renderer *FUN_140ae5ca0(BSFixedString const &astrName);
extern Renderer *FUN_140ae59b0(BSFixedString const &astrName, int aeDepth,
                               float aFOV, bool aAlwaysRenderWhenEnabled);
extern void FUN_140ae63d0(Renderer *self, int aeSize);
extern void FUN_140ae6470(Renderer *self, int aeEffect);
extern void FUN_140ae5eb0(Renderer *self, int aeMode);
extern void FUN_140ae6420(Renderer *self, int aeMode,
                          char const *apScreenGeomName,
                          char const *apScreenMaterialName);
extern void FUN_140ae5f30(Renderer *self, NiAVObject *apRoot3D);
extern void FUN_140ae5bc0(Renderer *self, bool aUnhideGeometries);
extern bool FUN_1409cc980(Actor const &arActor);
extern BSFixedString const &FUN_14204c5d0();
extern BSFixedString const &FUN_14204bd30();
extern void FUN_14204f7c0(BSFixedString const &arMenuName, int aeType,
                          BSFixedString const &arFixedString, bool abBoolData);
extern void FUN_140ae6c80(Renderer *self, Movie &arUI,
                          const NiRect<float> &arRenderArea);
extern bool FUN_1420b1d20(Value::ObjectInterface *self, void *pdata,
                          Value *presult, char const *name, const Value *pargs,
                          unsigned __int64 nargs, bool isdobj);
// SetMode takes the integer mode code in the second argument.
extern void FUN_140bc87c0(TerminalMenu *self, int aeNewMode);
extern void FUN_1420b9c80(Value::ObjectInterface *self, Value *val, void *pobj);

class IUIMessageData {
public:
  virtual ~IUIMessageData();
  char message[16];
};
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
extern PlayerCharacter *DAT_145aa4388;
extern NiPointer<TESObjectREFR> DAT_145a68e40;
extern BGSTerminal *DAT_145a68d48;
extern BGSTerminal *DAT_145a68c38;
extern bool DAT_145a68d45, DAT_145a68d44;
extern BGSTerminal::MenuItem DAT_145a68e18;
extern const char *DAT_143731b58;
extern PipboyManager *DAT_1459d9dd0;
extern BGSKeyword *DAT_1459dc8a0;
extern BGSKeyword *DAT_1459dc638;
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
extern NiRect<float> DAT_143782988;
// The screen visitor receives the menu and the address of the output pointer.
struct ScreenSearch {
  TerminalMenu *menu;
  NiAVObject *&screen;
};
extern void FUN_140bd0a50(NiAVObject *, const ScreenSearch &);
struct MenuValue : Value {
  MenuValue(bool value) {
    pObjectInterface = 0;
    Type = VT_Boolean;
    mValue.BValue = value;
  }
  bool IsManaged() const { return (Type & VTC_ManagedBit) != 0; }
  ~MenuValue() {
    if (IsManaged())
      FUN_1420b9c80(pObjectInterface, this, mValue.pData);
  }
};

class TerminalMenu {
public:
  char menuBase[0x20];
  struct MenuRoot : Value {
    bool Invoke(const char *name, const Value *args, unsigned count) {
      return FUN_1420b1d20(pObjectInterface, mValue.pData, 0, name, args, count,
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
  return FUN_140bcb820(handle, baseId, refId);
}

static __forceinline void SetHolotape(BGSNote *note) {
  FUN_1403072c0(&DAT_145a68e18, note);
  FUN_14204f6a0(BSFixedString("TerminalMenuButtons"), 6,
                BSFixedString("SetHolotapeButtonText"));
}

// src: PC_PDB_2019 0x140bc8ea0
void TerminalMenu::InitMenu(IUIMessageData *apShowMessageData) {
  if (eMode != 0)
    return;
  BGSSoundDescriptorForm *form = FUN_14082f700("UITerminalCharScrollLP");
  if (form) {
    FUN_141aca5d0(&FUN_141ac9a70(), hCharScrollLoop, *form, 0, 0, 0);
  }
  FUN_141ac81f0(&hCharScrollLoop);
  if (RefHandleUIData *ref =
          dynamic_cast<RefHandleUIData *>(apShowMessageData)) {
    FUN_14000ab60(ref->handle, DAT_145a68e40);
  } else if (TESFormUIData *data =
                 dynamic_cast<TESFormUIData *>(apShowMessageData)) {
    if (data->form && data->form->cFormType == 0x37)
      DAT_145a68d48 = static_cast<BGSTerminal *>(data->form);
  }
  BGSTerminal *terminal = 0;
  if (DAT_145a68e40)
    terminal = GetBaseObject(DAT_145a68e40.get());
  else if (DAT_145a68d48)
    terminal = DAT_145a68d48;
  else if (DAT_145aa4388->holotape)
    terminal = FUN_14056eb10(DAT_145aa4388->holotape);
  DAT_145a68c38 = terminal;
  DAT_145a68d45 = false;
  DAT_145a68d44 = false;
  if (DAT_145a68e40 && FUN_140315260(GetBaseObject(DAT_145a68e40.get()))) {
    SetHolotape(CurrentHolotape());
    FUN_1401b2e60(&DAT_145a68e18.displayText, DAT_143731b58);
  } else
    SetHolotape(0);
  rendererName = DAT_145a68e40 ? FUN_14204c570() : FUN_140c20120(DAT_1459d9dd0);
  Renderer *renderer = FUN_140ae5ca0(rendererName);
  if (!renderer) {
    renderer = FUN_140ae59b0(rendererName, 6, 0, false);
    if (renderer) {
      FUN_140ae63d0(renderer, 0);
      FUN_140ae6470(renderer, 1);
      FUN_140ae5eb0(renderer, 0);
    }
  }
  if (renderer) {
    if (DAT_145a68e40) {
      NiAVObject *pscreen = 0;
      ScreenSearch search = {this, pscreen};
      FUN_140bd0a50(Get3D(DAT_145a68e40.get()), search);
      FUN_140ae6420(renderer, 1, "Screen:0", 0);
      FUN_140ae5f30(renderer, pscreen);
      DAT_143782988.Set(
          Keywords(DAT_145a68e40.get()).HasKeyword(DAT_1459dc8a0, 0));
      FUN_140ae5bc0(renderer, false);
    } else {
      DAT_143782988.Set(FUN_1409cc980(*DAT_145aa4388));
      FUN_14204f7c0(FUN_14204bd30(), 0, FUN_14204c5d0(), true);
    }
    FUN_140ae6c80(renderer, *movie, DAT_143782988);
  }
  AutoLoadHolotape =
      DAT_145a68e40 &&
      Keywords(DAT_145a68e40.get()).HasKeyword(DAT_1459dc638, 0) &&
      CurrentHolotape();
  MenuValue intro(AutoLoadHolotape);
  root.Invoke("RegisterTerminalElements", &intro, 1);
  if (AutoLoadHolotape)
    FUN_140bc87c0(this, 6);
}
