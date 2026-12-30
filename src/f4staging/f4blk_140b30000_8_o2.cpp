// src/f4staging/f4blk_140b30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSFixedString.h"
#include <stddef.h>
#include <type_traits>

// @f4 0x140b38010
namespace f4m_140b38010 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b38010 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b38010 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b38010* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b38010* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b38010(void* context, Entry140b38010** item)
{
    EntryManager140b38010* manager = DAT_1458cd0a0;
    Entry140b38010* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b38010

// @f4 0x140b38350
namespace f4m_140b38350 {
struct LevelUpMenu;
struct Object2;
struct Object3;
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
    Object5* m108;
    Object4* m110;
    Object3* m118;
    unsigned char m120;
    uint8_t pad121[0x17];
    unsigned char m138;
    uint8_t pad139[0x17];
    unsigned char m150;
    uint8_t pad151[0x17];
    unsigned char m168;
    uint8_t pad169[0x20];
    unsigned char m189;
    unsigned char m18a;
};

struct Object2
{
    uint8_t pad0[0x1e1];
    unsigned char m1e1;
};

struct Object3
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

extern Object2* DAT_1459d9dd0;
extern unsigned char DAT_142d1daf8[];
extern unsigned char DAT_142d1db18[];
extern unsigned char DAT_142d1dbc8[];
extern unsigned char DAT_142d1dc18[];
extern void* DAT_145a735c8;
extern void* DAT_145aa4388;
void* FUN_14056f300(void*);
void FUN_140b325a0(LevelUpMenu*);
void* FUN_140cf1220(void*, int);
int FUN_140eb06b0(void*);
void* FUN_1420b9c80(void*, Object6*, void*);
void* FUN_142114350(void*);
void* FUN_1421143f0(void*);

void FUN_140b38350(LevelUpMenu* apThis)
{
    apThis->m0 = DAT_142d1db18;
    apThis->m10 = DAT_142d1dbc8;
    apThis->me0 = DAT_142d1dc18;
    if (apThis->m18a != 0)
    {
        int result = FUN_140eb06b0(DAT_145aa4388);
        if (result != 6)
        {
            if (apThis->m189 != 0)
            {
                DAT_1459d9dd0->m1e1 = 1;
            }
            else
            {
                FUN_140cf1220(DAT_145a735c8, 1);
            }
        }
    }
    FUN_14056f300(&apThis->me0);
    FUN_1421143f0(&apThis->m120);
    FUN_1421143f0(&apThis->m138);
    FUN_1421143f0(&apThis->m150);
    FUN_1421143f0(&apThis->m168);
    FUN_142114350(&apThis->m168);
    FUN_142114350(&apThis->m150);
    FUN_142114350(&apThis->m138);
    FUN_142114350(&apThis->m120);
    if (apThis->m118 != 0)
    {
        apThis->m118->vf0(1);
    }
    if (apThis->m110 != 0)
    {
        apThis->m110->vf0(1);
    }
    if (apThis->m108 != 0)
    {
        apThis->m108->vf0(1);
    }
    Object6* sub = (Object6*)&apThis->me8;
    uint8_t flags = (uint8_t)(sub->m8 >> 6);
    if (flags & 1)
    {
        FUN_1420b9c80(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    apThis->me0 = DAT_142d1daf8;
    FUN_140b325a0(apThis);
}
}   // namespace f4m_140b38350

// @f4 0x140b384e0
namespace f4m_140b384e0 {
enum UI_MESSAGE_TYPE { kUpdate, kShow, kReshow, kHide };
enum UI_MESSAGE_RESULTS { kHandled, kIgnore, kPassOn };
class IUIMessageData;
class UIMessage {
public:
  virtual ~UIMessage();
  virtual IUIMessageData *QData();
  virtual const IUIMessageData *QData() const;
  BSFixedString menu;
  UI_MESSAGE_TYPE type;
};
class IUIMessageData : public UIMessage {};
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
class ControlMap {
public:
  bool PopInputContext(UserEvents::INPUT_CONTEXT_ID);
  void PushInputContext(UserEvents::INPUT_CONTEXT_ID);
};
class HUDModeType;
namespace HUDMode {
const HUDModeType &QSpecialMode();
}
extern void FUN_140ae2030(const HUDModeType &);
extern void FUN_140ae1ff0(const HUDModeType &);
extern bool FUN_141ac8110(BSSoundHandle *);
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
extern BGSSaveLoadManager *DAT_145a735c8;
extern ControlMap *DAT_1459da210;
extern UIMessageQueue *DAT_1458d0ac8;
extern PipboyManager *DAT_1459d9dd0;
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
    DAT_1459da210->PushInputContext(kBasicMenuNav);
    DAT_1459da210->PushInputContext(kThumbNav);
    DAT_1459da210->PushInputContext(kLevelupMenu);
    DAT_1459da210->PushInputContext(kLevelupMenuPrevNext);
    FUN_140ae1ff0(HUDMode::QSpecialMode());
    if (arMessage.QData())
      bFromPipboy = static_cast<BSUIMessageData *>(arMessage.QData())->data.b;
    if (bFromPipboy)
      menuFlags |= kAlwaysOpen;
    else
      DAT_145a735c8->BufferSceneScreenShot();
    UIUtils::PlayMenuSound("UIPerkMenuEnter");
    break;
  case kHide: {
    UIMessageQueue *queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QVignetteMenu(), kHide);
    FUN_141ac8110(&hPerkSound);
    DAT_1459da210->PopInputContext(kBasicMenuNav);
    DAT_1459da210->PopInputContext(kThumbNav);
    DAT_1459da210->PopInputContext(kLevelupMenu);
    DAT_1459da210->PopInputContext(kLevelupMenuPrevNext);
    FUN_140ae2030(HUDMode::QSpecialMode());
    if (DAT_1459d9dd0)
      DAT_1459d9dd0->RaisePipboy();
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
}   // namespace f4m_140b384e0

// @f4 0x140b38720
namespace f4m_140b38720 {
void FUN_140b38fb0();

void FUN_140b38720(void)
{
    FUN_140b38fb0();
    return;
}
}   // namespace f4m_140b38720

// @f4 0x140b38730
namespace f4m_140b38730 {
void FUN_14210eed0();
char* FUN_142114570(char*);
void FUN_1420b1d20(char*, char*, uint32_t, const char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b38730(char* arg0)
{
    FUN_14210eed0();
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x188));
    if (value2 == 0) {
        uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0xF0));
        uint32_t value4 = value3 & 0x8f;
        if (value4 == 0xA) {
            char* result5 = FUN_142114570((arg0 + 0x120));
            if (result5 != 0) {
                char* result6 = FUN_142114570((arg0 + 0x138));
                if (result6 != 0) {
                    char* result7 = FUN_142114570((arg0 + 0x150));
                    if (result7 != 0) {
                        char* result8 = FUN_142114570((arg0 + 0x168));
                        if (result8 != 0) {
                            uint32_t value9 = *reinterpret_cast<uint32_t*>((arg0 + 0xF0));
                            char* value10 = *reinterpret_cast<char**>((arg0 + 0xF8));
                            char* value11 = *reinterpret_cast<char**>((arg0 + 0xE8));
                            uint32_t value12 = value9 & 0x8f;
                            bool value13 = value12 == 0xA;
                            FUN_1420b1d20(value11, value10, 0, "onTexturesRegistered", 0, 0, value13);
                            *reinterpret_cast<uint8_t*>((arg0 + 0x188)) = 1;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140b38730

// @f4 0x140b38800
namespace f4m_140b38800 {
void FUN_142110390(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b38800(char* arg0)
{
    FUN_142110390(arg0, "RegisterPerkGridComponents", 0);
    FUN_142110390(arg0, "PlaySound", 1);
    FUN_142110390(arg0, "PlayZoomSound", 2);
    FUN_142110390(arg0, "PlayPerkSound", 3);
    FUN_142110390(arg0, "StopPerkSound", 4);
    FUN_142110390(arg0, "GetPerkInfoByRank", 5);
    FUN_142110390(arg0, "GetXPInfo", 6);
    FUN_142110390(arg0, "SelectPerk", 7);
    FUN_142110390(arg0, "onGridAddedToStage", 8);
    FUN_142110390(arg0, "CloseMenu", 9);
}
}   // namespace f4m_140b38800

// @f4 0x140b38c40
namespace f4m_140b38c40 {
struct TargetStruct
{
    uint8_t unk00[0xe0];
    uint32_t unkE0;
    uint8_t unkE4[0x94];
    uint8_t unk178;
};

extern "C" bool FUN_140b38c40(TargetStruct* self)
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
}   // namespace f4m_140b38c40

// @f4 0x140b38c70
namespace f4m_140b38c70 {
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
    void FUN_140b38c70(InputEvent* event);
};

struct InputController {
    std::aligned_storage<0x10, 8>::type controllerState;
    InputReceiver receiver;
};

void FUN_140b397a0(InputController* controller, float value);
void FUN_140b39660(InputController* controller, float x, float y);

inline InputController* GetController(InputReceiver* receiver)
{
    return reinterpret_cast<InputController*>(
        reinterpret_cast<uint8_t*>(receiver) - offsetof(InputController, receiver));
}

void InputReceiver::FUN_140b38c70(InputEvent* event)
{
    if (event->type == 12)
        FUN_140b397a0(GetController(this), event->y);
    if (event->type == 11)
        FUN_140b39660(GetController(this), event->x, event->y);
    event->response = 2;
}
}   // namespace f4m_140b38c70

// @f4 0x140b38f50
namespace f4m_140b38f50 {
void FUN_1420b1d20(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* DAT_1459d6fd0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b38f50(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = DAT_1459d6fd0;
        if (value1 == value2) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 - 0xB8));
            char* value4 = *reinterpret_cast<char**>((arg0 - 0xB0));
            char* value5 = *reinterpret_cast<char**>((arg0 - 0xC0));
            uint32_t value6 = value3 & 0x8f;
            bool value7 = value6 == 0xA;
            FUN_1420b1d20(value5, value4, 0, "InvalidateGrid", 0, 0, value7);
        }
    }
    return 0;
}
}   // namespace f4m_140b38f50
