// Functions of bsmenu/IMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <wchar.h>
#include "shared/AllocatorStub.h"
#include "shared/Member20_Object.h"
#include "BSFixedString.h"
#include "fields/IMenu.h"
#include "fields/IDEvent.h"
#include "types/IUIMessageData.h"

// @f4 0x14210ed80  bsmenu/IMenu.cpp:51
// src: PC_PDB_2019 0x14210ed80 (declaration types; members are read and written at byte offsets)

extern uint8_t BSInputEventUser_vftable[];
extern uint8_t IMenu_vftable_SWFToCodeFunctionHandler[];
extern uint8_t IMenu_vftable_BSInputEventUser[];
uint8_t* Scaleform_GetCurrentThreadId();
void BSFixedString_dtor(uint8_t*);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint8_t*, uint8_t*, uint8_t*);
void Scaleform_GFx_Movie_Release(uint8_t*);
void Scaleform_MemoryHeap_AssignToCurrentThread(uint8_t*);
void SWFToCodeFunctionHandler_dtor(uint8_t*);

void IMenu_dtor(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint8_t* currentThreadId;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    t0 = *(uint64_t *)&((fields::IMenu *)self)->pUIMovie_pObject;
    *(uint64_t*)(self) = (uint64_t)IMenu_vftable_SWFToCodeFunctionHandler;
    *(uint64_t*)(self + 0x10) = (uint64_t)IMenu_vftable_BSInputEventUser;
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        currentThreadId = Scaleform_GetCurrentThreadId();
        ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0xd8))(t0, currentThreadId);
        t3 = *(uint64_t *)&((fields::IMenu *)self)->pUIMovie_pObject;
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r5 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x180))(t3);
        Scaleform_MemoryHeap_AssignToCurrentThread((uint8_t*)r5);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    BSFixedString_dtor((self + 0x50));
    BSFixedString_dtor((self + 0x48));
    if ((*(uint64_t *)&((fields::IMenu *)self)->pUIMovie_pObject != (uint64_t)0)) {
        Scaleform_GFx_Movie_Release((uint8_t*)*(uint64_t *)&((fields::IMenu *)self)->pUIMovie_pObject);
    }
    if (((uint8_t)((uint8_t)(*(uint32_t *)&((fields::IMenu *)self)->MenuObj_Type >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t *)&((fields::IMenu *)self)->MenuObj_pObjectInterface, (self + 0x20), (uint8_t*)*(uint64_t*)(self + 0x30));
        *(uint64_t *)&((fields::IMenu *)self)->MenuObj_pObjectInterface = (uint64_t)0;
    }
    ((uint32_t*)(self + 0x28))[0] = 0;
    *(uint64_t*)(self + 0x10) = (uint64_t)BSInputEventUser_vftable;
    SWFToCodeFunctionHandler_dtor(self);
}

// @f4 0x14210ee50  bsmenu/IMenu.cpp:205
struct ContainerMovie;
struct ContainerMessageData;

struct ContainerMessage {
    virtual void Slot0();
    virtual void Slot1();
    virtual ContainerMessageData* GetData();

    char unknown[8];
    uint32_t type;
};

struct ContainerMenuBase {
    char unknown[0x40];
    ContainerMovie* movie;

    int IMenu_ProcessMessage(ContainerMessage* message);
};

void IMenu_RefreshPlatform(ContainerMenuBase* menu, ContainerMessage* message);
int IMenu_ProcessScaleformEvent(ContainerMenuBase* menu, ContainerMovie* movie,
                   ContainerMessageData* data);

int ContainerMenuBase::IMenu_ProcessMessage(ContainerMessage* message)
{
    switch (message->type) {
    case 1:
    case 3:
        return 0;
    case 5: {
        ContainerMovie* view = movie;
        ContainerMessageData* data = message->GetData();
        return IMenu_ProcessScaleformEvent(this, view, data);
    }
    case 7:
        return 2;
    case 11:
        IMenu_RefreshPlatform(this, message);
        return 2;
    default:
        return 2;
    }
}

// @f4 0x14210eed0  bsmenu/IMenu.cpp:431
namespace ns_IMenu_AdvanceMovie {
// A Scaleform movie view: slot 24 advances it.  src: modding community (CommonLibF4 Scaleform::GFx::Movie)
class Movie {
public:
    virtual ~Movie();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Advance(float deltaT, uint32_t frameCatchUpCount, bool capture);
};

// The base of the game's menus: its movie at 0x40, the advance count at 0x5c, the first-advance mark at 0x63.  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void AdvanceMovie(float timeDelta, uint32_t currentTime);

