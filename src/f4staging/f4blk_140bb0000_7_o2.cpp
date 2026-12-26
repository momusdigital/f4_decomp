// src/f4staging/f4blk_140bb0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140bb7160
namespace f4m_140bb7160 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

char* FUN_140ae5ca0(char*);
void FUN_140ae5c10(char*);
void FUN_140ae5ad0(char*);
void FUN_140396340(char*);
uint32_t FUN_141b22460(char*);
void FUN_140b325a0(char*);
extern char DAT_142d24e48[];
extern char DAT_142d24ef8[];
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bb7160(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x48) - 0x48)) = DAT_142d24e48;
    *reinterpret_cast<char**>(((arg0 + 0x48) - 0x38)) = DAT_142d24ef8;
    char* value1 = DAT_145aa4388;
    *reinterpret_cast<uint8_t*>((value1 + 0xE01)) &= 0xF7;
    char* result2 = FUN_140ae5ca0((arg0 + 0x48));
    if (result2 != 0) {
        FUN_140ae5c10(result2);
        FUN_140ae5ad0(result2);
    }
    char* value6 = *reinterpret_cast<char**>((arg0 + 0xF0));
    if (value6 != 0) {
        FUN_140396340(value6);
        char* value8 = *reinterpret_cast<char**>((arg0 + 0xF0));
        if (value8 != 0) {
            *reinterpret_cast<char**>((arg0 + 0xF0)) = 0;
            long value9 = _InterlockedDecrement(reinterpret_cast<long*>((value8 + 0x8)));
            if (value9 == 0) {
                char* value10 = *reinterpret_cast<char**>(value8);
                (*reinterpret_cast<void (***)(char*)>(value8))[1](value8);
            }
        }
    }
    char* value15 = *reinterpret_cast<char**>((arg0 + 0xF0));
    if (value15 != 0) {
        long value16 = _InterlockedDecrement(reinterpret_cast<long*>((value15 + 0x8)));
        if (value16 == 0) {
            char* value17 = *reinterpret_cast<char**>(value15);
            (*reinterpret_cast<void (***)(char*)>(value15))[1](value15);
        }
    }
    char* value21 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value21 != 0) {
        uint32_t result22 = FUN_141b22460(value21);
        if (result22 == 0) {
            int value23 = DAT_1438cce00;
            if (value23 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value21, false);
        }
    }
    char* value29 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value29 != 0) {
        long value30 = _InterlockedDecrement(reinterpret_cast<long*>((value29 + 0x8)));
        if (value30 == 0) {
            char* value31 = *reinterpret_cast<char**>(value29);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value29))[0](value29, 1);
        }
    }
    FUN_140b325a0(arg0);
}
}   // namespace f4m_140bb7160

