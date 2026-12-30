// Functions of game/interface/menus/ButtonBarMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "shared/ManagedObject.h"
#include "shared/Member40_Object.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/BSFixedStringCS.h"
#include "types/UIMessage.h"
#include "types/MemoryManager.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/HUDColorTypes.h"
#include "enums/UI_MESSAGE_RESULTS.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140b04c70  game/interface/menus/ButtonBarMenu.cpp:33
namespace ns_nsButtonBarMenu_ShowMenu {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void* InterfaceStrings_QButtonBarMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsButtonBarMenu_ShowMenu()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QButtonBarMenu(), UIMT_SHOW);
}
}   // namespace ns_nsButtonBarMenu_ShowMenu

// @f4 0x140b04ca0  game/interface/menus/ButtonBarMenu.cpp:38
namespace ns_nsButtonBarMenu_HideMenu {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void* InterfaceStrings_QButtonBarMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsButtonBarMenu_HideMenu()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QButtonBarMenu(), UIMT_HIDE);
}
}   // namespace ns_nsButtonBarMenu_HideMenu

// @f4 0x140b04cd0  game/interface/menus/ButtonBarMenu.cpp:43
namespace ns_nsButtonBarMenu_SetButtonHintData {
extern void* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(char* registry, char* base);
void BSTEventSource_ButtonBarMenuUpdateEvent_Notify(void* target, void* value);

struct ValueHolder {
    void* value;
    uint32_t flags;
};

void nsButtonBarMenu_SetButtonHintData(void* arSourceButtonBar)
{
    ValueHolder holder;
    holder.value = arSourceButtonBar;
    holder.flags = 0;

    void* instance = BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;

    if (instance == 0)
    {
        instance = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = instance;
    }

    BSTEventSource_ButtonBarMenuUpdateEvent_Notify((char*)instance + 0x10, &holder);
}
}   // namespace ns_nsButtonBarMenu_SetButtonHintData

// @f4 0x140b04d30  game/interface/menus/ButtonBarMenu.cpp:48
namespace ns_nsButtonBarMenu_HideButtons {
extern "C" void* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent;
extern "C" void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(void* a, void* b);
extern "C" void BSTEventSource_ButtonBarMenuUpdateEvent_Notify(void* a, void* b);

struct Cls {
    void* ptr;
    uint32_t flag;
};

extern "C" void nsButtonBarMenu_HideButtons(void* arSourceButtonBar)
{
    void* p = BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
    Cls local;
    local.ptr = arSourceButtonBar;
    local.flag = 1;
    if (p == nullptr) {
        p = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent, static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = p;
    }
    BSTEventSource_ButtonBarMenuUpdateEvent_Notify(static_cast<uint8_t*>(p) + 0x10, &local);
}
}   // namespace ns_nsButtonBarMenu_HideButtons

// @f4 0x140b04d90  game/interface/menus/ButtonBarMenu.cpp:274
namespace ns_ButtonHintData_ReadValues {
struct ButtonHintData;

struct BSFixedStringCS
{
	char data[0x51];
};

struct ButtonHintData
{
	char pad00[0x40];
	BSFixedStringCS ButtonText;
	unsigned char bButtonDisabled;
	unsigned char bSecondaryButtonDisabled;
	unsigned char bButtonVisible;
	unsigned char bButtonFlashing;
    void ReadValues();
};

extern char str_ButtonText[];
extern char str_ButtonDisabled[];
extern char str_SecondaryButtonDisabled[];
extern char str_ButtonVisible[];
extern char str_ButtonFlashing[];
unsigned __int64 BSGFxObject_GetMemberString(ButtonHintData*, void*);
unsigned __int64 BSFixedStringCS_operator_shl(void*, unsigned __int64);
unsigned char BSGFxObject_GetMemberBool(ButtonHintData*, void*);

void ButtonHintData::ReadValues()
{
	unsigned __int64 memberString = BSGFxObject_GetMemberString(this, str_ButtonText);
	unsigned __int64 r1 = BSFixedStringCS_operator_shl(&ButtonText, memberString);
	unsigned __int64 v0 = r1;
	unsigned char memberBool = BSGFxObject_GetMemberBool(this, str_ButtonDisabled);
	bButtonDisabled = (unsigned char)memberBool;
	unsigned __int64 v1 = memberBool;
	unsigned char memberBool2 = BSGFxObject_GetMemberBool(this, str_SecondaryButtonDisabled);
	bSecondaryButtonDisabled = (unsigned char)memberBool2;
	unsigned __int64 v2 = memberBool2;
	unsigned char memberBool3 = BSGFxObject_GetMemberBool(this, str_ButtonVisible);
	bButtonVisible = (unsigned char)memberBool3;
	unsigned __int64 v3 = memberBool3;
	unsigned char memberBool4 = BSGFxObject_GetMemberBool(this, str_ButtonFlashing);
	unsigned __int64 v4 = memberBool4;
	bButtonFlashing = (unsigned char)v4;
}
}   // namespace ns_ButtonHintData_ReadValues

