// Functions of game/interface/menus/ConsoleNativeUIMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141263320  game/interface/menus/ConsoleNativeUIMenu.cpp:22
namespace ns_ConsoleNativeUIMenu_ctor {
struct ConsoleNativeUIMenu;

struct ConsoleNativeUIMenu
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x40];
	unsigned int uiMenuFlags;
	char pad5c[0x84];
	unsigned char bShiftKeyUpDetected;
};

extern void* ConsoleNativeUIMenu_vftable_SWFToCodeFunctionHandler[];
extern void* ConsoleNativeUIMenu_vftable_BSInputEventUser[];
void GameMenuBase_ctor();

ConsoleNativeUIMenu* ConsoleNativeUIMenu_ctor(ConsoleNativeUIMenu* apThis)
{
	GameMenuBase_ctor();
	apThis->uiMenuFlags = apThis->uiMenuFlags | 1;
	apThis->bShiftKeyUpDetected = 0;
	apThis->pVtable = ConsoleNativeUIMenu_vftable_SWFToCodeFunctionHandler;
	apThis->pVtable10 = ConsoleNativeUIMenu_vftable_BSInputEventUser;
	return apThis;
}
}   // namespace ns_ConsoleNativeUIMenu_ctor

// @f4 0x141263360  game/interface/menus/ConsoleNativeUIMenu.cpp:31
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ConsoleNativeUIMenu_ProcessMessage(char* self, char* arMessage)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arMessage + 0x10));
    if (value1 == 5) {
        uint8_t value2 = *((self + 0xE0));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(arMessage);
            char* result4 = (*reinterpret_cast<char* (***)(char*)>(arMessage))[2](arMessage);
            char* value5 = *reinterpret_cast<char**>((result4 + 0x18));
            uint32_t value6 = *reinterpret_cast<uint32_t*>(value5);
            if (value6 == 6) {
                uint32_t value7 = *reinterpret_cast<uint32_t*>((value5 + 0x8));
                if (value7 == 0x10) {
                    *((self + 0xE0)) = 1;
                    return 2;
                }
                return 0;
            }
        }
    }
    return 0;
}

// @f4 0x1412633b0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_ctor {
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void* UI_ctor(void* arg);
void UI_RegisterMenu(void* registry, const char* name, void* callback, void* userData);
void TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_CreateMenu();

struct Registrar_TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_ctor { void* pad; };

Registrar_TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_ctor* TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_ctor(Registrar_TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_ctor* self, void* apfStaticUpdate)
{
    void* registry = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!registry)
    {
        registry = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = registry;
    }
    UI_RegisterMenu(registry, "ConsoleNativeUIMenu", (void*)&TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_CreateMenu, apfStaticUpdate);
    return self;
}
}   // namespace ns_TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_ctor

// @f4 0x141263440
namespace ns_ConsoleNativeUIMenu_scalar_deleting_dtor {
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

// ConsoleNativeUIMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct ConsoleNativeUIMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of ConsoleNativeUIMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const ConsoleNativeUIMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* const ConsoleNativeUIMenu_vftable_BSInputEventUser[];
// GameMenuBase destructor
void GameMenuBase_dtor(ConsoleNativeUIMenu* menu);

// src: RTTI: scalar deleting destructor of ConsoleNativeUIMenu (vtable slot 0)
ConsoleNativeUIMenu* ConsoleNativeUIMenu_ScalarDeletingDestructor(ConsoleNativeUIMenu* menu, uint32_t flags)
{
    menu->vtable = ConsoleNativeUIMenu_vftable_SWFToCodeFunctionHandler;
    menu->inputEventUserVtable = ConsoleNativeUIMenu_vftable_BSInputEventUser;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace ns_ConsoleNativeUIMenu_scalar_deleting_dtor

// @f4 0x142ac7760  Scaleform/src/kernel/sf_array.h:61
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

// @f4 0x142ac77b0  game/interface/menus/ConsoleNativeUIMenu.cpp:17
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_CreateMenu();

uint64_t init_g_ConsoleNativeUIMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "ConsoleNativeUIMenu", (void*)&TMenuFactory_ConsoleNativeUIMenu_g_pConsoleNativeUIMenuNameA_CreateMenu, 0);
}