    char unk00[0x40];
    Movie* uiMovie;
    char unk48[0x14];
    volatile long advanceWithoutRenderCount;
    bool passesTopMenuTest;
    bool menuCanBeVisible;
    bool hasQuadsForCustomRenderer;
    bool hasDoneFirstAdvanceMovie;
};

// Advances the menu's movie by the frame time and counts the advance until the next render.  src: modding community (F4SE 0.6.23)
void GameMenuBase::AdvanceMovie(float afTimeDelta, uint32_t currentTime)
{
    if (uiMovie) {
        _InterlockedIncrement(&advanceWithoutRenderCount);
        uiMovie->Advance(afTimeDelta, 2, true);
        hasDoneFirstAdvanceMovie = true;
    }
}
}   // namespace ns_IMenu_AdvanceMovie

// @f4 0x14210ef10  bsmenu/IMenu.cpp:468
namespace ns_IMenu_DoAdvanceMovie {
class Movie
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0(uint32_t context, uint32_t value, bool flag);
};

struct IMenu
{
    uint8_t unknown000[0x40];
    Movie* pUIMovie;
    uint8_t unknown048[0x14];
    uint32_t AdvanceWithoutRenderCount;
    void DoAdvanceMovie(uint32_t context);
};

void IMenu::DoAdvanceMovie(uint32_t afTimeDelta)
{
    _InterlockedIncrement((long*)&AdvanceWithoutRenderCount);
    pUIMovie->unknown0c0(afTimeDelta, 2, true);
}
}   // namespace ns_IMenu_DoAdvanceMovie

// @f4 0x14210f0d0  bsmenu/IMenu.cpp:413
namespace ns_IMenu_OnSetSafeRect {
extern "C" const char str_SetSafeRect[]; // "SetSafeRect"

struct SafeRect
{
    float x1;
    float y1;
    float x2;
    float y2;
};

// Layout mirrored from the value type used by the Scaleform code (src: PDB 1.10.155).
struct Value
{
    void* pObjectInterface; // +0x00
    union
    {
        unsigned int Type;  // +0x08
        struct
        {
            unsigned int typeLow : 6;
            unsigned int flags : 26;
        } typeBits;
    };
    unsigned int reserved;  // +0x0C
    union
    {
        double NValue;      // +0x10
        void* pObject;      // +0x10
    } mValue;
    char pad[8];            // +0x18

    void SetNumber(float value)
    {
        mValue.NValue = (double)value;
        pObjectInterface = nullptr;
        Type = 5;
    }
};

struct GFxMovieVTable
{
    char pad[0x98];
    void (*GetSafeRect)(void* movie, SafeRect* rect);
};

struct GFxMovie
{
    GFxMovieVTable* vtable;
};

struct IMenu
{
    char pad0[0x20];
    Value MenuObj;       // +0x20
    void* pUIMovieObject;   // +0x40
    void OnSetSafeRect();
};

extern "C" bool Scaleform_GFx_Value_ObjectInterface_HasMember(void* pObjectInterface, void* pStringManaged, const char* name, bool isString);
extern "C" void Scaleform_GFx_Value_ObjectInterface_Invoke(void* pObjectInterface, void* pStringManaged, void* pUnused, const char* name, Value* args, unsigned __int64 count, bool isString);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* pObjectInterface, Value* value, void* pObject);

// IMenu::OnSetSafeRect (src: PDB 1.10.155)
void IMenu::OnSetSafeRect()
{
    SafeRect safeRect;

    GFxMovie* movie = (GFxMovie*)pUIMovieObject;
    if (movie == nullptr)
        return;

    movie->vtable->GetSafeRect(movie, &safeRect);

    unsigned int menuType = MenuObj.Type & 0x8f;
    if ((unsigned int)(menuType - 8) > 3)
        return;

    if (!Scaleform_GFx_Value_ObjectInterface_HasMember(MenuObj.pObjectInterface, MenuObj.mValue.pObject, str_SetSafeRect, menuType == 10))
        return;

    Value paramsA[2];
    paramsA[0].SetNumber(safeRect.x1);
    menuType = MenuObj.Type & 0x8f;
    paramsA[1].SetNumber(safeRect.y1);

    Scaleform_GFx_Value_ObjectInterface_Invoke(MenuObj.pObjectInterface, MenuObj.mValue.pObject, nullptr, str_SetSafeRect, paramsA, 2, menuType == 10);

    Value* cursor = paramsA + 2;
    for (int i = 1; i >= 0; --i)
    {
        unsigned int releaseFlags = (cursor - 1)->typeBits.flags;
        --cursor;
        if ((releaseFlags & 1) != 0)
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(cursor->pObjectInterface, cursor, cursor->mValue.pObject);
            cursor->pObjectInterface = nullptr;
        }
        cursor->Type = 0;
    }
}
}   // namespace ns_IMenu_OnSetSafeRect

