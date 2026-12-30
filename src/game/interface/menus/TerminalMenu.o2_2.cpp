// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x142a8c1a0  game/interface/menus/TerminalMenu.cpp:180
namespace ns_init_TerminalRunResultsCallback_RunCallbackCS {
extern unsigned char TerminalRunResultsCallback_RunCallbackCS[];
extern unsigned char atexit_TerminalRunResultsCallback_RunCallbackCS[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_TerminalRunResultsCallback_RunCallbackCS()
{
    InitializeCriticalSection(&TerminalRunResultsCallback_RunCallbackCS);
    atexit_atonexit((void (*)())&atexit_TerminalRunResultsCallback_RunCallbackCS);
}
}   // namespace ns_init_TerminalRunResultsCallback_RunCallbackCS

// @f4 0x142a8c1d0  game/interface/menus/TerminalMenu.cpp:178
namespace ns_init_TerminalRunResultsCallback_sCallbackTypeC {
class BSFixedString;

extern BSFixedString TerminalRunResultsCallback_sCallbackTypeC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_TerminalRunResultsCallback_sCallbackTypeC();

// src: The initializer's string literal supplies the name.
void InitializeTerminalRunResultsFixedString()
{
    BSFixedString_ctor_char(&TerminalRunResultsCallback_sCallbackTypeC, "TerminalRunResults");
    atexit_atonexit(atexit_TerminalRunResultsCallback_sCallbackTypeC);
}
}   // namespace ns_init_TerminalRunResultsCallback_sCallbackTypeC

// @f4 0x142a8c200  game/interface/menus/TerminalMenu.cpp:436
namespace ns_init_HackingGame_AllWordsMap {
extern unsigned char HackingGame_AllWordsMap[];
extern unsigned char HackingGame_AllWordsMap_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_HackingGame_AllWordsMap();

void init_HackingGame_AllWordsMap()
{
    BSTArrayHeapAllocator_ctor(HackingGame_AllWordsMap);
    BSTArrayBase_ctor(HackingGame_AllWordsMap_iSize);
    atexit_atonexit(atexit_HackingGame_AllWordsMap);
}
}   // namespace ns_init_HackingGame_AllWordsMap

// @f4 0x142a8c230  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TerminalMenu {
extern float DEG_1_TerminalMenu;
extern float DEG_15_TerminalMenu;

// Derives one global setting from another at startup.
void init_DEG_15_TerminalMenu()
{
    DEG_15_TerminalMenu = DEG_1_TerminalMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_TerminalMenu

// @f4 0x142a8c250  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TerminalMenu {
extern float DEG_TO_RAD_TerminalMenu;
extern float DEG_1_TerminalMenu;

void init_DEG_1_TerminalMenu()
{
    DEG_1_TerminalMenu = DEG_TO_RAD_TerminalMenu;
}
}   // namespace ns_init_DEG_1_TerminalMenu

// @f4 0x142a8c270  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TerminalMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TerminalMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TerminalMenu, 0);
}

// @f4 0x142a8c280  game/interface/menus/TerminalMenu.cpp:437
namespace ns_init_HackingGame_GameWordMap {
extern unsigned char HackingGame_GameWordMap[];
extern unsigned char HackingGame_GameWordMap_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_HackingGame_GameWordMap();

void init_HackingGame_GameWordMap()
{
    BSTArrayHeapAllocator_ctor(HackingGame_GameWordMap);
    BSTArrayBase_ctor(HackingGame_GameWordMap_iSize);
    atexit_atonexit(atexit_HackingGame_GameWordMap);
}
}   // namespace ns_init_HackingGame_GameWordMap

// @f4 0x142a8c2b0  game/interface/menus/TerminalMenu.cpp:438
namespace ns_init_HackingGame_PastGuesses {
extern unsigned char HackingGame_PastGuesses[];
extern unsigned char HackingGame_PastGuesses_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_HackingGame_PastGuesses();

void init_HackingGame_PastGuesses()
{
    BSTArrayHeapAllocator_ctor(HackingGame_PastGuesses);
    BSTArrayBase_ctor(HackingGame_PastGuesses_iSize);
    atexit_atonexit(atexit_HackingGame_PastGuesses);
}
}   // namespace ns_init_HackingGame_PastGuesses

