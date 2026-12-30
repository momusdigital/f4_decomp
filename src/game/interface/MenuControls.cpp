// Functions of game/interface/MenuControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <functional>
#include <memory>
#include <stdint.h>
#include <xutility>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <atomic>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueState.h"
#include "shared/BlockPipboyOpeningEvent.h"
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Part.h"
#include "shared/Form.h"
#include "BSFixedString.h"
#include "shared/BSInputEventUser.h"
#include "types/GFxConvertHandler.h"
#include "types/CameraZoomHandler.h"
#include "types/PipboyHandler.h"
#include "types/BSUIScaleformData.h"
#include "types/DisconnectHandler.h"
#include "types/ClickHandler.h"
#include "types/MenuOpenHandler.h"
#include "types/ScreenshotHandler.h"
#include "types/MenuControls.h"
#include "types/InputEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/DIRECTION_VAL.h"
#include "enums/INPUT_EVENT_TYPE.h"

// @f4 0x1412a7a50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuControls_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MenuControls_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuControls_lambda_3917b636_operator_call

// @f4 0x1412a7aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MenuControls_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MenuControls_lambda_4b841932_operator_call

// @f4 0x1412a7af0  game/interface/MenuControls.cpp:81
namespace ns_MenuControls_ctor {

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

class MenuControls;
extern MenuControls* BSTSingletonSDMBase_pinstanceS_MenuControls;


struct HandlerArray
{
    HandlerArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSInputEventReceiver
{
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(-1) {}
    virtual ~BSInputEventReceiver();

    int32_t uiCurrInputTimeCount;
};

class BSTSingletonMenuControls
{
public:
    BSTSingletonMenuControls();
    uint64_t singletonStorage;
};

class QuickSaveLoadHandler;
class MenuControls : public BSInputEventReceiver, public BSTSingletonMenuControls
{
public:
    MenuControls() throw();
    virtual ~MenuControls();
    void RegisterHandlers();

    HandlerArray HandlersA;
    GFxConvertHandler* pConvertHandler;
    DisconnectHandler* pDisconnectHandler;
    ClickHandler* pClickHandler;
    QuickSaveLoadHandler* pQuickSaveLoadHandler;
    MenuOpenHandler* pMenuOpenHandler;
    ScreenshotHandler* pScreenshotHandler;
    CameraZoomHandler* pCameraZoomHandler;
    PipboyHandler* pPipboyHandler;
};

inline BSTSingletonMenuControls::BSTSingletonMenuControls()
{
    BSTSingletonSDMBase_pinstanceS_MenuControls = static_cast<MenuControls*>(this);
}

// src: PC_PDB_2019 0x1412a7af0
MenuControls::MenuControls() throw()
{
    pConvertHandler = nullptr;
    pDisconnectHandler = nullptr;
    pClickHandler = nullptr;
    pQuickSaveLoadHandler = nullptr;
    pMenuOpenHandler = nullptr;
    pScreenshotHandler = nullptr;
    pCameraZoomHandler = nullptr;
    pPipboyHandler = nullptr;
    RegisterHandlers();
}
}   // namespace ns_MenuControls_ctor

// @f4 0x1412a7bf0  game/interface/MenuControls.cpp:753
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool MenuControls_IsScreenshotQueued(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x58));
    if (value1 != 0) {
        uint8_t value2 = *((value1 + 0x10));
        if (value2 != 0) {
            *((value1 + 0x10)) = 0;
            return true;
        }
        return false;
    }
    return false;
}

// @f4 0x1412a7c10  game/interface/MenuControls.cpp:766
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool MenuControls_IsMultiScreenshotQueued(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x58));
    if (value1 != 0) {
        uint8_t value2 = *((value1 + 0x11));
        if (value2 != 0) {
            *((value1 + 0x11)) = 0;
            return true;
        }
        return false;
    }
    return false;
}

// @f4 0x1412a7c30  game/interface/MenuControls.cpp:778


// Atomically-style one-shot flag test and set: returns true only when it changes the flag.
bool MenuControls::QueueScreenshot()
{
    ScreenshotHandler* holder = pScreenshotHandler;
    if (holder != nullptr && holder->bScreenshotQueued == 0)
    {
        holder->bScreenshotQueued = 1;
        return true;
    }
    return false;
}

// @f4 0x1412a7c50  game/interface/MenuControls.cpp:792
namespace ns_MenuControls_ForcePauseGame {
struct IntField { int value; };

struct MenuOpenHandler {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8(__int64);
};

extern "C" int atexit(void(*)());
extern unsigned char atexit_BSFixedString_QEmptyString_empty[];
extern unsigned char str_empty[];
extern unsigned char IDEvent_vftable[];
extern unsigned char ButtonEvent_vftable[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_UIMessageQueue[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char BSFixedString_QEmptyString_local_static_guard[];
extern unsigned char tes_2[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent[];
void PauseMenu_TogglePauseMenu();
__int64 BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(__int64, __int64);
__int64 BSTEventSource_BGSAppPausedEvent_Notify(__int64, __int64);
__int64 UserEvents_QPause();
void ButtonEvent_Init(void*, int, int, int, float, float);
struct AppPausedEvent { unsigned char flag; };
void BSFixedString_ctor_char(__int64, __int64);
void BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_dtor(__int64);
void BSFixedString_operator_assign(__int64, __int64);
unsigned char UI_GetMenuOpen_BSFixedString(__int64, __int64);
__int64 InterfaceStrings_QFaderMenu();
__int64 InterfaceStrings_QPauseMenu();
void UIMessageQueue_AddMessage(__int64, __int64, int);

__int64 MenuControls_ForcePauseGame(__int64 self)
{
    struct { __int64 q[8]; } pauseEvent;
    __int64 v1003;
    __int64 v1005;
    __int64 faderMenu;
    __int64 v1019;
    __int64 v1020;
    unsigned char bSFixedString;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1067;
    __int64 v1068;
    unsigned int v1082;
    __int64 v1083;
    float v1084;
    __int64 v1085;
    unsigned int v1086;
    unsigned int v1087;
    __int64 pause;
    __int64 v1114;
    __int64 v1115;
    __int64 v1129;
    __int64 v1130;
    __int64 v1131;
    __int64 v1145;
    __int64 pauseMenu;
    __int64 v1172;
    __int64 v1173;
    unsigned char bSFixedString2;
    __int64 v1187;
    __int64 pauseMenu2;
    unsigned int v1201;
    __int64 v1202;
    __int64 v1203;
    __int64 v1230;
    AppPausedEvent appPausedEvent;
    __int64 v1232;
    __int64 v1233;
    __int64 v1234;
    __int64 v1247;
    __int64 v1248;
    unsigned char t8;
    v1003 = (__int64)((__int64)(*(__int64*)tes_2));
    if (v1003 != (__int64)0) {
        if ((unsigned char)*(unsigned char*)((char*)(v1003) + 197) != (unsigned char)0) goto LCopy;
        if ((unsigned char)*(unsigned char*)((char*)(v1003) + 198) != (unsigned char)0) goto LCopy;
    }
    v1005 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer));
    if ((unsigned int)*(int*)((char*)(v1005) + 480) <= (unsigned int)0) {
        faderMenu = (__int64)InterfaceStrings_QFaderMenu();
        v1019 = (__int64)(v1005);
        v1020 = (__int64)(faderMenu);
        bSFixedString = (unsigned char)UI_GetMenuOpen_BSFixedString((__int64)(v1019), (__int64)(v1020));
        if (bSFixedString == (unsigned char)0) {
            v1034 = (unsigned int)((unsigned int)0);
            v1035 = (__int64)((__int64)IDEvent_vftable);
            *(int*)((char*)((__int64)&pauseEvent) + 8) = (int)((int)(-1));
            *(__int64*)((char*)((__int64)&pauseEvent)) = (__int64)(v1035);
            v1036 = (unsigned int)((int)(*(int*)BSFixedString_QEmptyString_local_static_guard));
            *(int*)((char*)((__int64)&pauseEvent) + 16) = (int)((int)7);
            *(int*)((char*)((__int64)&pauseEvent) + 12) = (int)((unsigned int)(v1034));
            *(__int64*)((char*)((__int64)&pauseEvent) + 24) = (__int64)(v1034);
            *(int*)((char*)((__int64)&pauseEvent) + 32) = (int)((int)(-1));
            *(int*)((char*)((__int64)&pauseEvent) + 36) = (int)((unsigned int)(v1034));
            t8 = (unsigned char)((unsigned char)(v1036) & (unsigned char)1);
            if (t8 == (unsigned char)0) {
                v1037 = (unsigned int)(v1036 | (unsigned int)1);
                v1038 = (__int64)((__int64)str_empty);
                v1039 = (__int64)((__int64)BSFixedString_QEmptyString_empty);
                *(int*)BSFixedString_QEmptyString_local_static_guard = (int)(v1037);
                BSFixedString_ctor_char((__int64)(v1039), (__int64)(v1038));
                atexit((void(*)())(void*)atexit_BSFixedString_QEmptyString_empty);
            }
            v1067 = (__int64)((__int64)BSFixedString_QEmptyString_empty);
            v1068 = (__int64)((__int64)&pauseEvent + (__int64)40);
            BSFixedString_ctor_2((__int64)(v1068), (__int64)(v1067));
            v1082 = (unsigned int)((unsigned int)0);
            v1083 = (__int64)((__int64)ButtonEvent_vftable);
            v1084 = (float)((float)0);
            v1085 = (__int64)((__int64)&pauseEvent);
            v1086 = (unsigned int)(v1082 + (unsigned int)2);
            v1087 = (unsigned int)((unsigned int)0);
            (&((IntField*)((char*)&pauseEvent + 48))->value)[0] = -1;
            *(unsigned char*)((char*)((__int64)&pauseEvent) + 52) = (unsigned char)((unsigned char)(v1034));
            *(__int64*)((char*)((__int64)&pauseEvent)) = (__int64)(v1083);
            *(__int64*)((char*)((__int64)&pauseEvent) + 56) = (__int64)(v1034);
            *(int*)((char*)((__int64)&pauseEvent) + 16) = (int)((unsigned int)(v1034));
            ButtonEvent_Init((void*)&pauseEvent, (int)((int)(v1086)), (int)((int)(v1087)), (int)((int)(v1082)), (float)(v1084), (float)(v1084));
            pause = (__int64)UserEvents_QPause();
            v1114 = (__int64)((__int64)&pauseEvent + (__int64)40);
            v1115 = (__int64)(pause);
            BSFixedString_operator_assign((__int64)(v1114), (__int64)(v1115));
            v1129 = (__int64)(*(__int64*)((char*)(self) + 80));
            v1130 = (__int64)((__int64)&pauseEvent);
            v1131 = (__int64)(*(__int64*)((char*)(v1129)));
            ((MenuOpenHandler*)(v1129))->s8((__int64)(v1130));
            v1145 = (__int64)((__int64)&pauseEvent + (__int64)40);
            BSFixedString_dtor((__int64)(v1145));
            goto LocalL;
        }
        v1005 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer));
    }
    pauseMenu = (__int64)InterfaceStrings_QPauseMenu();
    v1172 = (__int64)(v1005);
    v1173 = (__int64)(pauseMenu);
    bSFixedString2 = (unsigned char)UI_GetMenuOpen_BSFixedString((__int64)(v1172), (__int64)(v1173));
    if (bSFixedString2 != (unsigned char)0) {
        v1187 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_UIMessageQueue));
        if (v1187 == (__int64)0) goto LocalL;
        pauseMenu2 = (__int64)InterfaceStrings_QPauseMenu();
        v1201 = (unsigned int)((int)1);
        v1202 = (__int64)(v1187);
        v1203 = (__int64)(pauseMenu2);
        UIMessageQueue_AddMessage((__int64)(v1202), (__int64)(v1203), (int)((int)(v1201)));
        goto LocalL;
    }
    PauseMenu_TogglePauseMenu();
    LocalL:;
    v1230 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent));
    (&appPausedEvent.flag)[0] = 1;
    if (v1230 == (__int64)0) {
        v1232 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer));
        v1233 = (__int64)((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent);
        v1234 = (__int64)(v1232 + (__int64)16);
        v1230 = (__int64)BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor((__int64)(v1233), (__int64)(v1234));
        *(__int64*)BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = (__int64)(v1230);
    }
    v1247 = (__int64)(v1230 + (__int64)16);
    v1248 = (__int64)((__int64)&appPausedEvent);
    v1003 = (__int64)BSTEventSource_BGSAppPausedEvent_Notify((__int64)(v1247), (__int64)(v1248));
    LCopy:;
    return (__int64)(v1003);
}
}   // namespace ns_MenuControls_ForcePauseGame

