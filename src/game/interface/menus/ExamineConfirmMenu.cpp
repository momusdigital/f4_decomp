// Functions of game/interface/menus/ExamineConfirmMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <memory>
#include <atomic>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/TableEntry.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "types/IUIMessageData.h"
#include "types/HUDModeType.h"
#include "types/ExamineConfirmMenu.h"
#include "enums/BSContainer.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140b14ba0  game/interface/menus/ExamineConfirmMenu.cpp:37
namespace ns_ExamineConfirmMenu_InitData_ctor {
void BSFixedString_ctor_char(char*);
void BSFixedStringCS_ctor_char(char*, void*);
extern char ExamineConfirmMenu_InitData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ExamineConfirmMenu_InitData_ctor(char* self, void* apConfirmQuestion, void* apButtonLabel, bool aHasCancelButton)
{
    *reinterpret_cast<char**>(((self + 0x8) - 0x8)) = ExamineConfirmMenu_InitData_vftable;
    BSFixedString_ctor_char((self + 0x8));
    BSFixedStringCS_ctor_char((self + 0x10), apButtonLabel);
    *((self + 0x1C)) = aHasCancelButton;
    *reinterpret_cast<uint32_t*>((self + 0x18)) = 0x0;
    return self;
}
}   // namespace ns_ExamineConfirmMenu_InitData_ctor

// @f4 0x140b14c00  game/interface/menus/ExamineConfirmMenu.cpp:45
namespace ns_ExamineConfirmMenu_InitDataBuild_ctor {
uint64_t BSFixedString_ctor_char(uint64_t);
uint64_t BSFixedStringCS_ctor_char(uint64_t, uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArray_CopyTo_Workshop(uint64_t, uint64_t);

extern unsigned char ExamineConfirmMenu_InitData_vftable[];
extern unsigned char ExamineConfirmMenu_InitDataBuild_vftable[];

uint64_t ExamineConfirmMenu_InitDataBuild_ctor(uint64_t self, uint64_t apConfirmQuestion, uint64_t apButtonLabel, uint64_t arRequiredItemsA, uint64_t arConsumedItemsA)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(ExamineConfirmMenu_InitData_vftable);
    BSFixedString_ctor_char((self + 8));
    BSFixedStringCS_ctor_char(self + 0x10, apButtonLabel);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ExamineConfirmMenu_InitDataBuild_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x18) = 0;
    *reinterpret_cast<uint8_t*>(self + 0x1c) = 1;
    *reinterpret_cast<uint64_t*>(self + 0x20) = arRequiredItemsA;
    BSTArrayHeapAllocator_ctor(self + 0x28);
    BSTArrayBase_ctor(self + 0x38);
    BSTArray_CopyTo_Workshop(arConsumedItemsA, self + 0x28);
    *reinterpret_cast<uint32_t*>(self + 0x18) = 1;
    return self;
}
}   // namespace ns_ExamineConfirmMenu_InitDataBuild_ctor

// @f4 0x140b14ca0  game/interface/menus/ExamineConfirmMenu.cpp:55
namespace ns_ExamineConfirmMenu_InitDataScrap_ctor {
uint64_t BSFixedString_ctor_char(uint64_t);
uint64_t BSFixedStringCS_ctor_char(uint64_t, uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArray_CopyTo_ExamineConfirmMenu(uint64_t, uint64_t);

extern unsigned char ExamineConfirmMenu_InitData_vftable[];
extern unsigned char ExamineConfirmMenu_InitDataScrap_vftable[];

uint64_t ExamineConfirmMenu_InitDataScrap_ctor(uint64_t self, uint64_t apConfirmQuestion, uint64_t apButtonLabel, uint64_t apScrapSourceName, uint64_t arScrapResultsA)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(ExamineConfirmMenu_InitData_vftable);
    BSFixedString_ctor_char((self + 8));
    BSFixedStringCS_ctor_char(self + 0x10, apButtonLabel);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ExamineConfirmMenu_InitDataScrap_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x18) = 0;
    *reinterpret_cast<uint8_t*>(self + 0x1c) = 1;
    BSFixedStringCS_ctor_char(self + 0x20, apScrapSourceName);
    BSTArrayHeapAllocator_ctor(self + 0x28);
    BSTArrayBase_ctor(self + 0x38);
    BSTArray_CopyTo_ExamineConfirmMenu(arScrapResultsA, self + 0x28);
    *reinterpret_cast<uint32_t*>(self + 0x18) = 2;
    return self;
}
}   // namespace ns_ExamineConfirmMenu_InitDataScrap_ctor

// @f4 0x140b14d40  game/interface/menus/ExamineConfirmMenu.cpp:63
namespace ns_ExamineConfirmMenu_InitDataRepairFailure_ctor {
class TESBoundObject;
class BSTDefaultScatterTable;
class BSScatterTable;

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int uiValue;
        float fValue;
    };
}

template <class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};


// An interned string and its case-sensitive twin; both hold a pointer into the string table.
class BSFixedString {
public:
    BSFixedString(const char* apText);   // 0x141b41d40

    const char* pText;                   // 0x00
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apText); // 0x141b42740

    const char* pText;                   // 0x00
};

extern const char* const sCannotRepairMessage_uValue_str;
extern const char str_OK[];
extern const char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_TESBoundObject_uint;         // the empty table's sentinel object

// The map that records which components a repair needs, in its empty state.
template <class Key, class Value, class Hash>
class BSTHashMap {
public:
    BSTHashMap()
        : uiSize(0), uiMask(0), uiFree(0), pSentinel(&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_TESBoundObject_uint), pAllocator(0)
    {
    }

    unsigned int uiCapacity;    // 0x00
    unsigned int uiFreeCount;   // 0x04
    unsigned int uiBucketCount; // 0x08
    unsigned int uiSize;        // 0x0c
    unsigned int uiMask;        // 0x10
    unsigned int uiFree;        // 0x14
    const char* pSentinel;      // 0x18
    unsigned int uiPad0;        // 0x20
    unsigned int uiPad1;        // 0x24
    void* pAllocator;           // 0x28
};