// @f4 0x142a8c2e0  game/interface/menus/TerminalMenu.cpp:433
namespace ns_init_HackingGame_TerminalMenuObj {
void atexit_atonexit(void (*)());
void atexit_HackingGame_TerminalMenuObj();

void init_HackingGame_TerminalMenuObj()
{
    atexit_atonexit(atexit_HackingGame_TerminalMenuObj);
}
}   // namespace ns_init_HackingGame_TerminalMenuObj

// @f4 0x142a8c2f0  game/interface/menus/TerminalMenu.cpp:179
namespace ns_init_TerminalRunResultsCallbackFactory {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_atonexit(void (*handler)());
void atexit_TerminalRunResultsCallbackFactory();

extern char TerminalRunResultsCallback_sCallbackTypeC;
extern void* TerminalRunResultsCallbackFactory;
extern char TerminalRunResultsCallbackFactory_pType_0[0x50];
extern void* TerminalRunResultsCallbackFactory_pNext;
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_TerminalRunResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&TerminalRunResultsCallback_sCallbackTypeC);
    TerminalRunResultsCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback;
    TerminalRunResultsCallbackFactory_pNext = 0;
    strncpy_s(TerminalRunResultsCallbackFactory_pType_0, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&TerminalRunResultsCallbackFactory);
    atexit_atonexit(atexit_TerminalRunResultsCallbackFactory);
}
}   // namespace ns_init_TerminalRunResultsCallbackFactory

// @f4 0x142a8c350  game/interface/menus/TerminalMenu.cpp:439
namespace ns_init_HackingGame_UsedBonuses {
extern unsigned char HackingGame_UsedBonuses[];
extern unsigned char HackingGame_UsedBonuses_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_HackingGame_UsedBonuses();

void init_HackingGame_UsedBonuses()
{
    BSTArrayHeapAllocator_ctor(HackingGame_UsedBonuses);
    BSTArrayBase_ctor(HackingGame_UsedBonuses_iSize);
    atexit_atonexit(atexit_HackingGame_UsedBonuses);
}
}   // namespace ns_init_HackingGame_UsedBonuses