// @f4 0x1412a7fa0  game/interface/MenuControls.cpp:102
namespace ns_MenuControls_RegisterHandler {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiCount, uint32_t uiElemSize);

struct Functor
{
	void* m_o0;
	void* m_o8;
};

struct BSInputEventUser
{
	uint8_t m_o0[8];
	uint8_t InputEventHandlingEnabled;
};

struct Array
{
	BSInputEventUser** m_o0;
	uint32_t m_o8;
	uint32_t m_oc;
	uint8_t m_o10[1];
};

struct MenuControls
{
	uint8_t m_o0[0x18];
	Array HandlersA;
    void RegisterHandler(BSInputEventUser* pElem);
};

void MenuControls::RegisterHandler(BSInputEventUser* apHandler)
{
	if (!apHandler)
	{
		return;
	}

	apHandler->InputEventHandlingEnabled = 1;
	Array* pArr = &HandlersA;
	Functor functor;
	functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
	functor.m_o8 = pArr;

	uint32_t idx = BSTArrayBase_AddUninitialized(pArr->m_o10, &functor, pArr->m_o8, 8);
	if (idx != (uint32_t)-1)
	{
		BSInputEventUser** pSlot = &pArr->m_o0[idx];
		if (pSlot)
		{
			*pSlot = apHandler;
		}
	}
}
}   // namespace ns_MenuControls_RegisterHandler

// @f4 0x1412a8010  game/interface/MenuControls.cpp:115
namespace ns_MenuControls_UnregisterHandler {
struct MenuControls {
    uint8_t unk00[0x18];
    uint64_t* HandlersA_pBuffer;
    uint32_t HandlersA_iAllocSize;
    uint32_t unk24;
    BSTArrayBase base;
    void UnregisterHandler(uint64_t val);
};

void MenuControls::UnregisterHandler(uint64_t apHandler) {
    uint32_t size = base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (HandlersA_pBuffer[i] == apHandler) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        uint32_t count = 1;
        uint32_t rem = size - (uint32_t)idx - 1;
        if (rem < count) {
            count = rem;
        }
        base.MoveItems(HandlersA_pBuffer, (uint32_t)idx, size - count, count, sizeof(uint64_t));
        base.size--;
    }
}
}   // namespace ns_MenuControls_UnregisterHandler

// @f4 0x1412a8630  game/interface/MenuControls.cpp:723
namespace ns_MenuControls_UnregisterHandlers {
struct MenuControls;
struct GFxConvertHandler;
struct DisconnectHandler;
struct ClickHandler;
struct QuickSaveLoadHandler;
struct MenuOpenHandler;
struct ScreenshotHandler;
struct CameraZoomHandler;
struct PipboyHandler;

struct MenuControls
{
    uint8_t pad0[0x30];
    GFxConvertHandler* pConvertHandler; // +0x30
    DisconnectHandler* pDisconnectHandler; // +0x38
    ClickHandler* pClickHandler; // +0x40
    QuickSaveLoadHandler* pQuickSaveLoadHandler; // +0x48
    MenuOpenHandler* pMenuOpenHandler; // +0x50
    ScreenshotHandler* pScreenshotHandler; // +0x58
    CameraZoomHandler* pCameraZoomHandler; // +0x60
    PipboyHandler* pPipboyHandler; // +0x68
    void UnregisterHandlers();
};

struct GFxConvertHandler
{
    virtual void* vf0(int);
};

struct DisconnectHandler
{
    virtual void* vf0(int);
};

struct ClickHandler
{
    virtual void* vf0(int);
};

struct QuickSaveLoadHandler
{
    virtual void* vf0(int);
};

struct MenuOpenHandler
{
    virtual void* vf0(int);
};

struct ScreenshotHandler
{
    virtual void* vf0(int);
};

struct CameraZoomHandler
{
    virtual void* vf0(int);
};

struct PipboyHandler
{
    virtual void* vf0(int);
};

void* MenuControls_UnregisterHandler(MenuControls*, void*);

void MenuControls::UnregisterHandlers()
{
    MenuControls_UnregisterHandler(this, pConvertHandler);
    MenuControls_UnregisterHandler(this, pDisconnectHandler);
    MenuControls_UnregisterHandler(this, pClickHandler);
    MenuControls_UnregisterHandler(this, pQuickSaveLoadHandler);
    MenuControls_UnregisterHandler(this, pMenuOpenHandler);
    MenuControls_UnregisterHandler(this, pScreenshotHandler);
    MenuControls_UnregisterHandler(this, pCameraZoomHandler);
    MenuControls_UnregisterHandler(this, pPipboyHandler);
    if (pConvertHandler != 0)
    {
        pConvertHandler->vf0(1);
    }
    (&pConvertHandler)[0] = 0;
    if (pDisconnectHandler != 0)
    {
        pDisconnectHandler->vf0(0 + 1);
    }
    (&pDisconnectHandler)[0] = 0;
    if (pClickHandler != 0)
    {
        pClickHandler->vf0(1);
    }
    (&pClickHandler)[0] = 0;
    if (pQuickSaveLoadHandler != 0)
    {
        pQuickSaveLoadHandler->vf0(1);
    }
    (&pQuickSaveLoadHandler)[0] = 0;
    if (pMenuOpenHandler != 0)
    {
        pMenuOpenHandler->vf0(1);
    }
    (&pMenuOpenHandler)[0] = 0;
    if (pScreenshotHandler != 0)
    {
        pScreenshotHandler->vf0(1);
    }
    (&pScreenshotHandler)[0] = 0;
    if (pCameraZoomHandler != 0)
    {
        pCameraZoomHandler->vf0(1);
    }
    (&pCameraZoomHandler)[0] = 0;
    if (pPipboyHandler != 0)
    {
        pPipboyHandler->vf0(1);
    }
    pPipboyHandler = 0;
}
}   // namespace ns_MenuControls_UnregisterHandlers

// @f4 0x1412a8770  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int MenuControls_lambda_3cde0ce5_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1412a87a0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int MenuControls_lambda_3cde0ce5_helper_func_cdecl(BGSBaseAlias* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1412a87e0  game/ai/AIProcess.h:1380
namespace ns_MenuControls_lambda_ab67ec2a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MenuControls_lambda_ab67ec2a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_MenuControls_lambda_ab67ec2a_operator_call

// @f4 0x1412a8810  game/ai/AIProcess.h:1395
namespace ns_MenuControls_lambda_76a223c7_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MenuControls_lambda_76a223c7_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_MenuControls_lambda_76a223c7_operator_call

// @f4 0x1412a88e0  game/interface/MenuControls.cpp:531
// src: PC_PDB_2019 0x1412a88e0

struct PipboyBlockState {
    char pad00[0x20];
    uint8_t value;
    uint8_t hasValue;
    char pad22[2];
    BSSpinLock lock;
};

struct OptionalBool {
    uint8_t value;
    uint8_t hasValue;
};

struct BlockPipboyEventLambda {
    PipboyBlockState* state;
    bool MenuControls_lambda_33fbded8_operator_call() const;
};

bool BlockPipboyEventLambda::MenuControls_lambda_33fbded8_operator_call() const
{
    PipboyBlockState* st = state;
    OptionalBool blockPipboyEvent;
    OptionalBool* pEvent = &blockPipboyEvent;
    {
        BSAutoLock<BSSpinLock> lock(st->lock);
        pEvent->hasValue = 0;
        if (st->hasValue) {
            pEvent->value = st->value;
            pEvent->hasValue = 1;
        }
    }
    if (blockPipboyEvent.hasValue && blockPipboyEvent.value)
        return true;
    return false;
}

// @f4 0x1412a8970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuControls_lambda_ea821aea_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MenuControls_lambda_ea821aea_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuControls_lambda_ea821aea_operator_call