// @f4 0x140b04e20  game/interface/menus/ButtonBarMenu.cpp:225
namespace ns_ButtonHintData_ctor {
void BSGFxObject_ctor_Scaleform_Value();
char* BSGFxObject_GetMemberString(char*, const char*);
void BSFixedStringCS_ctor_char(char*, char*);
uint32_t BSGFxObject_GetMemberUInt(char*, const char*);
void BSFixedStringCS_ctor(char*);
uint8_t BSGFxObject_GetMemberBool(char*, const char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ButtonHintData_ctor(char* self)
{
    BSGFxObject_ctor_Scaleform_Value();
    char* result2 = BSGFxObject_GetMemberString(self, "PCKey");
    BSFixedStringCS_ctor_char((self + 0x38), result2);
    char* result4 = BSGFxObject_GetMemberString(self, "ButtonText");
    BSFixedStringCS_ctor_char((self + 0x40), result4);
    char* result6 = BSGFxObject_GetMemberString(self, "XenonButton");
    BSFixedStringCS_ctor_char((self + 0x48), result6);
    char* result8 = BSGFxObject_GetMemberString(self, "PSNButton");
    BSFixedStringCS_ctor_char((self + 0x50), result8);
    char* result10 = BSGFxObject_GetMemberString(self, "SecondaryPCKey");
    BSFixedStringCS_ctor_char((self + 0x58), result10);
    char* result12 = BSGFxObject_GetMemberString(self, "SecondaryXenonButton");
    BSFixedStringCS_ctor_char((self + 0x60), result12);
    char* result14 = BSGFxObject_GetMemberString(self, "SecondaryPSNButton");
    BSFixedStringCS_ctor_char((self + 0x68), result14);
    uint32_t result16 = BSGFxObject_GetMemberUInt(self, "Justification");
    *reinterpret_cast<uint32_t*>((self + 0x70)) = result16;
    BSFixedStringCS_ctor((self + 0x78));
    BSFixedStringCS_ctor((self + 0x80));
    char* result19 = BSGFxObject_GetMemberString(self, "DynamicMovieClipName");
    BSFixedStringCS_ctor_char((self + 0x88), result19);
    uint8_t result21 = BSGFxObject_GetMemberBool(self, "hasSecondaryButton");
    *((self + 0x90)) = result21;
    uint8_t result22 = BSGFxObject_GetMemberBool(self, "ButtonDisabled");
    *((self + 0x91)) = result22;
    uint8_t result23 = BSGFxObject_GetMemberBool(self, "SecondaryButtonDisabled");
    *((self + 0x92)) = result23;
    uint8_t result24 = BSGFxObject_GetMemberBool(self, "ButtonVisible");
    *((self + 0x93)) = result24;
    uint8_t result25 = BSGFxObject_GetMemberBool(self, "ButtonFlashing");
    *((self + 0x94)) = result25;
    return self;
}
}   // namespace ns_ButtonHintData_ctor

// @f4 0x140b04fb0  game/interface/menus/ButtonBarMenu.cpp:283
namespace ns_ButtonHintData_ImportValues {
struct ButtonHintData {
    uint64_t pObjectInterface;
    uint64_t unk08;
    uint64_t mValue;
    uint64_t DataAux;
    uint64_t pFunctionsA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t PCKey;
    void* ButtonText;
    uint64_t XenonButton;
    uint64_t PSNButton;
    uint64_t SecondaryPCKey;
    uint64_t SecondaryXenonButton;
    uint64_t SecondaryPSNButton;
    uint64_t unk70;
    uint64_t CallbackFunction;
    uint64_t SecondaryCallbackFunction;
    uint64_t DynamicMovieClipName;
    uint8_t HasSecondaryButton;
    uint8_t bButtonDisabled;
    uint8_t bSecondaryButtonDisabled;
    uint8_t bButtonVisible;
    uint8_t bButtonFlashing;
    void ImportValues(ButtonHintData* source);
};

void BSFixedStringCS_operator_assign(void** dest, void** source);
const char* BSFixedStringCS_QString(void** text);
void BSGFxObject_SetMemberString(ButtonHintData* info, const char* name, const char* value);
void BSGFxObject_SetMemberBool(ButtonHintData* info, const char* name, uint8_t value);

void ButtonHintData::ImportValues(ButtonHintData* arRHS)
{
    BSFixedStringCS_operator_assign(&ButtonText, &arRHS->ButtonText);
    BSGFxObject_SetMemberString(this, "ButtonText", BSFixedStringCS_QString(&ButtonText));
    bButtonDisabled = arRHS->bButtonDisabled;
    BSGFxObject_SetMemberBool(this, "ButtonDisabled", bButtonDisabled);
    bSecondaryButtonDisabled = arRHS->bSecondaryButtonDisabled;
    BSGFxObject_SetMemberBool(this, "SecondaryButtonDisabled", bSecondaryButtonDisabled);
    bButtonVisible = arRHS->bButtonVisible;
    BSGFxObject_SetMemberBool(this, "ButtonVisible", bButtonVisible);
    bButtonFlashing = arRHS->bButtonFlashing;
    BSGFxObject_SetMemberBool(this, "ButtonFlashing", bButtonFlashing);
}
}   // namespace ns_ButtonHintData_ImportValues

// @f4 0x140b05080  game/interface/menus/ButtonBarMenu.cpp:292
namespace ns_ButtonHintData_SetButtonText {
struct ButtonHintData;

struct ButtonHintData
{
	char pad00[0x40];
	Member40_Object k40;
    void SetButtonText();
};

extern char str_ButtonText[];
unsigned __int64 BSFixedStringCS_operator_assign(void*);
unsigned __int64 BSFixedStringCS_QString(void*);
void BSGFxObject_SetMemberString(ButtonHintData*, void*, unsigned __int64);

void ButtonHintData::SetButtonText()
{
	unsigned __int64 k402 = BSFixedStringCS_operator_assign(&k40);
	unsigned __int64 v0 = k402;
	unsigned __int64 k403 = BSFixedStringCS_QString(&k40);
	BSGFxObject_SetMemberString(this, str_ButtonText, k403);
}
}   // namespace ns_ButtonHintData_SetButtonText

// @f4 0x140b050d0  game/interface/menus/ButtonBarMenu.cpp:298
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetButtonDisabled(char* self, uint8_t abDisabled)
{
    *((self + 0x91)) = abDisabled;
    BSGFxObject_SetMemberBool(self, "ButtonDisabled", abDisabled);
}

// @f4 0x140b050f0  game/interface/menus/ButtonBarMenu.cpp:304
namespace ns_ButtonHintData_SetSecondaryButtonDisabled {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetSecondaryButtonDisabled(char* self, bool abDisabled)
{
    *((self + 0x92)) = abDisabled;
    BSGFxObject_SetMemberBool(self, "SecondaryButtonDisabled", abDisabled);
}
}   // namespace ns_ButtonHintData_SetSecondaryButtonDisabled

// @f4 0x140b05110  game/interface/menus/ButtonBarMenu.cpp:310
namespace ns_ButtonHintData_SetButtonVisible {
void BSGFxObject_SetMemberBool(char*, const char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintData_SetButtonVisible(char* self, bool abVisible)
{
    *((self + 0x93)) = abVisible;
    BSGFxObject_SetMemberBool(self, "ButtonVisible", abVisible);
}
}   // namespace ns_ButtonHintData_SetButtonVisible

// @f4 0x140b05130  game/interface/menus/ButtonBarMenu.cpp:316
// ButtonHintData_SetButtonFlashing: sets the button-flashing state and forwards it to the movie's
// "ButtonFlashing" property.

struct FlashingWidget
{
    void ButtonHintData_SetButtonFlashing(bool a_flashing);
    void BSGFxObject_SetMemberBool(const char* a_property, bool a_value);