// @f4 0x14210f210  bsmenu/IMenu.cpp:352
namespace ns_IMenu_SetMenuCodeObject {
struct IMenu;

struct IMenu
{
	char pad00[0x20];
	Member20_Object k20;
    void SetMenuCodeObject(unsigned __int64 auiArg1);
};

void Scaleform_GFx_Movie_GetVariable(unsigned __int64, void*);
void SWFToCodeFunctionHandler_RegisterCodeObject(IMenu*, unsigned __int64, void*);

void IMenu::SetMenuCodeObject(unsigned __int64 arMovie)
{
	Scaleform_GFx_Movie_GetVariable(arMovie, &k20);
	SWFToCodeFunctionHandler_RegisterCodeObject(this, arMovie, &k20);
}
}   // namespace ns_IMenu_SetMenuCodeObject

// @f4 0x14210f260  bsmenu/IMenu.cpp:361
namespace ns_IMenu_ReleaseMenuCodeObject {
void SWFToCodeFunctionHandler_UnregisterCodeObject(void* first, void* second);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* first, void* second, void* third);

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0C;
    void* mValue;
};

struct IMenu
{
    char pad00[0x20];
    Value MenuObj;
    void ReleaseMenuCodeObject();
};

void IMenu::ReleaseMenuCodeObject()
{
    Value* handle = &MenuObj;
    SWFToCodeFunctionHandler_UnregisterCodeObject(this, handle);
    if ((uint8_t)(handle->Type >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(handle->pObjectInterface, handle, handle->mValue);
        handle->pObjectInterface = 0;
        handle->Type = 0;
    }
    else
    {
        handle->Type = 0;
    }
}
}   // namespace ns_IMenu_ReleaseMenuCodeObject

// @f4 0x14210f2b0  bsmenu/IMenu.cpp:334
namespace ns_IMenu_SetCaptureThreadID {
extern "C" void* Scaleform_GetCurrentThreadId();
extern "C" void Scaleform_MemoryHeap_AssignToCurrentThread(void* self);

struct IMenu {
    uint8_t unk00[0x40];
    void* pUIMovie;
};

extern "C" void IMenu_SetCaptureThreadID(IMenu* self)
{
    void* p = self->pUIMovie;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        void* r = Scaleform_GetCurrentThreadId();
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1b])(p, r);
        void* q = self->pUIMovie;
        void** vt2 = *reinterpret_cast<void***>(q);
        void* r2 = reinterpret_cast<void*(*)(void*)>(vt2[0x30])(q);
        Scaleform_MemoryHeap_AssignToCurrentThread(r2);
    }
}
}   // namespace ns_IMenu_SetCaptureThreadID

// @f4 0x14210f310  bsmenu/IMenu.cpp:150
namespace ns_IMenu_PassesRenderConditionText {

class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
    char pad00[0x24a];
    bool bFlag24a;
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
}

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern bool UI_UseFreezeFrameDuringGamePause(const UI* self);

enum MENU_RENDER_CONTEXT {
    kMenuDelete,
    kPreDisplay,
    kRenderScreenspace,
    kRenderCopyQuads,
    kRenderImagespace,
    kEnsureDisplayMenuCalled,
    kPostDisplay
};

class IMenu {
public:
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString& arCustomRendererName) const;

    char pad08[0x48 - 8];
    BSFixedString CustomRendererName;
    char pad50[0x58 - 0x50];
    unsigned int uiMenuFlags;
    unsigned int AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
};

