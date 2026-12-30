// Functions of game/interface/menus/BookMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include <stdlib.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AllocatorStub.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTSingletonImplicit.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSAnimationGraphEvent.h"
#include "TESObjectREFR.h"
#include "types/NiNode.h"
#include "types/BSGeometry.h"
#include "types/BSInputDeviceManager.h"
#include "types/GameMenuBase.h"
#include "shared/NiQuaternion.h"
#include "types/BookMenu.h"
#include "enums/INTERFACE_LIGHT_SCHEME.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x141257680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BookMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BookMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BookMenu_lambda_3917b636_operator_call

// @f4 0x1412576d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BookMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BookMenu_lambda_4b841932_operator_call

// @f4 0x141257890  game/interface/menus/BookMenu.cpp:306
namespace ns_BookMenu_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

// src: modding community, the mutable string stores 16-bit length and capacity.
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;


};

// src: modding community, the interface uses Scaleform values for movie objects.
namespace Scaleform {
namespace GFx {
struct Value {
    ~Value();

    void* objectInterface;
    uint32_t type;
    uint64_t value;
};

struct Movie;
}
}

void BSScaleformExternalTexture_dtor(Scaleform::GFx::Value*);
inline Scaleform::GFx::Value::~Value() {
    BSScaleformExternalTexture_dtor(this);
}

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

// src: reasoned name, holds the values exposed to the book movie.
struct BookPageArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        Scaleform::GFx::Value* page = static_cast<Scaleform::GFx::Value*>(data);
        if (page) {
            uint32_t count = size;
            if (count) {
                size_t remaining = count;
                do {
                    page->~Value();
                    ++page;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
    }

    void Destroy() {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: RTTI and modding community.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct NiPointer {
    NiRefObject* object;

    void Reset() {
        NiRefObject* previous = object;
        if (previous) {
            object = nullptr;
            if (AtomicDecrement(&previous->refCount) == 0) {
                previous->DeleteThis();
            }
        }
    }

    void Release() {
        NiRefObject* previous = object;
        if (previous && AtomicDecrement(&previous->refCount) == 0) {
            previous->DeleteThis();
        }
    }
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct MenuVTable;

// src: RTTI.
class SWFToCodeFunctionHandler {
public:
    const MenuVTable* menuVTable;

    uint32_t refCount;
};

class BSInputEventUser {
public:
    const MenuVTable* inputVTable;
    bool inputEnabled;
    uint32_t inputContextState;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    struct MenuObject {
        void* objectInterface;
        uint32_t type;
        uint64_t value;
        void* displayObject;
    };

    MenuObject menuObject;
    Scaleform::GFx::Movie* movie;
    const char* customRendererName;
    const char* menuName;
    uint32_t menuFlags;
    uint32_t advancesWithoutRender;
    uint32_t depthPriority;
    uint32_t inputContext;
    void* menuViewport;
};

class GameMenuBase;
void GameMenuBase_dtor(GameMenuBase*);

class ButtonHintBar;
class GameMenuBase : public IMenu {
protected:

    BSTArrayHeapAllocator shaderTargetAllocator;
    BSTArrayBase shaderTargetCount;
    BSGFxShaderFXTarget* shaderFilters;
    ButtonHintBar* buttonHintBar;
    void* menuDisplay;
    float viewportLeft;
    float viewportRight;
    float viewportTop;
    float viewportBottom;
    void* screenFilter;
    void* colorFilter;
    void* menuRenderTarget;
    void* menuEffect;
    void* filterHolder;
    void* displayState;
};

class SimpleAnimationGraphManagerHolder;
void SimpleAnimationGraphManagerHolder_dtor(SimpleAnimationGraphManagerHolder*);

class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder {
public:
    const MenuVTable* animationVTable;

    BSAnimationGraphManager* animationGraphManager;
    SimpleAnimationGraphManagerLoadingTask* animationGraphOwner;
};

template <class Event>
class BSTEventSink {
public:
    const MenuVTable* eventVTable;
};

struct MenuGraphics;
struct AnimationManager;
struct MenuEventSource;
struct MenuEvent;
struct BookMenuRuntime {
    std::aligned_storage<0x1B0, 8>::type runtimeState;
    uint32_t openBookCount;
};

class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    ~BookMenu();

private:
    BookPageArray pages;
    NiPointer bookScene;
    NiPointer pageScene;
};

extern const MenuVTable BookMenu_vftable_SWFToCodeFunctionHandler;
extern const MenuVTable BookMenu_vftable_BSInputEventUser;
extern const MenuVTable BookMenu_vftable_SimpleAnimationGraphManagerHolder;
extern const MenuVTable BookMenu_vftable_BSTEventSink;
extern const MenuVTable BSTEventSink_BSAnimationGraphEvent_vftable;

extern BookMenu* pBookMenu;
extern void* BookMenu_pTextExtra;
extern void* BookMenu_pBookExtraDataList;
extern BSString BookMenu_strBookText;
extern TESObjectREFR* BookMenu_spBookREFR;
extern AnimationManager* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
extern MenuGraphics* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern BookMenuRuntime* ImageSpaceManager_pInstance;
extern MenuEventSource* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void UI3DSceneManager_DetachChild(AnimationManager*, NiRefObject*, unsigned int);
void UI3DSceneManager_PopLightScheme(AnimationManager*, unsigned int);
void* Interface3D_Renderer_GetByName(const char**);
void Interface3D_Renderer_Release(void*);
void* HUDMode_QBookMode();
void SendHUDMessage_PopHudMode(void*);
void PipboyManager_RaisePipboy(MenuGraphics*);
MenuEvent* InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(MenuEventSource*, MenuEvent*, unsigned int);

// src: RTTI, the destructor restores the BookMenu vtables before tearing down the book.
BookMenu::~BookMenu() {
    menuVTable = &BookMenu_vftable_SWFToCodeFunctionHandler;
    inputVTable = &BookMenu_vftable_BSInputEventUser;
    animationVTable = &BookMenu_vftable_SimpleAnimationGraphManagerHolder;
    eventVTable = &BookMenu_vftable_BSTEventSink;
    pBookMenu = nullptr;
    pages.Clear();
    {
        BSString& text = BookMenu_strBookText;
        char* buffer = text.data;
        size_t required = 1;
        char* previous = buffer;
        if (static_cast<uint16_t>(required) > text.capacity) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            buffer = static_cast<char*>(MemoryManager_Instance_cbuffer.Allocate(required, 0, false));
            text.data = buffer;
            size_t allocated = buffer ? required : 0;
            text.capacity = allocated <= UINT16_MAX ? static_cast<uint16_t>(allocated) : UINT16_MAX;
            if (text.capacity < required) {
                required = text.capacity;
            }
        }
        if (buffer) {
            if (required) {
                buffer[0] = '\0';
                text.length = 0;
            } else {
                text.length = 0;
                text.capacity = 0;
                text.data = nullptr;
            }
            if (previous != text.data && previous) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(previous, false);
            }
        }
    }
    BookMenu_pTextExtra = nullptr;
    BookMenu_pBookExtraDataList = nullptr;
    UI3DSceneManager_DetachChild(BSTSingletonSDMBase_pinstanceS_UI3DSceneManager, bookScene.object, ILS_BOOK_MENU);
    bookScene.Reset();
    TESObjectREFR* book = BookMenu_spBookREFR;
    if (book) {
        BookMenu_spBookREFR = nullptr;
        book->DecRefCount();
    }
    UI3DSceneManager_PopLightScheme(BSTSingletonSDMBase_pinstanceS_UI3DSceneManager, ILS_BOOK_MENU);
    void* renderer = Interface3D_Renderer_GetByName(&customRendererName);
    if (renderer) {
        Interface3D_Renderer_Release(renderer);
    }
    SendHUDMessage_PopHudMode(HUDMode_QBookMode());
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager) {
        PipboyManager_RaisePipboy(BSTSingletonSDMBase_pinstanceS_PipboyManager);
    }
    --ImageSpaceManager_pInstance->openBookCount;
    MenuEventSource* eventSource = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(eventSource, InterfaceStrings_QVignetteMenu(), UIMT_HIDE);

    pageScene.Release();
    bookScene.Release();
    pages.Destroy();
    eventVTable = &BSTEventSink_BSAnimationGraphEvent_vftable;
    SimpleAnimationGraphManagerHolder_dtor(this);
    GameMenuBase_dtor(this);
}
}   // namespace ns_BookMenu_dtor