// @f4 0x140bb7290
namespace f4m_140bb7290 {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool FUN_1420b1d20(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, size_t argCount,
                   bool isDisplayObject) throw();
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data) throw();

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
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              size_t argCount) {
    return FUN_1420b1d20(pObjectInterface, mValue.pData, result, name, args,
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

class BGSEquipIndex;
class BSInputDeviceManager;
class BSKeyboardDevice;
class HUDModeType;
class IFadeDoneCallback;
class IMenu;
class ImageSpaceModifierInstance;
class ImageSpaceModifierInstanceForm;
class NiAVObject;
class ScopeMenu;
namespace ScopeMenuUtil {
class FadeCallback;
}
class TESImageSpaceModifier;
class TESObjectWEAP;
class UI;
class UIMessageQueue;

extern class BSFixedString const &FUN_14204c1b0();
extern void FUN_14210f6c0(IMenu *self, bool abMenuCanBeVisible) throw();
extern class ImageSpaceModifierInstanceForm *
FUN_140396840(class TESImageSpaceModifier *apMod, float afStrength,
              class NiAVObject *apTarget) throw();
extern void *FUN_140398250(void *self,
                           class ImageSpaceModifierInstance *apObject) throw();
extern bool FUN_141b2bf40(BSInputDeviceManager const *self) throw();
extern class BSKeyboardDevice *
FUN_141b2bfd0(BSInputDeviceManager *self) throw();
extern class BSFixedString const &FUN_14204c870();
class UI {
public:
  bool FUN_142042160(const BSFixedString &) throw();
};
extern void *FUN_1400030d0(unsigned __int64 aSize) throw();
extern void *FUN_140bb7f10(void *self,
                           ScopeMenuUtil::FadeCallback *psrc) throw();
extern void FUN_140bb8340(void *self, int aeTargetState) throw();
extern void FUN_140bb79c0(ScopeMenu *self) throw();
extern void FUN_14210ec90(void *self) throw();
extern class HUDModeType const &FUN_140a50560();
extern void FUN_140ae2030(class HUDModeType const &arHUDMode) throw();
extern void FUN_1412b9410(bool abFadeOut, bool abBlackFade,
                          float afFadeDuration, bool abRemainVisible,
                          float afMinSeconds,
                          class IFadeDoneCallback *apCallback,
                          bool abBlockPlayerInput,
                          unsigned int aeDataFlags) throw();
class UIMessageQueue {
public:
  void FUN_14204cb90(const BSFixedString &, int) throw();
};
extern void FUN_140396340(class ImageSpaceModifierInstance *apInstance) throw();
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
class BGSEquipIndex {
public:
  unsigned index;
};
struct ZoomData {
  char cameraData[0x24];
  unsigned overlay;
  char scopeData[16];
  TESImageSpaceModifier *imageSpace;
};
struct InstanceData {
  virtual ~InstanceData();
  long refs;
  char fields[0x84];
  ZoomData *zoom;
};
class TESObjectWEAP {
public:
  char baseAndInstanceData[0x228];
  ZoomData *zoom;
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
  BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd00(BGSEquipIndex) const throw();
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
  static void *operator new(size_t size) { return FUN_1400030d0(size); }
  explicit FadeCallback(void *) throw();
};
} // namespace ScopeMenuUtil
using ScopeMenuUtil::FadeCallback;
extern void FUN_140bb8130(FadeCallback *) throw();
extern Actor *DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;
extern BSInputDeviceManager *DAT_145a5f668;
extern UI *DAT_1458d0898;
extern UIMessageQueue *DAT_1458d0ac8;
extern bool DAT_1438c4e46;
extern float DAT_143732bf0;
struct CameraState {
  char camera[0x40];
  unsigned state;
};
extern CameraState *DAT_1458e2a30;
static inline bool IsVATSOpen() {
  UI *ui = DAT_1458d0898;
  return ui->FUN_142042160(FUN_14204c870());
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
  void *spInputLayer;
  ImageSpaceModifierInstance *spImageSpaceMod;
  bool bWasIn3rdPerson;
};

// src: PC_PDB_2019 0x140bb7290
UI_MESSAGE_RESULTS ScopeMenu::ProcessMessage(UIMessage &arMessage) throw() {
  UI_MESSAGE_RESULTS result = kPassOn;
  if (arMessage.menu.pData == FUN_14204c1b0().pData) {
    ScopeMessageData *data = arMessage.GetData() ? arMessage.GetData() : 0;
    switch (arMessage.type) {
    case kUpdate:
      if (!data)
        break;
      if (data->action == 0 && !IsVATSOpen()) {
        if (spFadeCallback)
          FUN_140bb8130(spFadeCallback);
        FUN_140bb7f10(&spFadeCallback, new FadeCallback(this));
        FUN_140bb8340(spFadeCallback, 1);
      } else if (data->action == 1 && spFadeCallback) {
        FadeCallback *callback = spFadeCallback;
        int previous = callback->state;
        callback->state = 4;
        if (previous != 4) {
          if (previous != 3)
            callback->interrupted = true;
          if (callback->menu)
            FUN_140bb79c0(callback->menu);
          if (callback->menu)
            FUN_14210ec90(callback->menu);
          callback->menu = 0;
          FUN_140ae2030(FUN_140a50560());
          FUN_1412b9410(false, true, DAT_143732bf0, false, 0.0f, callback,
                        false, 1);
          DAT_1438c4e46 = true;
        }
      } else if (!spFadeCallback && data->action == 1 &&
                 !DAT_1458e2a30->state) {
        UIMessageQueue *queue = DAT_1458d0ac8;
        queue->FUN_14204cb90(FUN_14204c1b0(), kHide);
        if (spImageSpaceMod) {
          FUN_140396340(spImageSpaceMod);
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
        bWasIn3rdPerson = DAT_145aa4388->methods->IsThirdPerson(DAT_145aa4388);
        BGSObjectInstanceT<TESObjectWEAP> weapon =
            DAT_145aa4388->FUN_140dffd00(DAT_1458e2998);
        ZoomData *zoom = weapon.object
                             ? (weapon.instanceData ? weapon.instanceData->zoom
                                                    : weapon.object->zoom)
                             : 0;
        unsigned objectType = menuObj.Type & Value::VTC_TypeMask;
        if (objectType - 8 <= 3) {
          Value overlayFrame(zoom ? zoom->overlay : 0u);
          Scaleform::GFx::FUN_1420b1d20(
              menuObj.pObjectInterface, menuObj.mValue.pData, 0, "SetOverlay",
              &overlayFrame, 1, objectType == Value::VT_DisplayObject);
        }
        if (data->action == 2) {
          FUN_14210f6c0(this, true);
          if (!spImageSpaceMod && zoom && zoom->imageSpace)
            FUN_140398250(&spImageSpaceMod,
                          FUN_140396840(zoom->imageSpace, 1.0f, 0));
        }
        Value bIsVita(FUN_141b2bf40(DAT_145a5f668) &&
                      FUN_141b2bfd0(DAT_145a5f668) &&
                      FUN_141b2bfd0(DAT_145a5f668)->IsVita());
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
}   // namespace f4m_140bb7290

// @f4 0x140bb78a0
namespace f4m_140bb78a0 {
struct ScopeMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct ScopeMenu
{
    uint8_t pad0[0xf0];
    Object6* mf0;
    unsigned char mf8;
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

struct Object6
{
    virtual void vf0(int);
    virtual void* vf1();
    int m8;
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

extern "C" void* FUN_14210f6c0(void*, unsigned char);
extern "C" void* FUN_14124a230(void*);
extern "C" void* FUN_140d5e030(void*, unsigned char, unsigned char);
extern "C" void* FUN_140dffd00(void*, void*, int);
extern "C" void* FUN_140396c50(void*);
extern "C" void* FUN_140396840(void*, float, void*);

extern "C" void* DAT_1458ceb28;
extern "C" void* DAT_145ac64f0;
extern "C" int DAT_1458e2998;
extern "C" Object7* DAT_145aa4388;
extern "C" float DAT_142c48d60;

void FUN_140bb78a0(ScopeMenu* apThis)
{
    StackObj20 weapon;
    Object4* value6;
    Object6* value10;
    void* value5;
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    result = FUN_14210f6c0(apThis, true);
    if (0 != apThis->mf8)
    {
        result2 = FUN_14124a230(DAT_1458ceb28);
    }
    result3 = FUN_140d5e030(DAT_145ac64f0, true, true);
    result4 = FUN_140dffd00(DAT_145aa4388, &weapon, DAT_1458e2998);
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
    if ((apThis->mf0 == 0 && value6 != 0) && value6->m38 != 0)
    {
        result5 = FUN_140396c50(value6->m38);
        result6 = FUN_140396840(value6->m38, DAT_142c48d60, 0);
        if ((void*)apThis->mf0 != result6)
        {
            value10 = apThis->mf0;
            if (result6 != 0)
            {
                void* value9 = apThis->mf0;
                _InterlockedIncrement((long*)((uint8_t*)result6 + 8));
                value10 = (Object6*)value9;
            }
            apThis->mf0 = (Object6*)result6;
            if (value10 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value10->m8);
                if (count0 == 0)
                {
                    result7 = value10->vf1();
                }
            }
        }
    }
    DAT_145aa4388->me01 |= 4;
    if (weapon.m8 != 0)
    {
        Object2* value12 = weapon.m8;
        if (_InterlockedDecrement((long*)&weapon.m8->m8) == 0)
        {
            value12->vf0(1);
        }
    }
}
}   // namespace f4m_140bb78a0

// @f4 0x140bb79c0
namespace f4m_140bb79c0 {
// src: PC_PDB_2019 0x140bb79c0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458ceb28;
extern uint64_t DAT_1458d0898;
extern uint64_t DAT_145aa4388;
extern uint64_t DAT_145ac64f0;
bool FUN_14124e7f0(uint8_t*, uint32_t);
bool FUN_142042160(uint8_t*, uint8_t*);
uint8_t* FUN_14204c870();
void FUN_140396340(uint8_t*);
void FUN_140d5e030(uint8_t*, bool, bool);
void FUN_14124a520(uint8_t*);
void FUN_14210f6c0(uint8_t*, bool);

void FUN_140bb79c0(uint8_t* self)
{
    uint64_t t0;
    bool r1;
    uint64_t t2;
    uint8_t* r3;
    bool r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    int32_t r9;
    FUN_14210f6c0(self, false);
    t0 = DAT_1458ceb28;
    r1 = FUN_14124e7f0((uint8_t*)t0, 0xc);
    if (((uint8_t)r1 == (uint8_t)0x0)) {
        t2 = DAT_1458d0898;
        r3 = FUN_14204c870();
        r4 = FUN_142042160((uint8_t*)t2, r3);
        if (((uint8_t)r4 == (uint8_t)0x0)) {
            t5 = DAT_145aa4388;
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5);
            r7 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x600))(t5, 0);
            if (((uint8_t)r7 == (uint8_t)0x0)) {
                if ((*(uint8_t*)(self + 0xf8) != (uint8_t)0x0)) {
                    FUN_14124a520((uint8_t*)DAT_1458ceb28);
                } else {
                    FUN_140d5e030((uint8_t*)DAT_145ac64f0, true, false);
                }
            }
        }
    }
    if ((*(uint64_t*)(self + 0xf0) != (uint64_t)0)) {
        FUN_140396340((uint8_t*)*(uint64_t*)(self + 0xf0));
        t8 = *(uint64_t*)(self + 0xf0);
        if ((t8 != (uint64_t)0)) {
            *(uint64_t*)(self + 0xf0) = (uint64_t)0;
            r9 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t8 + 0x8));
            if ((r9 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t8) + 0x8))();
            }
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)DAT_145aa4388 + 0xe01) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)DAT_145aa4388 + 0xe01) & (uint8_t)0xfb);
}
}   // namespace f4m_140bb79c0