// src: PC_PDB_2019 0x14210f310
bool IMenu::PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString& arCustomRendererName) const {
    bool bResult = false;
    switch (aeReason) {
    case kMenuDelete:
    case kPreDisplay:
    case kPostDisplay:
        bResult = true;
        break;
    case kRenderScreenspace:
        if (bHasDoneFirstAdvanceMovie && !((uiMenuFlags & 0x8000) > 0)) {
            bResult = true;
            if (UI_UseFreezeFrameDuringGamePause(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)) {
                UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
                if (pUI->GetMenuOpen(InterfaceStrings::QPauseMenu()) && (uiMenuFlags & 0x2000000) > 0 && !BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bFlag24a)
                    bResult = false;
            }
        } else {
            bResult = false;
        }
        break;
    case kRenderCopyQuads:
        if (bPassesTopMenuTest && bMenuCanBeVisible && bHasDoneFirstAdvanceMovie && bHasQuadsForCumstomRenderer &&
            (uiMenuFlags & 0x8000) > 0 && arCustomRendererName.QLength() && arCustomRendererName.pData == CustomRendererName.pData)
            bResult = true;
        else
            bResult = false;
        break;
    case kRenderImagespace:
        if (bHasDoneFirstAdvanceMovie && (uiMenuFlags & 0x8000) > 0 && arCustomRendererName.QLength() &&
            arCustomRendererName.pData == CustomRendererName.pData)
            bResult = true;
        else
            bResult = false;
        break;
    case kEnsureDisplayMenuCalled:
        bResult = AdvanceWithoutRenderCount > 0;
        break;
    }
    return bResult;
}
}   // namespace ns_IMenu_PassesRenderConditionText

// @f4 0x14210f450  bsmenu/IMenu.cpp:189
namespace ns_IMenu_DisplayMenu {
class IMenu;
struct Settings {
    uint8_t pad0[0x248];
    uint8_t flag;
};

struct Manager {
    uint8_t pad0[0x18];
    void* inner;
};

extern "C" {
void Scaleform_RefCountImpl_AddRef(void* p);
void Scaleform_Render_ContextImpl_RTHandle_dtor(void* p);
void BSScaleformRenderer_DisplayMovie(void* mgr, void* handle, bool flag);
extern Settings* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
}

struct Handle {
    void* p;
    Handle(const Handle& o)
    {
        if (o.p) {
            Scaleform_RefCountImpl_AddRef(o.p);
        }
        p = o.p;
    }
};

extern "C" void IMenu_DisplayMenu(IMenu* self, bool abRenderMenu)
{
    void* obj = *(void* *)&((fields::IMenu *)self)->pUIMovie_pObject;
    if (obj) {
        Handle* src = ((Handle*(*)(void*))(*(void***)obj)[26])(obj);
        Handle h(*src);
        BSScaleformRenderer_DisplayMovie(*(void**)(BSTSingletonSDMBase_pinstanceS_BSScaleformManager + 0x18), &h, abRenderMenu && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->flag != 0);
        _InterlockedExchange((long*)((uint8_t*)self + 0x5c), 0);
        Scaleform_Render_ContextImpl_RTHandle_dtor(&h);
    }
}
}   // namespace ns_IMenu_DisplayMenu

// @f4 0x14210f4f0  bsmenu/IMenu.cpp:129
extern "C" {
    void IMenu_ShutdownRendering_VirtualMethod(void* rcx, uint32_t edx);
}

extern "C" {
    void IMenu_ShutdownRendering_VirtualTable_Callee(void* rcx, uint32_t edx);
}

struct IMenu_ShutdownRendering_Context {
    uint8_t unk00[0x40];
    void* target_ptr;
};

extern "C" void IMenu_ShutdownRendering(void* rcx)
{
    IMenu_ShutdownRendering_Context* self = (IMenu_ShutdownRendering_Context*)rcx;
    void* target = self->target_ptr;

    if (target != nullptr)
    {
        void* vtable_ptr = *(void**)target;
        void** vtable = (void**)vtable_ptr;
        void* method_ptr = vtable[0xe0 >> 3];

        ((void (*)(void*, uint32_t))method_ptr)(target, 0);
    }
}

// @f4 0x14210f510  bsmenu/IMenu.cpp:137
class IMenu_IsShutdownRenderingComplete_Check
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();    virtual bool Passes(); // 0xe8
};

// Reasoned: the check at 0x40 (true without one).
struct IMenu_IsShutdownRenderingComplete_Owner
{
    bool IMenu_IsShutdownRenderingComplete();