// @f4 0x141258300  game/interface/menus/BookMenu.cpp:523
namespace ns_BookMenu_ShouldHandleEvent {
struct BookMenu;

struct BookMenu
{
	char pad00[0x108];
	unsigned __int64 u108;
};

unsigned char IMenu_ShouldHandleEvent();

unsigned char BookMenu_ShouldHandleEvent(BookMenu* apThis)
{
	if (apThis->u108)
	{
	unsigned char shouldHandleEvent = IMenu_ShouldHandleEvent();
	unsigned __int64 v0 = shouldHandleEvent;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BookMenu_ShouldHandleEvent

// @f4 0x141258330  game/interface/menus/BookMenu.cpp:528
namespace ns_BookMenu_OnButtonEventRelease {

// src: RTTI; PickUpObject is virtual slot 0xEC (+0x760), the slots before it are placeholders
class PlayerCharacter {
public:
    virtual void UnmappedSlot000();
    virtual void UnmappedSlot001();
    virtual void UnmappedSlot002();
    virtual void UnmappedSlot003();
    virtual void UnmappedSlot004();
    virtual void UnmappedSlot005();
    virtual void UnmappedSlot006();
    virtual void UnmappedSlot007();
    virtual void UnmappedSlot008();
    virtual void UnmappedSlot009();
    virtual void UnmappedSlot00A();
    virtual void UnmappedSlot00B();
    virtual void UnmappedSlot00C();
    virtual void UnmappedSlot00D();
    virtual void UnmappedSlot00E();
    virtual void UnmappedSlot00F();
    virtual void UnmappedSlot010();
    virtual void UnmappedSlot011();
    virtual void UnmappedSlot012();
    virtual void UnmappedSlot013();
    virtual void UnmappedSlot014();
    virtual void UnmappedSlot015();
    virtual void UnmappedSlot016();
    virtual void UnmappedSlot017();
    virtual void UnmappedSlot018();
    virtual void UnmappedSlot019();
    virtual void UnmappedSlot01A();
    virtual void UnmappedSlot01B();
    virtual void UnmappedSlot01C();
    virtual void UnmappedSlot01D();
    virtual void UnmappedSlot01E();
    virtual void UnmappedSlot01F();
    virtual void UnmappedSlot020();
    virtual void UnmappedSlot021();
    virtual void UnmappedSlot022();
    virtual void UnmappedSlot023();
    virtual void UnmappedSlot024();
    virtual void UnmappedSlot025();
    virtual void UnmappedSlot026();
    virtual void UnmappedSlot027();
    virtual void UnmappedSlot028();
    virtual void UnmappedSlot029();
    virtual void UnmappedSlot02A();
    virtual void UnmappedSlot02B();
    virtual void UnmappedSlot02C();
    virtual void UnmappedSlot02D();
    virtual void UnmappedSlot02E();
    virtual void UnmappedSlot02F();
    virtual void UnmappedSlot030();
    virtual void UnmappedSlot031();
    virtual void UnmappedSlot032();
    virtual void UnmappedSlot033();
    virtual void UnmappedSlot034();
    virtual void UnmappedSlot035();
    virtual void UnmappedSlot036();
    virtual void UnmappedSlot037();
    virtual void UnmappedSlot038();
    virtual void UnmappedSlot039();
    virtual void UnmappedSlot03A();
    virtual void UnmappedSlot03B();
    virtual void UnmappedSlot03C();
    virtual void UnmappedSlot03D();
    virtual void UnmappedSlot03E();
    virtual void UnmappedSlot03F();
    virtual void UnmappedSlot040();
    virtual void UnmappedSlot041();
    virtual void UnmappedSlot042();
    virtual void UnmappedSlot043();
    virtual void UnmappedSlot044();
    virtual void UnmappedSlot045();
    virtual void UnmappedSlot046();
    virtual void UnmappedSlot047();
    virtual void UnmappedSlot048();
    virtual void UnmappedSlot049();
    virtual void UnmappedSlot04A();
    virtual void UnmappedSlot04B();
    virtual void UnmappedSlot04C();
    virtual void UnmappedSlot04D();
    virtual void UnmappedSlot04E();
    virtual void UnmappedSlot04F();
    virtual void UnmappedSlot050();
    virtual void UnmappedSlot051();
    virtual void UnmappedSlot052();
    virtual void UnmappedSlot053();
    virtual void UnmappedSlot054();
    virtual void UnmappedSlot055();
    virtual void UnmappedSlot056();
    virtual void UnmappedSlot057();
    virtual void UnmappedSlot058();
    virtual void UnmappedSlot059();
    virtual void UnmappedSlot05A();
    virtual void UnmappedSlot05B();
    virtual void UnmappedSlot05C();
    virtual void UnmappedSlot05D();
    virtual void UnmappedSlot05E();
    virtual void UnmappedSlot05F();
    virtual void UnmappedSlot060();
    virtual void UnmappedSlot061();
    virtual void UnmappedSlot062();
    virtual void UnmappedSlot063();
    virtual void UnmappedSlot064();
    virtual void UnmappedSlot065();
    virtual void UnmappedSlot066();
    virtual void UnmappedSlot067();
    virtual void UnmappedSlot068();
    virtual void UnmappedSlot069();
    virtual void UnmappedSlot06A();
    virtual void UnmappedSlot06B();
    virtual void UnmappedSlot06C();
    virtual void UnmappedSlot06D();
    virtual void UnmappedSlot06E();
    virtual void UnmappedSlot06F();
    virtual void UnmappedSlot070();
    virtual void UnmappedSlot071();
    virtual void UnmappedSlot072();
    virtual void UnmappedSlot073();
    virtual void UnmappedSlot074();
    virtual void UnmappedSlot075();
    virtual void UnmappedSlot076();
    virtual void UnmappedSlot077();
    virtual void UnmappedSlot078();
    virtual void UnmappedSlot079();
    virtual void UnmappedSlot07A();
    virtual void UnmappedSlot07B();
    virtual void UnmappedSlot07C();
    virtual void UnmappedSlot07D();
    virtual void UnmappedSlot07E();
    virtual void UnmappedSlot07F();
    virtual void UnmappedSlot080();
    virtual void UnmappedSlot081();
    virtual void UnmappedSlot082();
    virtual void UnmappedSlot083();
    virtual void UnmappedSlot084();
    virtual void UnmappedSlot085();
    virtual void UnmappedSlot086();
    virtual void UnmappedSlot087();
    virtual void UnmappedSlot088();
    virtual void UnmappedSlot089();
    virtual void UnmappedSlot08A();
    virtual void UnmappedSlot08B();
    virtual void UnmappedSlot08C();
    virtual void UnmappedSlot08D();
    virtual void UnmappedSlot08E();
    virtual void UnmappedSlot08F();
    virtual void UnmappedSlot090();
    virtual void UnmappedSlot091();
    virtual void UnmappedSlot092();
    virtual void UnmappedSlot093();
    virtual void UnmappedSlot094();
    virtual void UnmappedSlot095();
    virtual void UnmappedSlot096();
    virtual void UnmappedSlot097();
    virtual void UnmappedSlot098();
    virtual void UnmappedSlot099();
    virtual void UnmappedSlot09A();
    virtual void UnmappedSlot09B();
    virtual void UnmappedSlot09C();
    virtual void UnmappedSlot09D();
    virtual void UnmappedSlot09E();
    virtual void UnmappedSlot09F();
    virtual void UnmappedSlot0A0();
    virtual void UnmappedSlot0A1();
    virtual void UnmappedSlot0A2();
    virtual void UnmappedSlot0A3();
    virtual void UnmappedSlot0A4();
    virtual void UnmappedSlot0A5();
    virtual void UnmappedSlot0A6();
    virtual void UnmappedSlot0A7();
    virtual void UnmappedSlot0A8();
    virtual void UnmappedSlot0A9();
    virtual void UnmappedSlot0AA();
    virtual void UnmappedSlot0AB();
    virtual void UnmappedSlot0AC();
    virtual void UnmappedSlot0AD();
    virtual void UnmappedSlot0AE();
    virtual void UnmappedSlot0AF();
    virtual void UnmappedSlot0B0();
    virtual void UnmappedSlot0B1();
    virtual void UnmappedSlot0B2();
    virtual void UnmappedSlot0B3();
    virtual void UnmappedSlot0B4();
    virtual void UnmappedSlot0B5();
    virtual void UnmappedSlot0B6();
    virtual void UnmappedSlot0B7();
    virtual void UnmappedSlot0B8();
    virtual void UnmappedSlot0B9();
    virtual void UnmappedSlot0BA();
    virtual void UnmappedSlot0BB();
    virtual void UnmappedSlot0BC();
    virtual void UnmappedSlot0BD();
    virtual void UnmappedSlot0BE();
    virtual void UnmappedSlot0BF();
    virtual void UnmappedSlot0C0();
    virtual void UnmappedSlot0C1();
    virtual void UnmappedSlot0C2();
    virtual void UnmappedSlot0C3();
    virtual void UnmappedSlot0C4();
    virtual void UnmappedSlot0C5();
    virtual void UnmappedSlot0C6();
    virtual void UnmappedSlot0C7();
    virtual void UnmappedSlot0C8();
    virtual void UnmappedSlot0C9();
    virtual void UnmappedSlot0CA();
    virtual void UnmappedSlot0CB();
    virtual void UnmappedSlot0CC();
    virtual void UnmappedSlot0CD();
    virtual void UnmappedSlot0CE();
    virtual void UnmappedSlot0CF();
    virtual void UnmappedSlot0D0();
    virtual void UnmappedSlot0D1();
    virtual void UnmappedSlot0D2();
    virtual void UnmappedSlot0D3();
    virtual void UnmappedSlot0D4();
    virtual void UnmappedSlot0D5();
    virtual void UnmappedSlot0D6();
    virtual void UnmappedSlot0D7();
    virtual void UnmappedSlot0D8();
    virtual void UnmappedSlot0D9();
    virtual void UnmappedSlot0DA();
    virtual void UnmappedSlot0DB();
    virtual void UnmappedSlot0DC();
    virtual void UnmappedSlot0DD();
    virtual void UnmappedSlot0DE();
    virtual void UnmappedSlot0DF();
    virtual void UnmappedSlot0E0();
    virtual void UnmappedSlot0E1();
    virtual void UnmappedSlot0E2();
    virtual void UnmappedSlot0E3();
    virtual void UnmappedSlot0E4();
    virtual void UnmappedSlot0E5();
    virtual void UnmappedSlot0E6();
    virtual void UnmappedSlot0E7();
    virtual void UnmappedSlot0E8();
    virtual void UnmappedSlot0E9();
    virtual void UnmappedSlot0EA();
    virtual void UnmappedSlot0EB();
    virtual void PickUpObject(TESObjectREFR* apObject, int aiCount, bool abPlaySound);
};

// src: PDB 1.10.155
class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder {
    // Virtual methods preceding the Boolean graph-variable getter.
    virtual void UnmappedSlot00();
    virtual void UnmappedSlot01();
    virtual void UnmappedSlot02();
    virtual void UnmappedSlot03();
    virtual void UnmappedSlot04();
    virtual void UnmappedSlot05();
    virtual void UnmappedSlot06();
    virtual void UnmappedSlot07();
    virtual void UnmappedSlot08();
    virtual void UnmappedSlot09();
    virtual void UnmappedSlot10();
    virtual void UnmappedSlot11();
    virtual void UnmappedSlot12();
    virtual void UnmappedSlot13();
    virtual void UnmappedSlot14();
    virtual void UnmappedSlot15();
    virtual void UnmappedSlot16();
    virtual void UnmappedSlot17();
    virtual void UnmappedSlot18();
    virtual void UnmappedSlot19();
    virtual void UnmappedSlot20();
protected:
    // src: reasoned from the graph variable query
    virtual bool GetGraphVariableImpl(const BSFixedString& name, bool& value) const;

private:
    BSAnimationGraphManager* spAnimationGraphManager;
    SimpleAnimationGraphManagerLoadingTask* spAnimationLoadingTask;
};


// src: PC_PDB_2019 0x141258330
class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

protected:
    // src: PC_PDB_2019 0x141258d00
    void AnimatePageFlip(bool nextPage);

private:
    BSTArrayHeapAllocator bookTextureAllocator;
    BSTArrayBase bookTextureArray;
    NiNode* spBookModel;
    BSGeometry* spTextSpecifierGeom;
    unsigned short uiStartAnimating;
    bool bCloseMenu;
    bool bNote;
    bool bBookInitialized;
    unsigned int uiOffsetX;
    unsigned int uiOffsetY;
};

// src: PC_PDB_2019 0x14204cb90
enum UI_MESSAGE_TYPE {
    kHide = 3
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};


namespace UserEvents {
const BSFixedString& QActivate();
}

namespace InterfaceStrings {
const BSFixedString& QBookMenu();
}

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern const BSFixedString strPageFlipping; // src: PC_PDB_2019 strPageFlipping
extern TESObjectREFR* BookMenu_spBookREFR; // src: PDB 1.10.155 spBookREFR
extern PlayerCharacter* pPlayer_2; // src: reasoned player singleton
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern const char str_PrevPage[]; // "PrevPage"
extern const char str_NextPage[]; // "NextPage"
extern const char str_Cancel[]; // "Cancel"
extern const char str_Accept[]; // "Accept"

extern BSFixedString UserEvents_QPrevPage_PrevPageStr;
extern unsigned int UserEvents_QPrevPage_local_static_guard;
void atexit_UserEvents_QPrevPage_PrevPageStr();
extern BSFixedString UserEvents_QNextPage_NextPageStr;
extern unsigned int UserEvents_QNextPage_local_static_guard;
void atexit_UserEvents_QNextPage_NextPageStr();
extern BSFixedString UserEvents_QCancel_CancelStr;
extern unsigned int UserEvents_QCancel_local_static_guard;
void atexit_UserEvents_QCancel_CancelStr();
extern BSFixedString UserEvents_QAccept_AcceptStr;
extern unsigned int UserEvents_QAccept_local_static_guard;
void atexit_UserEvents_QAccept_AcceptStr();

namespace UserEvents {

inline const BSFixedString& QPrevPage()
{
    const unsigned int initialized = UserEvents_QPrevPage_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QPrevPage_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QPrevPage_PrevPageStr, str_PrevPage);
        atexit(atexit_UserEvents_QPrevPage_PrevPageStr);
    }
    return UserEvents_QPrevPage_PrevPageStr;
}

inline const BSFixedString& QNextPage()
{
    const unsigned int initialized = UserEvents_QNextPage_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QNextPage_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QNextPage_NextPageStr, str_NextPage);
        atexit(atexit_UserEvents_QNextPage_NextPageStr);
    }
    return UserEvents_QNextPage_NextPageStr;
}

