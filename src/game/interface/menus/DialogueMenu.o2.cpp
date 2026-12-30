// Functions of game/interface/menus/DialogueMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "Setting.h"
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "types/IMenu.h"
#include "enums/HUDColorTypes.h"

// @f4 0x14126b0e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DialogueMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialogueMenu_lambda_3917b636_operator_call

// @f4 0x14126b130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DialogueMenu_lambda_4b841932_operator_call

// @f4 0x14126b780  game/interface/menus/DialogueMenu.cpp:382
struct Object;
bool IMenu_ShouldHandleEvent(Object* object, void* item); // base check
bool BSInputDeviceManager_QUsingGamepad(void* manager);

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

// An entry whose kind sits at 0x10.
struct Item
{
    uint8_t  unk00[0x10];
    uint32_t kind; // 0x10
};

struct Object
{
    bool DialogueMenu_ShouldHandleEvent(Item* item);
};

bool Object::DialogueMenu_ShouldHandleEvent(Item* item)
{
    return IMenu_ShouldHandleEvent(this, item) || (item->kind == 2 && !BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager));
}

// @f4 0x14126ba80  game/interface/menus/DialogueMenu.cpp:278
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void DialogueMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "registerObjects", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onButtonRelease", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "OnSpeechChallengeAnimComplete", 2);
}

// @f4 0x14126bad0  game/interface/menus/DialogueMenu.cpp:288
namespace ns_DialogueMenu_Call {

namespace Scaleform {
namespace GFx {

class Movie;

// A value passed between the game and a Flash movie.  src: PC_PDB_2019 Scaleform::GFx::Value
class Value {
public:
    class ObjectInterface;

    enum ValueType {
        VT_UInt = 4,
        VTC_TypeMask = 0x8f
    };

    union ValueUnion {
        uint32_t UInt;
        void* pData;
    };

    bool IsUInt() const { return (Type & VTC_TypeMask) == VT_UInt; }
    uint32_t GetUInt() const { return mValue.UInt; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A call from a Flash movie into the game.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler::Params
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };
};

}
}

// A display object of a menu movie with shader effects.  src: PC_PDB_2019 BSGFxShaderFXTarget

// src: f4decomp_symbols.json (BSGFxObject::make_unique_ptr)
class BSGFxObject {
public:
    template <class T, class V>
    static void make_unique_ptr(std::unique_ptr<T>& arPtr, V& arValue);
};

enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {
};

// Runs the topics of the current conversation.  src: f4decomp_symbols.json (MenuTopicManager::OnMenuButtonPress)
class MenuTopicManager {
public:
    void OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType);
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSGFxShaderFXTarget*> on the heap allocator.
struct Unknown_Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(BSGFxShaderFXTarget* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSGFxShaderFXTarget*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<BSGFxShaderFXTarget**>(data) + index) BSGFxShaderFXTarget*(item);
    }
};


// src: PC_PDB_2019 GameMenuBase
class ButtonHintBar;
class GameMenuBase : public IMenu {
public:
    Unknown_Array ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    ButtonHintBar* pButtonHintBar_mc;
    uint8_t CachedColorFXInfosA[0x18];
    uint8_t CachedBackgroundFXInfosA[0x18];
    void* CachedQuadsLock;
    const char* MenuHUDMode;
    bool MenuHUDModeSet;
};

// The conversation menu.  src: PC_PDB_2019 DialogueMenu
class DialogueMenu : public GameMenuBase {
public:
    void Call(const Scaleform::GFx::FunctionHandler::Params& params);

protected:
    void OnSpeechChallengeAnimComplete();
    void SetClipColorByDifficulty(BSGFxShaderFXTarget& arTarget, uint8_t aucDifficulty, bool abSelected);

public:

    std::unique_ptr<BSGFxShaderFXTarget> DialogueButtonObjs[4];
    std::unique_ptr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;
};

// Handles the calls of the dialogue movie: 0 registers the four buttons and the speech challenge animation, 1 presses
// a response button, 2 ends the speech challenge animation.  src: PC_PDB_2019 0x14126bad0
void DialogueMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 5) {
            std::unique_ptr<BSGFxShaderFXTarget>* button = DialogueButtonObjs;
            for (uint32_t i = 0; i < 4; ++button, ++i) {
                BSGFxObject::make_unique_ptr(*button, params.pArgs[i]);
                SetClipColorByDifficulty(**button, 0, false);
                ShaderFXObjectsA.Add(button->get());
            }
            BSGFxObject::make_unique_ptr(SpeechChallengeAnimObj, params.pArgs[4]);
            SetClipColorByDifficulty(*SpeechChallengeAnimObj, 0, false);
            ShaderFXObjectsA.Add(SpeechChallengeAnimObj.get());
        }
        break;
    case 1:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < 4) {
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->OnMenuButtonPress(static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(params.pArgs[0].GetUInt()));
        }
        break;
    case 2:
        OnSpeechChallengeAnimComplete();
        break;
    }
}
}   // namespace ns_DialogueMenu_Call