class ExamineConfirmMenu {
public:
    class InitData {
    public:
        InitData(const char* apName, const char* apNameCS)
            : strName(apName), strNameCS(apNameCS), uiType(0), bFlag(false)
        {
        }

        virtual ~InitData() {}

        BSFixedString strName;      // 0x08
        BSFixedStringCS strNameCS;  // 0x10
        unsigned int uiType;        // 0x18
        bool bFlag;                 // 0x1c
    };

    class InitDataRepairFailure : public InitData {
    public:
        typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

        InitDataRepairFailure(RequiredItemArray const& arRequiredItemsA);

        RequiredItemArray const& rRequiredItemsA;                                       // 0x20
        BSTHashMap<TESBoundObject*, unsigned int, BSTDefaultScatterTable> AvailableComponents; // 0x28
    };
};

// src: PC_PDB_2019 0x140b14d40
ExamineConfirmMenu::InitDataRepairFailure::InitDataRepairFailure(RequiredItemArray const& arRequiredItemsA)
    : InitData(sCannotRepairMessage_uValue_str, str_OK)
    , rRequiredItemsA(arRequiredItemsA)
    , AvailableComponents()
{
    uiType = 3;
}
}   // namespace ns_ExamineConfirmMenu_InitDataRepairFailure_ctor

// @f4 0x140b14e60  game/interface/menus/ExamineConfirmMenu.cpp:82
namespace ns_ExamineConfirmMenu_dtor {
extern "C" void* ExamineConfirmMenu_vftable_SWFToCodeFunctionHandler;
extern "C" void* ExamineConfirmMenu_vftable_BSInputEventUser;
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);
extern "C" void GameMenuBase_dtor(void* self);

struct ExamineConfirmMenu {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    uint8_t unk18[0xc8];
    void* ConfirmObj_pObjectInterface;
    uint32_t ConfirmObj_Type;
    uint32_t unkEC;
    void* ConfirmObj_mValue;
};

extern "C" void ExamineConfirmMenu_dtor(ExamineConfirmMenu* self)
{
    self->vtable = &ExamineConfirmMenu_vftable_SWFToCodeFunctionHandler;
    self->vtable10 = &ExamineConfirmMenu_vftable_BSInputEventUser;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0xe0;
    uint32_t eax = *reinterpret_cast<uint32_t*>(rbx + 8);
    eax >>= 6;
    if ((uint8_t)eax & 1) {
        void* r8 = *reinterpret_cast<void**>(rbx + 0x10);
        void* rcx = *reinterpret_cast<void**>(rbx);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(rcx, rbx, r8);
        *reinterpret_cast<void**>(rbx) = nullptr;
    }
    *reinterpret_cast<uint32_t*>(rbx + 8) = 0;
    GameMenuBase_dtor(self);
}
}   // namespace ns_ExamineConfirmMenu_dtor

// @f4 0x140b14ed0  game/interface/menus/ExamineConfirmMenu.cpp:30
namespace ns_ExamineConfirmMenu_QLastResult {
extern uint8_t nsExamineConfirmMenu_LastResult;

uint32_t ExamineConfirmMenu_QLastResult()
{
    return nsExamineConfirmMenu_LastResult;
}
}   // namespace ns_ExamineConfirmMenu_QLastResult

// @f4 0x140b14ee0  game/interface/menus/ExamineConfirmMenu.cpp:301
extern "C" void* ExamineConfirmMenu_pConfirmCallback;
extern "C" uint8_t ExamineConfirmMenu_ConfirmDebounce;

extern "C" void ExamineConfirmMenu_SetConfirmCallback(void* obj)
{
    void* old = ExamineConfirmMenu_pConfirmCallback;
    if (old != nullptr) {
        void** vtable = *reinterpret_cast<void***>(old);
        reinterpret_cast<void (*)(void*, int)>(vtable[0])(old, 1);
    }
    ExamineConfirmMenu_pConfirmCallback = obj;
    ExamineConfirmMenu_ConfirmDebounce = (obj != nullptr) ? 1 : 0;
}

// @f4 0x140b14f20  game/interface/menus/ExamineConfirmMenu.cpp:195
namespace ns_ExamineConfirmMenu_AdvanceMovie {
// src: PC_PDB_2019 0x140b14f20
class GameMenuBase
{
public:
    virtual ~GameMenuBase();
    void AdvanceMovie(float afTimeDelta, unsigned int auiTime);
};

class ExamineConfirmMenu : public GameMenuBase
{
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};

// src: PC_PDB_2019 0x140b14f20
void ExamineConfirmMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    GameMenuBase::AdvanceMovie(afTimeDelta, static_cast<unsigned int>(auiTime));
}
}   // namespace ns_ExamineConfirmMenu_AdvanceMovie

// @f4 0x140b14f30  game/interface/menus/ExamineConfirmMenu.cpp:202
namespace ns_ExamineConfirmMenu_Call {
// The event argument.  src: reasoned name
struct Params {
    char pad00[0x30];
    uint32_t state;  // +0x30
};

// The global "menu open" flag.  src: reasoned name
extern "C" uint8_t nsExamineConfirmMenu_LastResult;

// The string the cancel menu is registered under.  src: a string in the executable
extern "C" char str_UIMenuCancel[];

// The menu manager global.  src: reasoned name
extern "C" BSFixedString* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// Raises the cancel menu.  src: reasoned name
extern "C" void UIUtils_PlayMenuSound_char(const char* name);

// Returns the confirm menu's name.  src: reasoned name
extern "C" BSFixedString* InterfaceStrings_QExamineConfirmMenu();

// Shows the menu.  src: reasoned name
extern "C" void UIMessageQueue_AddMessage(BSFixedString* owner, BSFixedString* name, int mode);

// Opens either the cancel or the confirm menu depending on the event state.
// src: reasoned name
void ExamineConfirmMenu_Call(ExamineConfirmMenu* unused, Params* params)
{
    switch (params->state)
    {
    case 1:
        UIUtils_PlayMenuSound_char(str_UIMenuCancel);
        nsExamineConfirmMenu_LastResult = 0;
        break;

    default:
        nsExamineConfirmMenu_LastResult = 1;
        break;
    }

    BSFixedString* manager = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    BSFixedString* name = InterfaceStrings_QExamineConfirmMenu();
    UIMessageQueue_AddMessage(manager, name, UIMT_HIDE);
}
}   // namespace ns_ExamineConfirmMenu_Call

