// Functions of game/interface/menus/TitleSequenceMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x1412b4c50  game/interface/menus/TitleSequenceMenu.cpp:26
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
extern const char str_empty[];

class TitleSequenceMenu : public MenuBase_GameMenuBase_ctor {
public:
    TitleSequenceMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();
};

TitleSequenceMenu::TitleSequenceMenu()
{
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, this, &movie, "Titles", str_empty, 1, 0.0f);
    field64 = 10;
}

// @f4 0x1412b4f00  game/interface/menus/TitleSequenceMenu.cpp:83
char* InterfaceStrings_QTitleSequenceMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TitleSequenceMenu_StartSequence(char* arSequenceName)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x42;
    char* result2 = InterfaceStrings_QTitleSequenceMenu();
    BSUIMessageData_SendUIStringMessage(result2, UIMT_UPDATE, arSequenceName);
    etMemContextS = value1;
}

// @f4 0x1412b5040  game/interface/menus/TitleSequenceMenu.cpp:21
char* InterfaceStrings_QTitleSequenceMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TitleSequenceMenuUtils_StartSequence(char* arString)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x42;
    char* result2 = InterfaceStrings_QTitleSequenceMenu();
    BSUIMessageData_SendUIStringMessage(result2, UIMT_UPDATE, arString);
    etMemContextS = value1;
}

// @f4 0x1412b50a0  bsmenu/tmenufactory.h:39
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_TitleSequenceMenu_g_pTitleSequenceMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TitleSequenceMenu creator with the UI, creating the UI on first use.  src: STRING "TitleSequenceMenu"
Registration* TMenuFactory_TitleSequenceMenu_g_pTitleSequenceMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "TitleSequenceMenu", TMenuFactory_TitleSequenceMenu_g_pTitleSequenceMenuNameA_CreateMenu, argument);
    return registration;
}

// @f4 0x1412b5110
namespace ns_TitleSequenceMenu_scalar_deleting_dtor {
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

// TitleSequenceMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct TitleSequenceMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of TitleSequenceMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const TitleSequenceMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* const TitleSequenceMenu_vftable_BSInputEventUser[];
// GameMenuBase destructor
void GameMenuBase_dtor(TitleSequenceMenu* menu);

// src: RTTI: scalar deleting destructor of TitleSequenceMenu (vtable slot 0)
TitleSequenceMenu* TitleSequenceMenu_ScalarDeletingDestructor(TitleSequenceMenu* menu, uint32_t flags)
{
    menu->vtable = TitleSequenceMenu_vftable_SWFToCodeFunctionHandler;
    menu->inputEventUserVtable = TitleSequenceMenu_vftable_BSInputEventUser;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace ns_TitleSequenceMenu_scalar_deleting_dtor