// @f4 0x142a8c380  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TerminalMenu {
extern float fHk2BSScaleSC_TerminalMenu;
extern float fBS2HkScaleSC_TerminalMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TerminalMenu()
{
    fBS2HkScaleSC_TerminalMenu = 1.0f / fHk2BSScaleSC_TerminalMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TerminalMenu

// @f4 0x142a8c3a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TerminalMenu {
extern float DEG_15_TerminalMenu;
extern float fMaxAngleToConsiderForwardC_TerminalMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TerminalMenu()
{
    fMaxAngleToConsiderForwardC_TerminalMenu = DEG_15_TerminalMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TerminalMenu

// @f4 0x142a8c3c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TerminalMenu {
extern float DEG_15_TerminalMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TerminalMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TerminalMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TerminalMenu = DEG_15_TerminalMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TerminalMenu

// @f4 0x142a8c3e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TerminalMenu {
extern float DEG_1_TerminalMenu;
extern float fSmallAngleS_TerminalMenu;

void init_Movement_Constants_fSmallAngleS_TerminalMenu()
{
    fSmallAngleS_TerminalMenu = DEG_1_TerminalMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TerminalMenu

// @f4 0x142a8c400  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TerminalMenu {
extern float DEG_1_TerminalMenu;
extern float fSmallAngleSpeedS_TerminalMenu;

void init_Movement_Constants_fSmallAngleSpeedS_TerminalMenu()
{
    fSmallAngleSpeedS_TerminalMenu = DEG_1_TerminalMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TerminalMenu

// @f4 0x142a8c420  game/interface/menus/TerminalMenu.cpp:55
namespace ns_init_g_TerminalMenuButtonsFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_CreateMenu();

uint64_t init_g_TerminalMenuButtonsFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "TerminalMenuButtons", (void*)&TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_TerminalMenuButtonsFactory

// @f4 0x142a8c460  game/interface/menus/TerminalMenu.cpp:54
namespace ns_init_g_TerminalMenuFactory {
struct LocalUI;
// The UI singleton, its storage and creator.
extern LocalUI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];
LocalUI* UI_ctor(void* storage);
// UI::RegisterMenu(name, create function, optional callback).
void UI_RegisterMenu(LocalUI* ui, const char* menuName, void* (*create)(void*), void* callback);
// TerminalMenu's create function.
void* TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_CreateMenu(void* message);

// src: string "TerminalMenu" - static initializer: register the menu with the UI.
void init_g_TerminalMenuFactory()
{
    LocalUI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui == NULL)
    {
        ui = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = ui;
    }
    UI_RegisterMenu(ui, "TerminalMenu", TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_CreateMenu, NULL);
}
}   // namespace ns_init_g_TerminalMenuFactory

// @f4 0x142a8c4a0  game/interface/menus/TerminalMenu.cpp:186
namespace ns_init_TerminalMenuUtils_holotapeMenuItemHandler {
struct GlobalObject;
extern GlobalObject TerminalMenuUtils_holotapeMenuItemHandler;
void BGSTerminal_MenuItem_ctor(GlobalObject* object);
void atexit_TerminalMenuUtils_holotapeMenuItemHandler();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TerminalMenuUtils_holotapeMenuItemHandler()
{
    BGSTerminal_MenuItem_ctor(&TerminalMenuUtils_holotapeMenuItemHandler);
    return atexit_atonexit(atexit_TerminalMenuUtils_holotapeMenuItemHandler);
}
}   // namespace ns_init_TerminalMenuUtils_holotapeMenuItemHandler

// @f4 0x142a8c4c0  game/interface/menus/TerminalMenu.cpp:190
namespace ns_init_TerminalMenuUtils_pHolotapeMovie {
void atexit_atonexit(void (*)());
void atexit_TerminalMenuUtils_pHolotapeMovie();

void init_TerminalMenuUtils_pHolotapeMovie()
{
    atexit_atonexit(atexit_TerminalMenuUtils_pHolotapeMovie);
}
}   // namespace ns_init_TerminalMenuUtils_pHolotapeMovie

// @f4 0x142a8c4d0  game/interface/menus/TerminalMenu.cpp:187
namespace ns_init_TerminalMenuUtils_spTerminalRef {
void atexit_atonexit(void (*)());
void atexit_TerminalMenuUtils_spTerminalRef();

void init_TerminalMenuUtils_spTerminalRef()
{
    atexit_atonexit(atexit_TerminalMenuUtils_spTerminalRef);
}
}   // namespace ns_init_TerminalMenuUtils_spTerminalRef

// @f4 0x142a8c4e0  game/interface/menus/TerminalMenu.cpp:197
namespace ns_init_TerminalMenuUtils_strBackLevel {
class BSFixedString;

extern BSFixedString TerminalMenuUtils_strBackLevel;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_TerminalMenuUtils_strBackLevel();

// src: The initializer's string literal supplies the name.
void InitializeBackLevelFixedString()
{
    BSFixedString_ctor_char(&TerminalMenuUtils_strBackLevel, "BackLevel");
    atexit_atonexit(atexit_TerminalMenuUtils_strBackLevel);
}
}   // namespace ns_init_TerminalMenuUtils_strBackLevel

// @f4 0x142a8c510  game/interface/menus/TerminalMenu.cpp:440
namespace ns_init_HackingGame_strGameBoard {
void atexit_atonexit(void (*)());
void atexit_HackingGame_strGameBoard();

void init_HackingGame_strGameBoard()
{
    atexit_atonexit(atexit_HackingGame_strGameBoard);
}
}   // namespace ns_init_HackingGame_strGameBoard

// @f4 0x142a8c520  game/interface/menus/TerminalMenu.cpp:198
namespace ns_init_TerminalMenuUtils_strHolotapeActivate {
class BSFixedString;

extern BSFixedString TerminalMenuUtils_strHolotapeActivate;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_TerminalMenuUtils_strHolotapeActivate();

// src: The initializer's string literal supplies the name.
void InitializeHolotapeActivateFixedString()
{
    BSFixedString_ctor_char(&TerminalMenuUtils_strHolotapeActivate, "HolotapeActivate");
    atexit_atonexit(atexit_TerminalMenuUtils_strHolotapeActivate);
}
}   // namespace ns_init_TerminalMenuUtils_strHolotapeActivate

// @f4 0x142a8c550  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TerminalMenu {
extern float fBS2HkScaleSC_TerminalMenu;
extern float vBS2HkScaleSC_TerminalMenu;
extern float vBS2HkScaleSC_m128_f32_1_TerminalMenu;
extern float vBS2HkScaleSC_m128_f32_2_TerminalMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_TerminalMenu()
{
    vBS2HkScaleSC_TerminalMenu = fBS2HkScaleSC_TerminalMenu;
    vBS2HkScaleSC_m128_f32_1_TerminalMenu = fBS2HkScaleSC_TerminalMenu;
    vBS2HkScaleSC_m128_f32_2_TerminalMenu = fBS2HkScaleSC_TerminalMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TerminalMenu

// @f4 0x142a8c580  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TerminalMenu {
extern float fHk2BSScaleSC_TerminalMenu;
extern float vHk2BSScaleSC_TerminalMenu;
extern float vHk2BSScaleSC_m128_f32_1_TerminalMenu;
extern float vHk2BSScaleSC_m128_f32_2_TerminalMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_TerminalMenu()
{
    vHk2BSScaleSC_TerminalMenu = fHk2BSScaleSC_TerminalMenu;
    vHk2BSScaleSC_m128_f32_1_TerminalMenu = fHk2BSScaleSC_TerminalMenu;
    vHk2BSScaleSC_m128_f32_2_TerminalMenu = fHk2BSScaleSC_TerminalMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TerminalMenu

// @f4 0x142bd0d60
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

// @f4 0x142bd0e20
namespace ns_atexit_TerminalRunResultsCallback_RunCallbackCS {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION TerminalRunResultsCallback_RunCallbackCS;

void atexit_TerminalRunResultsCallback_RunCallbackCS()
{
    DeleteCriticalSection(&TerminalRunResultsCallback_RunCallbackCS);
}
}   // namespace ns_atexit_TerminalRunResultsCallback_RunCallbackCS

// @f4 0x142bd0e30
namespace ns_atexit_TerminalRunResultsCallback_sCallbackTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalRunResultsCallback_sCallbackTypeC;
void BSFixedString_dtor(void *object);

void atexit_TerminalRunResultsCallback_sCallbackTypeC() { BSFixedString_dtor(&TerminalRunResultsCallback_sCallbackTypeC); }
}   // namespace ns_atexit_TerminalRunResultsCallback_sCallbackTypeC

// @f4 0x142bd0e40
namespace ns_atexit_HackingGame_AllWordsMap {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern Object* HackingGame_AllWordsMap;
extern int HackingGame_AllWordsMap_iSize;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedStringCS_dtor(void*);

void atexit_HackingGame_AllWordsMap()
{
    Object2* value11 = (Object2*)HackingGame_AllWordsMap;
    if (HackingGame_AllWordsMap != 0)
    {
        Object2* value10 = (Object2*)HackingGame_AllWordsMap;
        if (HackingGame_AllWordsMap_iSize != 0)
        {
            int value = HackingGame_AllWordsMap_iSize;
            unsigned __int64 cur = (unsigned int)value;
            Object2* cur2 = (Object2*)&HackingGame_AllWordsMap->m8;
            void* value9;
            do
            {
                value9 = cur2->m0;
                if (cur2->m0 != 0)
                {
                    void* value8 = cur2->m0;
                    if (cur2->m10 != 0)
                    {
                        void* value4 = cur2->m0;
                        int value5 = cur2->m10;
                        void* cur3 = value4;
                        unsigned __int64 cur4 = (unsigned int)value5;
                        do
                        {
                            BSFixedStringCS_dtor(cur3);
                            cur3 = (uint8_t*)cur3 + 0x8;
                            cur4 = cur4 - 1;
                        } while ((cur4) != 0);
                        value8 = cur3;
                    }
                    BSTArrayHeapAllocator_Deallocate(cur2);
                    cur2->m10 = 0;
                    value9 = value8;
                }
                BSTArrayBase_dtor((uint8_t*)cur2 + 0x10);
                BSTArrayHeapAllocator_dtor(cur2);
                cur = cur - 1;
                cur2 = (Object2*)((uint8_t*)cur2 + 0x20);
            } while ((cur) != 0);
            value10 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(&HackingGame_AllWordsMap);
        HackingGame_AllWordsMap_iSize = 0;
        value11 = value10;
    }
    BSTArrayBase_dtor(&HackingGame_AllWordsMap_iSize);
    BSTArrayHeapAllocator_dtor(&HackingGame_AllWordsMap);
}
}   // namespace ns_atexit_HackingGame_AllWordsMap

// @f4 0x142bd0f10
namespace ns_atexit_HackingGame_GameWordMap {
extern BSTArrayHeapAllocator HackingGame_GameWordMap;
extern BSTArrayBase HackingGame_GameWordMap_iSize;
void BSFixedStringCS_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a68e98: its items (BSFixedStringCS_dtor), its block, then the base and allocator.
void atexit_HackingGame_GameWordMap()
{
    char* item = static_cast<char*>(HackingGame_GameWordMap.data);
    if (item) {
        uint32_t count = HackingGame_GameWordMap_iSize.size;
        if (count) {
            size_t n = count;
            do {
                BSFixedStringCS_dtor(item);
                item += 0x10;
            } while (--n);
        }
        HackingGame_GameWordMap.Deallocate();
        HackingGame_GameWordMap_iSize.size = 0;
    }
    BSTArrayBase_dtor(&HackingGame_GameWordMap_iSize);
    BSTArrayHeapAllocator_dtor(&HackingGame_GameWordMap);
}
}   // namespace ns_atexit_HackingGame_GameWordMap

// @f4 0x142bd0f80
namespace ns_atexit_HackingGame_PastGuesses {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray HackingGame_PastGuesses;
void BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_HackingGame_PastGuesses()
{
    if (HackingGame_PastGuesses.heap.data) {
        BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(&HackingGame_PastGuesses, 0, HackingGame_PastGuesses.base.size);
        HackingGame_PastGuesses.heap.Deallocate();
        HackingGame_PastGuesses.base.size = 0;
    }
    BSTArrayBase_dtor(&HackingGame_PastGuesses.base);
    BSTArrayHeapAllocator_dtor(&HackingGame_PastGuesses.heap);
}
}   // namespace ns_atexit_HackingGame_PastGuesses

// @f4 0x142bd0fe0
namespace ns_atexit_HackingGame_TerminalMenuObj {
extern void* HackingGame_TerminalMenuObj;
extern uint32_t HackingGame_TerminalMenuObj_Type;
extern void* HackingGame_TerminalMenuObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_HackingGame_TerminalMenuObj()
{
    const bool isSet = (HackingGame_TerminalMenuObj_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(HackingGame_TerminalMenuObj, &HackingGame_TerminalMenuObj, HackingGame_TerminalMenuObj_mValue_IValue);
        HackingGame_TerminalMenuObj = 0;
    }
    HackingGame_TerminalMenuObj_Type = 0;
}
}   // namespace ns_atexit_HackingGame_TerminalMenuObj

// @f4 0x142bd1030
namespace ns_atexit_TerminalRunResultsCallbackFactory {
extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback[];
extern void* TerminalRunResultsCallbackFactory;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void atexit_TerminalRunResultsCallbackFactory()
{
    TerminalRunResultsCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&TerminalRunResultsCallbackFactory);
    REFREventCallbacks_IEventCallbackFactory_dtor(&TerminalRunResultsCallbackFactory);
}
}   // namespace ns_atexit_TerminalRunResultsCallbackFactory

// @f4 0x142bd1060
namespace ns_atexit_HackingGame_UsedBonuses {
struct BSTArray_HackingGame_UsedBonuses : BSTArrayHeapAllocator, BSTArrayBase {};

extern BSTArray_HackingGame_UsedBonuses HackingGame_UsedBonuses;
void BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(void* array, uint32_t index, uint32_t count);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

// Exit-time destructor of a global BSTArray.
void atexit_HackingGame_UsedBonuses()
{
    if (HackingGame_UsedBonuses.data) {
        BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(&HackingGame_UsedBonuses, 0, HackingGame_UsedBonuses.size);
        HackingGame_UsedBonuses.Deallocate();
        HackingGame_UsedBonuses.size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(&HackingGame_UsedBonuses));
    BSTArrayHeapAllocator_dtor(&HackingGame_UsedBonuses);
}
}   // namespace ns_atexit_HackingGame_UsedBonuses

// @f4 0x142bd10c0
namespace ns_atexit_TerminalMenuUtils_holotapeMenuItemHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuUtils_holotapeMenuItemHandler;
void BGSTerminal_MenuItem_dtor(void *object);

void atexit_TerminalMenuUtils_holotapeMenuItemHandler() { BGSTerminal_MenuItem_dtor(&TerminalMenuUtils_holotapeMenuItemHandler); }
}   // namespace ns_atexit_TerminalMenuUtils_holotapeMenuItemHandler

// @f4 0x142bd10d0
namespace ns_atexit_TerminalMenuUtils_pHolotapeMovie {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* TerminalMenuUtils_pHolotapeMovie;

void Scaleform_GFx_Movie_Release(void* instance);

void atexit_TerminalMenuUtils_pHolotapeMovie()
{
    if (TerminalMenuUtils_pHolotapeMovie) {
        Scaleform_GFx_Movie_Release(TerminalMenuUtils_pHolotapeMovie);
    }
}
}   // namespace ns_atexit_TerminalMenuUtils_pHolotapeMovie

// @f4 0x142bd10f0
namespace ns_atexit_TerminalMenuUtils_spTerminalRef {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> TerminalMenuUtils_spTerminalRef;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_TerminalMenuUtils_spTerminalRef()
{
    TerminalMenuUtils_spTerminalRef.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_TerminalMenuUtils_spTerminalRef

// @f4 0x142bd1120
namespace ns_atexit_TerminalMenuUtils_strBackLevel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuUtils_strBackLevel;
void BSFixedString_dtor(void *object);

void atexit_TerminalMenuUtils_strBackLevel() { BSFixedString_dtor(&TerminalMenuUtils_strBackLevel); }
}   // namespace ns_atexit_TerminalMenuUtils_strBackLevel

// @f4 0x142bd1130
namespace ns_atexit_HackingGame_strGameBoard {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* HackingGame_strGameBoard;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_HackingGame_strGameBoard()
{
    void* rbx = HackingGame_strGameBoard;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        HackingGame_strGameBoard = 0;
    }
}
}   // namespace ns_atexit_HackingGame_strGameBoard

// @f4 0x142bd1190
namespace ns_atexit_TerminalMenuUtils_strHolotapeActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuUtils_strHolotapeActivate;
void BSFixedString_dtor(void *object);

void atexit_TerminalMenuUtils_strHolotapeActivate() { BSFixedString_dtor(&TerminalMenuUtils_strHolotapeActivate); }
}   // namespace ns_atexit_TerminalMenuUtils_strHolotapeActivate

// @f4 0x142bd11a0
namespace ns_atexit_TerminalMenu_AdvanceMovie_thButtonState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char thButtonState;
void BSFixedString_dtor(void *object);

void atexit_TerminalMenu_AdvanceMovie_thButtonState() { BSFixedString_dtor(&thButtonState); }
}   // namespace ns_atexit_TerminalMenu_AdvanceMovie_thButtonState

// @f4 0x142bd11b0
namespace ns_atexit_TerminalMenu_AdvanceMovie_tmButtons {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tmButtons;
void BSFixedString_dtor(void *object);

void atexit_TerminalMenu_AdvanceMovie_tmButtons() { BSFixedString_dtor(&tmButtons); }
}   // namespace ns_atexit_TerminalMenu_AdvanceMovie_tmButtons