    unsigned char pad00[0x94];
    bool flashing;
};

void FlashingWidget::ButtonHintData_SetButtonFlashing(bool a_flashing)
{
    flashing = a_flashing;
    BSGFxObject_SetMemberBool("ButtonFlashing", a_flashing);
}

// @f4 0x140b05390  game/interface/menus/ButtonBarMenu.cpp:332
void ButtonHintData_ReadValues(char*);
void ButtonHintData_ImportValues(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonHintDataWithClone_onAnnounceDataChange(char* self)
{
    ButtonHintData_ReadValues(self);
    ButtonHintData_ImportValues((self + 0x98), self);
}

// @f4 0x140b053c0  game/interface/menus/ButtonBarMenu.cpp:338
namespace ns_ButtonHintDataWithClone_onTextClick {
namespace Scaleform { namespace GFx {
class Value;
class FunctionHandler
{
public:
    struct Params;
};
} }

class BSGFxObject
{
public:
    bool Invoke(const char* methodName, Scaleform::GFx::Value* result);
};

class ButtonHintDataWithClone : public BSGFxObject
{
public:
    void onTextClick(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Handler registered under the name "onTextClick": passes the click on to the movie object.
void ButtonHintDataWithClone::onTextClick(const Scaleform::GFx::FunctionHandler::Params&)
{
    Invoke("onTextClick", nullptr);
}
}   // namespace ns_ButtonHintDataWithClone_onTextClick

// @f4 0x140b056d0  game/interface/menus/ButtonBarMenu.cpp:346
namespace ns_ButtonHintDataVector_ctor {
struct Localm28;
struct ButtonHintDataVector;

struct Localm28
{
	char pad00[0x20];
};

struct Member58_Object
{
	char data[0x10];
};

struct Member68_Object
{
	char data[0x8];
};

struct ButtonHintDataVector
{
	char pad00[0x38];
	unsigned __int64 SourceButtons_pObjectInterface;
	unsigned int SourceButtons_Type;
	char pad44[0x14];
	Member58_Object LocalButtonA;
	Member68_Object k68;
};

extern char str_Vector_Shared_AS3_BSButtonHintData[];
unsigned __int64 BSGFxObject_BSGFxObjectInit_ctor(void*, void*, unsigned int, unsigned int);
void BSGFxObject_ctor_BSGFxObjectInit(ButtonHintDataVector*, unsigned __int64, unsigned __int64);
void BSFixedStringCS_dtor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);

ButtonHintDataVector* ButtonHintDataVector_ctor(ButtonHintDataVector* apThis, unsigned __int64 arParentMovie)
{
	Localm28 kLocalm28;
	unsigned __int64 r0 = BSGFxObject_BSGFxObjectInit_ctor(&kLocalm28, str_Vector_Shared_AS3_BSButtonHintData, 0, 0);
	BSGFxObject_ctor_BSGFxObjectInit(apThis, arParentMovie, r0);
	BSFixedStringCS_dtor(&kLocalm28);
	apThis->SourceButtons_pObjectInterface = 0;
	apThis->SourceButtons_Type = 0;
	BSTArrayHeapAllocator_ctor(&apThis->LocalButtonA);
	BSTArrayBase_ctor(&apThis->k68);
	return apThis;
}
}   // namespace ns_ButtonHintDataVector_ctor

// @f4 0x140b05a20  game/interface/menus/ButtonBarMenu.cpp:366
namespace ns_ButtonHintDataVector_ClearSourceButtons {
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
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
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

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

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
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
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

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool BSGFxObject_Invoke_uint(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);
    // BSGFxObject::ClearElements  // src: modding community (Buffout 4 PDB)
    void ClearElements();
};

// One button hint.  src: modding community (Buffout 4 PDB)
struct ButtonHintDataWithClone;

// The button hints of a menu: a movie array of buttons.  src: modding community (Buffout 4 PDB)
class ButtonHintDataVector : public BSGFxObject {
public:
    // The hints, each owned by the array.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct HintArray {
        // BSTArray<std::unique_ptr<ButtonHintDataWithClone>,BSTArrayHeapAllocator>::Clear  // src: modding community (Buffout 4 PDB)
        void BSTArray_Clear_ButtonHintDataWithClone(bool freeMemory);

        uint8_t storage[0x18];
    };

    // ButtonHintDataVector::ClearSourceButtons  // src: modding community (Buffout 4 PDB)
    void ClearSourceButtons();

    uint8_t pad020[0x18];  // src: reasoned (the source buttons start at +0x38)
    Scaleform::GFx::Value sourceButtons;
    HintArray hints;  // src: reasoned (+0x58)
};

// Forgets the source buttons and every hint, then empties the movie array.
void ButtonHintDataVector::ClearSourceButtons()
{
    sourceButtons.SetUndefined();
    hints.BSTArray_Clear_ButtonHintDataWithClone(false);
    ClearElements();
}
}   // namespace ns_ButtonHintDataVector_ClearSourceButtons

// @f4 0x140b05a80  game/interface/menus/ButtonBarMenu.cpp:57
namespace ns_ButtonBarMenu_ctor {
class ButtonBarMenuUpdateEvent;

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent[0x68];
}

void GameMenuBase_ctor(void* menu);
void BSTValueEventSink_SaveLoadMessageStringEvent_ctor(void* sink);
bool BSScaleformManager_LoadMovie(void* scaleformMgr, void* menu, void* moviePtr, const char* menuName, const char* rootPath, uint32_t scaleMode, float backgroundAlpha);
void BSGFxObject_make_unique_ptr_ButtonHintDataVector_Scaleform_GFx_Movie(void* targetPtr, void* movie);
void BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void* filterHolderPtr, void* menuObj);
void GameMenuBase_SetUpButtonBar(void* menu, void* filterHolder, const char* path, uint32_t colorType);
void BSGFxObject_make_unique_ptr_char_36(void* targetPtr, void* filterHolder, const char* path);
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* shaderFXTarget, uint32_t colorType, float alpha);
void* BSGFxDisplayObjectScopedUpdate_ctor(void* displayInfo, void* displayObject);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void* displayInfo, bool visible);
void BSGFxDisplayObjectScopedUpdate_dtor(void* displayInfo);
void BSGFxObject_make_unique_ptr_BSGFxDisplayObject(void* textFieldPtr, void* parentTarget, const char* path);
void BSGFxDisplayObject_SetText(void* textField, const char* text);
void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(void* storage, void* globalEvent);
void BSTEventSource_ButtonBarMenuUpdateEvent_RegisterSink(void* eventSource, void* eventSink);