// @f4 0x140b14f90  game/interface/menus/ExamineConfirmMenu.cpp:186
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void ExamineConfirmMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onAcceptPress", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onCancelPress", 1);
}

// @f4 0x140b14fd0  game/interface/menus/ExamineConfirmMenu.cpp:226
namespace ns_ExamineConfirmMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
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

// A kind of HUD mode.  src: PC_PDB_2019 (class name)

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QMessageMode();
}

// SendHUDMessage::PushHudMode  // src: modding community (Buffout 4 PDB) 0x140ae1ff0
void SendHUDMessage_PushHudMode(const HUDModeType& mode);
// SendHUDMessage::PopHudMode  // src: modding community (Buffout 4 PDB) 0x140ae2030
void SendHUDMessage_PopHudMode(const HUDModeType& mode);

// The HUD's colour kinds.  src: PC_PDB_2019 (enum name)
enum HUDColorTypes {
    kHUDColor_Menu = 2,   // src: reasoned
};
// The default alpha of a HUD filter.  src: reasoned
extern const float real_3f800000;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes colorType, float alpha);
};

// A display object of a menu's movie.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // src: PC_PDB_2019 (bound name)
    template <class T, class Source>
    static void make_unique_ptr(std::unique_ptr<T>& object, Source& source);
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

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the menu's movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0x30];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// GameMenuBase)
class GameMenuBase : public IMenu {
public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;   // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;    // +88
    uint8_t pad90[0x50];
};

// The menu that asks to confirm an action at a workbench.  src: PC_PDB_2019 (class name); layout src: reasoned
class ExamineConfirmMenu : public GameMenuBase {
public:
    // What the menu is opened with.  src: PC_PDB_2019 (struct name)
    struct InitData {
        virtual ~InitData();
    };

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

private:
    // src: PC_PDB_2019 (bound name)
    void Initialize(InitData* data);

public:
    Scaleform::GFx::Value ConfirmObj;   // +E0
};

// Handles a message to the confirm menu: opening it finds its confirm clip, colours the menu for the HUD, sets the
// HUD's message mode and fills the menu from the data it came with, which it then frees; closing it ends the
// message mode.
// src: PC_PDB_2019 0x140b14fd0
UI_MESSAGE_RESULTS ExamineConfirmMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Show: {
        menuObj.GetMember("Confirm_mc", &ConfirmObj);
        BSGFxObject::make_unique_ptr(filterHolder, menuObj);
        filterHolder->CreateAndSetFiltersToHUD(kHUDColor_Menu, real_3f800000);
        shaderFXObjects.push_back(filterHolder.get());
        SendHUDMessage_PushHudMode(HUDMode::QMessageMode());
        InitData* data = static_cast<InitData*>(static_cast<BSUIMessageData*>(arMessage.QData())->data2.p);
        Initialize(data);
        delete data;
        break;
    }
    case kMessage_Hide:
        SendHUDMessage_PopHudMode(HUDMode::QMessageMode());
        break;
    default:
        IMenu::ProcessMessage(arMessage);
        break;
    }
    return kMessageResult_Handled;
}
}   // namespace ns_ExamineConfirmMenu_ProcessMessage

// @f4 0x140b15210  game/interface/menus/ExamineConfirmMenu.cpp:290
namespace ns_ExamineConfirmMenu_HandleEvent_ThumbstickEvent {
struct ExamineMenuValue;

bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* objectInterface, void* data, ExamineMenuValue* result, const char* name, const ExamineMenuValue* args,
                   size_t count, bool isDisplayObject) throw();               // the movie's ObjectInterface::Invoke
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, ExamineMenuValue* value, void* data) throw();  // its ObjectRelease

// src: modding community (Scaleform GFx::Value as the game uses it: object interface, type, data). Only what this
// function needs: a uint value, the managed-bit release, the display-object test and Invoke.
struct ExamineMenuValue {
    void* objectInterface;  // 00
    uint32_t type;          // 08 4 = unsigned int; 0x40 = managed
    uint32_t pad0C;
    void* data;             // 10

    ExamineMenuValue(uint32_t value) : objectInterface(0), type(4)
    {
        *reinterpret_cast<uint32_t*>(&data) = value;
    }
    ~ExamineMenuValue()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
        }
    }
    bool IsManagedValue() const
    {
        return ((type >> 6) & 1) != 0;
    }
    bool IsDisplayObject() const
    {
        return (type & 0x8F) == 10;
    }
    bool Invoke(const char* name, ExamineMenuValue* result, const ExamineMenuValue* args, size_t count)
    {
        return Scaleform_GFx_Value_ObjectInterface_Invoke(objectInterface, data, result, name, args, count, IsDisplayObject());
    }
};

// src: reasoned layout from this function: the thumbstick event (its id at +0x30, the stick at +0x40, the direction at +0x44)
struct ExamineThumbstickEvent {
    uint8_t unk00[0x30];
    int eventId;        // 30
    uint8_t unk34[0xc];
    int stick;          // 40 0 = left
    uint32_t direction; // 44
};

// src: RTTI (.?AVExamineConfirmMenu@@, its BSInputEventUser part); fields from this function
struct ExamineConfirmMenuInputView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    ExamineMenuValue menuObject;  // D0 the menu's movie object
};

// src: modding community (BSInputEventUser::OnThumbstickEvent, slot 4) and RTTI (ExamineConfirmMenu). Passes a
// left-thumbstick direction to the menu's movie as onLeftThumbstickInput.
void OnThumbstickEvent(ExamineConfirmMenuInputView* menu, ExamineThumbstickEvent* apEvent)
{
    if (apEvent->eventId == 0xb && apEvent->stick == 0 && apEvent->direction != 0) {
        ExamineMenuValue directionVal(apEvent->direction);
        menu->menuObject.Invoke("onLeftThumbstickInput", 0, &directionVal, 1);
    }
}
}   // namespace ns_ExamineConfirmMenu_HandleEvent_ThumbstickEvent

