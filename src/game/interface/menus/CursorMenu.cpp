// Functions of game/interface/menus/CursorMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "types/ControlMap.h"
#include "types/IUIMessageData.h"
#include "enums/UserEvents.h"

// @f4 0x14126ab10  game/interface/menus/CursorMenu.cpp:28
namespace ns_CursorMenu_ctor {
class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    virtual void RegisterFunctions() = 0;
private:
    void* handler;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void ProcessInput() = 0;
private:
    void* inputControl;
};

class Movie
{
public:
    virtual void Slot00();
    virtual void ProcessEvent();
    virtual void GetCurrentFrame();
    virtual void HasLooped();
    virtual void GotoFrame();
    virtual void GotoLabeledFrame();
    virtual void SetPlayState();
    virtual void GetPlayState();
    virtual void IsValid();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void GetASTimerMs();
    virtual void SetViewport();
    virtual void GetViewport();
    virtual void SetViewScaleMode();
    virtual void GetViewScaleMode();
    virtual void SetViewAlignment();
    virtual void GetViewAlignment();
    virtual void GetVisibleFrameRect();
    virtual void GetSafeRect();
    virtual void SetSafeRect();
    virtual void SetEdgeAAMode();
    virtual void GetEdgeAAMode();
    virtual void Restart();
    virtual void Advance();
    virtual void Capture();
    virtual void GetDisplayHandle();
    virtual void SetCaptureThread();
    virtual void ShutdownRendering();
    virtual void IsShutdownRenderingComplete();
    virtual void Slot30();
    virtual void IsPaused();
    virtual void SetBackgroundColor();
    virtual void SetBackgroundAlpha();
    virtual void GetBackgroundAlpha();
    virtual void HandleEvent();
    virtual void GetMouseState();
    virtual void NotifyMouseState();
    virtual void HitTest();
    virtual void GetUserData();
    virtual void SetUserData();
    virtual void IsMovieFocused();
    virtual void GetDirtyFlag();
    virtual void SetPause(int value);   // 0x158
};
class DisplayObject;

class __declspec(novtable) MenuBase_GameMenuBase_ctor : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    MenuBase_GameMenuBase_ctor() throw();

    unsigned char inheritedState[0x20];
    Movie* movie;                       // 0x40
    unsigned char movieState[0x10];
    uint32_t menuFlags;                 // 0x58
    unsigned char pad5c[8];
    uint8_t field64;                    // 0x64
    unsigned char pad65[3];
    uint32_t field68;                   // 0x68
    unsigned char pad6c[4];
    BSTArrayHeapAllocator displaysStorage;
    BSTArrayBase displaysEntries;
    DisplayObject* root;
    unsigned char rootState[0x50];
};

struct Member
{
    Member() throw() : value(0) {}
    void BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void* source) throw();
    void* value;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern const char str_root1_Cursor_mc[];
void BSScaleformManager_LoadMovie(void* manager, MenuBase_GameMenuBase_ctor*, Movie**, const char*, const char*, int, float);
void* InterfaceStrings_QCursorMenu() throw();
const char* BSFixedString_QString(void* string) throw();
void MenuCursor_RegisterCursor(void* object) throw();
void CursorMenu_RefreshInputContext(void* menu) throw();

class CursorMenu : public MenuBase_GameMenuBase_ctor {
public:
    CursorMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();

    Member member;
};

CursorMenu::CursorMenu()
{
    const char* name = BSFixedString_QString(InterfaceStrings_QCursorMenu());
    const char* path = str_root1_Cursor_mc;
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, this, &movie, name, path, 1, 0.0f);
    movie->SetPause(1);
    MenuCursor_RegisterCursor(BSTSingletonSDMBase_pinstanceS_MenuCursor);
    menuFlags |= 0x2800800;
    field64 = 0x14;
    CursorMenu_RefreshInputContext(this);
    member.BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(inheritedState);
}
}   // namespace ns_CursorMenu_ctor

// @f4 0x14126abf0  game/interface/menus/CursorMenu.cpp:43
namespace ns_CursorMenu_dtor {
void MenuCursor_UnregisterCursor(char*);
void GameMenuBase_dtor(char*);
extern char CursorMenu_vftable_SWFToCodeFunctionHandler[];
extern char CursorMenu_vftable_BSInputEventUser[];
extern char* BSTSingletonSDMBase_pinstanceS_MenuCursor;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CursorMenu_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = CursorMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>((self + 0x10)) = CursorMenu_vftable_BSInputEventUser;
    char* value1 = BSTSingletonSDMBase_pinstanceS_MenuCursor;
    if (value1 != 0) {
        MenuCursor_UnregisterCursor(value1);
    }
    char* value4 = *reinterpret_cast<char**>((self + 0xE0));
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    GameMenuBase_dtor(self);
}
}   // namespace ns_CursorMenu_dtor