    uint8_t               unk00[0x40];
    IMenu_IsShutdownRenderingComplete_Check* check; // 0x40
};

bool IMenu_IsShutdownRenderingComplete_Owner::IMenu_IsShutdownRenderingComplete()
{
    if (check)
        return check->Passes();
    return true;
}

// @f4 0x14210f530  bsmenu/IMenu.cpp:79
namespace ns_IMenu_UpdateFlag {
// An object with 32-bit flags at +0x58.  src: reasoned name
struct IMenu {
    char unknown000[0x58];
    uint32_t uiMenuFlags;

    void IMenu_UpdateFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void IMenu::IMenu_UpdateFlag(uint32_t auiFlag, bool aOn)
{
    if (aOn)
        uiMenuFlags |= auiFlag;
    else
        uiMenuFlags &= ~auiFlag;
}
}   // namespace ns_IMenu_UpdateFlag

// @f4 0x14210f550  bsmenu/IMenu.cpp:91
namespace ns_IMenu_OnMenuStackChanged {
// A pooled string (one pointer); equal strings share one entry.  src: Fallout 3 twin (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    void* data;
};

const BSFixedString& InterfaceStrings_QPauseMenu();

// The base of the game's menus: flags at 0x58 (0x200000: shown only on top), the top-menu test result at 0x60; slot 10
// reacts to a display state change.  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    virtual ~GameMenuBase();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void Unk09();
    virtual void OnMenuDisplayStateChanged();

    void OnMenuStackChanged(const BSFixedString& menuName, bool onStack);

    char unk08[0x50];
    uint32_t menuFlags;
    uint32_t AdvanceWithoutRenderCount_Value;
    bool passesTopMenuTest;
};

// Re-evaluates whether the menu passes the top-menu test after the menu stack changed, and reacts if that changed.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnMenuStackChanged(const BSFixedString& arTopMenuName, bool abPassesTopMenuTest)
{
    bool passes = abPassesTopMenuTest || (arTopMenuName == InterfaceStrings_QPauseMenu() && (menuFlags & 0x200000) > 0);
    if (passesTopMenuTest != passes) {
        passesTopMenuTest = passes;
        OnMenuDisplayStateChanged();
    }
}
}   // namespace ns_IMenu_OnMenuStackChanged

// @f4 0x14210f5b0  bsmenu/IMenu.cpp:59
namespace ns_IMenu_OnAddedToMenuStack {
class IMenu;

class IMenu
{

public:
	virtual void V0();
	virtual void Call();
	virtual void MapCodeObjectFunctions();
	virtual void ProcessMessage();
	virtual void AdvanceMovie();
	virtual void PreDisplay();
	virtual void PostDisplay();
	virtual void PassesRenderConditionText();
	virtual void SetIsTopButtonBar();
	virtual void OnMenuStackChanged();
	virtual void OnMenuDisplayStateChanged();
	char pad08[0x50];
	unsigned int uiMenuFlags;
};

void IMenu_OnAddedToMenuStack(IMenu* apThis)
{
	apThis->uiMenuFlags = apThis->uiMenuFlags | 0x40;
	apThis->OnMenuDisplayStateChanged();
}
}   // namespace ns_IMenu_OnAddedToMenuStack

// @f4 0x14210f5d0  bsmenu/IMenu.cpp:66
namespace ns_IMenu_OnRemovedFromMenuStack {
class IMenu;

class IMenu
{

public:
	virtual void V0();
	virtual void Call();
	virtual void MapCodeObjectFunctions();
	virtual void ProcessMessage();
	virtual void AdvanceMovie();
	virtual void PreDisplay();
	virtual void PostDisplay();
	virtual void PassesRenderConditionText();
	virtual void SetIsTopButtonBar();
	virtual void OnMenuStackChanged();
	virtual void OnMenuDisplayStateChanged();
	char pad08[0x50];
	unsigned int uiMenuFlags;
};

void IMenu_OnRemovedFromMenuStack(IMenu* apThis)
{
	apThis->uiMenuFlags = apThis->uiMenuFlags & 0xffffffbf;
	apThis->OnMenuDisplayStateChanged();
}
}   // namespace ns_IMenu_OnRemovedFromMenuStack