// @f4 0x140bb7aa0
namespace f4m_140bb7aa0 {
class BGSKeyword;
class BGSSoundDescriptorForm;
class TBO_InstanceData;

// src: Fallout 4 RTTI (BGSDefaultObject)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* pForm;   // 20
};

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
extern const IronSightsSoundEntry DAT_142d24c80[6];
extern BGSDefaultObject DAT_1459dd990;   // default scope enter sound
extern BGSDefaultObject DAT_1459dd9c8;   // default scope exit sound

// src: PC_PDB_2019 0x140bb7aa0 (Game/Interface/Menus/ScopeMenu.cpp)
void ScopeMenu::PlayIronSightsSound(const TESObjectWEAP& arWeapon, ScopeReason aeReason)
{
    BGSDefaultObject* pSound = 0;
    for (unsigned int i = 0; i < 6 && !pSound; ++i)
    {
        const BGSKeyword* pKeyword = (const BGSKeyword*)DAT_142d24c80[i].pKeyword->pForm;
        if (arWeapon.AsKeywordFormBase().HasKeyword(pKeyword, 0))
        {
            if (aeReason == kReason_Enter)
                pSound = DAT_142d24c80[i].pEnterSound;
            else
                pSound = DAT_142d24c80[i].pExitSound;
        }
    }
    if (!pSound)
        pSound = aeReason == kReason_Enter ? &DAT_1459dd990 : &DAT_1459dd9c8;
    const BGSSoundDescriptorForm* pDescriptor = (const BGSSoundDescriptorForm*)pSound->pForm;
    if (pDescriptor)
        UIUtils::PlayMenuSound(pDescriptor, true);
}
}   // namespace f4m_140bb7aa0