// @f4 0x14126bc80  game/interface/menus/DialogueMenu.cpp:185
namespace ns_DialogueMenu_SetIsLookingAtSpeaker {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A HUD mode.  src: modding community (Buffout 4 PDB)
struct HUDModeType;

namespace HUDMode {
// HUDMode::QDialogueMode  // src: modding community (Buffout 4 PDB)
HUDModeType& QDialogueMode();
}

namespace SendHUDMessage {
// SendHUDMessage::SetHUDMode  // src: modding community (Buffout 4 PDB)
void SetHUDMode(HUDModeType& mode, bool on);
}

// The dialogue menu.  src: RTTI
class DialogueMenu {
public:
    // DialogueMenu::SetIsLookingAtSpeaker  // src: modding community (Buffout 4 PDB)
    void SetIsLookingAtSpeaker(bool looking);
    // DialogueMenu::UpdateInputContext  // src: modding community (Buffout 4 PDB)
    void UpdateInputContext();

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    uint8_t pad040[0x124];  // src: reasoned (the flag is at +0x164)
    bool isLookingAtSpeaker;
};

// The menu is usable only while the player looks at the speaker; the dialogue HUD mode follows it.
void DialogueMenu::SetIsLookingAtSpeaker(bool aIsLookingAtPlayer)
{
    if (isLookingAtSpeaker != aIsLookingAtPlayer) {
        isLookingAtSpeaker = aIsLookingAtPlayer;
        menuObj.Invoke(aIsLookingAtPlayer ? "EnableMenu" : "DisableMenu", 0, 0, 0);
        SendHUDMessage::SetHUDMode(HUDMode::QDialogueMode(), isLookingAtSpeaker);
        UpdateInputContext();
    }
}
}   // namespace ns_DialogueMenu_SetIsLookingAtSpeaker

// @f4 0x14126bd10  game/interface/menus/DialogueMenu.cpp:325
struct ColorEffect;

extern uint32_t iDialogueSC_Easy_TintR_uValue_str;
extern uint32_t iDialogueSC_Easy_TintG_uValue_str;
extern uint32_t iDialogueSC_Easy_TintB_uValue_str;
extern uint32_t iDialogueSC_Med_TintR_uValue_str;
extern uint32_t iDialogueSC_Med_TintG_uValue_str;
extern uint32_t iDialogueSC_Med_TintB_uValue_str;
extern uint32_t iDialogueSC_Hard_TintR_uValue_str;
extern uint32_t iDialogueSC_Hard_TintG_uValue_str;
extern uint32_t iDialogueSC_Hard_TintB_uValue_str;

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(ColorEffect* effect, uint32_t preset, float strength);
void BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint(ColorEffect* effect, uint32_t red, uint32_t green, uint32_t blue, float strength);

struct EffectController
{
    void DialogueMenu_SetClipColorByDifficulty(ColorEffect* effect, uint8_t palette, bool dimmed);
};

void EffectController::DialogueMenu_SetClipColorByDifficulty(ColorEffect* effect, uint8_t palette, bool dimmed)
{
    const float strength = dimmed ? 0.4f : 1.0f;
    switch (palette)
    {
        case 0:
            return BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(effect, GAMEPLAY_HUD_COLOR, strength);
        case 1:
        case 4:
        case 5:
            BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint(effect, iDialogueSC_Easy_TintR_uValue_str, iDialogueSC_Easy_TintG_uValue_str, iDialogueSC_Easy_TintB_uValue_str, strength);
            break;
        case 2:
        case 6:
            BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint(effect, iDialogueSC_Med_TintR_uValue_str, iDialogueSC_Med_TintG_uValue_str, iDialogueSC_Med_TintB_uValue_str, strength);
            break;
        case 3:
        case 7:
            BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint(effect, iDialogueSC_Hard_TintR_uValue_str, iDialogueSC_Hard_TintG_uValue_str, iDialogueSC_Hard_TintB_uValue_str, strength);
            break;
    }
}

// @f4 0x14126bf00  game/interface/menus/DialogueMenu.cpp:243
namespace ns_DialogueMenu_OnSpeechChallengeAnimComplete {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct State
{
    void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent() throw();