// @f4 0x1412a89f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuControls_lambda_619b2b47_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MenuControls_lambda_619b2b47_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuControls_lambda_619b2b47_operator_call

// @f4 0x1412a8a70  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MenuControls_lambda_0b8d429f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1412a8af0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuControls_lambda_dd88321a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool MenuControls_lambda_dd88321a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuControls_lambda_dd88321a_operator_call

// @f4 0x1412a8b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuControls_lambda_21809fd9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool MenuControls_lambda_21809fd9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuControls_lambda_21809fd9_operator_call

// @f4 0x1412a8c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_aa5a4952_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuControls_lambda_aa5a4952_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MenuControls_lambda_aa5a4952_operator_call

// @f4 0x1412a8c50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_aa5a4952_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuControls_lambda_aa5a4952_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MenuControls_lambda_aa5a4952_helper_func_cdecl

// @f4 0x1412a8cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_c85c8912_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MenuControls_lambda_c85c8912_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MenuControls_lambda_c85c8912_operator_call

// @f4 0x1412a8cf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_c85c8912_helper_func_cdecl {
// Hands the object to the global manager and reports success.
// src: reasoned name unknown; kept as the placeholder.

extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;   // the manager

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

bool MenuControls_lambda_c85c8912_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MenuControls_lambda_c85c8912_helper_func_cdecl

// @f4 0x1412a8d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_e22cfb0b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MenuControls_lambda_e22cfb0b_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MenuControls_lambda_e22cfb0b_operator_call

// @f4 0x1412a8d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_e22cfb0b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuControls_lambda_e22cfb0b_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MenuControls_lambda_e22cfb0b_helper_func_cdecl

// @f4 0x1412a8dd0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool MenuControls_lambda_22811c61_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1412a8df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_22811c61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool MenuControls_lambda_22811c61_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_MenuControls_lambda_22811c61_helper_func_cdecl

// @f4 0x1412a8e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuControls_lambda_85a8e658_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool MenuControls_lambda_85a8e658_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_MenuControls_lambda_85a8e658_operator_call

// @f4 0x1412a8e40  bsmain/BSQueuedResourceCollection.h:251
// Global object pointer and the forwarding call target (src: executable data/callee at the referenced addresses).
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
    void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* object, void* value);
}

// 26 bytes: forwards the supplied value to the global object's handler, then reports success.
bool MenuControls_lambda_85a8e658_helper_func_cdecl(void* value)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, value);
    return true;
}

// @f4 0x1412a8eb0  game/ai/AIProcess.h:1441
namespace ns_MenuControls_lambda_dd506b95_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int MenuControls_lambda_dd506b95_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MenuControls_lambda_dd506b95_operator_call

// @f4 0x1412a8ef0  game/ai/AIProcess.h:1453
namespace ns_MenuControls_lambda_c4883228_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int MenuControls_lambda_c4883228_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_MenuControls_lambda_c4883228_operator_call

// @f4 0x1412a8f30  game/ai/AIProcess.h:1441
namespace ns_MenuControls_lambda_9dd66571_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t MenuControls_lambda_9dd66571_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_MenuControls_lambda_9dd66571_operator_call

// @f4 0x1412a8fd0  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_CameraZoomHandler {
// DeleteAndClear_CameraZoomHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class CameraZoomHandler {
public:
    virtual ~CameraZoomHandler();
};

struct Object {
    CameraZoomHandler* object;  // 00

    void DeleteAndClear_CameraZoomHandler();
};

void Object::DeleteAndClear_CameraZoomHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_CameraZoomHandler

// @f4 0x1412a9000  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_ClickHandler {
// DeleteAndClear_ClickHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class ClickHandler {
public:
    virtual ~ClickHandler();
};

struct Object {
    ClickHandler* object;  // 00

    void DeleteAndClear_ClickHandler();
};

void Object::DeleteAndClear_ClickHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_ClickHandler

// @f4 0x1412a9030  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_DisconnectHandler {
// DeleteAndClear_DisconnectHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class DisconnectHandler {
public:
    virtual ~DisconnectHandler();
};

struct Object {
    DisconnectHandler* object;  // 00

    void DeleteAndClear_DisconnectHandler();
};

void Object::DeleteAndClear_DisconnectHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_DisconnectHandler

// @f4 0x1412a9060  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_GFxConvertHandler {
struct GFxConvertHandler
{
    virtual ~GFxConvertHandler();
};

struct Owner
{
    void DeleteAndClear_GFxConvertHandler();

    GFxConvertHandler* object; // 0x00
};

// Deletes the owned object and clears the pointer.
void Owner::DeleteAndClear_GFxConvertHandler()
{
    if (object)
    {
        delete object;
    }
    object = NULL;
}
}   // namespace ns_DeleteAndClear_GFxConvertHandler

// @f4 0x1412a9090  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_MenuOpenHandler {
// DeleteAndClear_MenuOpenHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class MenuOpenHandler {
public:
    virtual ~MenuOpenHandler();
};

struct Object {
    MenuOpenHandler* object;  // 00

    void DeleteAndClear_MenuOpenHandler();
};

void Object::DeleteAndClear_MenuOpenHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_MenuOpenHandler

// @f4 0x1412a90c0  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_PipboyHandler {
// DeleteAndClear_PipboyHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class PipboyHandler {
public:
    virtual ~PipboyHandler();
};

struct Object {
    PipboyHandler* object;  // 00

    void DeleteAndClear_PipboyHandler();
};

void Object::DeleteAndClear_PipboyHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_PipboyHandler

// @f4 0x1412a90f0  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_QuickSaveLoadHandler {
// DeleteAndClear_QuickSaveLoadHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class QuickSaveLoadHandler {
public:
    virtual ~QuickSaveLoadHandler();
};

struct Object {
    QuickSaveLoadHandler* object;  // 00

    void DeleteAndClear_QuickSaveLoadHandler();
};

void Object::DeleteAndClear_QuickSaveLoadHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_QuickSaveLoadHandler

// @f4 0x1412a9120  game/interface/MenuControls.cpp:716
namespace ns_DeleteAndClear_ScreenshotHandler {
// DeleteAndClear_ScreenshotHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class ScreenshotHandler {
public:
    virtual ~ScreenshotHandler();
};

struct Object {
    ScreenshotHandler* object;  // 00

    void DeleteAndClear_ScreenshotHandler();
};

void Object::DeleteAndClear_ScreenshotHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_ScreenshotHandler

// @f4 0x1412a9150  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSAppPausedEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1412a91a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSAppPausedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BGSAppPausedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSAppPausedEvent

// @f4 0x1412a91f0  bscore/bstarrayalg.h:197
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_BSInputEventUser(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::Find_BSInputEventUser(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}

// @f4 0x1412a9240  bscore/bstarrayalg.h:220
namespace ns_Find_BSInputEventUser_BSTArrayHeapAllocator_BSInputEventUser {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSInputEventUser_BSTArrayHeapAllocator_BSInputEventUser(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSInputEventUser_BSTArrayHeapAllocator_BSInputEventUser

// @f4 0x1412a9290  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BGSAppPausedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
void* BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BGSAppPausedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAppPausedEvent

// @f4 0x1412a92c0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAppPausedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
void* BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BGSAppPausedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAppPausedEvent

// @f4 0x1412a92f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSAppPausedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSAppPausedEvent>*, BSTEventSink<BGSAppPausedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSAppPausedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSAppPausedEvent* a, const BSTEventSinkBGSAppPausedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSAppPausedEventPtrArray& arArray, BSTEventSinkBGSAppPausedEvent*& arValue, BSTEventSinkBGSAppPausedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSAppPausedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSAppPausedEvent_ArrayEqualFunctor

// @f4 0x1412a9350  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSAppPausedEvent {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSAppPausedEventPtrArray& arArray, BSTEventSinkBGSAppPausedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSAppPausedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSAppPausedEvent

// @f4 0x1412a93b0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BGSAppPausedEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent;
Owner* BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_BGSAppPausedEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BGSAppPausedEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent)
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BGSAppPausedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BGSAppPausedEvent

// @f4 0x1412a9400  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_BlockPipboyOpeningEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_BlockPipboyOpeningEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x1412a9450  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_BlockPipboyOpeningEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent[];
Manager* BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(void* storage, void* source);
void BSTEventSource_BlockPipboyOpeningEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_BlockPipboyOpeningEvent(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = manager;
    }
    BSTEventSource_BlockPipboyOpeningEvent_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BlockPipboyOpeningEvent

// @f4 0x1412a94c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1412a94e0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSInputEventUser_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSInputEventUser_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412a9570  bscore/bstevent.h:126
namespace ns_BSTEventSource_BGSAppPausedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412A9570 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412A9570();
};

// Starts unlocked with empty lists.
LockedLists1412A9570::LockedLists1412A9570() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BGSAppPausedEvent_ctor

// @f4 0x1412a96c0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_ctor {

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(void* buffer, void* manager);
void BSTEventSource_BlockPipboyOpeningEvent_RegisterSink(void* source, BSTEventSink<BlockPipboyOpeningEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify(void* source, BSTValueRequestEvent<BlockPipboyOpeningEvent>* event);

template <>
BSTValueEventSink<BlockPipboyOpeningEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = holder;
    }
    BSTEventSource_BlockPipboyOpeningEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<BlockPipboyOpeningEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_ctor

// @f4 0x1412a9910  game/interface/MenuControls.cpp:413
namespace ns_PipboyHandler_ctor {
// PipboyHandler vtable.  src: RTTI (class key)
extern "C" char PipboyHandler_vftable[];
// Initialises the handler sub-object at +0x18.  src: reasoned name
extern "C" void BSTValueEventSink_BlockPipboyOpeningEvent_ctor(void* sub);

// Pipboy handler object.  src: RTTI
struct PipboyHandler {
    char** vtbl;        // +0
    uint8_t InputEventHandlingEnabled;     // +8
    char pad009[7];
    uint8_t bButtonHoldDebounce;    // +0x10
    uint8_t bPressRegistered;    // +0x11
    char pad012[6];
    char member18[1];   // +0x18
};

// Constructs a Pipboy handler.  src: reasoned name
PipboyHandler* PipboyHandler_ctor(PipboyHandler* self)
{
    self->InputEventHandlingEnabled = 1;
    self->bButtonHoldDebounce = 0;
    self->bPressRegistered = 0;
    self->vtbl = (char**)PipboyHandler_vftable;
    BSTValueEventSink_BlockPipboyOpeningEvent_ctor(self->member18);
    return self;
}
}   // namespace ns_PipboyHandler_ctor

// @f4 0x1412a9980  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSAppPausedEventPtrArray::BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1412a99c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_dtor {
struct BSInputEventUser;  // BSInputEventUser
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSInputEventUser_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSInputEventUserPtrArray::BSTArray_BSInputEventUser_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_dtor

// @f4 0x1412a9a70
namespace ns_BSTEventSource_BGSAppPausedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BGSAppPausedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BGSAppPausedEvent_dtor

// @f4 0x1412a9b70  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_dtor {
// BSTValueEventSink<BlockPipboyOpeningEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_BlockPipboyOpeningEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<BlockPipboyOpeningEvent> and of its base BSTEventSink<BlockPipboyOpeningEvent> (src: RTTI)
extern const void* const BSTValueEventSink_BlockPipboyOpeningEvent_vftable[];
extern const void* const BSTEventSink_BlockPipboyOpeningEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
// BSTEventSource<BlockPipboyOpeningEvent>::UnregisterSink
void BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<BlockPipboyOpeningEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_BlockPipboyOpeningEvent(BSTValueEventSink_BlockPipboyOpeningEvent* sink)
{
    sink->vtable = BSTValueEventSink_BlockPipboyOpeningEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent) {
        BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_BlockPipboyOpeningEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_dtor

// @f4 0x1412a9bc0
namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_dtor {
struct BSTGlobalEvent_EventSource_BGSAppPausedEvent_dtor_Object {
    void** vtable;
    uint8_t reserved[8];
    uint8_t member[1];
};

void BSTEventSource_BGSAppPausedEvent_dtor(void* member);

extern void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;

// Destructor: destroys the embedded member, resets the vtable and clears the global instance pointer.
void BSTGlobalEvent_EventSource_BGSAppPausedEvent_dtor(BSTGlobalEvent_EventSource_BGSAppPausedEvent_dtor_Object* object)
{
    BSTEventSource_BGSAppPausedEvent_dtor(object->member);
    object->vtable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_dtor

// @f4 0x1412a9c00
namespace ns_CameraZoomHandler_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct SharedHandler;

int BSInputEnableLayer_DecRef(SharedHandler* handler) throw();

// Receiver of input events.  src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    uint8_t pad08[0x10];
};

// Input user that shares a handler; the last release frees it.
class CameraZoomHandler : public BSInputEventUser
{
public:
    void CameraZoomHandler_dtor();

    SharedHandler* spInputLayer;  // 0x18
};

// Destructor: releases the shared handler.
void CameraZoomHandler::CameraZoomHandler_dtor()
{
    SharedHandler* held = spInputLayer;
    if (held && BSInputEnableLayer_DecRef(held) == 0)
        GameHeapFree(held);
    this->BSInputEventUser::~BSInputEventUser();
}
}   // namespace ns_CameraZoomHandler_dtor

// @f4 0x1412a9cc0
namespace ns_PipboyHandler_dtor {
// src: RTTI (??_7?$BSTEventSink@...@@6B@)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source);
};

void BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(void* source, void* sink) throw();

struct ValueEventSourceSingleton {
    void* pad00[2];
    char source[1];     // BSTEventSource<...> at +0x10
};

extern ValueEventSourceSingleton* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;

inline void UnregisterValueSink(BSTEventSink<BlockPipboyOpeningEvent>* sink) {
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent)
        BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent->source, sink);
}