struct BSDisplayInfo {
    uint8_t data[0x1c8];
};

struct SaveLoadMessageSink {
    SaveLoadMessageSink() {
        BSTValueEventSink_SaveLoadMessageStringEvent_ctor(this);
    }

    uint8_t data[0x30];
};

struct BSTArrayShaderFXTarget {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void PushBack(BSGFxShaderFXTarget* const& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(BSGFxShaderFXTarget*));
        BSGFxShaderFXTarget** slot = static_cast<BSGFxShaderFXTarget**>(allocator.data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

class __declspec(novtable) GameMenuBase {
public:
    GameMenuBase() {
        GameMenuBase_ctor(this);
    }
    virtual void HandleSWFFunction();
    uint64_t refCountPad;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void HandleInputEvent();
    uint8_t inputEventHandlingEnabled;
    uint8_t pad19[7];
    uint8_t menuObj[0x20];
    void* uiMovie;
    uint64_t customRendererName;
    uint64_t menuName;
    uint32_t menuFlags;
    uint32_t pad5c;
    uint32_t pad60;
    uint8_t depthPriority;
    uint8_t pad65[0xb];
    BSTArrayShaderFXTarget shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    BSGFxShaderFXTarget* buttonHintBar;
    uint8_t pad98[0x48];
};

template <class T>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent();
};

class ButtonHintDataVector;
class ButtonBarMenu : public GameMenuBase, public BSInputEventUser, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    ButtonBarMenu();

