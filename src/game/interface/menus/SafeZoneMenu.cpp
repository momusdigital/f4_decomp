// Functions of game/interface/menus/SafeZoneMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "types/SafeZoneMenu.h"

// @f4 0x1412afa20  game/interface/menus/SafeZoneMenu.cpp:17
namespace ns_SafeZoneMenu_ctor {
extern "C" void GameMenuBase_ctor(void* self);
extern "C" void BSScaleformManager_LoadMovie(void* a, void* b, void* c, const char* d, void* e, int f, float g);
extern "C" void* SafeZoneMenu_vftable_SWFToCodeFunctionHandler;
extern "C" void* SafeZoneMenu_vftable_BSInputEventUser;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern "C" char str_empty;

struct SafeZoneMenu {
    void* vtable;
    uint8_t unk08[8];
    void* vtable10;
    uint8_t unk18[0x28];
    uint8_t unk40[0x24];
    uint8_t ucDepthPriority;
};

extern "C" SafeZoneMenu* SafeZoneMenu_ctor(SafeZoneMenu* self)
{
    GameMenuBase_ctor(self);
    self->vtable = &SafeZoneMenu_vftable_SWFToCodeFunctionHandler;
    self->vtable10 = &SafeZoneMenu_vftable_BSInputEventUser;
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, self, &self->unk40, "SafeZone", &str_empty, 1, 0.0f);
    self->ucDepthPriority = 0x12;
    return self;
}
}   // namespace ns_SafeZoneMenu_ctor

// @f4 0x1412afa90  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_SafeZoneMenu_g_pSafeZoneMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_SafeZoneMenu_g_pSafeZoneMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SafeZoneMenu creator with the UI, creating the UI on first use.  src: STRING "SafeZoneMenu"
Registration* TMenuFactory_SafeZoneMenu_g_pSafeZoneMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "SafeZoneMenu", TMenuFactory_SafeZoneMenu_g_pSafeZoneMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_SafeZoneMenu_g_pSafeZoneMenuNameA_ctor

// @f4 0x1412afb0c
struct SafeZoneMenuPrimaryBase {
    virtual ~SafeZoneMenuPrimaryBase();
    char pad[0x8];
};

struct SafeZoneMenuSecondaryBase {
    virtual ~SafeZoneMenuSecondaryBase();
};



template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<SafeZoneMenu>();

// @f4 0x1412afb20
namespace ns_SafeZoneMenu_scalar_deleting_dtor {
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

// SafeZoneMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct SafeZoneMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of SafeZoneMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const SafeZoneMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* const SafeZoneMenu_vftable_BSInputEventUser[];
// GameMenuBase destructor
void GameMenuBase_dtor(SafeZoneMenu* menu);

// src: RTTI: scalar deleting destructor of SafeZoneMenu (vtable slot 0)
SafeZoneMenu* SafeZoneMenu_ScalarDeletingDestructor(SafeZoneMenu* menu, uint32_t flags)
{
    menu->vtable = SafeZoneMenu_vftable_SWFToCodeFunctionHandler;
    menu->inputEventUserVtable = SafeZoneMenu_vftable_BSInputEventUser;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace ns_SafeZoneMenu_scalar_deleting_dtor

// @f4 0x142ace9d0  game/interface/menus/SafeZoneMenu.cpp:14
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_SafeZoneMenu_g_pSafeZoneMenuNameA_CreateMenu();

uint64_t init_g_SafeZoneMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "SafeZoneMenu", (void*)&TMenuFactory_SafeZoneMenu_g_pSafeZoneMenuNameA_CreateMenu, 0);
}