inline const BSFixedString& QCancel()
{
    const unsigned int initialized = UserEvents_QCancel_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QCancel_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QCancel_CancelStr, str_Cancel);
        atexit(atexit_UserEvents_QCancel_CancelStr);
    }
    return UserEvents_QCancel_CancelStr;
}

inline const BSFixedString& QAccept()
{
    const unsigned int initialized = UserEvents_QAccept_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QAccept_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QAccept_AcceptStr, str_Accept);
        atexit(atexit_UserEvents_QAccept_AcceptStr);
    }
    return UserEvents_QAccept_AcceptStr;
}

} // namespace UserEvents

// src: PC_PDB_2019 0x141258330
bool BookMenu::OnButtonEventRelease(const BSFixedString& arEventName)
{
    bool bhandled;
    bool banimating = false;
    GetGraphVariableImpl(strPageFlipping, banimating);

    if ((arEventName.pData == UserEvents::QPrevPage().pData ||
         arEventName.pData == UserEvents::QNextPage().pData) &&
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->QUsingGamepad()) {
        bhandled = true;
        AnimatePageFlip(arEventName.pData == UserEvents::QNextPage().pData);
    } else if (arEventName.pData == UserEvents::QCancel().pData && !banimating) {
        UIMessageQueue* messageQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else if ((arEventName.pData == UserEvents::QAccept().pData || arEventName.pData == UserEvents::QActivate().pData) &&
               BookMenu_spBookREFR && !banimating && !bCloseMenu) {
        pPlayer_2->PickUpObject(BookMenu_spBookREFR, 1, true);
        UIMessageQueue* messageQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else {
        bhandled = false;
    }
    return bhandled;
}
}   // namespace ns_BookMenu_OnButtonEventRelease

// @f4 0x141258550  game/interface/menus/BookMenu.cpp:774
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "SetButtonVisibility" and 0.  src: STRING "SetButtonVisibility"
void CallSetButtonVisibility(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "SetButtonVisibility", 0);
}