    ButtonHintDataVector* codeObject;
    BSGFxShaderFXTarget* messageHolder;
    BSGFxDisplayObject* messageTextField;
    SaveLoadMessageSink saveLoadMessageSink;
    bool showingMessage;
};

// src: RTTI
ButtonBarMenu::ButtonBarMenu()
    : codeObject(0),
      messageHolder(0),
      messageTextField(0),
      saveLoadMessageSink()
{
    menuFlags |= 0x80c900;
    showingMessage = false;
    depthPriority = 0x10;
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, this, &uiMovie, "ButtonBarMenu", "root1", 2, 0.0f);
    BSGFxObject_make_unique_ptr_ButtonHintDataVector_Scaleform_GFx_Movie(&codeObject, uiMovie);
    BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&filterHolder, menuObj);
    BSGFxShaderFXTarget* holder = filterHolder;
    GameMenuBase_SetUpButtonBar(this, holder, "ButtonBarHolder_mc.ButtonHintBar_mc", GAMEPLAY_HUD_COLOR);
    BSGFxObject_make_unique_ptr_char_36(&messageHolder, holder, "PromptMenuPanel_mc.MessageHolder_mc");

    BSGFxShaderFXTarget* msgHolder = messageHolder;
    shaderFXObjects.PushBack(msgHolder);

    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(msgHolder, GAMEPLAY_HUD_COLOR, 1.0f);

#ifdef __clang__
    // ScopedUpdate constructs two DisplayInfo objects with aligned matrices.
    alignas(16) unsigned char displayInfo[0x1d0];
#else
    BSDisplayInfo displayInfo;
#endif
    BSGFxDisplayObjectScopedUpdate_SetVisible(BSGFxDisplayObjectScopedUpdate_ctor(&displayInfo, msgHolder), false);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayInfo);

    BSGFxObject_make_unique_ptr_BSGFxDisplayObject(&messageTextField, msgHolder, "textField");
    BSGFxDisplayObject_SetText(messageTextField, 0);

    void* eventSource = BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
    if (!eventSource) {
        eventSource = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent, static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = eventSource;
    }
    BSTEventSource_ButtonBarMenuUpdateEvent_RegisterSink(static_cast<char*>(eventSource) + 0x10, static_cast<BSTEventSink<ButtonBarMenuUpdateEvent>*>(this));
}
}   // namespace ns_ButtonBarMenu_ctor

// @f4 0x140b05de0  game/interface/menus/ButtonBarMenu.cpp:89
uint64_t BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(uint64_t, uint32_t, float);
uint64_t ButtonHintDataVector_SetSourceButtons(uint64_t, uint64_t);
uint64_t BSGFxObject_Invoke_uint(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(uint64_t, uint64_t, uint64_t);

extern float real_3f800000;
extern unsigned char str_SetButtonHintData[];

void ButtonBarMenu_SetButtonHintData(uint64_t self, uint64_t arSourceButtonBar)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe8);
    const float value2 = real_3f800000;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arSourceButtonBar + 0xa8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x90);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(value4, value3, value2);
    ButtonHintDataVector_SetSourceButtons(value1, arSourceButtonBar + 0xb0);
    localState1.value1 = 0;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    localState1.value2 = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    localState1.value3 = value10;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    localState1.value4 = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if ((static_cast<uint8_t>((value14 >> 6)) & 1) == 0) {
        const uint64_t value15 = *reinterpret_cast<const uint64_t*>(self + 0x90);
        const uint64_t callResult3 = BSGFxObject_Invoke_uint((value15 + 8), reinterpret_cast<uintptr_t>(str_SetButtonHintData), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
        const uint32_t value24 = localState1.value2;
        *reinterpret_cast<uint32_t*>(self + 0x58) = (*reinterpret_cast<const uint32_t*>(self + 0x58) | 0x404);
        if ((static_cast<uint8_t>((value24 >> 6)) & 1) == 0) {
            return;
        }
        const uint64_t value32 = localState1.value3;
        const uint64_t value20 = localState1.value1;
        const uint64_t callResult4 = Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value20, reinterpret_cast<uintptr_t>(&localState1), value32);
        return;
    }
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value1);
    localState1.value1 = value15;
    const uint64_t callResult3 = Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(value15, reinterpret_cast<uintptr_t>(&localState1), value10);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(self + 0x90);
    const uint64_t callResult4 = BSGFxObject_Invoke_uint((value18 + 8), reinterpret_cast<uintptr_t>(str_SetButtonHintData), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value20 = localState1.value2;
    *reinterpret_cast<uint32_t*>(self + 0x58) = (*reinterpret_cast<const uint32_t*>(self + 0x58) | 0x404);
    if ((static_cast<uint8_t>((value20 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value33 = localState1.value3;
    const uint64_t value13 = localState1.value1;
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value13, reinterpret_cast<uintptr_t>(&localState1), value33);
    return;
}

// @f4 0x140b05ed0  game/interface/menus/ButtonBarMenu.cpp:102
namespace ns_ButtonBarMenu_HideButtons {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apVal, void* apData) throw();
        void ObjectRelease(Value* apVal, void* apData) throw();
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* mExtra;

    bool IsManaged() const { return (Type >> 6) & 1; }
    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), mExtra(other.mExtra) {
        if (IsManaged()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue);
        }
    }
    ~Value() {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue);
    }
    void SetUndefined() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    bool operator==(const Value& other) const throw();
};
}
}