// @f4 0x140b15390  game/interface/menus/ExamineConfirmMenu.cpp:88
namespace ns_ExamineConfirmMenu_Initialize {
struct Value
{
    void* interfacePtr;
    uint32_t flags;
    uint8_t unk0c[4];
    union
    {
        const char* text;
        uint8_t byteText;
    };
};

struct ArrayElement
{
    void* pointer;
    uint32_t value;
    uint8_t unk0c[4];
};

struct ElementArray
{
    ArrayElement* data;
    uint32_t capacity;
    uint8_t unk0c[4];
    uint32_t count;
    __forceinline ArrayElement* begin() { if (!count) return 0; return data; }
    __forceinline ArrayElement* end() { if (!count) return 0; return data + count; }
};

class ExamineConfirmMenu
{
public:
    struct InitData;
private:
    void Initialize(InitData* apData);
};

struct ExamineConfirmMenu::InitData
{
    uint8_t unk00[8];
    uint8_t confirmQuestion[8];
    uint8_t acceptButtonText[8];
    uint32_t kind;
    uint8_t showCancel;
    uint8_t unk1d[3];
    ElementArray* arrayPtr;
    ElementArray inlineArray;
};
typedef ExamineConfirmMenu::InitData LocalInitData;

struct Menu
{
    uint8_t unk00[0xe0];
    void* interfacePtr;
    uint32_t flags;
    uint8_t unkec[4];
    void* gfxObject;
};

struct Context
{
    LocalInitData* initData;
};

struct Holder
{
    Context* context;
    void* owner;
    Holder() {}
    Holder(Context* c, void* o) : context(c), owner(o) {}
};

static inline bool IsConfirmFlag(uint32_t flags)
{
    return (flags & 0x8f) == 0xa;
}

static inline bool NeedsRelease(uint32_t flags)
{
    return ((uint8_t)(flags >> 6) & 1) != 0;
}


const char* BSFixedString_QString(void* string);
const char* BSFixedStringCS_QString(void* string);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* iface, void* object, const char* name, const Value& value, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* iface, Value* value, const char* text);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* iface, void* object, void* result, const char* name, const Value* args, uint64_t count, bool flag);
int ExamineConfirmMenu_lambda_fb438109_operator_call(void* holder, void* pointer, uint32_t value);
int ExamineConfirmMenu_lambda_739269c8_operator_call(void* holder, const ArrayElement* element);
void BGSTypedFormValuePair_ForEachPair_lambda_880ec738(const Holder& holder, ElementArray* array);

// src: PC_PDB_2019 0x140b15390
void ExamineConfirmMenu::Initialize(InitData* apData)
{
    Menu* menu = reinterpret_cast<Menu*>(this);
    {
    Value value;
    const char* question = BSFixedString_QString(&apData->confirmQuestion);
    void* object = menu->gfxObject;
    void* iface = menu->interfacePtr;
    value.text = question;
    bool flag = IsConfirmFlag(menu->flags);
    value.flags = 6;
    value.interfacePtr = 0;
    Scaleform_GFx_Value_ObjectInterface_SetMember(iface, object, "confirmQuestion", value, flag);
    if (NeedsRelease(value.flags))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.interfacePtr, &value, value.text);

    }
    {
    Value value;
    const char* acceptText = BSFixedStringCS_QString(&apData->acceptButtonText);
    void* object = menu->gfxObject;
    void* iface = menu->interfacePtr;
    value.text = acceptText;
    bool flag = IsConfirmFlag(menu->flags);
    value.interfacePtr = 0;
    value.flags = 6;
    Scaleform_GFx_Value_ObjectInterface_SetMember(iface, object, "acceptButtonText", value, flag);
    if (NeedsRelease(value.flags))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.interfacePtr, &value, value.text);
    }

    switch (apData->kind)
    {
    case 1:
    {
        Context pdata;
        pdata.initData = apData;
        BGSTypedFormValuePair_ForEachPair_lambda_880ec738(Holder(&pdata, menu), pdata.initData->arrayPtr);
        break;
    }
    case 2:
    {
        Context pdata;
        pdata.initData = apData;
        Holder holder;
        holder.owner = menu;
        holder.context = &pdata;
        for (ArrayElement* element = apData->inlineArray.begin(), *end = apData->inlineArray.end(); element != end; ++element)
        {
            ArrayElement temp;
            temp.pointer = element->pointer;
            temp.value = element->value;
            if (ExamineConfirmMenu_lambda_739269c8_operator_call(&holder, &temp) != 1)
                break;
        }
        break;
    }
    case 3:
    {
        Context pdata;
        pdata.initData = apData;
        Holder holder;
        holder.owner = menu;
        holder.context = &pdata;
        ElementArray* pArray = apData->arrayPtr;
        if (pArray != 0)
        {
            for (ArrayElement* element = pArray->begin(), *end = pArray->end(); element != end; ++element)
            {
                if (ExamineConfirmMenu_lambda_fb438109_operator_call(&holder, element->pointer, element->value) == 0)
                    break;
            }
        }
        break;
    }
    }

    void* buildIface = menu->interfacePtr;
    void* buildObject = menu->gfxObject;
    bool buildFlag = IsConfirmFlag(menu->flags);
    Scaleform_GFx_Value_ObjectInterface_Invoke(buildIface, buildObject, 0, "Build", 0, 0, buildFlag);

    if (apData->showCancel == 0)
    {
        Value value;
        value.interfacePtr = 0;
        value.flags = 2;
        value.byteText = 0;
        buildIface = menu->interfacePtr;
        buildObject = menu->gfxObject;
        buildFlag = IsConfirmFlag(menu->flags);
        Scaleform_GFx_Value_ObjectInterface_SetMember(buildIface, buildObject, "hasCancelButton", value, buildFlag);
        if (NeedsRelease(value.flags))
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.interfacePtr, &value, value.text);
    }
}
}   // namespace ns_ExamineConfirmMenu_Initialize