// @f4 0x141258570  game/interface/menus/BookMenu.cpp:780
namespace ns_BookMenu_Call {
void BookMenu_SetButtonVisibility(char*, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BookMenu_Call(char* self, char* arParams)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arParams + 0x28));
    if (value1 == 3) {
        char* value2 = *reinterpret_cast<char**>((arParams + 0x20));
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x50));
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value2 + 0x30));
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value2 + 0x10));
        BookMenu_SetButtonVisibility(self, value5, value4, value3);
    }
}
}   // namespace ns_BookMenu_Call

// @f4 0x141258a20  game/interface/menus/BookMenu.cpp:847

extern char* pBookMenu;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BookMenu::SetBookVisibility(bool aVisible)
{
    char* value1 = pBookMenu;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x118));
        if (value2 != 0) {
            char* value3 = *reinterpret_cast<char**>(value2);
            bool value4 = aVisible == 0;
            (*reinterpret_cast<void (***)(char*, bool)>(value2))[45](value2, value4);
        }
        return;
    }
}


// @f4 0x141259120  game/interface/menus/BookMenu.cpp:674
namespace ns_BookMenu_GetIMGTagFilename {
// src: PC_PDB_2019 0x141259120 (function name)
// src: PDB 1.10.155 (class, class template, member, method and parameter names and the layout of the stand-in types)


namespace BSResource
{
    // src: PDB 1.10.155 (class and members)
    class RemapTable : public BSTSingletonImplicit<RemapTable>
    {
    public:
        RemapTable();
        ~RemapTable();

        const char* QTable() const;
        int RemapChar(int aiChar) const { return TableA[aiChar & 0xFF]; }

    private:
        char TableA[256];
    };
}

// src: PC_PDB_2019 0x140127220
char* BSstristr(char*, const char*);

// src: PDB 1.10.155 (class and member)
class BookMenu
{
protected:
    void GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename);
};

// src: PC_PDB_2019 0x141259120
void BookMenu::GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename)
{
    unsigned int uiNameStart = auiTagOffset + 9;
    unsigned int uiNameEnd = 0;

    if (uiNameStart < auiStrLength)
    {
        for (unsigned int uiScan = uiNameStart + 1; uiNameEnd == 0 && uiScan < auiStrLength; ++uiScan)
        {
            if (astrBookText[uiScan] == '\'' || astrBookText[uiScan] == '"')
                uiNameEnd = uiScan;
        }

        if (uiNameEnd != 0)
        {
            for (unsigned int uiScan = uiNameStart + 7; uiScan <= uiNameEnd; ++uiScan)
                astrBookText[uiScan] = (char)BSTSingletonImplicit<BSResource::RemapTable>::QInstance().RemapChar(astrBookText[uiScan]);

            if (BSstristr(astrBookText + uiNameStart, "img://"))
                uiNameStart += 6;

            if (uiNameEnd > uiNameStart + 1)
                strncpy_s(astrFilename, uiNameEnd - uiNameStart - 1 + sizeof(char), astrBookText + uiNameStart + 1, uiNameEnd - uiNameStart - 1);
        }
    }
}
}   // namespace ns_BookMenu_GetIMGTagFilename