// @f4 0x140bb7b70
namespace f4m_140bb7b70 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bb7b70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb7b70

// @f4 0x140bb7bf0
namespace f4m_140bb7bf0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bb7bf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb7bf0

// @f4 0x140bb7c80
namespace f4m_140bb7c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bb7c80(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bb7c80

// @f4 0x140bb7cd0
namespace f4m_140bb7cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bb7cd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bb7cd0

// @f4 0x140bb7d50
namespace f4m_140bb7d50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bb7d50(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bb7d50

// @f4 0x140bb7d70
namespace f4m_140bb7d70 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bb7d70(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bb7d70

// @f4 0x140bb7dc0
namespace f4m_140bb7dc0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_140bb7dc0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_140bb7dc0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_140bb7dc0

// @f4 0x140bb7e00
namespace f4m_140bb7e00 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140bb80b0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ScopeMenu creator with the UI, creating the UI on first use.  src: STRING "ScopeMenu"
Registration* FUN_140bb7e00(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "ScopeMenu", FUN_140bb80b0, argument);
    return registration;
}
}   // namespace f4m_140bb7e00

// @f4 0x140bb7e60
namespace f4m_140bb7e60 {
extern "C" void FUN_14210ebf0(void* object);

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

ScopeMenuUtil::FadeCallback::FadeCallback(void* object)
{
    field10 = 0;
    if (object != 0)
        FUN_14210ebf0(object);
    this->object = object;
    uint8_t* flag = &field20;
    *flag = 0;
}
}   // namespace f4m_140bb7e60

// @f4 0x140bb7ee0
namespace f4m_140bb7ee0 {
void FUN_14210ec90(char*);
extern char DAT_142c7dad8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bb7ee0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        FUN_14210ec90(value1);
    }
    *reinterpret_cast<char**>(arg0) = DAT_142c7dad8;
}
}   // namespace f4m_140bb7ee0