// @f4 0x140b15680  game/interface/menus/ExamineConfirmMenu.cpp:98
namespace ns_ExamineConfirmMenu_lambda_880ec738_operator_call {
struct WorkItem {
    void* form;
    char pad[8];
};

struct WorkArray {
    char pad0[0x28];
    WorkItem* first;
    char pad1[8];
    unsigned int count;
};

struct FormHolder {
    WorkArray* work;
};

struct ExamineForm {
    FormHolder* holder;
    void* sourceFiles;
};

struct SearchContext {
    void** needed;
    void** sourceFiles;
    int* count;
};

extern "C" int ExamineConfirmMenu_lambda_bf116c57_operator_call(SearchContext* ctx, WorkItem* item);

extern "C" __int64 ExamineConfirmMenu_lambda_880ec738_operator_call(ExamineForm* apForm, void* aNeeded, int a3)
{
    WorkItem* end = nullptr;
    SearchContext ctx;
    void*& apForma = aNeeded;
    WorkItem* cur = end;
    ctx.needed = &apForma;
    ctx.sourceFiles = &apForm->sourceFiles;
    int count = a3;
    ctx.count = &count;

    WorkArray*& work = apForm->holder->work;
    unsigned int n = work->count;
    if (n) {
        cur = work->first;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        WorkItem*& t1 = cur;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        end = n + t1;
        std::atomic_signal_fence(std::memory_order_seq_cst);
    }
    while (1) {
        WorkItem* t0 = end;
        WorkItem*& t6 = t0;
        WorkItem* t8 = t6;
        WorkItem*& t9 = cur;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        WorkItem*& t7 = t9;
        WorkItem* t10 = t8;
        if (cur == t10)
            break;
        WorkItem*& t3 = cur;
        WorkItem*& t4 = t7;
        WorkItem*& t2 = t4;
        if (ExamineConfirmMenu_lambda_bf116c57_operator_call(&ctx, t2) != 1)
            break;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        cur = t3 + 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineConfirmMenu_lambda_880ec738_operator_call

// @f4 0x140b15df0  game/interface/menus/ExamineConfirmMenu.cpp:100
namespace ns_ExamineConfirmMenu_lambda_bf116c57_operator_call {
struct MovieValue;
struct ObjectInterface;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(ObjectInterface*, MovieValue*, void*);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface*, void*, MovieValue*, const char*, const MovieValue*, size_t, bool);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, UInt = 4, String = 6, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union { void* object; const char* string; uint32_t integer; } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(const char* value) : objectInterface(0), type(String) { data.string = value; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    bool Managed() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Release() {
        if (Managed()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Copy(const MovieValue& source) {
        Release();
        type = source.type;
        data.object = source.data.object;
        movieState = source.movieState;
        if (Managed()) {
            objectInterface = source.objectInterface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(objectInterface, this, data.object);
        }
    }
    void SetArg(MovieValue& source) {
        Copy(source);
        source.Release();
    }
    void Invoke(const MovieValue* args) {
        Scaleform_GFx_Value_ObjectInterface_Invoke(objectInterface, data.object, 0, "AddComponentSource", args, 4, (type & Mask) == DisplayObject);
    }
};

struct FullName;
struct NameMethods { void* componentMethods[8]; const char* (*getName)(FullName*); };
struct FullName { NameMethods* methods; };
struct ComponentArray;
struct BaseForm {
    unsigned char formHeader[0x1a];
    uint8_t formType;
};
struct MiscItem : BaseForm {
    unsigned char modelData[0x68 - sizeof(BaseForm)];
    FullName fullName;
    unsigned char itemData[0x158 - 0x70];
    ComponentArray* components;
};
struct InventoryItem { BaseForm* object; uint32_t count; };
struct CraftingMenu { unsigned char menuState[0xe0]; MovieValue componentList; };
struct ComponentVisitor { BaseForm** component; CraftingMenu** menu; int32_t* remaining; };
const char* TESFullName_GetFullName_TESForm(BaseForm*);
int32_t BGSTypedFormValuePair_GetFormValue(ComponentArray*, BaseForm*);
int32_t ExamineConfirmMenu_lambda_bf116c57_operator_call(ComponentVisitor* visitor, InventoryItem* arTuple) {
    BaseForm* requested = *visitor->component;
    BaseForm* object = arTuple->object;
    if (object == requested) {
        MovieValue args[4];
        { MovieValue name(TESFullName_GetFullName_TESForm(requested)); args[0].SetArg(name); }
        { MovieValue count(arTuple->count); args[1].SetArg(count); }
        { MovieValue sourceName(""); args[2].SetArg(sourceName); }
        { MovieValue quantity(0u); args[3].SetArg(quantity); }
        (*visitor->menu)->componentList.Invoke(args);
        MovieValue* end = args + 4;
        for (int i = 3; i >= 0; --i) (--end)->Release();
    } else if (object->formType == 0x23) {
        MiscItem* source = static_cast<MiscItem*>(object);
        int32_t count = BGSTypedFormValuePair_GetFormValue(source->components, requested) * arTuple->count;
        if (count) {
            if (count > *visitor->remaining) count = *visitor->remaining;
            MovieValue args[4];
            { MovieValue name(source->fullName.methods->getName(&source->fullName)); args[0].SetArg(name); }
            { MovieValue stackCount(arTuple->count); args[1].SetArg(stackCount); }
            { MovieValue componentName(TESFullName_GetFullName_TESForm(*visitor->component)); args[2].SetArg(componentName); }
            { MovieValue quantity(static_cast<uint32_t>(count)); args[3].SetArg(quantity); }
            (*visitor->menu)->componentList.Invoke(args);
            *visitor->remaining -= count;
            MovieValue* end = args + 4;
            for (int i = 3; i >= 0; --i) (--end)->Release();
        }
    }
    return *visitor->remaining != 0;
}
}   // namespace ns_ExamineConfirmMenu_lambda_bf116c57_operator_call

// @f4 0x140b16420  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExamineConfirmMenu_lambda_e58296b9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineConfirmMenu_lambda_e58296b9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ExamineConfirmMenu_lambda_e58296b9_operator_call

// @f4 0x140b164a0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineConfirmMenu_lambda_c56ecb9e_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140b16530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineConfirmMenu_lambda_d9a41000_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ExamineConfirmMenu_lambda_d9a41000_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ExamineConfirmMenu_lambda_d9a41000_operator_call

// @f4 0x140b16580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineConfirmMenu_lambda_d9a41000_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExamineConfirmMenu_lambda_d9a41000_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ExamineConfirmMenu_lambda_d9a41000_helper_func_cdecl

// @f4 0x140b16600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineConfirmMenu_lambda_84e8574b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ExamineConfirmMenu_lambda_84e8574b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ExamineConfirmMenu_lambda_84e8574b_operator_call

// @f4 0x140b16620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineConfirmMenu_lambda_84e8574b_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ExamineConfirmMenu_lambda_84e8574b_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ExamineConfirmMenu_lambda_84e8574b_helper_func_cdecl

// @f4 0x140b16650  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_ExamineConfirmMenu {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown {
public:
    Unknown_Iterator<const Unknown_Item> begin() const
    {
        const Unknown_Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<const Unknown_Item>(first);
    }
    Unknown_Iterator<const Unknown_Item> end() const
    {
        const Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<const Unknown_Item>(last);
    }

    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }
    Unknown_Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize_BSTTuple_TESBoundObject(uint32_t count);

    void Push(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo_ExamineConfirmMenu(const Unknown& source, Unknown& arDestArray)
{
    if (arDestArray.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            arDestArray[i++] = item;
        }
        arDestArray.BSTArray_SetSize_BSTTuple_TESBoundObject(source.base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < source.base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, source.base.size, 16);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : source) {
        if (i < count) {
            arDestArray[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_ExamineConfirmMenu

// @f4 0x140b167e0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_739269c8 {
struct FormEntry {
    __forceinline FormEntry(const FormEntry& other) : form(other.form), count(other.count) {}

    void* form;
    uint32_t count;
};

struct EntryVisitor;
uint32_t ExamineConfirmMenu_lambda_739269c8_operator_call(EntryVisitor* visitor, FormEntry entry);

struct FormEntryArray {
    FormEntry* begin() { return size == 0 ? 0 : data; }
    FormEntry* end() { return size ? data + size : 0; }

    uint32_t BSTArray_ForEach_lambda_739269c8(EntryVisitor* visitor);

    FormEntry* data;
    uint64_t unk08;
    uint32_t size;
};

// Visits each entry until the visitor stops (returns != 1).
uint32_t FormEntryArray::BSTArray_ForEach_lambda_739269c8(EntryVisitor* functor) {
    uint32_t result = 1;
    for (FormEntry* it = begin(), *last = end(); it != last; ++it) {
        result = ExamineConfirmMenu_lambda_739269c8_operator_call(functor, *it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_739269c8

// @f4 0x140b16860  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_bf116c57 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t ExamineConfirmMenu_lambda_bf116c57_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_lambda_bf116c57(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ExamineConfirmMenu_lambda_bf116c57_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_bf116c57

// @f4 0x140b168d0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_880ec738 {
// addr: 0x140b168d0
// src: public symbol name, PC_PDB_2019 0x140b168d0

class TESForm;

struct FormValue
{
    unsigned int value;                     // 0x00
};

struct FormValuePair
{
    TESForm* pForm;               // 0x00
    FormValue kValue;             // 0x08
};

struct PairIterator
{
    FormValuePair* pCurrent;      // 0x00

    PairIterator(FormValuePair* apCurrent) : pCurrent(apCurrent) {}
    FormValuePair& operator*() const { return *pCurrent; }
    PairIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const PairIterator& arOther) const { return pCurrent != arOther.pCurrent; }
};

struct PairArray
{
    FormValuePair* pData;         // 0x00
    unsigned int uiCapacity;                // 0x08
    unsigned int uiPad0c;                   // 0x0c
    unsigned int uiSize;                    // 0x10

    PairIterator begin() const { return PairIterator(uiSize == 0 ? 0 : pData); }
    PairIterator end() const { return PairIterator(uiSize == 0 ? 0 : pData + uiSize); }
};

struct PairOwner
{
    char unk00[0x28];
    PairArray kPairs;             // 0x28
};

struct PairOwnerHolder
{
    PairOwner* pOwner;            // 0x00
};

struct InnerFunctor
{
    TESForm** ppForm;             // 0x00
    void* const* ppCapture;                 // 0x08
    FormValue* pValue;            // 0x10
};

int ExamineConfirmMenu_lambda_bf116c57_operator_call(InnerFunctor* apFunc, const FormValuePair* apPair);

struct OuterFunctor
{
    PairOwnerHolder* pHolder;     // 0x00
    void* pCapture;                         // 0x08

    void operator()(FormValue aValue, TESForm* apForm) const
    {
        InnerFunctor kInner = { &apForm, &pCapture, &aValue };
        const PairArray& arPairs = pHolder->pOwner->kPairs;
        for (PairIterator iter = arPairs.begin(), last = arPairs.end(); iter != last; ++iter)
        {
            if (ExamineConfirmMenu_lambda_bf116c57_operator_call(&kInner, &*iter) != 1)
                break;
        }
    }
};

class BGSTypedFormValuePair
{
public:
    static void BGSTypedFormValuePair_ForEachPair_lambda_880ec738(const OuterFunctor& arFunc, const PairArray* apPairs);
};

void BGSTypedFormValuePair::BGSTypedFormValuePair_ForEachPair_lambda_880ec738(const OuterFunctor& arFunc, const PairArray* apPairs)
{
    if (!apPairs)
        return;

    for (PairIterator iter = apPairs->begin(), last = apPairs->end(); iter != last; ++iter)
        arFunc((*iter).kValue, (*iter).pForm);
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_880ec738

// @f4 0x140b169e0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_fb438109 {
extern "C" int ExamineConfirmMenu_lambda_fb438109_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_fb438109(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineConfirmMenu_lambda_fb438109_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_fb438109

// @f4 0x140b16a50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ExamineConfirmMenu {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_ExamineConfirmMenu(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExamineConfirmMenu

// @f4 0x140b16ac0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ExamineConfirmMenu {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_ExamineConfirmMenu(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ExamineConfirmMenu

// @f4 0x140b16b80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_ExamineConfirmMenu {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_ExamineConfirmMenu(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_ExamineConfirmMenu

// @f4 0x140b16c70  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ExamineConfirmMenu creator with the UI, creating the UI on first use.  src: STRING "ExamineConfirmMenu"
Registration* TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "ExamineConfirmMenu", TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_ctor

// @f4 0x140b16d10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ExamineConfirmMenu {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_ExamineConfirmMenu(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_ExamineConfirmMenu(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_ExamineConfirmMenu(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_ExamineConfirmMenu

// @f4 0x140b16e00  game/interface/menus/ExamineConfirmMenu.h:72
namespace ns_ExamineConfirmMenu_InitData_dtor {
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
extern char ExamineConfirmMenu_InitData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineConfirmMenu_InitData_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x10) - 0x10)) = ExamineConfirmMenu_InitData_vftable;
    BSFixedStringCS_dtor((self + 0x10));
    BSFixedString_dtor((self + 0x8));
}
}   // namespace ns_ExamineConfirmMenu_InitData_dtor

// @f4 0x140b16e30
namespace ns_ExamineConfirmMenu_InitDataBuild_dtor {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    void* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    void* pData;
};

class TESBoundObject;
struct BGSTypedFormValuePair { union SharedVal { unsigned int i; float f; }; };
template <class A, class B> struct BSTTuple { A first; B second; };

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T, class A>
class BSTArray_Stand : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~BSTArray_Stand() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class ExamineConfirmMenu
{
public:
    struct InitData
    {
        virtual ~InitData() throw() {}

        BSFixedString strName;      // 0x08
        BSFixedStringCS strSound;   // 0x10
        int iType;                  // 0x18
        bool bFlag;                 // 0x1c
        char pad1d[3];
    };

    struct __declspec(novtable) InitDataBuild : public InitData
    {
        virtual ~InitDataBuild() throw();

        const void* rRequiredItemsA;    // 0x20
        BSTArray_Stand<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator> ConsumedItemsA;  // 0x28
    };
};

// src: PC_PDB_2019 0x140b16e30
ExamineConfirmMenu::InitDataBuild::~InitDataBuild() throw()
{
}
}   // namespace ns_ExamineConfirmMenu_InitDataBuild_dtor

// @f4 0x140b16e90
namespace ns_ExamineConfirmMenu_InitDataRepairFailure_dtor {
void BSTScatterTableBase_dtor_ExamineConfirmMenu(char*);
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
extern char ExamineConfirmMenu_InitData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineConfirmMenu_InitDataRepairFailure_dtor(char* self)
{
    BSTScatterTableBase_dtor_ExamineConfirmMenu((self + 0x30));
    *reinterpret_cast<char**>(self) = ExamineConfirmMenu_InitData_vftable;
    BSFixedStringCS_dtor((self + 0x10));
    BSFixedString_dtor((self + 0x8));
}
}   // namespace ns_ExamineConfirmMenu_InitDataRepairFailure_dtor

// @f4 0x140b16f38
struct ExamineConfirmMenuPrimaryBase {
    virtual ~ExamineConfirmMenuPrimaryBase();
    char pad[0x8];
};

struct ExamineConfirmMenuSecondaryBase {
    virtual ~ExamineConfirmMenuSecondaryBase();
};



template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ExamineConfirmMenu>();

// @f4 0x140b16f50
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_ExamineConfirmMenu(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140b16fa0
#pragma push_macro("LocalGameMenuBase")
#pragma push_macro("LocalObjectInterface")
#pragma push_macro("LocalValue")
namespace ns_ExamineConfirmMenu_scalar_deleting_dtor {
// addr: 0x140b16fa0
// src: RTTI, PC_PDB_2019 0x140b16fa0

#define LocalValue Value
#define LocalObjectInterface ObjectInterface
#define LocalGameMenuBase GameMenuBase

// ExamineConfirmMenu scalar deleting destructor: restores vtables, releases the confirm value,
// runs the base destructor, then optionally frees the object.

namespace Scaleform { namespace GFx {
class LocalValue {
public:
    class LocalObjectInterface {
    public:
        void ObjectRelease(LocalValue* apVal, void* apData);
    };
    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void Clear()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    LocalObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t pad;
    void* mValue;
};
} }

class MemoryHeap {
public:
    virtual void v00(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v09(); virtual void v0a(); virtual void Realloc();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* ExamineConfirmMenu_vftable_SWFToCodeFunctionHandler[];
extern void* ExamineConfirmMenu_vftable_BSInputEventUser[];

class LocalGameMenuBase {
public:
    uint8_t unk08[0xe0 - 0x08];
protected:
    virtual ~LocalGameMenuBase();
};

class ExamineConfirmMenu : public LocalGameMenuBase {
public:
    Scaleform::GFx::LocalValue ConfirmObj;
    uint8_t unk100[0x20];
    void* ExamineConfirmMenu_scalar_deleting_dtor(uint32_t flags);
    ~ExamineConfirmMenu();
};

void* ExamineConfirmMenu::ExamineConfirmMenu_scalar_deleting_dtor(uint32_t flags)
{
    *(void***)this = ExamineConfirmMenu_vftable_SWFToCodeFunctionHandler;
    *(void***)((uint8_t*)this + 0x10) = ExamineConfirmMenu_vftable_BSInputEventUser;
    ConfirmObj.Clear();
    this->GameMenuBase::~LocalGameMenuBase();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_ExamineConfirmMenu_scalar_deleting_dtor
#pragma pop_macro("LocalGameMenuBase")
#pragma pop_macro("LocalObjectInterface")
#pragma pop_macro("LocalValue")

// @f4 0x140b17030
namespace ns_ExamineConfirmMenu_InitData_scalar_deleting_dtor {
extern "C" void* ExamineConfirmMenu_InitData_vftable;
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct InitData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" InitData* ExamineConfirmMenu_InitData_scalar_deleting_dtor(InitData* self, uint32_t flags)
{
    self->vtable = &ExamineConfirmMenu_InitData_vftable;
    BSFixedStringCS_dtor(&self->unk10);
    BSFixedString_dtor(&self->unk08);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_ExamineConfirmMenu_InitData_scalar_deleting_dtor

// @f4 0x140b170a0
namespace ns_ExamineConfirmMenu_InitDataBuild_scalar_deleting_dtor {
struct InitDataBuild;

struct InitDataBuild
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    void* ConsumedItemsA_pBuffer; // +0x28
    uint8_t pad30[0x8];
    int ConsumedItemsA_iSize; // +0x38
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ExamineConfirmMenu_InitData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, InitDataBuild*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);

InitDataBuild* ExamineConfirmMenu_InitDataBuild_scalar_deleting_dtor(InitDataBuild* apArg1, int apArg2)
{
    if (apArg1->ConsumedItemsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->ConsumedItemsA_pBuffer, apArg2);
        apArg1->ConsumedItemsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ConsumedItemsA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->ConsumedItemsA_pBuffer);
    apArg1->m0 = ExamineConfirmMenu_InitData_vftable;
    BSFixedStringCS_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_ExamineConfirmMenu_InitDataBuild_scalar_deleting_dtor

// @f4 0x140b17140
namespace ns_ExamineConfirmMenu_InitDataRepairFailure_scalar_deleting_dtor {
struct InitDataRepairFailure;

struct InitDataRepairFailure
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    unsigned char m30; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ExamineConfirmMenu_InitData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_dtor_ExamineConfirmMenu(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);

void* ExamineConfirmMenu_InitDataRepairFailure_scalar_deleting_dtor(InitDataRepairFailure* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_ExamineConfirmMenu(&apArg1->m30, apArg2);
    apArg1->m0 = ExamineConfirmMenu_InitData_vftable;
    BSFixedStringCS_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_ExamineConfirmMenu_InitDataRepairFailure_scalar_deleting_dtor

// @f4 0x140b171c0
namespace ns_ExamineConfirmMenu_InitDataScrap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ExamineConfirmMenu_InitDataScrap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExamineConfirmMenu_InitDataScrap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ExamineConfirmMenu_InitDataScrap_dtor(apArg1, apArg2);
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
}   // namespace ns_ExamineConfirmMenu_InitDataScrap_scalar_deleting_dtor

// @f4 0x140b172a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExamineConfirmMenu {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ExamineConfirmMenu(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExamineConfirmMenu

// @f4 0x140b17300  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_ExamineConfirmMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_ExamineConfirmMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}

// @f4 0x140b17360  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_ExamineConfirmMenu(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x140b17450  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ExamineConfirmMenu {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ExamineConfirmMenu()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ExamineConfirmMenu

// @f4 0x140b17460  bsdevices/UserEventDefines.h:100
namespace ns_UserEvents_QAccept {
extern int UserEvents_QAccept_local_static_guard;
extern unsigned char UserEvents_QAccept_AcceptStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QAccept_AcceptStr();

void* UserEvents_QAccept()
{
    if ((UserEvents_QAccept_local_static_guard & 1) == 0)
    {
        UserEvents_QAccept_local_static_guard = UserEvents_QAccept_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QAccept_AcceptStr, "Accept");
        atexit_atonexit(atexit_UserEvents_QAccept_AcceptStr);
    }
    return UserEvents_QAccept_AcceptStr;
}
}   // namespace ns_UserEvents_QAccept

// @f4 0x140b174e0  bsdevices/UserEventDefines.h:129
namespace ns_UserEvents_QLeftStick {
extern int UserEvents_QLeftStick_local_static_guard;
extern unsigned char UserEvents_QLeftStick_LeftStickStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QLeftStick_LeftStickStr();

void* UserEvents_QLeftStick()
{
    if ((UserEvents_QLeftStick_local_static_guard & 1) == 0)
    {
        UserEvents_QLeftStick_local_static_guard = UserEvents_QLeftStick_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QLeftStick_LeftStickStr, "LeftStick");
        atexit_atonexit(atexit_UserEvents_QLeftStick_LeftStickStr);
    }
    return UserEvents_QLeftStick_LeftStickStr;
}
}   // namespace ns_UserEvents_QLeftStick

// @f4 0x142a835b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu

// @f4 0x142a835e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExamineConfirmMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a835f0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a83640  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu

// @f4 0x142a83650  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExamineConfirmMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExamineConfirmMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExamineConfirmMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExamineConfirmMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExamineConfirmMenu

// @f4 0x142a83660  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ExamineConfirmMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExamineConfirmMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ExamineConfirmMenu, 0);
}

// @f4 0x142a83670  game/interface/menus/ExamineConfirmMenu.cpp:11
namespace ns_init_g_ExamineConfirmMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_CreateMenu();

void init_g_ExamineConfirmMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "ExamineConfirmMenu", TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_ExamineConfirmMenuFactory

// @f4 0x142bcbf10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExamineConfirmMenu

// @f4 0x142bcbf70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExamineConfirmMenu

// @f4 0x142bcbf80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExamineConfirmMenu()
{
}

// @f4 0x142bcbf90
namespace ns_atexit_UserEvents_QAccept_AcceptStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QAccept_AcceptStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QAccept_AcceptStr() { BSFixedString_dtor(&UserEvents_QAccept_AcceptStr); }
}   // namespace ns_atexit_UserEvents_QAccept_AcceptStr

// @f4 0x142bcbfa0
namespace ns_atexit_UserEvents_QLeftStick_LeftStickStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QLeftStick_LeftStickStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QLeftStick_LeftStickStr() { BSFixedString_dtor(&UserEvents_QLeftStick_LeftStickStr); }
}   // namespace ns_atexit_UserEvents_QLeftStick_LeftStickStr