class ButtonHintDataWithClone;

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool freeMem) throw();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    void* pFunctionsA_pBuffer;
    void* unknown28;
    void* unknown30;
    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator> hints;

    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count) throw();
    void ClearElements() throw();
};

struct ButtonHintBar {
    char unused[0xb0];
    Scaleform::GFx::Value SourceButtons;
};

struct MovieHolder {
    void* header;
    BSGFxObject root;
};

struct GameMenuBase {
    char unused[0x58];
    unsigned int flags;
    char unused2[0x34];
    struct MovieHolder* movie;
};

struct ButtonBarMenu : GameMenuBase {
    char unused3[0x50];
    BSGFxObject* spButtonHintDataVector;
    char unused4[0x40];
    bool QueueCollectGarbage;
    void HideButtons(const ButtonHintBar& arSourceButtonBar);
};

// src: PC_PDB_2019 0x140b05ed0
void ButtonBarMenu::HideButtons(const ButtonHintBar& arSourceButtonBar) {
    BSGFxObject* hintObject = spButtonHintDataVector;
    if (hintObject->SourceButtons == arSourceButtonBar.SourceButtons) {
        hintObject->SourceButtons.SetUndefined();
        hintObject->hints.Clear(false);
        hintObject->ClearElements();
        Scaleform::GFx::Value gfxParamsA(*hintObject);
        movie->root.Invoke("SetButtonHintData", 0, &gfxParamsA, 1);
        flags &= 0xfffffbfb;
        QueueCollectGarbage = true;
    }
}
}   // namespace ns_ButtonBarMenu_HideButtons

// @f4 0x140b05ff0  game/interface/menus/ButtonBarMenu.cpp:202
struct A2
{
    uint8_t  m_auGap00[8];
    uint32_t m_uField8;
    uint8_t  m_auGap0c[4];
    uint32_t m_uField10;
};

struct Self
{
    uint8_t m_auGap00[0x48];
    uint8_t m_uFlags48;
};

extern "C" bool IMenu_ShouldHandleEvent(void* self, A2* a2);

bool ButtonBarMenu_ShouldHandleEvent(Self* self, A2* apEvent)
{
    return (self->m_uFlags48 & 4) > 0
        && (IMenu_ShouldHandleEvent(self, apEvent)
            || (apEvent->m_uField8 == 1 && apEvent->m_uField10 == 1));
}

// @f4 0x140b06030  game/interface/menus/ButtonBarMenu.cpp:118
namespace ns_ButtonBarMenu_ProcessMessage {

struct ButtonBarMenu;
int IMenu_ProcessMessage(ButtonBarMenu* object, const UIMessage* event);

struct ButtonBarMenu
{
    int ButtonBarMenu_ProcessMessage(UIMessage& event);

    uint8_t unk00[0x58];
    uint8_t flags; // 0x58
};

int ButtonBarMenu::ButtonBarMenu_ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType)
    {
    case UIMT_SHOW:
    case UIMT_HIDE:
        return UIMR_HANDLED;
    case UIMT_SCALEFORM_EVENT:
        if ((flags & 4) > 0)
        {
            IMenu_ProcessMessage(this, &arMessage);
        }
        break;
    case UIMT_UPDATE_CONTROLLER:
        return IMenu_ProcessMessage(this, &arMessage);
    }
    return UIMR_PASS_ON;
}
}   // namespace ns_ButtonBarMenu_ProcessMessage

// @f4 0x140b062c0  game/interface/menus/ButtonBarMenu.cpp:187
namespace ns_ButtonBarMenu_ProcessEvent {
struct LocalOwner;
void ButtonBarMenu_SetButtonHintData(LocalOwner* owner, void* data); // kind 0
void ButtonBarMenu_HideButtons(LocalOwner* owner, void* data); // kind 1


class ButtonHintBar;
struct ButtonBarMenuUpdateEvent
{
    ButtonHintBar*    pSourceButtonBar; // 0x00
    uint32_t eEventType; // 0x08
};

// The owner's event sink, embedded at 0xe0.
struct ButtonBarMenu
{
    int ButtonBarMenu_ProcessEvent(const ButtonBarMenuUpdateEvent* event);

    LocalOwner* Owner() { return (LocalOwner*)(this - 0xe0); }
};

int ButtonBarMenu::ButtonBarMenu_ProcessEvent(const ButtonBarMenuUpdateEvent* arEvent)
{
    switch (arEvent->eEventType)
    {
    case 0:
        ButtonBarMenu_SetButtonHintData(Owner(), arEvent->pSourceButtonBar);
        break;
    case 1:
        ButtonBarMenu_HideButtons(Owner(), arEvent->pSourceButtonBar);
        break;
    }
    return Continue;
}
}   // namespace ns_ButtonBarMenu_ProcessEvent