// @f4 0x140bb7f10
namespace f4m_140bb7f10 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140bb7f10(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140bb7f10(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140bb7f10

// @f4 0x140bb7f50
namespace f4m_140bb7f50 {
struct ReferenceHolder
{
    void* unknown000;
};

void FUN_14210ebf0(void* value);
void FUN_14210ec90(void* value);

ReferenceHolder* FUN_140bb7f50(ReferenceHolder* object, void* value)
{
    if (value != NULL)
        FUN_14210ebf0(value);
    void* previousValue = object->unknown000;
    if (previousValue != NULL)
        FUN_14210ec90(previousValue);
    object->unknown000 = value;
    return object;
}
}   // namespace f4m_140bb7f50

// @f4 0x140bb7fe4
namespace f4m_140bb7fe4 {
class UIMessage;

// src: RTTI ScopeMenu, primary and secondary interfaces
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    long refCount;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
};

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
}   // namespace f4m_140bb7fe4

// @f4 0x140bb7ff0
namespace f4m_140bb7ff0 {
// ScopeMenuUtil::FadeCallback, virtual function slot 0.  src: RTTI (??_7IFadeDoneCallback@@6B@) and pack owner.
// Releases the owned object, installs the IFadeDoneCallback vtable, and optionally re-registers the callback.

extern "C" void FUN_14210ec90(void*);
extern "C" void FUN_141b0f450(char*, int32_t*);
extern "C" void FUN_141b0f2e0(char*, void*, int);
extern "C" char  DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" char  DAT_142c7dad8[];   // ??_7IFadeDoneCallback@@6B@

struct FadeCallback {
    void*    vtable;   // 0x00
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    void*    unk18;    // 0x18
};

FadeCallback* FUN_140bb7ff0(FadeCallback* self, int flag)
{
    void* owned = self->unk18;
    if (owned)
        FUN_14210ec90(owned);
    self->vtable = DAT_142c7dad8;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140bb7ff0