    char pad00[8];
    union
    {
        struct
        {
            uint8_t flagA;      // 0x08
            uint8_t flagB;      // 0x09
        };
        uint16_t flags;
    };
    char pad0a[2];
    BSSpinLock lock;            // 0x0c
};

class DialogueMenu
{
public:
    void DialogueMenu_OnSpeechChallengeAnimComplete();

    char pad00[0x140];
    State ShowingSpeechChallenge;      // 0x140
};

void DialogueMenu::DialogueMenu_OnSpeechChallengeAnimComplete()
{
    State* s = &ShowingSpeechChallenge;
    BSAutoLock guard(&s->lock);
    if (s->flagB)
        s->flagA = 0;
    else
        { s->flagA = 0; s->flagB = 1; }
    s->BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent();
}
}   // namespace ns_DialogueMenu_OnSpeechChallengeAnimComplete

// @f4 0x14126c100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueMenu_lambda_0bb04cb0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DialogueMenu_lambda_0bb04cb0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialogueMenu_lambda_0bb04cb0_operator_call

// @f4 0x14126c180  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueMenu_lambda_85d4e4bc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DialogueMenu_lambda_85d4e4bc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialogueMenu_lambda_85d4e4bc_operator_call

// @f4 0x14126c210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueMenu_lambda_60169c07_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueMenu_lambda_60169c07_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DialogueMenu_lambda_60169c07_operator_call

// @f4 0x14126c260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueMenu_lambda_60169c07_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueMenu_lambda_60169c07_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DialogueMenu_lambda_60169c07_helper_func_cdecl

// @f4 0x14126c2e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueMenu_lambda_861c666c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DialogueMenu_lambda_861c666c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialogueMenu_lambda_861c666c_operator_call

// @f4 0x14126c300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueMenu_lambda_861c666c_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool DialogueMenu_lambda_861c666c_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialogueMenu_lambda_861c666c_helper_func_cdecl

// @f4 0x14126c340  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ShowingDialogueSpeechChallengeAnim {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim[];
Manager* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void* storage, void* source);
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ShowingDialogueSpeechChallengeAnim(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = manager;
    }
    BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowingDialogueSpeechChallengeAnim

// @f4 0x14126c390  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_DialogueMenu {
struct LazyTableKeyHolder {
    uint8_t header[0x10];
    uint8_t key[0x10];
};

struct LazyTableEntry {
    uint8_t header[0x10];
    uint8_t data[0x10];
};

extern LazyTableEntry* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;   // cached result of the lookup
extern LazyTableKeyHolder* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];             // the table searched
LazyTableEntry* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void* table, void* key);
void* BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim(void* data, void* argument);

// src: reasoned name (resolves and caches a table entry on first use, then forwards to it)
void* ForwardToCachedEntry(void* apSink)
{
    LazyTableEntry* entry = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
    if (!entry) {
        entry = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = entry;
    }
    return BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim(entry->data, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_DialogueMenu

// @f4 0x14126c4b0  bsmenu/tmenufactory.h:39
extern unsigned char g_pDialogueMenuNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_DialogueMenu_g_pDialogueMenuNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_DialogueMenu_g_pDialogueMenuNameA_ctor(void* object, void* object2)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, g_pDialogueMenuNameA, TMenuFactory_DialogueMenu_g_pDialogueMenuNameA_CreateMenu, object2);
    return object;
}