// src: RTTI (??_7?$BSTValueEventSink@...@@6B@)
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    struct Optional {
        Event value;
        bool hasValue;
        ~Optional() throw() {
            if (hasValue)
                hasValue = false;
        }
    };

    virtual ~BSTValueEventSink() throw() { UnregisterValueSink(this); }
    virtual int ProcessEvent(const Event* event, void* source);

    Optional value;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser() throw() {}
    void* inputState;
};

class __declspec(novtable) PipboyOpeningUser_PipboyHandler_dtor : public BSInputEventUser {
public:
    ~PipboyOpeningUser_PipboyHandler_dtor() throw();
    void* pad10;
    BSTValueEventSink<BlockPipboyOpeningEvent> sink;    // 0x18
};

PipboyOpeningUser_PipboyHandler_dtor::~PipboyOpeningUser_PipboyHandler_dtor() throw() {
}
}   // namespace ns_PipboyHandler_dtor

// @f4 0x1412a9e10
namespace ns_BSTEventSink_BlockPipboyOpeningEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<BlockPipboyOpeningEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BlockPipboyOpeningEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BlockPipboyOpeningEvent>::BSTEventSink_BlockPipboyOpeningEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BlockPipboyOpeningEvent_scalar_deleting_dtor

// @f4 0x1412a9e60
namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_scalar_deleting_dtor {
extern const void* const BSTValueEventSink_BlockPipboyOpeningEvent_vftable[];
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
void BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(void* source, void* sink);
extern const void* const BSTEventSink_BlockPipboyOpeningEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTValueEventSink_BlockPipboyOpeningEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent) {
        BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 9;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = BSTEventSink_BlockPipboyOpeningEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_scalar_deleting_dtor

// @f4 0x1412a9ef0
namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BGSAppPausedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfBGSAppPausedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfBGSAppPausedEvent(void* object, uint32_t flags) {
    BSTEventSource_BGSAppPausedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_scalar_deleting_dtor

// @f4 0x1412a9f60
namespace ns_CameraZoomHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CameraZoomHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CameraZoomHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CameraZoomHandler_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CameraZoomHandler_scalar_deleting_dtor

// @f4 0x1412a9fc0
namespace ns_ClickHandler_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* ClickHandler_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::ClickHandler_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ClickHandler_scalar_deleting_dtor

// @f4 0x1412aa010
namespace ns_DisconnectHandler_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* DisconnectHandler_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::DisconnectHandler_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_DisconnectHandler_scalar_deleting_dtor

// @f4 0x1412aa060
namespace ns_GFxConvertHandler_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* GFxConvertHandler_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::GFxConvertHandler_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_GFxConvertHandler_scalar_deleting_dtor

// @f4 0x1412aa0b0
namespace ns_MenuOpenHandler_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* MenuOpenHandler_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::MenuOpenHandler_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MenuOpenHandler_scalar_deleting_dtor

// @f4 0x1412aa100
namespace ns_PipboyHandler_scalar_deleting_dtor {
struct PipboyHandler;
struct Object2;

struct PipboyHandler
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x1];
    unsigned char BlockPipboyOpening_EventDataStruct_OptionalValue_hasValue; // +0x21
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSInputEventUser_vftable[];
extern unsigned char BSTEventSink_BlockPipboyOpeningEvent_vftable[];
extern unsigned char BSTValueEventSink_BlockPipboyOpeningEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyHandler_scalar_deleting_dtor(PipboyHandler* apArg1, int apArg2)
{
    apArg1->m18 = BSTValueEventSink_BlockPipboyOpeningEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent != 0)
    {
        BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent->m10, &apArg1->m18);
    }
    if (apArg1->BlockPipboyOpening_EventDataStruct_OptionalValue_hasValue != 0)
    {
        apArg1->BlockPipboyOpening_EventDataStruct_OptionalValue_hasValue = 0;
    }
    apArg1->m18 = BSTEventSink_BlockPipboyOpeningEvent_vftable;
    apArg1->m0 = BSInputEventUser_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PipboyHandler_scalar_deleting_dtor

// @f4 0x1412aa1a0
namespace ns_QuickSaveLoadHandler_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* QuickSaveLoadHandler_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::QuickSaveLoadHandler_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_QuickSaveLoadHandler_scalar_deleting_dtor

// @f4 0x1412aa1f0
namespace ns_ScreenshotHandler_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* ScreenshotHandler_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::ScreenshotHandler_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ScreenshotHandler_scalar_deleting_dtor

// @f4 0x1412aa240  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_Add

// @f4 0x1412aa2a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_Add {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSInputEventUser* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSInputEventUserPtrArray::Add(BSInputEventUser* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSInputEventUser*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSInputEventUser**>(data)[index]) BSInputEventUser*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_Add

// @f4 0x1412aa300  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSAppPausedEvent {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSAppPausedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSAppPausedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSAppPausedEvent

// @f4 0x1412aa340  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_AddUninitialized {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSInputEventUserPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSInputEventUser*));
}
}   // namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1412aa380  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSAppPausedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1412aa3b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_Clear {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSInputEventUserPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_Clear

// @f4 0x1412aa3e0  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_CopyEventData {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Holder {
    uint64_t field_00;
    uint8_t first;
    uint8_t flag;
    uint8_t third;
    uint8_t field_0b;
    BSSpinLock lock;
};

struct Pair3 {
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Copies the holder's fields into the result under the holder's lock.
Pair3* BSTValueEventSink_BlockPipboyOpeningEvent_CopyEventData(Holder* holder, Pair3* result)
{
    AutoLock guard(&holder->lock);
    result->second = 0;
    if (holder->flag != 0) {
        uint8_t* p = &result->first;
        *p = holder->first;
        p[1] = 1;
    }
    result->third = holder->third;
    return result;
}
}   // namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_CopyEventData

// @f4 0x1412aa9b0  game/interface/MenuControls.cpp:318
namespace ns_DisconnectHandler_HandleEvent {
struct DisconnectHandler;
extern "C" void UI_UpdateControllerType(void* self);
extern "C" void UIUtils_UpdateGamepadDependentButtonCodes(uint8_t value);
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ControlMap;

extern "C" void DisconnectHandler_HandleEvent(DisconnectHandler* unused, uint8_t* apEvent)
{
    UI_UpdateControllerType(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    uint8_t value = apEvent[0x28];
    UIUtils_UpdateGamepadDependentButtonCodes(value);
    uint8_t* target = reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_ControlMap);
    target[0x141] = value;
    *reinterpret_cast<uint32_t*>(apEvent + 0x24) = 1;
}
}   // namespace ns_DisconnectHandler_HandleEvent