// @f4 0x140b06320  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ButtonBarMenu_lambda_3224a76e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ButtonBarMenu_lambda_3224a76e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ButtonBarMenu_lambda_3224a76e_operator_call

// @f4 0x140b063a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ButtonBarMenu_lambda_77af5f3f_operator_call {
struct TrackedObject;
struct ObjectTracker;

// Singleton holding the tracker at 0x200.
struct TrackerOwner
{
    uint8_t pad000[0x200];
    uint8_t tracker[8];  // 0x200
};

extern TrackerOwner* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* tracker, TrackedObject* object, uint32_t value);

// Visitor that hands every object to the global tracker with a fixed value.
struct TrackObjectVisitor
{
    uint32_t value;

    bool ButtonBarMenu_lambda_77af5f3f_operator_call(TrackedObject* const& object);
};

// Tracks one object (if any); never stops the walk.
bool TrackObjectVisitor::ButtonBarMenu_lambda_77af5f3f_operator_call(TrackedObject* const& aHandle)
{
    if (aHandle)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->tracker, aHandle, value);
    return false;
}
}   // namespace ns_ButtonBarMenu_lambda_77af5f3f_operator_call

// @f4 0x140b06430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ButtonBarMenu_lambda_73d131a8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ButtonBarMenu_lambda_73d131a8_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ButtonBarMenu_lambda_73d131a8_operator_call

// @f4 0x140b06480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ButtonBarMenu_lambda_73d131a8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ButtonBarMenu_lambda_73d131a8_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ButtonBarMenu_lambda_73d131a8_helper_func_cdecl

// @f4 0x140b06500  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ButtonBarMenu_lambda_9399ab74_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140b06520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ButtonBarMenu_lambda_9399ab74_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ButtonBarMenu_lambda_9399ab74_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ButtonBarMenu_lambda_9399ab74_helper_func_cdecl

// @f4 0x140b06550  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxFunctionBase_ButtonHintDataWithClone {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSGFxFunctionBase_ButtonHintDataWithClone(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxFunctionBase_ButtonHintDataWithClone

// @f4 0x140b065b0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_unique_ptr_ButtonHintDataWithClone {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_unique_ptr_ButtonHintDataWithClone(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_unique_ptr_ButtonHintDataWithClone

// @f4 0x140b06610  bsmenu/components/BSGFxFunctionHandler.h:116
namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_ButtonBarMenu {
namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
class FunctionHandler { public: struct Params; };
} }


extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, unsigned int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSGFxObject
{
public:
    Scaleform::GFx::Value value;
};

class BSGFxFunctionBase;

class UsesBSGFXFunctionHandler : public BSTArrayHeapAllocator
{
public:
    template <class T>
    void AddFunction(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& arFuncName);

    BSTArrayBase base;      // 0x10
};

class BSGFxFunctionBase
{
public:
    BSGFxFunctionBase(UsesBSGFXFunctionHandler& arOwner, const BSFixedStringCS& arFuncName, const Scaleform::GFx::Value& arFlashObject) throw();
    virtual void Call(void* params);

    char pad[0x18];
};

class ButtonHintData : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    char pad[0x78];
};

class ButtonHintDataWithClone : public ButtonHintData
{
public:
    void Dummy(const Scaleform::GFx::FunctionHandler::Params& params);
    ButtonHintData ClonedButton;
};

template <class T>
class BSTFunction : public BSGFxFunctionBase
{
public:
    typedef void (T::*Fn)(const Scaleform::GFx::FunctionHandler::Params&);

    BSTFunction(T* apOwner, Fn aFunc, const BSFixedStringCS& arFuncName)
        : BSGFxFunctionBase(*apOwner, arFuncName, apOwner->value), pFunc(aFunc), pOwner(apOwner)
    {
    }

    virtual void Call(void* params);

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    Fn pFunc;       // 0x20
    T* pOwner;      // 0x30
};

// src: PC_PDB_2019 0x140b06610
template <>
void UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>(ButtonHintDataWithClone& arOwner,
    void (ButtonHintDataWithClone::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&),
    const BSFixedStringCS& arFuncName)
{
    BSGFxFunctionBase* pFunc;
    {
        pFunc = new BSTFunction<ButtonHintDataWithClone>(&arOwner, pMemberFunc, arFuncName);
    }
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, 8);
    if (index != 0xffffffff)
    {
        BSGFxFunctionBase** slot = (BSGFxFunctionBase**)data + index;
        if (slot)
            *slot = pFunc;
    }
}
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_ButtonBarMenu