// @f4 0x141259210  game/interface/menus/BookMenu.cpp:299
namespace ns_BookMenu_InitBook {
// The global mode flag.  src: reasoned name
extern "C" char BookMenu_bFromInventory;

// Applies the new selection to the object.  src: reasoned name
extern "C" void BookMenu_SetButtonVisibility(void* aSelf, int a2, int aFlag, int a4);

// Rebuilds the object's state.  src: reasoned name
extern "C" void BookMenu_SetBookText(void* aSelf);

// Applies the selection and rebuilds the state.
// src: reasoned name
void BookMenu_InitBook(void* self, int a2)
{
    int flag = (BookMenu_bFromInventory == 0);
    BookMenu_SetButtonVisibility(self, a2 | -1, flag, -1);
    BookMenu_SetBookText(self);
}
}   // namespace ns_BookMenu_InitBook

// @f4 0x141259710  game/interface/menus/BookMenu.cpp:809
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" bool BGSAnimSoundStateManager_IsAnimSoundTag(void* self, uint32_t value);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void UIUtils_PlayMenuSound_char(void* self);

extern "C" int BookMenu_ProcessEvent(void* self, uint8_t* obj)
{
    uint32_t value = BSFixedString_QLength(obj + 0x10);
    if (BGSAnimSoundStateManager_IsAnimSoundTag(obj + 8, value)) {
        void* p = BSFixedString_QString(obj + 0x10);
        UIUtils_PlayMenuSound_char(p);
    }
    return 1;
}

// @f4 0x141259760  game/interface/menus/BookMenu.cpp:820
namespace ns_BookMenu_SetupAnimEventSinks {
struct Object;
struct BookMenu;
struct BShkbAnimationGraph;

struct Object
{
    BShkbAnimationGraph* m0; // +0x0
};

struct BookMenu
{
    uint8_t pad0[0x18];
    unsigned char InputEventHandlingEnabled; // +0x18
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void*, void*, void*);

bool BookMenu_SetupAnimEventSinks(BookMenu* apThis, Object* aspNewGraph)
{
    if (aspNewGraph->m0 != 0)
    {
        if (((uint8_t*)apThis - 0xe0) != 0)
        {
            BSTEventSource_BSAnimationGraphEvent_RegisterSink(&aspNewGraph->m0->m68, &apThis->InputEventHandlingEnabled, aspNewGraph->m0);
            return true;
        }
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(&aspNewGraph->m0->m68, 0, aspNewGraph->m0);
        return true;
    }
    return false;
}
}   // namespace ns_BookMenu_SetupAnimEventSinks

// @f4 0x1412597b0  game/interface/menus/BookMenu.cpp:833
namespace ns_BookMenu_ModifyInitialAnimationStateImpl {
extern char strOpen[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BookMenu_ModifyInitialAnimationStateImpl(char* self)
{
    char* v1 = *reinterpret_cast<char**>(self);
    (*reinterpret_cast<void (***)(char*, char*)>(self))[1](self, strOpen);
}
}   // namespace ns_BookMenu_ModifyInitialAnimationStateImpl

// @f4 0x1412597d0  game/interface/menus/BookMenu.cpp:839
// Reasoned: hands the object at 0x38 to IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject (with the flag set) when there is one.
struct BookMenu_BackgroundTaskFinishedLoading_Owner
{
    void IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(void* object, bool flag);
    void BookMenu_BackgroundTaskFinishedLoading();

    uint8_t unk00[0x38];
    void*   object; // 0x38
};

void BookMenu_BackgroundTaskFinishedLoading_Owner::BookMenu_BackgroundTaskFinishedLoading()
{
    if (object)
        IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(object, true);
}

// @f4 0x1412597f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BookMenu_lambda_98fab872_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141259800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BookMenu_lambda_98fab872_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BookMenu_lambda_98fab872_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BookMenu_lambda_98fab872_operator_call

// @f4 0x141259880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BookMenu_lambda_bfef8d31_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BookMenu_lambda_bfef8d31_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BookMenu_lambda_bfef8d31_operator_call

// @f4 0x141259900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BookMenu_lambda_70ef4a16_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BookMenu_lambda_70ef4a16_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BookMenu_lambda_70ef4a16_operator_call

// @f4 0x141259980  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BookMenu_lambda_a041e186_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BookMenu_lambda_a041e186_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BookMenu_lambda_a041e186_operator_call

// @f4 0x141259a00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BookMenu_lambda_c463fb3b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BookMenu_lambda_c463fb3b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BookMenu_lambda_c463fb3b_operator_call

// @f4 0x141259a90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_1a9be0f5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BookMenu_lambda_1a9be0f5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BookMenu_lambda_1a9be0f5_operator_call

// @f4 0x141259ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_1a9be0f5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BookMenu_lambda_1a9be0f5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BookMenu_lambda_1a9be0f5_helper_func_cdecl

// @f4 0x141259b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_fdbaee6b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BookMenu_lambda_fdbaee6b_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BookMenu_lambda_fdbaee6b_operator_call

// @f4 0x141259b90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_fdbaee6b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BookMenu_lambda_fdbaee6b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BookMenu_lambda_fdbaee6b_helper_func_cdecl

// @f4 0x141259bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_bcedc675_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BookMenu_lambda_bcedc675_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BookMenu_lambda_bcedc675_operator_call

// @f4 0x141259c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_bcedc675_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool BookMenu_lambda_bcedc675_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BookMenu_lambda_bcedc675_helper_func_cdecl

// @f4 0x141259c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_afd48ea8_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BookMenu_lambda_afd48ea8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BookMenu_lambda_afd48ea8_operator_call

// @f4 0x141259c60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_afd48ea8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool BookMenu_lambda_afd48ea8_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BookMenu_lambda_afd48ea8_helper_func_cdecl

// @f4 0x141259cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_3931d931_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BookMenu_lambda_3931d931_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BookMenu_lambda_3931d931_operator_call

// @f4 0x141259cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BookMenu_lambda_3931d931_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BookMenu_lambda_3931d931_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BookMenu_lambda_3931d931_helper_func_cdecl

// @f4 0x141259d20  bscore/BSTArray.inl:43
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
RecordArray* BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}

// @f4 0x141259d40  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_BookMenu_g_pBookMenuNameA_ctor {
struct BookMenuRegistration;
struct UIRegistry;
struct UIRegistryStorage;
struct MenuOpenContext;
struct Menu;

extern UIRegistry* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIRegistryStorage BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UIRegistry* UI_ctor(UIRegistryStorage* storage);
Menu* TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu();
void UI_RegisterMenu(UIRegistry* registry, const char* name, Menu* (*create)(), MenuOpenContext* context);

inline UIRegistry* GetMenuRegistry()
{
    UIRegistry* registry = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!registry)
    {
        registry = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = registry;
    }
    return registry;
}

