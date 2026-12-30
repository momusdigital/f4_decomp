// Functions of game/interface/menus/VignetteMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140be9cb0  game/interface/menus/VignetteMenu.cpp:30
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

class Movie;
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

extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
void BSScaleformManager_LoadMovie(void* manager, MenuBase_GameMenuBase_ctor*, Movie**, const char*, const char*, int, float);

class VignetteMenu : public MenuBase_GameMenuBase_ctor {
public:
    VignetteMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();

private:
    uint8_t active;                     // 0xe0
};

VignetteMenu::VignetteMenu()
    : active(0)
{
    menuFlags |= 0x800;
    field68 = 0x22;
    field64 = 3;
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, this, &movie, "VignetteMenu", "root1.VignetteClipInstance", 2, 0.0f);
}

// @f4 0x140be9d60  game/interface/menus/VignetteMenu.cpp:45
namespace ns_VignetteMenu_ProcessMessage {
namespace Scaleform {

typedef unsigned __int64 UPInt;

namespace GFx {

// A Scaleform value: an interface pointer, a type tag and the payload.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined,
        VT_Null,
        VT_Boolean,
        VT_Int,
        VT_UInt,
        VT_Number,
        VT_String,
        VT_StringW,
        VT_Object,
        VT_Array,
        VT_DisplayObject,
        VT_Closure,

        VT_ConvertBit = 0x80,
        VTC_TypeMask = VT_ConvertBit | 0x0F
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, UPInt nargs, bool isdobj);
    };

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsObject() const { return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject || GetType() == VT_Closure; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, UPInt nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* pmethodName, Value* presult = 0)
    {
        return Invoke(pmethodName, presult, 0, 0);
    }

    ObjectInterface* pObjectInterface;   // 0x00
    ValueType        Type;               // 0x08
    union ValueUnion
    {
        void* pData;
        double NValue;
    } mValue;                            // 0x10
    UPInt            DataAux;            // 0x18
};

} // namespace GFx
} // namespace Scaleform

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_UPDATE,
    UI_MESSAGE_SHOW,
    UI_MESSAGE_RESHOW,
    UI_MESSAGE_HIDE
};

enum UI_MESSAGE_RESULTS
{
    UI_MESSAGE_HANDLED,
    UI_MESSAGE_IGNORE,
    UI_MESSAGE_PASS_ON
};

class UIMessage
{
public:
    virtual ~UIMessage();

    BSFixedString   Menu;    // 0x08
    UI_MESSAGE_TYPE eType;   // 0x10
};

// The menu base: its Scaleform movie object at 0x20; the rest of its 0xE0 bytes are not modelled here.
class IMenu
{
public:
    virtual ~IMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    __int64 unk08;                           // 0x08
    __int64 unk10;                           // 0x10
    __int64 unk18;                           // 0x18
    Scaleform::GFx::Value menuObj;           // 0x20
    __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;   // 0x40
    __int64 unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;   // 0x80
    __int64 unkC0, unkC8, unkD0, unkD8;      // 0xC0
};

class GameMenuBase : public IMenu
{
};

class VignetteMenu : public GameMenuBase
{
protected:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    bool bClosing;   // 0xE0
};

// src: PC_PDB_2019 0x140be9d60
UI_MESSAGE_RESULTS VignetteMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS eResult = UI_MESSAGE_HANDLED;
    if (arMessage.eType != UI_MESSAGE_HIDE)
    {
        eResult = GameMenuBase::ProcessMessage(arMessage);
    }
    else if (!bClosing)
    {
        bClosing = true;
        if (menuObj.IsObject())
        {
            eResult = UI_MESSAGE_IGNORE;
            menuObj.Invoke("AnimateOut");
        }
    }
    return eResult;
}
}   // namespace ns_VignetteMenu_ProcessMessage

// @f4 0x140be9de0  game/interface/menus/VignetteMenu.cpp:70
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "OnAnimateOutComplete" and 0.  src: STRING "OnAnimateOutComplete"
void CallOnAnimateOutComplete(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "OnAnimateOutComplete", 0);
}

// @f4 0x140be9e00  game/interface/menus/VignetteMenu.cpp:77
char* InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VignetteMenu_Call(char* self, char* arParams)
{
    char* value1 = *reinterpret_cast<char**>((arParams + 0x30));
    if (value1 == 0) {
        char* value2 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        char* result3 = InterfaceStrings_QVignetteMenu();
        UIMessageQueue_AddMessage(value2, result3, UIMT_HIDE);
    }
}

// @f4 0x140be9e40  bsmenu/tmenufactory.h:39
extern unsigned char g_pVignetteMenuNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_VignetteMenu_g_pVignetteMenuNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_VignetteMenu_g_pVignetteMenuNameA_ctor(void* object, void* object2)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, g_pVignetteMenuNameA, TMenuFactory_VignetteMenu_g_pVignetteMenuNameA_CreateMenu, object2);
    return object;
}

// @f4 0x140be9eb0
namespace ns_VignetteMenu_scalar_deleting_dtor {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// VignetteMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct VignetteMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of VignetteMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const VignetteMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* const VignetteMenu_vftable_BSInputEventUser[];
// GameMenuBase destructor
void GameMenuBase_dtor(VignetteMenu* menu);

// src: RTTI: scalar deleting destructor of VignetteMenu (vtable slot 0)
VignetteMenu* VignetteMenu_ScalarDeletingDestructor(VignetteMenu* menu, uint32_t flags)
{
    menu->vtable = VignetteMenu_vftable_SWFToCodeFunctionHandler;
    menu->inputEventUserVtable = VignetteMenu_vftable_BSInputEventUser;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace ns_VignetteMenu_scalar_deleting_dtor