// @f4 0x14210f5f0  bsmenu/IMenu.cpp:73
namespace ns_IMenu_ReleaseMenu {
class IMenu {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t OnMenuDisplayStateChanged() = 0;
};
uint64_t SWFToCodeFunctionHandler_UnregisterCodeObject(uint64_t, uint64_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

uint32_t IMenu_ReleaseMenu(uint64_t self)
{
    reinterpret_cast<IMenu*>(self)->OnMenuDisplayStateChanged();
    SWFToCodeFunctionHandler_UnregisterCodeObject(self, self + 0x20);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(self + 0x28);
    if (!((static_cast<uint8_t>((value4 >> 6)) & 1) == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x20);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value6, self + 0x20, value5);
        *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(self + 0x28) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(self + 0x28) = 0;
    return 0;
}
}   // namespace ns_IMenu_ReleaseMenu

// @f4 0x14210f680  bsmenu/IMenu.cpp:115
// Reasoned: whether both flags (0x60, 0x61) are set.
struct IMenu_IsMenuDisplayEnabled_Object
{
    bool IMenu_IsMenuDisplayEnabled() const;

    uint8_t unk00[0x60];
    bool    first;  // 0x60
    bool    second; // 0x61
};

bool IMenu_IsMenuDisplayEnabled_Object::IMenu_IsMenuDisplayEnabled() const
{
    if (first && second)
        return true;
    return false;
}

// @f4 0x14210f6a0  bsmenu/IMenu.cpp:120
// A menu: flags at 0x58, depth at 0x64.  src: modding community (F4SE IMenu)
class GameMenuBase {
public:
    bool CanAdvanceMovie(bool paused);

    char unk00[0x58];
    uint32_t flags;
    uint32_t AdvanceWithoutRenderCount_Value;
    uint32_t unk60;
    uint8_t depth;
};

// Whether the menu's movie runs: always when not paused, else for deep menus or menus flagged to run while paused.  src: modding community (F4SE 0.6.23)
bool GameMenuBase::CanAdvanceMovie(bool paused)
{
    return !paused || depth >= 11 || (flags & 0x100000) > 0;
}

// @f4 0x14210f6c0  bsmenu/IMenu.cpp:106
// Reasoned: sets the flag at 0x61 and notifies (virtual 0x50) when it changes.
class IMenu_SetMenuCanBeVisible_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();    virtual void OnFlagChanged(bool value); // 0x50

    void IMenu_SetMenuCanBeVisible(bool value);

    uint8_t unk08[0x59];
    bool    flag; // 0x61
};

void IMenu_SetMenuCanBeVisible_Object::IMenu_SetMenuCanBeVisible(bool value)
{
    if (flag != value)
    {
        flag = value;
        OnFlagChanged(value);
    }
}

// @f4 0x14210f6e0  bsmenu/IMenu.cpp:258
class BarterMenu;

bool IMenu_CanHandleWhenDisabled(const BarterMenu*)
{
    return false;
}

// @f4 0x14210f9c0  bsmenu/IMenu.cpp:344
class DispatchInterface_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t IMenu_CacheShaderFXQuadsForRenderer(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_c*>(self)->Invoke();
    *reinterpret_cast<uint8_t*>(self + 0x62) = static_cast<uint8_t>(callResult1);
    return callResult1;
}

// @f4 0x14210f9f0  bsmenu/IMenu.cpp:299
namespace ns_IMenu_ProcessScaleformEvent {
enum UI_MESSAGE_RESULTS {
    kHandled = 0,
    kPassOn = 1,
    kIgnore = 2
};

namespace Scaleform {
namespace GFx {

struct Event {
    uint32_t Type;
    uint32_t Pad04;
    float x;
    float y;
};

struct Viewport {
    int32_t BufferWidth;
    int32_t BufferHeight;
    int32_t Left;
    int32_t Top;
    int32_t Width;
    int32_t Height;
    int32_t ScissorLeft;
    int32_t ScissorTop;
    int32_t ScissorWidth;
    int32_t ScissorHeight;
    uint32_t Flags;
    float Scale;
    float AspectRatio;