// @f4 0x14126c560  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_dtor {
extern "C" void* BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_vftable[];
extern "C" void* BSTEventSink_vftable_ShowingDialogueSpeechChallengeAnim[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern "C" void BSTEventSource_UnregisterSink_ShowingDialogueSpeechChallengeAnim(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_vftable_ShowingDialogueSpeechChallengeAnim;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x1];
    FlagWrap flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VShowingDialogueSpeechChallengeAnim value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim) {
        BSTEventSource_UnregisterSink_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_dtor

// @f4 0x14126c640
namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ShowingDialogueSpeechChallengeAnim;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingDialogueSpeechChallengeAnim@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x14126c690
namespace ns_BSTValueEventSource_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim(void* apArg1, int apArg2)
{
    BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x14126c6f0
extern "C" void DialogueMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *DialogueMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::DialogueMenu_scalar_deleting_dtor(unsigned int flag)
{
    DialogueMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x14126c730  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void* table, char* name);
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent

// @f4 0x14126c8e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify {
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

    void BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_Notify

// @f4 0x14126cc80  bsdevices/UserEventDefines.h:137
namespace ns_UserEvents_QMultiActivateA {
extern int UserEvents_QMultiActivateA_local_static_guard;
extern unsigned char UserEvents_QMultiActivateA_MultiActivateAStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMultiActivateA_MultiActivateAStr();

void* UserEvents_QMultiActivateA()
{
    if ((UserEvents_QMultiActivateA_local_static_guard & 1) == 0)
    {
        UserEvents_QMultiActivateA_local_static_guard = UserEvents_QMultiActivateA_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMultiActivateA_MultiActivateAStr, "MultiActivateA");
        atexit_atonexit(atexit_UserEvents_QMultiActivateA_MultiActivateAStr);
    }
    return UserEvents_QMultiActivateA_MultiActivateAStr;
}
}   // namespace ns_UserEvents_QMultiActivateA

// @f4 0x14126cce0  bsdevices/UserEventDefines.h:138
extern int UserEvents_QMultiActivateB_local_static_guard;
extern unsigned char UserEvents_QMultiActivateB_MultiActivateBStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMultiActivateB_MultiActivateBStr();

void* UserEvents_QMultiActivateB()
{
    if ((UserEvents_QMultiActivateB_local_static_guard & 1) == 0)
    {
        UserEvents_QMultiActivateB_local_static_guard = UserEvents_QMultiActivateB_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMultiActivateB_MultiActivateBStr, "MultiActivateB");
        atexit_atonexit(atexit_UserEvents_QMultiActivateB_MultiActivateBStr);
    }
    return UserEvents_QMultiActivateB_MultiActivateBStr;
}

// @f4 0x14126cd40  bsdevices/UserEventDefines.h:139
namespace ns_UserEvents_QMultiActivateX {
extern int UserEvents_QMultiActivateX_local_static_guard;
extern unsigned char UserEvents_QMultiActivateX_MultiActivateXStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMultiActivateX_MultiActivateXStr();

void* UserEvents_QMultiActivateX()
{
    if ((UserEvents_QMultiActivateX_local_static_guard & 1) == 0)
    {
        UserEvents_QMultiActivateX_local_static_guard = UserEvents_QMultiActivateX_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMultiActivateX_MultiActivateXStr, "MultiActivateX");
        atexit_atonexit(atexit_UserEvents_QMultiActivateX_MultiActivateXStr);
    }
    return UserEvents_QMultiActivateX_MultiActivateXStr;
}
}   // namespace ns_UserEvents_QMultiActivateX

// @f4 0x14126cda0  bsdevices/UserEventDefines.h:140
namespace ns_UserEvents_QMultiActivateY {
extern int UserEvents_QMultiActivateY_local_static_guard;
extern unsigned char UserEvents_QMultiActivateY_MultiActivateYStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMultiActivateY_MultiActivateYStr();

void* UserEvents_QMultiActivateY()
{
    if ((UserEvents_QMultiActivateY_local_static_guard & 1) == 0)
    {
        UserEvents_QMultiActivateY_local_static_guard = UserEvents_QMultiActivateY_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMultiActivateY_MultiActivateYStr, "MultiActivateY");
        atexit_atonexit(atexit_UserEvents_QMultiActivateY_MultiActivateYStr);
    }
    return UserEvents_QMultiActivateY_MultiActivateYStr;
}
}   // namespace ns_UserEvents_QMultiActivateY

// @f4 0x14126ce00  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim {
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
void BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim(RegistrationLists* lists, void* pSink)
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
}   // namespace ns_BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x14126cfb0  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_SetValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_SetValue(ValueSourceFields1* source, const uint8_t* arValue)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *arValue;
    } else {
        source->value = *arValue;
        source->present = true;
    }
    BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_SetValue

// @f4 0x14126d0e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_ShowingDialogueSpeechChallengeAnim {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_ShowingDialogueSpeechChallengeAnim(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x142ac7e80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DialogueMenu {
extern float DEG_1_DialogueMenu;
extern float real_41700000;
extern float DEG_15_DialogueMenu;

void init_DEG_15_DialogueMenu()
{
	DEG_15_DialogueMenu = real_41700000 * DEG_1_DialogueMenu;
}
}   // namespace ns_init_DEG_15_DialogueMenu

// @f4 0x142ac7ea0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_DialogueMenu;
extern float DEG_1_DialogueMenu;

void init_DEG_1_DialogueMenu()
{
    DEG_1_DialogueMenu = DEG_TO_RAD_DialogueMenu;
}

// @f4 0x142ac7ec0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DialogueMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DialogueMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DialogueMenu, 0);
}

// @f4 0x142ac7f30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueMenu {
extern float fHk2BSScaleSC_DialogueMenu;
extern float fBS2HkScaleSC_DialogueMenu;