BookMenuRegistration* TMenuFactory_BookMenu_g_pBookMenuNameA_ctor(BookMenuRegistration* registration, MenuOpenContext* apfStaticUpdate)
{
    UI_RegisterMenu(GetMenuRegistry(), "BookMenu", TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_BookMenu_g_pBookMenuNameA_ctor

// @f4 0x141259da0  game/interface/menus/BookMenu.cpp:124
namespace ns_LocationRotationInterpolator_ctor {
void* LocationRotationInterpolator_ctor(void* value)
{
    return value;
}
}   // namespace ns_LocationRotationInterpolator_ctor

// @f4 0x141259db0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_dtor {
extern void BSScaleformExternalTexture_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSScaleformExternalTexture_dtor(data);
                data += 0x18;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_dtor

// @f4 0x141259e30  bsresource/BSResourceID.h:34
namespace ns_BSResource_RemapTable_dtor {
// Does nothing (an empty override or callback).
void BSResource_RemapTable_dtor()
{
}
}   // namespace ns_BSResource_RemapTable_dtor

// @f4 0x141259e40  bscore/BSTArray.inl:462
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_operator_index(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}

// @f4 0x141259e80
extern "C" void BookMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *BookMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::BookMenu_scalar_deleting_dtor(unsigned int flag)
{
    BookMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x141259f30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSScaleformExternalTexture {
struct BSScaleformExternalTexture;  // BSScaleformExternalTexture

// BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>
struct BSScaleformExternalTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScaleformExternalTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSScaleformExternalTexture) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScaleformExternalTexture

// @f4 0x141259f70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear {
struct Element
{
    void BSScaleformExternalTexture_dtor() throw();
    char pad[0x18];
};

class Array : public BSTArrayHeapAllocator
{
public:
    void BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

void Array::BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
    Element* element = (Element*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].BSScaleformExternalTexture_dtor();
        if (abFreeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear

// @f4 0x141259fe0  bscore/BSTArray.inl:1313
void BSScaleformExternalTexture_ctor(void* item);

struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemArray
{
    Item* items;
};

void BSTArray_ConstructDefaultItems_BSScaleformExternalTexture(ItemArray* array, uint32_t index, uint32_t count)
{
    Item* item = &array->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            BSScaleformExternalTexture_ctor(item);
        ++item;
    }
}

// @f4 0x14125a0b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_DestructItems {
void BSScaleformExternalTexture_dtor(void* element);

struct Element24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ElementTable
{
    Element24* items;
};

void BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_DestructItems(ElementTable* table, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element24* item = &table->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSScaleformExternalTexture_dtor(item);
        ++item;
    }
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_DestructItems

// @f4 0x14125a100  game/interface/menus/BookMenu.cpp:167
namespace ns_LocationRotationInterpolator_GetLocation {
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x - b.x, a.y - b.y, a.z - b.z };
    return result;
}

inline NiPoint3 operator*(const NiPoint3& value, float factor)
{
    NiPoint3 result = { value.x * factor, value.y * factor, value.z * factor };
    return result;
}

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x + b.x, a.y + b.y, a.z + b.z };
    return result;
}

extern "C" float LocationRotationInterpolator_GetPercent();

namespace
{
class LocationRotationInterpolator
{
public:
    void GetLocation(NiPoint3& arLocation);

    NiPoint3 start;
    NiPoint3 end;
};

// src: PC_PDB_2019 0x14125a100
void LocationRotationInterpolator::GetLocation(NiPoint3& arLocation)
{
    const NiPoint3 delta = end - start;
    const float factor = LocationRotationInterpolator_GetPercent();
    arLocation = start + delta * factor;
}
}
}   // namespace ns_LocationRotationInterpolator_GetLocation

// @f4 0x14125a190  game/interface/menus/BookMenu.cpp:176
namespace ns_LocationRotationInterpolator_GetOffsetMult {
// A value that moves between two ends as a progress goes from 0 to 1 (its ends at +0x38 and +0x3C).
struct LocationRotationInterpolator
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	float m_start;
	float m_end;

	float LocationRotationInterpolator_GetPercent();
	float LocationRotationInterpolator_GetOffsetMult();
};

// The value at the present progress: start + (end - start) * progress.
float LocationRotationInterpolator::LocationRotationInterpolator_GetOffsetMult()
{
	float progress = LocationRotationInterpolator_GetPercent();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace ns_LocationRotationInterpolator_GetOffsetMult

// @f4 0x14125a2b0  game/interface/menus/BookMenu.cpp:172
namespace ns_LocationRotationInterpolator_GetRotation {

struct LocationRotationInterpolator
{
    uint8_t unk00[0x18];
    NiQuaternion rotations[2];
    void GetRotation(NiQuaternion& out);
};

float LocationRotationInterpolator_GetPercent(LocationRotationInterpolator* interpolator);
void NiQuaternion_Slerp(NiQuaternion* result, float percent, NiQuaternion* from, NiQuaternion* to);

// Interpolates the rotation between the two stored quaternions, at the fraction LocationRotationInterpolator_GetPercent returns.
void LocationRotationInterpolator::GetRotation(NiQuaternion& arRotation)
{
    NiQuaternion_Slerp(&arRotation, LocationRotationInterpolator_GetPercent(this), &rotations[0], &rotations[1]);
}
}   // namespace ns_LocationRotationInterpolator_GetRotation

// @f4 0x14125a2f0  game/interface/menus/BookMenu.cpp:177
namespace ns_LocationRotationInterpolator_GetScale {
// A value that moves between two ends as a progress goes from 0 to 1.
struct LocationRotationInterpolator
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t fOffsetMult;
	float m_start;
	float m_end;

	float LocationRotationInterpolator_GetPercent();
	float LocationRotationInterpolator_GetScale();
};

// The value at the present progress: start + (end - start) * progress.
float LocationRotationInterpolator::LocationRotationInterpolator_GetScale()
{
	float progress = LocationRotationInterpolator_GetPercent();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace ns_LocationRotationInterpolator_GetScale

// @f4 0x14125a350  bscore/bstsingleton.h:412
struct LS { volatile long v; };
extern LS BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier;
extern "C" {
    extern int BSTSingletonImplicit_BSResource_RemapTable_QInstance_local_static_guard;
    extern char BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance;
    extern char atexit_BSTSingletonImplicit_instance_BSResource;
    void BSResource_RemapTable_ctor(void*);
    void atexit_atonexit(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_BSResource_RemapTable_QInstance();
};

void* Factory::BSTSingletonImplicit_BSResource_RemapTable_QInstance()
{
    long state = BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v;
                if (state != 1) break;
            }
        }
    }
    int flags = BSTSingletonImplicit_BSResource_RemapTable_QInstance_local_static_guard;
    void* obj = &BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance;
    if (!(flags & 1)) {
        flags |= 1;
        BSTSingletonImplicit_BSResource_RemapTable_QInstance_local_static_guard = flags;
        BSResource_RemapTable_ctor(obj);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_BSResource);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v = 2;
    }
    return obj;
}

// @f4 0x14125a410  bsdevices/UserEventDefines.h:142
namespace ns_UserEvents_QNextPage {
extern int UserEvents_QNextPage_local_static_guard;
extern unsigned char UserEvents_QNextPage_NextPageStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QNextPage_NextPageStr();

void* UserEvents_QNextPage()
{
    if ((UserEvents_QNextPage_local_static_guard & 1) == 0)
    {
        UserEvents_QNextPage_local_static_guard = UserEvents_QNextPage_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QNextPage_NextPageStr, "NextPage");
        atexit_atonexit(atexit_UserEvents_QNextPage_NextPageStr);
    }
    return UserEvents_QNextPage_NextPageStr;
}
}   // namespace ns_UserEvents_QNextPage