// @f4 0x1412aaf50  game/interface/MenuControls.cpp:141
namespace ns_GFxConvertHandler_HandleEvent_CharacterEvent {

namespace Scaleform {
namespace GFx {
class Event {};
class CharEvent : public Event {};
}
}

namespace InterfaceStrings {
const BSFixedString& QTopMenu();
}


class BSGFxEventBuffer {
public:
    Scaleform::GFx::CharEvent* GetCharEvent(unsigned long charCode, unsigned char flags);
};

class InputEvent {
public:
    void* vtable;
    uint32_t deviceType;
    uint32_t eventType;
    InputEvent* next;
    uint64_t pNext;
    uint32_t uiTimeCode;
    mutable uint32_t handled;
};

class CharacterEvent : public InputEvent {
public:
    unsigned int uiChar;
};

struct GFxConvertHandler {
    virtual void HandleEvent(const CharacterEvent* apEvent);
};

extern __declspec(thread) int32_t etMemContextS;
extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x1412aaf50
void GFxConvertHandler::HandleEvent(const CharacterEvent* apEvent) {
    AllocationContextScope scope;
    scope.Enter(0x42);
    Scaleform::GFx::CharEvent* charEvent = BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetCharEvent(apEvent->uiChar, 0);
    if (charEvent) {
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), charEvent);
    }
    apEvent->handled = 1;
    scope.Leave();
}
}   // namespace ns_GFxConvertHandler_HandleEvent_CharacterEvent

// @f4 0x1412aafe0  game/interface/MenuControls.cpp:173
namespace ns_GFxConvertHandler_HandleEvent_ThumbstickEvent {
// src: PC_PDB_2019 0x1412aafe0

class BSFixedString {
public:
    BSFixedString(char const* apText) throw();
    void* data;
};

namespace Scaleform {
    enum PadKeyCode { kPadKeyCode_LeftStick = 0xff1a };
    namespace GFx {
        class Event {};
        class GamePadAnalogEvent : public Event {};
    }
}

class BSGFxEventBuffer {
public:
    Scaleform::GFx::GamePadAnalogEvent* GetGamePadAnalogEvent(Scaleform::PadKeyCode aKey, float aX, float aY);
};

namespace InterfaceStrings {
    BSFixedString const& QTopMenu();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(BSFixedString const& aName, Scaleform::GFx::Event* apEvent);
};

enum DIRECTION_VAL {
    kDirection_None = 0,
    kDirection_Left = 1,
    kDirection_Right = 2
};

class ThumbstickEvent {
public:
    virtual ~ThumbstickEvent();
    virtual void HasIDCode() = 0;
    virtual BSFixedString* GetName() const = 0;
    unsigned char pad08[0x1c];
    mutable unsigned int handled;
    unsigned char pad28[8];
    unsigned int key;
    unsigned int pad34;
    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;
};


class GFxConvertHandler : public BSInputEventUser {
public:
    virtual void HandleEvent(ThumbstickEvent const* apEvent);
    void HandleDirectionalEvent(DIRECTION_VAL aDir, bool abFlag);
};

extern "C" {
    extern __declspec(thread) unsigned int etMemContextS;
    extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
    extern BSFixedString UserEvents_QLeftStick_LeftStickStr;
    extern unsigned int UserEvents_QLeftStick_local_static_guard;
    extern void atexit_UserEvents_QLeftStick_LeftStickStr();
    extern int atexit(void (*apFn)());
}

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

void GFxConvertHandler::HandleEvent(ThumbstickEvent const* apEvent)
{
    struct Saved { unsigned int v; } saved;
    saved.v = etMemContextS;
    etMemContextS = 0x42;

    float fx = apEvent->fXValue;
    float fy = apEvent->fYValue;
    unsigned int code = (apEvent->key == 0xb);
    Scaleform::GFx::GamePadAnalogEvent* analog =
        BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetGamePadAnalogEvent(Scaleform::PadKeyCode(code + 0xff1a),
                                             fx, fy);
    if (analog)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), analog);

    if ((UserEvents_QLeftStick_local_static_guard & 1) == 0)
    {
        UserEvents_QLeftStick_local_static_guard |= 1;
        new (&UserEvents_QLeftStick_LeftStickStr) BSFixedString("LeftStick");
        atexit(&atexit_UserEvents_QLeftStick_LeftStickStr);
    }

    if (apEvent->GetName()->data == UserEvents_QLeftStick_LeftStickStr.data)
    {
        HandleDirectionalEvent((apEvent->ePrevDir == DV_NONE || apEvent->eCurrDir != DV_NONE) ? kDirection_None : apEvent->ePrevDir, false);
        HandleDirectionalEvent((apEvent->ePrevDir != DV_NONE || apEvent->eCurrDir == DV_NONE) ? kDirection_None : apEvent->eCurrDir, true);
    }

    apEvent->handled = 1;
    etMemContextS = saved.v;
}
}   // namespace ns_GFxConvertHandler_HandleEvent_ThumbstickEvent

// @f4 0x1412ab8c0  game/interface/MenuControls.cpp:417
namespace ns_PipboyHandler_IsValidPipboyOpenEvent {
struct PipboyHandler;
extern const char str_Pipboy[];     // "Pipboy"
extern const char str_QuickStats[];     // "QuickStats"
extern unsigned __int64 UserEvents_QPipboy_PipboyStr; // PipboyStr.pData
extern unsigned UserEvents_QPipboy_local_static_guard;         // PipboyStr init guard
extern unsigned __int64 UserEvents_QQuickStats_QuickStatsStr; // QuickStatsStr.pData
extern unsigned UserEvents_QQuickStats_local_static_guard;         // QuickStatsStr init guard

extern "C" {
    // src: PDB 1.10.155 BSFixedString::BSFixedString
    void BSFixedString_ctor_char(unsigned __int64* str, const char* text);
    // Register a cleanup callback to run at process exit.
    int atexit_atonexit(void (*cleanup)());
    // src: PDB 1.10.155 dynamic atexit destructors
    void atexit_UserEvents_QPipboy_PipboyStr();
    void atexit_UserEvents_QQuickStats_QuickStatsStr();
    // src: PDB 1.10.155 UserEvents::QQuick* accessors
    unsigned __int64* UserEvents_QQuickInventory();
    unsigned __int64* UserEvents_QQuickData();
    unsigned __int64* UserEvents_QQuickMap();
    unsigned __int64* UserEvents_QQuickRadio();
}

// src: PDB 1.10.155 PipboyHandler::IsValidPipboyOpenEvent
bool IsValidPipboyOpenEvent(PipboyHandler* thisPtr, const unsigned __int64* arEventName)
{
    int guard = UserEvents_QPipboy_local_static_guard;
    if ((guard & 1) == 0)
    {
        UserEvents_QPipboy_local_static_guard = guard | 1;
        BSFixedString_ctor_char(&UserEvents_QPipboy_PipboyStr, str_Pipboy);
        atexit_atonexit(atexit_UserEvents_QPipboy_PipboyStr);
    }
    if (*arEventName != UserEvents_QPipboy_PipboyStr)
    {
        int guard2 = UserEvents_QQuickStats_local_static_guard;
        if ((guard2 & 1) == 0)
        {
            UserEvents_QQuickStats_local_static_guard = guard2 | 1;
            BSFixedString_ctor_char(&UserEvents_QQuickStats_QuickStatsStr, str_QuickStats);
            atexit_atonexit(atexit_UserEvents_QQuickStats_QuickStatsStr);
        }
        if (*arEventName != UserEvents_QQuickStats_QuickStatsStr)
        {
            if (*arEventName != *UserEvents_QQuickInventory())
            {
                if (*arEventName != *UserEvents_QQuickData())
                {
                    if (*arEventName != *UserEvents_QQuickMap())
                    {
                        if (*arEventName != *UserEvents_QQuickRadio())
                            return false;
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace ns_PipboyHandler_IsValidPipboyOpenEvent

// @f4 0x1412ab990  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSAppPausedEvent {
// BSTGlobalEvent::EventSource<BGSAppPausedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBGSAppPausedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
};

extern BSTGlobalEvent_EventSourceBGSAppPausedEvent* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBGSAppPausedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBGSAppPausedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent) {
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent->~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAppPausedEvent

// @f4 0x1412ab9c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAppPausedEvent {
// BSTGlobalEvent::EventSource<BGSAppPausedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBGSAppPausedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
};

extern BSTGlobalEvent_EventSourceBGSAppPausedEvent* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>
struct BSTGlobalEvent_EventSourceBGSAppPausedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBGSAppPausedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent) {
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent->~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAppPausedEvent

// @f4 0x1412ab9f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSAppPausedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBGSAppPausedEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412aba20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_MoveItems {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSInputEventUserPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSInputEventUser*));
}
}   // namespace ns_BSTArray_BSInputEventUser_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412aba50  bscore/bstevent.h:207
namespace ns_BSTEventSource_BGSAppPausedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BGSAppPausedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BGSAppPausedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSAppPausedEvent_Notify

// @f4 0x1412abd50  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_Notify

// @f4 0x1412ac050  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_OnEventReceived {
// BSTValueEventSink_BlockPipboyOpeningEvent_OnEventReceived: under the object's spin lock, copies an optional byte into the object's own and marks the object
// changed. The shared BSSpinLock (scoped lock and unlock after CommonLibF4's BSAutoLock); the object and the optional
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct OptionalByte
{
    OptionalByte& operator=(const OptionalByte& other)
    {
        if (&other != this)
        {
            if (other.hasValue)
            {
                if (hasValue)
                    value = other.value;
                else
                    Emplace(other.value);
            }
            else if (hasValue)
            {
                Reset();
            }
        }
        return *this;
    }

    void Emplace(uint8_t newValue)
    {
        value = newValue;
        hasValue = true;
    }

    void Reset() { hasValue = false; }

    uint8_t value;
    bool hasValue;
};

struct LockedSetting
{
    void BSTValueEventSink_BlockPipboyOpeningEvent_OnEventReceived(const OptionalByte& newValue);

    uint8_t unknown000[8];
    OptionalByte value;
    bool changed;
    uint8_t unknown00b[1];
    BSSpinLock lock;
};

void LockedSetting::BSTValueEventSink_BlockPipboyOpeningEvent_OnEventReceived(const OptionalByte& arRHS)
{
    AutoLock guard(lock);
    value = arRHS;
    changed = true;
}
}   // namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_OnEventReceived

// @f4 0x1412ac0f0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_ProcessEvent {
void BSTValueEventSink_BlockPipboyOpeningEvent_OnEventReceived();

int BSTValueEventSink_BlockPipboyOpeningEvent_ProcessEvent()
{
    BSTValueEventSink_BlockPipboyOpeningEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_BlockPipboyOpeningEvent_ProcessEvent

// @f4 0x1412ac100  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_BGSAppPausedEvent_ProcessEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent) {
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_ProcessEvent

// @f4 0x1412ac150  bsdevices/UserEventDefines.h:106
namespace ns_UserEvents_QCameraPath {
extern int UserEvents_QCameraPath_local_static_guard;
extern unsigned char UserEvents_QCameraPath_CameraPathStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QCameraPath_CameraPathStr();

void* UserEvents_QCameraPath()
{
    if ((UserEvents_QCameraPath_local_static_guard & 1) == 0)
    {
        UserEvents_QCameraPath_local_static_guard = UserEvents_QCameraPath_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QCameraPath_CameraPathStr, "CameraPath");
        atexit_atonexit(atexit_UserEvents_QCameraPath_CameraPathStr);
    }
    return UserEvents_QCameraPath_CameraPathStr;
}
}   // namespace ns_UserEvents_QCameraPath

// @f4 0x1412ac1d0  bsdevices/UserEventDefines.h:112
extern int UserEvents_QConsole_local_static_guard;
extern unsigned char UserEvents_QConsole_ConsoleStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QConsole_ConsoleStr();

void* UserEvents_QConsole()
{
    if ((UserEvents_QConsole_local_static_guard & 1) == 0)
    {
        UserEvents_QConsole_local_static_guard = UserEvents_QConsole_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QConsole_ConsoleStr, "Console");
        atexit_atonexit(atexit_UserEvents_QConsole_ConsoleStr);
    }
    return UserEvents_QConsole_ConsoleStr;
}

// @f4 0x1412ac230  bsdevices/UserEventDefines.h:115
namespace ns_UserEvents_QConsoleToggles {
extern int UserEvents_QConsoleToggles_local_static_guard;
extern unsigned char UserEvents_QConsoleToggles_ConsoleTogglesStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QConsoleToggles_ConsoleTogglesStr();

void* UserEvents_QConsoleToggles()
{
    if ((UserEvents_QConsoleToggles_local_static_guard & 1) == 0)
    {
        UserEvents_QConsoleToggles_local_static_guard = UserEvents_QConsoleToggles_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QConsoleToggles_ConsoleTogglesStr, "ConsoleToggles");
        atexit_atonexit(atexit_UserEvents_QConsoleToggles_ConsoleTogglesStr);
    }
    return UserEvents_QConsoleToggles_ConsoleTogglesStr;
}
}   // namespace ns_UserEvents_QConsoleToggles