// @f4 0x140b06710  bsmenu/components/BSGFxFunctionHandler.h:122
namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_Value {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

// First base of the hint data: 0x20 bytes with its own vtable.
struct HintPrimaryBase {
    virtual void Unk00();
    uint8_t unk08[0x18];
};


// src: RTTI
class ButtonHintDataWithClone : public HintPrimaryBase, public UsesBSGFXFunctionHandler {
};

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase {
    uint8_t unk08[0x18];
};

void BSGFxFunctionBase_ctor(void* function, UsesBSGFXFunctionHandler* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<ButtonHintDataWithClone> HintFunction;

// Builds the shared part with its constructor, then the bound method on top of it.
inline HintFunction* ConstructHintFunction(void* memory, ButtonHintDataWithClone* hint, HintFunction::Method method, void* arg1, void* arg2)
{
    BSGFxFunctionBase_ctor(memory, hint, arg1, arg2);
    return new (memory) HintFunction(hint, method);
}

// Array of the hint's bound callbacks.
struct UsesBSGFXFunctionHandler : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(HintFunction* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(HintFunction*));
        if (index != 0xFFFFFFFF)
            new (static_cast<HintFunction**>(data) + index) HintFunction*(function);
    }

    void UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone(ButtonHintDataWithClone* hint, HintFunction::Method method, void* arg1, void* arg2);
};

// Binds a method of the hint into a new callback and appends it to the array (a null entry when allocation fails).
void UsesBSGFXFunctionHandler::UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone(ButtonHintDataWithClone* arOwner, HintFunction::Method pMemberFunc, void* arFuncName, void* arFlashTarget)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), sizeof(HintFunction), 0, false);
    HintFunction* function = memory ? ConstructHintFunction(memory, arOwner, pMemberFunc, arFuncName, arFlashTarget) : 0;
    PushBack(function);
}
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintDataWithClone_Value

// @f4 0x140b068b0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ButtonBarMenuUpdateEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140b06900  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ButtonBarMenuUpdateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ButtonBarMenuUpdateEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ButtonBarMenuUpdateEvent

// @f4 0x140b06950  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_ButtonBarMenuUpdateEvent {
struct GlobalEventRegistry;
struct ButtonBarMenuUpdateEventSource
{
    ButtonBarMenuUpdateEventSource* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(GlobalEventRegistry* registry);
};

extern ButtonBarMenuUpdateEventSource* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
extern ButtonBarMenuUpdateEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent;

void BSTSingletonSDM_InitSDM_ButtonBarMenuUpdateEvent(GlobalEventRegistry* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent.BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(aArg1);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ButtonBarMenuUpdateEvent

// @f4 0x140b06980  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_ButtonBarMenuUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
void* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_ButtonBarMenuUpdateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ButtonBarMenuUpdateEvent

// @f4 0x140b069b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ButtonBarMenuUpdateEvent_ArrayEqualFunctor {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTEventSink<ButtonBarMenuUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkButtonBarMenuUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkButtonBarMenuUpdateEvent* a, const BSTEventSinkButtonBarMenuUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& arArray, BSTEventSinkButtonBarMenuUpdateEvent*& arValue, BSTEventSinkButtonBarMenuUpdateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ButtonBarMenuUpdateEvent_ArrayEqualFunctor

// @f4 0x140b06a10  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ButtonBarMenuUpdateEvent {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& arArray, BSTEventSinkButtonBarMenuUpdateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ButtonBarMenuUpdateEvent

// @f4 0x140b06a70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_SaveLoadMessageStringEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_SaveLoadMessageStringEvent;
Owner* BSTGlobalEvent_EventSource_ctor_SaveLoadMessageStringEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_SaveLoadMessageStringEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent = BSTGlobalEvent_EventSource_ctor_SaveLoadMessageStringEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_SaveLoadMessageStringEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_SaveLoadMessageStringEvent

// @f4 0x140b06ac0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ButtonBarMenuUpdateEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent;
Owner* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_ButtonBarMenuUpdateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ButtonBarMenuUpdateEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_ButtonBarMenuUpdateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ButtonBarMenuUpdateEvent

// @f4 0x140b06b10  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_ButtonBarMenuUpdateEvent {
struct BSTEventSink;

struct BSTEventSource {
    void RegisterSink(BSTEventSink* sink);
};

struct EventHolder {
    uint8_t header[0x10];
    BSTEventSource source;
};

extern EventHolder* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
extern EventHolder BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent;
// The object whose member at +0x10 is handed to the holder when it is first created.
struct HolderOwner {
    uint8_t header[0x10];
    uint8_t member;
};

extern HolderOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

EventHolder* BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(EventHolder* holder, void* arg);

void BSTGlobalEvent_RegisterSink_ButtonBarMenuUpdateEvent(BSTEventSink* apSink)
{
    if (!BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ButtonBarMenuUpdateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->member);
    }
    BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent->source.RegisterSink(apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ButtonBarMenuUpdateEvent

// @f4 0x140b06cd0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_36 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_36(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSGFxShaderFXTarget* created;
    if (memory) {
        if (arParam1)
            arParam1 += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2);
    } else {
        created = 0;
    }
    void* self = &arPointer;
    if (arPointer != self) {
        if (created != *arPointer) {
            if (*arPointer)
                (*arPointer)->Destroy(1);
            *arPointer = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_36

// @f4 0x140b06f10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ButtonBarMenuUpdateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ButtonBarMenuUpdateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ButtonBarMenuUpdateEvent

// @f4 0x140b06f30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ButtonHintDataWithClone {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ButtonHintDataWithClone(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ButtonHintDataWithClone

// @f4 0x140b06fb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_ctor {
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
struct LockedLists140B06FB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B06FB0();
};

// Starts unlocked with empty lists.
LockedLists140B06FB0::LockedLists140B06FB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_ctor