// @f4 0x14125a470  bsdevices/UserEventDefines.h:154
namespace ns_UserEvents_QPrevPage {
extern int UserEvents_QPrevPage_local_static_guard;
extern BSFixedString UserEvents_QPrevPage_PrevPageStr;
extern void* atexit_UserEvents_QPrevPage_PrevPageStr;
void BSFixedString_ctor_char(BSFixedString* obj, const char* name);
void atexit_atonexit(void* reg);
// Returns the singleton, constructing it on first use.
BSFixedString* UserEvents_QPrevPage()
{
    if (!(UserEvents_QPrevPage_local_static_guard & 1)) {
        UserEvents_QPrevPage_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QPrevPage_PrevPageStr, "PrevPage");
        atexit_atonexit(&atexit_UserEvents_QPrevPage_PrevPageStr);
    }
    return &UserEvents_QPrevPage_PrevPageStr;
}
}   // namespace ns_UserEvents_QPrevPage

// @f4 0x14125a4e0  game/interface/menus/BookMenu.cpp:133
struct Int3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

union FloatBits {
    float value;
    uint32_t bits;
};

struct Vector4 {
    FloatBits x;
    FloatBits y;
    FloatBits z;
    FloatBits w;
    float Dot(const Vector4& q) const { return x.value * q.x.value + y.value * q.y.value + z.value * q.z.value + w.value * q.w.value; }
};

struct State {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    Vector4 direction;
    Vector4 opposite;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    uint32_t unk48;
    float unk4c;
    float unk50;
    bool unk54;
};

extern uint64_t appTimer_uiLastTime;

void NiQuaternion_FromRotation(Vector4* out, const Int3* in);
Vector4* NiQuaternion_operator_sub(Vector4* value, Vector4* scratch);

void LocationRotationInterpolator_StartInterpolation(State* state,
                               const Int3* sourceA,
                               const Int3* sourceB,
                               const Int3* sourceC,
                               const Int3* sourceD,
                               float value1, float value2,
                               float value3, float value4,
                               uint32_t value5, float value6)
{
    state->unk00 = sourceA->x;
    state->unk04 = sourceA->y;
    state->unk08 = sourceA->z;
    NiQuaternion_FromRotation(&state->direction, sourceB);

    state->unk0c = sourceC->x;
    state->unk10 = sourceC->y;
    state->unk14 = sourceC->z;
    NiQuaternion_FromRotation(&state->opposite, sourceD);

    float dot = state->opposite.Dot(state->direction);
    if (!(dot >= 0.0f)) {
        Vector4 scratch;
        Vector4* result = NiQuaternion_operator_sub(&state->opposite, &scratch);
        state->opposite.x.bits = result->x.bits;
        state->opposite.y.bits = result->y.bits;
        state->opposite.z.bits = result->z.bits;
        state->opposite.w.bits = result->w.bits;
    }

    state->unk38 = value1;
    state->unk3c = value2;
    state->unk40 = value3;
    state->unk48 = value5;
    state->unk54 = false;
    state->unk4c = value6;
    state->unk44 = value4;
    state->unk50 = (float)appTimer_uiLastTime;
}

// @f4 0x142ac6480  game/interface/menus/BookMenu.cpp:58
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float BookMenu_BookLoc;
extern float BookMenu_BookLoc_y;
extern float BookMenu_BookLoc_z;

void init_BookMenu_BookLoc()
{
    BookMenu_BookLoc = NiPoint3_ZERO;
    BookMenu_BookLoc_y = NiPoint3_ZERO_y;
    BookMenu_BookLoc_z = NiPoint3_ZERO_z;
}

// @f4 0x142ac64c0  game/interface/menus/BookMenu.cpp:59
struct Matrix3 {
    __m128 rows[3];
};
extern Matrix3 NiMatrix3_ZERO;
extern Matrix3 BookMenu_BookRot;

// Copies the 3x4 matrix at 0x145c08e40 into 0x145adb1f0.
void init_BookMenu_BookRot()
{
    BookMenu_BookRot = NiMatrix3_ZERO;
}

// @f4 0x142ac64f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu

// @f4 0x142ac6520  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BookMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac6530  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142ac6580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu

// @f4 0x142ac6590  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BookMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BookMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BookMenu);
}

// @f4 0x142ac65a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu

// @f4 0x142ac65b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu

// @f4 0x142ac65c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu

// @f4 0x142ac65d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu

// @f4 0x142ac65e0  game/interface/menus/BookMenu.cpp:55
namespace ns_init_BookMenu_spBookREFR {
void atexit_BookMenu_spBookREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BookMenu_spBookREFR()
{
    atexit_atonexit(atexit_BookMenu_spBookREFR);
}
}   // namespace ns_init_BookMenu_spBookREFR

// @f4 0x142ac65f0  game/interface/menus/BookMenu.cpp:52
namespace ns_init_BookMenu_strBookText {
void atexit_BookMenu_strBookText();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BookMenu_strBookText()
{
    atexit_atonexit(atexit_BookMenu_strBookText);
}
}   // namespace ns_init_BookMenu_strBookText

// @f4 0x142ac6600  game/interface/menus/BookMenu.cpp:192
namespace ns_init_BookMovement {
extern unsigned char BookMovement[];
void LocationRotationInterpolator_ctor(void*);

void init_BookMovement()
{
    LocationRotationInterpolator_ctor(BookMovement);
}
}   // namespace ns_init_BookMovement

// @f4 0x142ac6610  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BookMenu {
extern float DEG_1_BookMenu;
extern float real_41700000;
extern float DEG_15_BookMenu;

void init_DEG_15_BookMenu()
{
	DEG_15_BookMenu = real_41700000 * DEG_1_BookMenu;
}
}   // namespace ns_init_DEG_15_BookMenu

// @f4 0x142ac6630  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BookMenu {
extern float DEG_TO_RAD_BookMenu;
extern float DEG_1_BookMenu;

void init_DEG_1_BookMenu()
{
    DEG_1_BookMenu = DEG_TO_RAD_BookMenu;
}
}   // namespace ns_init_DEG_1_BookMenu

// @f4 0x142ac6650  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BookMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BookMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BookMenu, 0);
}

// @f4 0x142ac6660  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BookMenu {
extern float fHk2BSScaleSC_BookMenu;
extern float fBS2HkScaleSC_BookMenu;