    Viewport() {
        BufferWidth = 0;
        BufferHeight = 0;
        Left = 0;
        Top = 0;
        Height = 1;
        Width = 1;
        ScissorWidth = 0;
        ScissorHeight = 0;
        ScissorLeft = 0;
        ScissorTop = 0;
        Flags = 0;
        AspectRatio = 1.0f;
        Scale = 1.0f;
    }
};

class Movie {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void GetViewport(Viewport* pdesc) const;
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual unsigned int HandleEvent(const Event& event);
};

} // namespace GFx
} // namespace Scaleform


class BSUIScaleformData : public IUIMessageData {
public:
    Scaleform::GFx::Event* pEvent;
};

class IMenu {
protected:
    UI_MESSAGE_RESULTS ProcessScaleformEvent(Scaleform::GFx::Movie* apMovie, const IUIMessageData* apData);
};

// src: PC_PDB_2019 0x14210f9f0
UI_MESSAGE_RESULTS IMenu::ProcessScaleformEvent(Scaleform::GFx::Movie* apMovie, const IUIMessageData* apData) {
    UI_MESSAGE_RESULTS eResult = kIgnore;
    if (apMovie && apData) {
        Scaleform::GFx::Event* pEvent = static_cast<const BSUIScaleformData*>(apData)->pEvent;
        if (pEvent->Type >= 1 && pEvent->Type <= 4) {
            Scaleform::GFx::Viewport viewport;
            apMovie->GetViewport(&viewport);
            pEvent->x -= static_cast<float>(viewport.Left);
            pEvent->y -= static_cast<float>(viewport.Top);
        }

        apMovie->HandleEvent(*pEvent);
        eResult = kHandled;
    }
    return eResult;
}
}   // namespace ns_IMenu_ProcessScaleformEvent

// @f4 0x14210fac0
namespace ns_Scaleform_Render_ContextImpl_DisplayHandle_ctor_IMenu {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Render_ContextImpl_DisplayHandle_ctor_IMenu(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Render_ContextImpl_DisplayHandle_ctor_IMenu(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Render_ContextImpl_DisplayHandle_ctor_IMenu

// @f4 0x14210fb00  Scaleform/src/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor

// @f4 0x14210fb40  Scaleform/src/render/Render_Context.h:163
namespace ns_Scaleform_Render_ContextImpl_RTHandle_ctor_IMenu {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct RTHandle {
    Object* pData;

    RTHandle* Scaleform_Render_ContextImpl_RTHandle_ctor_IMenu(const RTHandle& other);
};

// Copies the other pointer, taking a reference.
RTHandle* RTHandle::Scaleform_Render_ContextImpl_RTHandle_ctor_IMenu(const RTHandle& other)
{
    if (other.pData)
        Scaleform_RefCountImpl_AddRef(other.pData);
    pData = other.pData;
    return this;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_ctor_IMenu

// @f4 0x14210fb80
namespace ns_IMenu_scalar_deleting_dtor {
extern "C" void IMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct IMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *IMenu_scalar_deleting_dtor(unsigned int flag);
};

void *IMenu::IMenu_scalar_deleting_dtor(unsigned int flag)
{
    IMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_IMenu_scalar_deleting_dtor

// @f4 0x14210fbc0  bsmenu/IMenu.h:130
class IMenu;

bool IMenu_CacheShaderFXQuadsForRenderer_Impl(const IMenu*)
{
    return false;
}

// @f4 0x14210fbd0  bsmenu/IMenu.h:93
class IMenu;

// src: RTTI (slot 10 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_OnMenuDisplayStateChanged(IMenu* object)
{
}

// @f4 0x14210fbe0  bsdevices/BSInputEvent.h:101
// movzx eax, byte ptr [rcx + 0x34]. // src: reasoned name

unsigned char IDEvent_QDisabled(void* self, void* a2)
{
    return *(unsigned char *)&((fields::IDEvent *)self)->bDisabled;
}

// @f4 0x14210fbf0  bsmenu/IMenu.h:105
// movzx eax, byte ptr [rcx + 0x60]. // src: reasoned name

unsigned char IMenu_QPassesTopMenuTest(void* self, void* a2)
{
    return *(unsigned char *)&((fields::IMenu *)self)->bPassesTopMenuTest;
}

// @f4 0x14210fc00  bsmenu/IMenu.h:91
class IMenu;

// src: RTTI (slot 8 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_SetIsTopButtonBar(IMenu* object)
{
}

// @f4 0x14210fc10  bsmenu/IMenu.h:133
class IMenu;

// src: RTTI (slot 18 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_SetViewportRect(IMenu* object)
{
}

// @f4 0x14210fc20  bsmenu/IMenu.h:132
class IMenu;

// src: RTTI (slot 17 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_TransferCachedShaderFXQuadsForRenderer(IMenu* object)
{
}