// @f4 0x1412ac300  bsdevices/UserEventDefines.h:126
namespace ns_UserEvents_QLand {
extern int UserEvents_QLand_local_static_guard;
extern unsigned char UserEvents_QLand_LandStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QLand_LandStr();

void* UserEvents_QLand()
{
    if ((UserEvents_QLand_local_static_guard & 1) == 0)
    {
        UserEvents_QLand_local_static_guard = UserEvents_QLand_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QLand_LandStr, "Land");
        atexit_atonexit(atexit_UserEvents_QLand_LandStr);
    }
    return UserEvents_QLand_LandStr;
}
}   // namespace ns_UserEvents_QLand

// @f4 0x1412ac370  bsdevices/UserEventDefines.h:146
namespace ns_UserEvents_QPageDown {
extern int UserEvents_QPageDown_local_static_guard;
extern unsigned char UserEvents_QPageDown_PageDownStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPageDown_PageDownStr();

void* UserEvents_QPageDown()
{
    if ((UserEvents_QPageDown_local_static_guard & 1) == 0)
    {
        UserEvents_QPageDown_local_static_guard = UserEvents_QPageDown_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPageDown_PageDownStr, "PageDown");
        atexit_atonexit(atexit_UserEvents_QPageDown_PageDownStr);
    }
    return UserEvents_QPageDown_PageDownStr;
}
}   // namespace ns_UserEvents_QPageDown

// @f4 0x1412ac3d0  bsdevices/UserEventDefines.h:147
namespace ns_UserEvents_QPageUp {
extern int UserEvents_QPageUp_local_static_guard;
extern unsigned char UserEvents_QPageUp_PageUpStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPageUp_PageUpStr();

void* UserEvents_QPageUp()
{
    if ((UserEvents_QPageUp_local_static_guard & 1) == 0)
    {
        UserEvents_QPageUp_local_static_guard = UserEvents_QPageUp_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPageUp_PageUpStr, "PageUp");
        atexit_atonexit(atexit_UserEvents_QPageUp_PageUpStr);
    }
    return UserEvents_QPageUp_PageUpStr;
}
}   // namespace ns_UserEvents_QPageUp

// @f4 0x1412ac430  bsdevices/UserEventDefines.h:148
namespace ns_UserEvents_QPause {
extern int UserEvents_QPause_local_static_guard;
extern unsigned char UserEvents_QPause_PauseStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPause_PauseStr();

void* UserEvents_QPause()
{
    if ((UserEvents_QPause_local_static_guard & 1) == 0)
    {
        UserEvents_QPause_local_static_guard = UserEvents_QPause_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPause_PauseStr, "Pause");
        atexit_atonexit(atexit_UserEvents_QPause_PauseStr);
    }
    return UserEvents_QPause_PauseStr;
}
}   // namespace ns_UserEvents_QPause

// @f4 0x1412ac4a0  bsdevices/UserEventDefines.h:183
namespace ns_UserEvents_QQuickload {
extern int UserEvents_QQuickload_local_static_guard;
extern unsigned char UserEvents_QQuickload_QuickloadStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickload_QuickloadStr();

void* UserEvents_QQuickload()
{
    if ((UserEvents_QQuickload_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickload_local_static_guard = UserEvents_QQuickload_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickload_QuickloadStr, "Quickload");
        atexit_atonexit(atexit_UserEvents_QQuickload_QuickloadStr);
    }
    return UserEvents_QQuickload_QuickloadStr;
}
}   // namespace ns_UserEvents_QQuickload

// @f4 0x1412ac500  bsdevices/UserEventDefines.h:186
namespace ns_UserEvents_QQuicksave {
extern int UserEvents_QQuicksave_local_static_guard;
extern unsigned char UserEvents_QQuicksave_QuicksaveStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuicksave_QuicksaveStr();

void* UserEvents_QQuicksave()
{
    if ((UserEvents_QQuicksave_local_static_guard & 1) == 0)
    {
        UserEvents_QQuicksave_local_static_guard = UserEvents_QQuicksave_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuicksave_QuicksaveStr, "Quicksave");
        atexit_atonexit(atexit_UserEvents_QQuicksave_QuicksaveStr);
    }
    return UserEvents_QQuicksave_QuicksaveStr;
}
}   // namespace ns_UserEvents_QQuicksave

// @f4 0x1412ac560  bsdevices/UserEventDefines.h:198
extern int UserEvents_QScreenshot_local_static_guard;
extern unsigned char UserEvents_QScreenshot_ScreenshotStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QScreenshot_ScreenshotStr();

void* UserEvents_QScreenshot()
{
    if ((UserEvents_QScreenshot_local_static_guard & 1) == 0)
    {
        UserEvents_QScreenshot_local_static_guard = UserEvents_QScreenshot_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QScreenshot_ScreenshotStr, "Screenshot");
        atexit_atonexit(atexit_UserEvents_QScreenshot_ScreenshotStr);
    }
    return UserEvents_QScreenshot_ScreenshotStr;
}

// @f4 0x1412ac5d0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BlockPipboyOpeningEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BlockPipboyOpeningEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_BlockPipboyOpeningEvent_RegisterSink

// @f4 0x1412ac780  bscore/BSTArray.inl:1146
void BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1412ac7e0  bscore/BSTArray.inl:1146
void BSTArray_BSInputEventUser_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1412ac850  game/interface/MenuControls.cpp:386
namespace ns_CameraZoomHandler_ShouldHandleEvent {
struct CameraZoomHandler;
struct InputEvent;
struct Object2;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
};

struct Object2
{
    void* m0; // +0x0
};

extern int UserEvents_QZoomIn_local_static_guard;
extern int UserEvents_QZoomOut_local_static_guard;
extern void* UserEvents_QZoomIn_ZoomInStr;
extern void* UserEvents_QZoomOut_ZoomOutStr;
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QZoomIn_ZoomInStr();
void atexit_UserEvents_QZoomOut_ZoomOutStr();

bool CameraZoomHandler_ShouldHandleEvent(CameraZoomHandler* apArg1, InputEvent* apEvent)
{
    if ((UserEvents_QZoomIn_local_static_guard & 1) == 0)
    {
        UserEvents_QZoomIn_local_static_guard = UserEvents_QZoomIn_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QZoomIn_ZoomInStr, "ZoomIn");
        atexit_atonexit(atexit_UserEvents_QZoomIn_ZoomInStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 != UserEvents_QZoomIn_ZoomInStr)
    {
        if ((UserEvents_QZoomOut_local_static_guard & 1) == 0)
        {
            UserEvents_QZoomOut_local_static_guard = UserEvents_QZoomOut_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QZoomOut_ZoomOutStr, "ZoomOut");
            atexit_atonexit(atexit_UserEvents_QZoomOut_ZoomOutStr);
        }
        Object2* result6 = apEvent->QUserEvent();
        if (result6->m0 != UserEvents_QZoomOut_ZoomOutStr)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CameraZoomHandler_ShouldHandleEvent

// @f4 0x1412ac900  game/interface/MenuControls.cpp:348
namespace ns_ClickHandler_ShouldHandleEvent {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
extern char atexit_UserEvents_QClick_ClickStr[];
extern char* UserEvents_QClick_ClickStr;
extern uint32_t UserEvents_QClick_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ClickHandler_ShouldHandleEvent(char* self, char* apEvent)
{
    uint32_t value1 = UserEvents_QClick_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QClick_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QClick_ClickStr, "Click");
        atexit_atonexit(atexit_UserEvents_QClick_ClickStr);
    }
    char* value6 = *reinterpret_cast<char**>(apEvent);
    char* result7 = (*reinterpret_cast<char* (***)(char*)>(apEvent))[2](apEvent);
    char* value8 = UserEvents_QClick_ClickStr;
    char* value9 = *reinterpret_cast<char**>(result7);
    bool value10 = value9 == value8;
    return value10;
}
}   // namespace ns_ClickHandler_ShouldHandleEvent