// @f4 0x14126ac50  game/interface/menus/CursorMenu.cpp:52
namespace ns_CursorMenu_ProcessMessage {
// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_PassOn = 2,
};


// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};


class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QCursorMenu();
}

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
        kContext_Cursor = 4,   // src: reasoned
    };
}

// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// The HUD's colour kinds.  src: PC_PDB_2019 (enum name)
enum HUDColorTypes {
    kHUDColor_Cursor = 2,   // src: reasoned
};
// The default alpha of a HUD filter.  src: reasoned
extern const float real_3f800000;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes colorType, float alpha);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// What a menu does.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MENU_FLAGS : unsigned int {
    kMenuFlag_CustomRendering = 1 << 15,
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x40];
    BSFixedString customRendererName;   // +48
    uint8_t pad50[8];
    unsigned int menuFlags;             // +58
    uint8_t pad5C[0x14];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the shader targets at +70)
class GameMenuBase : public IMenu {
public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;   // +70
    uint8_t pad88[0x58];
};

// The mouse cursor menu.  src: PC_PDB_2019 (class name); layout src: reasoned
class CursorMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound names)
    void RefreshInputContext();
    void UpdateCustomRenderer(IUIMessageData* data);

public:
    BSGFxShaderFXTarget* pCursor_mc;   // +E0 (a unique_ptr in the game; a plain pointer here, this function never frees it)
};

// Handles a message to the cursor menu: opening or reopening it takes the custom renderer from the message, opening
// also colours the cursor for the HUD; closing removes its input contexts; an update refreshes them and the renderer.
// src: PC_PDB_2019 0x14126ac50
UI_MESSAGE_RESULTS CursorMenu::ProcessMessage(UIMessage& arMessage)
{
    if (arMessage.eType == kMessage_Show) {
        if (BSUIMessageData* data = static_cast<BSUIMessageData*>(arMessage.QData())) {
            unsigned int flags = data->data2.u;
            if (flags & 0x10000) {
                customRendererName = data->fixedData;
                if (flags & 0x8000) {
                    menuFlags |= kMenuFlag_CustomRendering;
                } else {
                    menuFlags &= ~kMenuFlag_CustomRendering;
                }
            }
        }
        pCursor_mc->CreateAndSetFiltersToHUD(kHUDColor_Cursor, real_3f800000);
        shaderFXObjects.push_back(pCursor_mc);
    } else if (arMessage.eType == kMessage_Reshow) {
        if (BSUIMessageData* data = static_cast<BSUIMessageData*>(arMessage.QData())) {
            unsigned int flags = data->data2.u;
            if (flags & 0x10000) {
                customRendererName = data->fixedData;
                if (flags & 0x8000) {
                    menuFlags |= kMenuFlag_CustomRendering;
                } else {
                    menuFlags &= ~kMenuFlag_CustomRendering;
                }
            }
        }
    } else if (arMessage.eType == kMessage_Hide) {
        while (BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kContext_Cursor)) {
        }
    } else if (arMessage.eType == kMessage_Update && arMessage.Menu == InterfaceStrings::QCursorMenu()) {
        RefreshInputContext();
        UpdateCustomRenderer(arMessage.QData());
    } else {
        IMenu::ProcessMessage(arMessage);
    }
    return kMessageResult_PassOn;
}
}   // namespace ns_CursorMenu_ProcessMessage

// @f4 0x14126ae10  game/interface/menus/CursorMenu.cpp:84
uint8_t ControlMap_PopInputContext(char*, uint32_t);
void BSFixedString_ctor_char(char*, const char*);
void atexit_atonexit(char*);
uint8_t ControlMap_IsEventDefined(char*, char*);
void ControlMap_PushInputContext(char*, uint32_t);
extern char atexit_UserEvents_QCursor_CursorStr[];
extern char UserEvents_QCursor_CursorStr[];
extern char* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern uint32_t UserEvents_QCursor_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CursorMenu_RefreshInputContext()
{
    for (;;) {
        char* value1 = BSTSingletonSDMBase_pinstanceS_ControlMap;
        uint8_t result2 = ControlMap_PopInputContext(value1, ::UserEvents::ICI_CURSOR);
        if (result2 == 0) {
            break;
        }
        continue;
    }
    uint32_t value3 = UserEvents_QCursor_local_static_guard;
    if ((value3 & 1) == 0) {
        uint32_t value4 = value3 | 1;
        UserEvents_QCursor_local_static_guard = value4;
        BSFixedString_ctor_char(UserEvents_QCursor_CursorStr, "Cursor");
        atexit_atonexit(atexit_UserEvents_QCursor_CursorStr);
    }
    char* value8 = BSTSingletonSDMBase_pinstanceS_ControlMap;
    uint8_t result9 = ControlMap_IsEventDefined(value8, UserEvents_QCursor_CursorStr);
    if (result9 == 0) {
        char* value10 = BSTSingletonSDMBase_pinstanceS_ControlMap;
        ControlMap_PushInputContext(value10, ::UserEvents::ICI_CURSOR);
    }
}