float init_bhkConvert_fBS2HkScaleSC_BookMenu()
{
    fBS2HkScaleSC_BookMenu = 1.0f / fHk2BSScaleSC_BookMenu;
    return 1.0f / fHk2BSScaleSC_BookMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BookMenu

// @f4 0x142ac6d10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BookMenu {
extern float DEG_15_BookMenu;
extern float fMaxAngleToConsiderForwardC_BookMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BookMenu()
{
    fMaxAngleToConsiderForwardC_BookMenu = DEG_15_BookMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BookMenu

// @f4 0x142ac6da0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BookMenu {
extern float DEG_1_BookMenu;
extern float fSmallAngleS_BookMenu;

void init_Movement_Constants_fSmallAngleS_BookMenu()
{
    fSmallAngleS_BookMenu = DEG_1_BookMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BookMenu

// @f4 0x142ac6dc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BookMenu {
extern float DEG_1_BookMenu;
extern float fSmallAngleSpeedS_BookMenu;

void init_Movement_Constants_fSmallAngleSpeedS_BookMenu()
{
    fSmallAngleSpeedS_BookMenu = DEG_1_BookMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BookMenu

// @f4 0x142ac6de0  game/interface/menus/BookMenu.cpp:51
namespace ns_init_g_BookMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu();

uint64_t init_g_BookMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "BookMenu", (void*)&TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_BookMenuFactory

// @f4 0x142ac6e20  game/interface/menus/BookMenu.cpp:116
namespace ns_init_strClose {
class BSFixedString;

extern BSFixedString strClose;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strClose();
extern int atexit_atonexit(void (*cleanup)());

void init_strClose()
{
    BSFixedString_ctor_char(&strClose, "Close");
    atexit_atonexit(atexit_strClose);
}
}   // namespace ns_init_strClose

// @f4 0x142ac6e50  game/interface/menus/BookMenu.cpp:117
namespace ns_init_strNext {
class BSFixedString;

extern BSFixedString strNext;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strNext();
extern int atexit_atonexit(void (*cleanup)());

void init_strNext()
{
    BSFixedString_ctor_char(&strNext, "PageForward");
    atexit_atonexit(atexit_strNext);
}
}   // namespace ns_init_strNext

// @f4 0x142ac6e80  game/interface/menus/BookMenu.cpp:115
namespace ns_init_strOpen {
class BSFixedString;

extern BSFixedString strOpen;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strOpen();
extern int atexit_atonexit(void (*cleanup)());

void init_strOpen()
{
    BSFixedString_ctor_char(&strOpen, "Open");
    atexit_atonexit(atexit_strOpen);
}
}   // namespace ns_init_strOpen

// @f4 0x142ac6eb0  game/interface/menus/BookMenu.cpp:119
namespace ns_init_strPageFlipping {
class BSFixedString;

extern BSFixedString strPageFlipping;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strPageFlipping();
extern int atexit_atonexit(void (*cleanup)());

void init_strPageFlipping()
{
    BSFixedString_ctor_char(&strPageFlipping, "bPageFlipping");
    atexit_atonexit(atexit_strPageFlipping);
}
}   // namespace ns_init_strPageFlipping

// @f4 0x142ac6ee0  game/interface/menus/BookMenu.cpp:118
namespace ns_init_strPrevious {
class BSFixedString;

extern BSFixedString strPrevious;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strPrevious();
extern int atexit_atonexit(void (*cleanup)());

void init_strPrevious()
{
    BSFixedString_ctor_char(&strPrevious, "PageBack");
    atexit_atonexit(atexit_strPrevious);
}
}   // namespace ns_init_strPrevious

// @f4 0x142ac6f10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BookMenu {
extern float fBS2HkScaleSC_BookMenu;
extern float vBS2HkScaleSC_BookMenu;
extern float vBS2HkScaleSC_m128_f32_1_BookMenu;
extern float vBS2HkScaleSC_m128_f32_2_BookMenu;

void init_bhkConvert_vBS2HkScaleSC_BookMenu()
{
	vBS2HkScaleSC_BookMenu = fBS2HkScaleSC_BookMenu;
	vBS2HkScaleSC_m128_f32_1_BookMenu = fBS2HkScaleSC_BookMenu;
	vBS2HkScaleSC_m128_f32_2_BookMenu = fBS2HkScaleSC_BookMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BookMenu

// @f4 0x142ac6f40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BookMenu {
extern float fHk2BSScaleSC_BookMenu;
extern float vHk2BSScaleSC_BookMenu;
extern float vHk2BSScaleSC_m128_f32_1_BookMenu;
extern float vHk2BSScaleSC_m128_f32_2_BookMenu;

void init_bhkConvert_vHk2BSScaleSC_BookMenu()
{
	vHk2BSScaleSC_BookMenu = fHk2BSScaleSC_BookMenu;
	vHk2BSScaleSC_m128_f32_1_BookMenu = fHk2BSScaleSC_BookMenu;
	vHk2BSScaleSC_m128_f32_2_BookMenu = fHk2BSScaleSC_BookMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BookMenu

// @f4 0x142bf0380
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

// @f4 0x142bf03e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BookMenu

// @f4 0x142bf03f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BookMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BookMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BookMenu

// @f4 0x142bf0400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BookMenu

// @f4 0x142bf0410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BookMenu

// @f4 0x142bf0420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BookMenu

// @f4 0x142bf0430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BookMenu

// @f4 0x142bf0440
namespace ns_atexit_BookMenu_spBookREFR {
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
extern NiPointer<ReferenceObject> BookMenu_spBookREFR;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_BookMenu_spBookREFR()
{
    BookMenu_spBookREFR.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_BookMenu_spBookREFR

// @f4 0x142bf0470
namespace ns_atexit_BookMenu_strBookText {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BookMenu_strBookText;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_BookMenu_strBookText()
{
    void* rbx = BookMenu_strBookText;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        BookMenu_strBookText = 0;
    }
}
}   // namespace ns_atexit_BookMenu_strBookText

// @f4 0x142bf04d0
namespace ns_atexit_UserEvents_QNextPage_NextPageStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QNextPage_NextPageStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QNextPage_NextPageStr() { BSFixedString_dtor(&UserEvents_QNextPage_NextPageStr); }
}   // namespace ns_atexit_UserEvents_QNextPage_NextPageStr

// @f4 0x142bf04e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPrevPage_PrevPageStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPrevPage_PrevPageStr() { BSFixedString_dtor(&UserEvents_QPrevPage_PrevPageStr); }

// @f4 0x142bf08f0
namespace ns_atexit_BSTSingletonImplicit_instance_BSResource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance;
void BSResource_RemapTable_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BSResource() { BSResource_RemapTable_dtor(&BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSResource

// @f4 0x142bf0900
namespace ns_atexit_strClose {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strClose;
void BSFixedString_dtor(void *object);

void atexit_strClose() { BSFixedString_dtor(&strClose); }
}   // namespace ns_atexit_strClose

// @f4 0x142bf0910
namespace ns_atexit_strNext {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strNext;
void BSFixedString_dtor(void *object);

void atexit_strNext() { BSFixedString_dtor(&strNext); }
}   // namespace ns_atexit_strNext

// @f4 0x142bf0920
namespace ns_atexit_strOpen {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strOpen;
void BSFixedString_dtor(void *object);

void atexit_strOpen() { BSFixedString_dtor(&strOpen); }
}   // namespace ns_atexit_strOpen

// @f4 0x142bf0930
namespace ns_atexit_strPageFlipping {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPageFlipping;
void BSFixedString_dtor(void *object);

void atexit_strPageFlipping() { BSFixedString_dtor(&strPageFlipping); }
}   // namespace ns_atexit_strPageFlipping

// @f4 0x142bf0940
namespace ns_atexit_strPrevious {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPrevious;
void BSFixedString_dtor(void *object);

void atexit_strPrevious() { BSFixedString_dtor(&strPrevious); }
}   // namespace ns_atexit_strPrevious