// @f4 0x1412ac960  game/interface/MenuControls.cpp:313
namespace ns_DisconnectHandler_ShouldHandleEvent {

struct DisconnectHandler
{
    bool DisconnectHandler_ShouldHandleEvent(const InputEvent* other) const;
};

// Whether the other object is in state 5.
bool DisconnectHandler::DisconnectHandler_ShouldHandleEvent(const InputEvent* apEvent) const
{
    return apEvent->eEventType == IET_DEVICE_CONNECT;
}
}   // namespace ns_DisconnectHandler_ShouldHandleEvent

// @f4 0x1412ac970  game/interface/MenuControls.cpp:135
namespace ns_GFxConvertHandler_ShouldHandleEvent {
struct Arg1;
struct Type;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Type
{
	char pad00[0x140];
	unsigned char u140;
};

extern Type* BSTSingletonSDMBase_pinstanceS_ControlMap;

unsigned char GFxConvertHandler_ShouldHandleEvent(void*, Arg1* apEvent)
{
	unsigned int u102 = apEvent->u10;
	Type* v1 = BSTSingletonSDMBase_pinstanceS_ControlMap;
	if (u102 != 3 || BSTSingletonSDMBase_pinstanceS_ControlMap->u140 <= 0)
	{
	if ((u102 & 0xfffffffb))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_GFxConvertHandler_ShouldHandleEvent

// @f4 0x1412ac9a0  game/interface/MenuControls.cpp:555
namespace ns_MenuOpenHandler_ShouldHandleEvent {
struct MenuOpenHandler;
struct InputEvent;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

extern int UserEvents_QCameraPath_local_static_guard;
extern int UserEvents_QPause_local_static_guard;
extern void* UserEvents_QCameraPath_CameraPathStr;
extern void* UserEvents_QPause_PauseStr;
Object5* UserEvents_QVATS(void*);
Object3* UserEvents_QConsole(void*);
Object4* UserEvents_QConsoleToggles(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QCameraPath_CameraPathStr();
void atexit_UserEvents_QPause_PauseStr();

bool MenuOpenHandler_ShouldHandleEvent(MenuOpenHandler* apArg1, InputEvent* apEvent)
{
    if ((UserEvents_QCameraPath_local_static_guard & 1) == 0)
    {
        UserEvents_QCameraPath_local_static_guard = UserEvents_QCameraPath_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QCameraPath_CameraPathStr, "CameraPath");
        atexit_atonexit(atexit_UserEvents_QCameraPath_CameraPathStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 != UserEvents_QCameraPath_CameraPathStr)
    {
        if ((UserEvents_QPause_local_static_guard & 1) == 0)
        {
            UserEvents_QPause_local_static_guard = UserEvents_QPause_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QPause_PauseStr, "Pause");
            atexit_atonexit(atexit_UserEvents_QPause_PauseStr);
        }
        Object2* result6 = apEvent->QUserEvent();
        if (result6->m0 != UserEvents_QPause_PauseStr)
        {
            Object3* result7 = UserEvents_QConsole(UserEvents_QPause_PauseStr);
            Object2* result8 = apEvent->QUserEvent();
            Object5* value14 = (Object5*)result7;
            if (result8->m0 != result7->m0)
            {
                Object4* result9 = UserEvents_QConsoleToggles(result7->m0);
                Object2* result10 = apEvent->QUserEvent();
                Object5* value13 = (Object5*)result9;
                if (result10->m0 != result9->m0)
                {
                    Object5* result11 = UserEvents_QVATS(result9->m0);
                    Object2* result12 = apEvent->QUserEvent();
                    if (result12->m0 != result11->m0)
                    {
                        return false;
                    }
                    value13 = result11;
                }
                value14 = value13;
            }
        }
    }
    return true;
}
}   // namespace ns_MenuOpenHandler_ShouldHandleEvent

// @f4 0x1412acab0  game/interface/MenuControls.cpp:424
namespace ns_PipboyHandler_ShouldHandleEvent {
struct InputEvent {
    virtual void s0();
    virtual void s1();
    virtual __int64 s2();
};

extern unsigned char BSTSingletonSDMBase_pinstanceS_PlayerCamera[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_PipboyManager[];
extern unsigned char pPlayer_2[];
bool PipboyManager_QPipboyActive(__int64);
unsigned char PlayerCamera_QCameraEquals(__int64, int);
unsigned char PipboyHandler_IsValidPipboyOpenEvent(__int64, __int64);
bool UI_GetMenuOpen_BSFixedString(__int64, __int64);
__int64 InterfaceStrings_QVATSMenu();

bool PipboyHandler_ShouldHandleEvent(__int64 self, __int64 apEvent)
{
    struct { __int64 rz_v; } v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned char v1009;
    unsigned int v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned char v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1021;
    __int64 v1030;
    __int64 v1031;
    unsigned char validPipboyOpenEvent;
    __int64 v1045;
    unsigned char pipboyActive;
    __int64 v1059;
    __int64 vATSMenu;
    __int64 v1073;
    __int64 v1074;
    unsigned char bSFixedString;
    __int64 v1088;
    __int64 v1089;
    unsigned int v1090;
    unsigned char cameraEquals;
    unsigned char v1104;
    unsigned char v1106;
    unsigned int t4;
    v1002.rz_v = (__int64)((__int64)(*(__int64*)pPlayer_2));
    v1003 = (__int64)((__int64)(apEvent));
    v1004 = (__int64)((__int64)(self));
    if (v1002.rz_v != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)(v1002.rz_v) + 304));
        v1006 = (unsigned int)(v1005 >> (unsigned char)17);
        v1007 = (unsigned int)(v1006 & (unsigned int)15);
        v1008 = (unsigned int)(v1007 - (unsigned int)1);
        if (v1008 <= (unsigned int)1) {
            v1009 = (unsigned char)((unsigned char)1);
            goto LocalL;
        }
    }
    v1009 = (unsigned char)((unsigned char)0);
    LocalL:;
    if (v1002.rz_v != (__int64)0) {
        v1010 = (unsigned int)(*(int*)((char*)(v1002.rz_v) + 308));
        v1011 = (unsigned int)(v1010 >> (unsigned char)14);
        v1012 = (unsigned int)(v1011 & (unsigned int)15);
        v1013 = (unsigned int)(v1012 - (unsigned int)6);
        t4 = (unsigned int)(v1013 & (unsigned int)(-3));
        if (t4 == (unsigned int)0) {
            v1014 = (unsigned char)((unsigned char)1);
            goto LCopy;
        }
    }
    v1014 = (unsigned char)((unsigned char)0);
    LCopy:;
    if (v1009 == (unsigned char)0) {
        if (v1014 == (unsigned char)0) {
            v1015 = (__int64)(*(__int64*)((char*)(v1003)));
            v1016 = (__int64)(v1003);
            v1021 = (__int64)((InputEvent*)(v1016))->s2();
            v1030 = (__int64)(v1004);
            v1031 = (__int64)(v1021);
            validPipboyOpenEvent = (unsigned char)PipboyHandler_IsValidPipboyOpenEvent((__int64)(v1030), (__int64)(v1031));
            if (validPipboyOpenEvent != (unsigned char)0) {
                v1045 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_PipboyManager));
                if ((unsigned char)*(unsigned char*)((char*)(v1045) + 454) == (unsigned char)0) {
                    if ((unsigned char)*(unsigned char*)((char*)(v1045) + 455) == (unsigned char)0) {
                        if ((int)*(int*)((char*)(v1045) + 424) == (int)0) {
                            pipboyActive = (unsigned char)PipboyManager_QPipboyActive((__int64)(v1045));
                            if (pipboyActive == (unsigned char)0) {
                                v1059 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer));
                                vATSMenu = (__int64)InterfaceStrings_QVATSMenu();
                                v1073 = (__int64)(v1059);
                                v1074 = (__int64)(vATSMenu);
                                bSFixedString = (unsigned char)UI_GetMenuOpen_BSFixedString((__int64)(v1073), (__int64)(v1074));
                                if (bSFixedString == (unsigned char)0) {
                                    v1088 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer));
                                    if ((unsigned int)*(int*)((char*)(v1088) + 480) <= (unsigned int)0) {
                                        v1089 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_PlayerCamera));
                                        v1090 = (unsigned int)((int)12);
                                        cameraEquals = (unsigned char)PlayerCamera_QCameraEquals((__int64)(v1089), (int)((int)(v1090)));
                                        if (cameraEquals == (unsigned char)0) {
                                            v1104 = (unsigned char)((unsigned char)1);
                                            return ((unsigned char)(v1104)) != 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v1106 = (unsigned char)((unsigned char)0);
    return ((unsigned char)(v1106)) != 0;
}
}   // namespace ns_PipboyHandler_ShouldHandleEvent

// @f4 0x1412acbb0  game/interface/MenuControls.cpp:664
namespace ns_QuickSaveLoadHandler_ShouldHandleEvent {
struct QuickSaveLoadHandler;
struct Object;
struct InputEvent;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x1e0];
    unsigned int m1e0; // +0x1e0
};

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object3* QUserEvent();
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

extern Object* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern int UserEvents_QQuicksave_local_static_guard;
extern void* UserEvents_QQuicksave_QuicksaveStr;
Object4* UserEvents_QQuickload(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QQuicksave_QuicksaveStr();

bool QuickSaveLoadHandler_ShouldHandleEvent(QuickSaveLoadHandler* apArg1, InputEvent* apEvent)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->m1e0 <= 0)
    {
        if ((UserEvents_QQuicksave_local_static_guard & 1) == 0)
        {
            UserEvents_QQuicksave_local_static_guard = UserEvents_QQuicksave_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QQuicksave_QuicksaveStr, "Quicksave");
            atexit_atonexit(atexit_UserEvents_QQuicksave_QuicksaveStr);
        }
        Object3* result3 = apEvent->QUserEvent();
        if (result3->m0 != UserEvents_QQuicksave_QuicksaveStr)
        {
            Object4* result4 = UserEvents_QQuickload(UserEvents_QQuicksave_QuicksaveStr);
            Object3* result5 = apEvent->QUserEvent();
            if (result5->m0 != result4->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_QuickSaveLoadHandler_ShouldHandleEvent

// @f4 0x1412acc50  game/interface/MenuControls.cpp:640
namespace ns_ScreenshotHandler_ShouldHandleEvent {
struct ScreenshotHandler;
struct InputEvent;
struct Object2;
struct BSGameStreamUtility;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
};

struct Object2
{
    void* m0; // +0x0
};

struct BSGameStreamUtility
{
    virtual void vf0();
    virtual void IsChunkInstalled();
    virtual void doInitialize();
    virtual void doDestroy();
    virtual void doGetInstallProgress();
    virtual unsigned char doGetAllGameDataAvailable();
};

extern int UserEvents_QScreenshot_local_static_guard;
extern void* UserEvents_QScreenshot_ScreenshotStr;
void* BSFixedString_ctor_char(void*, const char*);
BSGameStreamUtility* BSGameStreamUtility_QInstance(void*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QScreenshot_ScreenshotStr();

bool ScreenshotHandler_ShouldHandleEvent(ScreenshotHandler* apArg1, InputEvent* apEvent)
{
    if ((UserEvents_QScreenshot_local_static_guard & 1) == 0)
    {
        UserEvents_QScreenshot_local_static_guard = UserEvents_QScreenshot_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QScreenshot_ScreenshotStr, "Screenshot");
        atexit_atonexit(atexit_UserEvents_QScreenshot_ScreenshotStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 == UserEvents_QScreenshot_ScreenshotStr)
    {
        BSGameStreamUtility* result4 = BSGameStreamUtility_QInstance(UserEvents_QScreenshot_ScreenshotStr);
        unsigned char result5 = result4->doGetAllGameDataAvailable();
        if (result5 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_ScreenshotHandler_ShouldHandleEvent

// @f4 0x1412accd0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_BSTEventSink_BlockPipboyOpeningEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTEventSink_BlockPipboyOpeningEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BlockPipboyOpeningEvent_UnregisterSink

// @f4 0x142ace410  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuControls {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuControls();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuControls() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuControls);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuControls

// @f4 0x142ace440  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MenuControls()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ace450  bscore/bstsingleton.h:138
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

// @f4 0x142ace4a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuControls {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuControls();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuControls

// @f4 0x142ace4b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuControls();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuControls);
}

// @f4 0x142ace4c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls

// @f4 0x142ace4d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls

// @f4 0x142ace4e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls

// @f4 0x142ace4f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls

// @f4 0x142ace500  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MenuControls {
extern float DEG_1_MenuControls;
extern float real_41700000;
extern float DEG_15_MenuControls;

void init_DEG_15_MenuControls()
{
	DEG_15_MenuControls = real_41700000 * DEG_1_MenuControls;
}
}   // namespace ns_init_DEG_15_MenuControls

// @f4 0x142ace520  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MenuControls {
extern float DEG_TO_RAD_MenuControls;
extern float DEG_1_MenuControls;

void init_DEG_1_MenuControls()
{
    DEG_1_MenuControls = DEG_TO_RAD_MenuControls;
}
}   // namespace ns_init_DEG_1_MenuControls

// @f4 0x142ace540  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MenuControls[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MenuControls()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MenuControls, 0);
}

// @f4 0x142ace550  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_MenuControls;
extern float fBS2HkScaleSC_MenuControls;

float init_bhkConvert_fBS2HkScaleSC_MenuControls()
{
    fBS2HkScaleSC_MenuControls = 1.0f / fHk2BSScaleSC_MenuControls;
    return 1.0f / fHk2BSScaleSC_MenuControls;
}

// @f4 0x142ace6c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MenuControls {
extern float DEG_15_MenuControls;
extern float fMaxAngleToConsiderForwardC_MenuControls;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MenuControls()
{
    fMaxAngleToConsiderForwardC_MenuControls = DEG_15_MenuControls;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MenuControls

// @f4 0x142ace6e0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuControls {
extern float DEG_15_MenuControls;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuControls;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuControls()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuControls = DEG_15_MenuControls;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuControls

// @f4 0x142ace7e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MenuControls {
extern float DEG_1_MenuControls;
extern float fSmallAngleS_MenuControls;

void init_Movement_Constants_fSmallAngleS_MenuControls()
{
    fSmallAngleS_MenuControls = DEG_1_MenuControls;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MenuControls

// @f4 0x142ace800  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MenuControls {
extern float DEG_1_MenuControls;
extern float fSmallAngleSpeedS_MenuControls;

void init_Movement_Constants_fSmallAngleSpeedS_MenuControls()
{
    fSmallAngleSpeedS_MenuControls = DEG_1_MenuControls;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MenuControls

// @f4 0x142ace820  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MenuControls {
extern float fBS2HkScaleSC_MenuControls;
extern float vBS2HkScaleSC_MenuControls;
extern float vBS2HkScaleSC_m128_f32_1_MenuControls;
extern float vBS2HkScaleSC_m128_f32_2_MenuControls;

void init_bhkConvert_vBS2HkScaleSC_MenuControls()
{
	vBS2HkScaleSC_MenuControls = fBS2HkScaleSC_MenuControls;
	vBS2HkScaleSC_m128_f32_1_MenuControls = fBS2HkScaleSC_MenuControls;
	vBS2HkScaleSC_m128_f32_2_MenuControls = fBS2HkScaleSC_MenuControls;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MenuControls

// @f4 0x142ace850  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MenuControls {
extern float fHk2BSScaleSC_MenuControls;
extern float vHk2BSScaleSC_MenuControls;
extern float vHk2BSScaleSC_m128_f32_1_MenuControls;
extern float vHk2BSScaleSC_m128_f32_2_MenuControls;

void init_bhkConvert_vHk2BSScaleSC_MenuControls()
{
	vHk2BSScaleSC_MenuControls = fHk2BSScaleSC_MenuControls;
	vHk2BSScaleSC_m128_f32_1_MenuControls = fHk2BSScaleSC_MenuControls;
	vHk2BSScaleSC_m128_f32_2_MenuControls = fHk2BSScaleSC_MenuControls;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MenuControls

// @f4 0x142bf4f20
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

// @f4 0x142bf4f80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuControls()
{
}

// @f4 0x142bf4f90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuControls

// @f4 0x142bf4fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuControls

// @f4 0x142bf4fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuControls

// @f4 0x142bf4fc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuControls

// @f4 0x142bf4fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuControls

// @f4 0x142bf4fe0
namespace ns_atexit_UserEvents_QCameraPath_CameraPathStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QCameraPath_CameraPathStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QCameraPath_CameraPathStr() { BSFixedString_dtor(&UserEvents_QCameraPath_CameraPathStr); }
}   // namespace ns_atexit_UserEvents_QCameraPath_CameraPathStr

// @f4 0x142bf4ff0
namespace ns_atexit_UserEvents_QConsole_ConsoleStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QConsole_ConsoleStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QConsole_ConsoleStr() { BSFixedString_dtor(&UserEvents_QConsole_ConsoleStr); }
}   // namespace ns_atexit_UserEvents_QConsole_ConsoleStr

// @f4 0x142bf5000
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QConsoleToggles_ConsoleTogglesStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QConsoleToggles_ConsoleTogglesStr() { BSFixedString_dtor(&UserEvents_QConsoleToggles_ConsoleTogglesStr); }

// @f4 0x142bf5010
namespace ns_atexit_UserEvents_QLand_LandStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QLand_LandStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QLand_LandStr() { BSFixedString_dtor(&UserEvents_QLand_LandStr); }
}   // namespace ns_atexit_UserEvents_QLand_LandStr

// @f4 0x142bf5020
namespace ns_atexit_UserEvents_QPageDown_PageDownStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPageDown_PageDownStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPageDown_PageDownStr() { BSFixedString_dtor(&UserEvents_QPageDown_PageDownStr); }
}   // namespace ns_atexit_UserEvents_QPageDown_PageDownStr

// @f4 0x142bf5030
namespace ns_atexit_UserEvents_QPageUp_PageUpStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPageUp_PageUpStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPageUp_PageUpStr() { BSFixedString_dtor(&UserEvents_QPageUp_PageUpStr); }
}   // namespace ns_atexit_UserEvents_QPageUp_PageUpStr

// @f4 0x142bf5040
namespace ns_atexit_UserEvents_QPause_PauseStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPause_PauseStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPause_PauseStr() { BSFixedString_dtor(&UserEvents_QPause_PauseStr); }
}   // namespace ns_atexit_UserEvents_QPause_PauseStr

// @f4 0x142bf5050
namespace ns_atexit_UserEvents_QQuickload_QuickloadStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickload_QuickloadStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickload_QuickloadStr() { BSFixedString_dtor(&UserEvents_QQuickload_QuickloadStr); }
}   // namespace ns_atexit_UserEvents_QQuickload_QuickloadStr

// @f4 0x142bf5060
namespace ns_atexit_UserEvents_QQuicksave_QuicksaveStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuicksave_QuicksaveStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuicksave_QuicksaveStr() { BSFixedString_dtor(&UserEvents_QQuicksave_QuicksaveStr); }
}   // namespace ns_atexit_UserEvents_QQuicksave_QuicksaveStr

// @f4 0x142bf5070
namespace ns_atexit_UserEvents_QScreenshot_ScreenshotStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QScreenshot_ScreenshotStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QScreenshot_ScreenshotStr() { BSFixedString_dtor(&UserEvents_QScreenshot_ScreenshotStr); }
}   // namespace ns_atexit_UserEvents_QScreenshot_ScreenshotStr

// @f4 0x142bf5080
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char blockPipboy;
void BSFixedString_dtor(void *object);

void atexit_lambda_d145360e_operator_blockPipboy() { BSFixedString_dtor(&blockPipboy); }