// @f4 0x14126aea0  game/interface/menus/CursorMenu.cpp:94
uint64_t BSFixedString_operator_assign(uint64_t, uint64_t);

void CursorMenu_UpdateCustomRenderer(uint64_t self, uint64_t apMessageData)
{
    if (!(apMessageData == 0)) {
        const uint32_t value151 = *reinterpret_cast<const uint32_t*>(apMessageData + 0x28);
        if (!((value151 & (1u << 16)) == 0)) {
            BSFixedString_operator_assign((self + 0x48), (apMessageData + 0x20));
            if (!((value151 & (1u << 15)) == 0)) {
                *reinterpret_cast<uint32_t*>(self + 0x58) = (*reinterpret_cast<const uint32_t*>(self + 0x58) | 0x8000);
            } else {
                *reinterpret_cast<uint32_t*>(self + 0x58) = (*reinterpret_cast<const uint32_t*>(self + 0x58) & 0xffff7fffu);
            }
        }
    }
}

// @f4 0x14126af00  bsmenu/tmenufactory.h:39
extern unsigned char g_pCursorMenuNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_CursorMenu_g_pCursorMenuNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_CursorMenu_g_pCursorMenuNameA_ctor(void* object, void* object2)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, g_pCursorMenuNameA, TMenuFactory_CursorMenu_g_pCursorMenuNameA_CreateMenu, object2);
    return object;
}

// @f4 0x14126af70
namespace ns_CursorMenu_scalar_deleting_dtor {
// vftables of CursorMenu (src: RTTI): primary, and the one at +0x10.
extern const void* const CursorMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* const CursorMenu_vftable_BSInputEventUser[];

struct BSGFxShaderFXTarget {
    virtual void DeleteThis(uint32_t flags);
};

// The menu allocator; slot 12 frees a menu.
struct MemoryHeap {
    virtual void Slot0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Realloc();
    virtual void Free(void* menu);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
void MenuCursor_UnregisterCursor(void* object);

// Stand-in for CursorMenu.
struct CursorMenu {
    const void* const* vftable;        // 00
    char pad08[8];
    const void* const* secondVftable;  // 10
    char pad18[0xc8];
    BSGFxShaderFXTarget* cursor;      // E0

    CursorMenu* CursorMenu_scalar_deleting_dtor(uint32_t flags);
};
// IMenu destructor.
void GameMenuBase_dtor(CursorMenu* menu);

// src: RTTI - CursorMenu, virtual function slot 0: scalar deleting destructor.
CursorMenu* CursorMenu::CursorMenu_scalar_deleting_dtor(uint32_t flags)
{
    vftable = CursorMenu_vftable_SWFToCodeFunctionHandler;
    secondVftable = CursorMenu_vftable_BSInputEventUser;
    if (BSTSingletonSDMBase_pinstanceS_MenuCursor != NULL)
    {
        MenuCursor_UnregisterCursor(BSTSingletonSDMBase_pinstanceS_MenuCursor);
    }
    if (cursor != NULL)
    {
        cursor->DeleteThis(1);
    }
    GameMenuBase_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_CursorMenu_scalar_deleting_dtor

// @f4 0x142ac7d80  game/interface/menus/CursorMenu.cpp:24
namespace ns_init_g_CursorMenuFactory {
struct MenuRegistry;
struct MenuRegistryStorage;
struct CursorMenu;

extern MenuRegistry* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuRegistryStorage BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;

MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
CursorMenu* TMenuFactory_CursorMenu_g_pCursorMenuNameA_CreateMenu();
void UI_RegisterMenu(MenuRegistry* registry, const char* name, CursorMenu* (*create)(), void* context);

void init_g_CursorMenuFactory()
{
    MenuRegistry* registry = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!registry)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = registry = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);

    UI_RegisterMenu(registry, "CursorMenu", TMenuFactory_CursorMenu_g_pCursorMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_CursorMenuFactory