float init_bhkConvert_fBS2HkScaleSC_DialogueMenu()
{
    fBS2HkScaleSC_DialogueMenu = 1.0f / fHk2BSScaleSC_DialogueMenu;
    return 1.0f / fHk2BSScaleSC_DialogueMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueMenu

// @f4 0x142ac80a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueMenu {
extern float DEG_15_DialogueMenu;
extern float fMaxAngleToConsiderForwardC_DialogueMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueMenu()
{
    fMaxAngleToConsiderForwardC_DialogueMenu = DEG_15_DialogueMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueMenu

// @f4 0x142ac80c0  bspathfinding/MovementDefines.h:205
extern float DEG_1_DialogueMenu;
extern float fSmallAngleS_DialogueMenu;

void init_Movement_Constants_fSmallAngleS_DialogueMenu()
{
    fSmallAngleS_DialogueMenu = DEG_1_DialogueMenu;
}

// @f4 0x142ac80e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueMenu {
extern float DEG_1_DialogueMenu;
extern float fSmallAngleSpeedS_DialogueMenu;

void init_Movement_Constants_fSmallAngleSpeedS_DialogueMenu()
{
    fSmallAngleSpeedS_DialogueMenu = DEG_1_DialogueMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueMenu

// @f4 0x142ac8100  game/interface/menus/DialogueMenu.cpp:37
namespace ns_init_g_DialogueMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_DialogueMenu_g_pDialogueMenuNameA_CreateMenu();

uint64_t init_g_DialogueMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "DialogueMenu", (void*)&TMenuFactory_DialogueMenu_g_pDialogueMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_DialogueMenuFactory

// @f4 0x142ac8800  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueMenu {
extern float fBS2HkScaleSC_DialogueMenu;
extern float vBS2HkScaleSC_DialogueMenu;
extern float vBS2HkScaleSC_m128_f32_1_DialogueMenu;
extern float vBS2HkScaleSC_m128_f32_2_DialogueMenu;

void init_bhkConvert_vBS2HkScaleSC_DialogueMenu()
{
	vBS2HkScaleSC_DialogueMenu = fBS2HkScaleSC_DialogueMenu;
	vBS2HkScaleSC_m128_f32_1_DialogueMenu = fBS2HkScaleSC_DialogueMenu;
	vBS2HkScaleSC_m128_f32_2_DialogueMenu = fBS2HkScaleSC_DialogueMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueMenu

// @f4 0x142ac8830  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_DialogueMenu;
extern float vHk2BSScaleSC_DialogueMenu;
extern float vHk2BSScaleSC_m128_f32_1_DialogueMenu;
extern float vHk2BSScaleSC_m128_f32_2_DialogueMenu;

void init_bhkConvert_vHk2BSScaleSC_DialogueMenu()
{
	vHk2BSScaleSC_DialogueMenu = fHk2BSScaleSC_DialogueMenu;
	vHk2BSScaleSC_m128_f32_1_DialogueMenu = fHk2BSScaleSC_DialogueMenu;
	vHk2BSScaleSC_m128_f32_2_DialogueMenu = fHk2BSScaleSC_DialogueMenu;
}

// @f4 0x142bf1140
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

// @f4 0x142bf11d0
namespace ns_atexit_UserEvents_QMultiActivateA_MultiActivateAStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QMultiActivateA_MultiActivateAStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QMultiActivateA_MultiActivateAStr() { BSFixedString_dtor(&UserEvents_QMultiActivateA_MultiActivateAStr); }
}   // namespace ns_atexit_UserEvents_QMultiActivateA_MultiActivateAStr

// @f4 0x142bf11e0
namespace ns_atexit_UserEvents_QMultiActivateB_MultiActivateBStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QMultiActivateB_MultiActivateBStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QMultiActivateB_MultiActivateBStr() { BSFixedString_dtor(&UserEvents_QMultiActivateB_MultiActivateBStr); }
}   // namespace ns_atexit_UserEvents_QMultiActivateB_MultiActivateBStr

// @f4 0x142bf11f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QMultiActivateX_MultiActivateXStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QMultiActivateX_MultiActivateXStr() { BSFixedString_dtor(&UserEvents_QMultiActivateX_MultiActivateXStr); }

// @f4 0x142bf1200
namespace ns_atexit_UserEvents_QMultiActivateY_MultiActivateYStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QMultiActivateY_MultiActivateYStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QMultiActivateY_MultiActivateYStr() { BSFixedString_dtor(&UserEvents_QMultiActivateY_MultiActivateYStr); }
}   // namespace ns_atexit_UserEvents_QMultiActivateY_MultiActivateYStr
