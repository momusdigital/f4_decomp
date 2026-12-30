// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <memory>
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <utility>
#include "BSTArray_inst.h"
#include "shared/BSInputEventUser.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "OBJ_REFR.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/TESObjectWEAP.h"
#include "BSPointerHandle.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/UIMessage.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSMessage.h"
#include "types/BGSStoryEventManager.h"

// @f4 0x140bc94d0  game/interface/menus/TerminalMenu.cpp:2141
#pragma push_macro("SF_INLINE")
namespace ns_TerminalMenu_SetHeaderText {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// A string from the game's string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    const char* QString() const;
    bool empty() const
    {
        const char* string = QString();
        return !string || !*string;
    }
    const char* data;
};

// A terminal.  src: PC_PDB_2019 (class name); layout src: reasoned (the header text at +1D0)
class BGSTerminal {
public:
    uint8_t pad000[0x1d0];
    BGSLocalizedString headerText;   // +1D0
};
// The terminal shown.  src: reasoned
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;

// The header shown when a terminal has none.  src: PC_PDB_2019 (symbol name)
extern SettingT<GameSettingCollection> sTerminalHeader;

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The terminal menu.  src: PC_PDB_2019 (class name)
class TerminalMenu : public IMenu {
public:
    // The parts of the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum Element {
        kHeader = 0,
    };
    // src: PC_PDB_2019 (bound names)
    void SetElementVisibility(Element element, bool visible);
    void SetHeaderText();
};

// Shows the terminal's header, or the default header when it has none.
// src: PC_PDB_2019 0x140bc94d0
void TerminalMenu::SetHeaderText()
{
    const char* text;
    if (TerminalMenuUtils_pTerminalObj && TerminalMenuUtils_pTerminalObj->headerText.QString() && !TerminalMenuUtils_pTerminalObj->headerText.empty()) {
        text = TerminalMenuUtils_pTerminalObj->headerText.QString();
    } else {
        text = sTerminalHeader.uValue.str;
    }
    menuObj.SetMember("headerText", Scaleform::GFx::Value(text));
    SetElementVisibility(kHeader, true);
}
}   // namespace ns_TerminalMenu_SetHeaderText
#pragma pop_macro("SF_INLINE")

// @f4 0x140bc9a10  game/interface/menus/TerminalMenu.cpp:2197
namespace ns_TerminalMenu_UpdateBackButtonText {
// TerminalMenu::UpdateBackButtonText

enum UI_MESSAGE_TYPE
{
    MESSAGE_TYPE_6 = 6
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
private:
    void* m_data;
};

class BSUIMessageData
{
public:
    static void SendUIStringBoolMessage(const BSFixedString& menu,
                                        UI_MESSAGE_TYPE type,
                                        const BSFixedString& field,
                                        bool value);
};

struct TerminalMenu
{
    char reserved0[0x1e0];
    int  state;   // +0x1e0
    char reserved1[0x5c];
    unsigned int mode;   // +0x240
    void UpdateBackButtonText();
};

void TerminalMenu::UpdateBackButtonText()
{
    bool value;
    unsigned int mode = this->mode;
    if (mode < 4 || mode > 5)
        value = state != 0;
    else
        value = true;

    BSUIMessageData::SendUIStringBoolMessage(BSFixedString("TerminalMenuButtons"),
                                             MESSAGE_TYPE_6,
                                             BSFixedString("SetExitButtonText"),
                                             value);
}
}   // namespace ns_TerminalMenu_UpdateBackButtonText

// @f4 0x140bc9e00  game/interface/menus/TerminalMenu.cpp:2331
namespace ns_TerminalMenu_ActivateList {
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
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
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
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

};

namespace Scaleform {
namespace GFx {
// A loaded Flash movie.  src: modding community (Buffout 4 PDB)
class Movie;
}
}

namespace UIUtils {
// UIUtils::CreateManagedString  // src: modding community (Buffout 4 PDB)
void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* out, const char* text);
}

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // The parts of the screen.  src: modding community (Buffout 4 PDB, name); values src: reasoned
    enum Element {
        ELEMENT_0,
        ELEMENT_1,
        ELEMENT_DISPLAY_TEXT,
        ELEMENT_3,
        ELEMENT_LIST
    };

    // TerminalMenu::SetElementVisibility  // src: modding community (Buffout 4 PDB)
    void SetElementVisibility(Element element, bool visible);

    // TerminalMenu::ActivateList  // src: modding community (Buffout 4 PDB)
    void ActivateList(bool active);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;  // src: reasoned (+0x40)
    uint8_t pad048[0x118];  // src: reasoned (the list object starts at +0x160)
    BSGFxObject list;
};

// Shows or hides the list; an inactive list also stops taking input.
void TerminalMenu::ActivateList(bool abActive)
{
    SetElementVisibility(ELEMENT_LIST, abActive);
    if (!abActive) {
        list.SetMember("disableInput", Scaleform::GFx::Value(true));
    }
}
}   // namespace ns_TerminalMenu_ActivateList

// @f4 0x140bc9ea0  game/interface/menus/TerminalMenu.cpp:2342
namespace ns_TerminalMenu_SetDisplayMode {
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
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

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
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

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // What the terminal shows.  src: modding community (Buffout 4 PDB, name); values src: reasoned
    enum Mode {
        MODE_0,
        MODE_1,
        MODE_2,
        MODE_3
    };

    // TerminalMenu::SetDisplayMode  // src: modding community (Buffout 4 PDB)
    void SetDisplayMode(Mode mode);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Tells the movie which display mode to use (only modes 1 and 3 are passed on).  src: modding community (Buffout 4 PDB)
void TerminalMenu::SetDisplayMode(Mode aeMode)
{
    Scaleform::GFx::Value param;
    switch (aeMode) {
    case MODE_1:
    case MODE_3:
        param.SetBoolean(aeMode == MODE_1);
        menuObj.Invoke("SetDisplayMode", 0, &param, 1);
        break;
    }
}
}   // namespace ns_TerminalMenu_SetDisplayMode

// @f4 0x140bc9f40  game/interface/menus/TerminalMenu.cpp:2360
namespace ns_TerminalMenu_SetDisplayText {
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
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
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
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

};

namespace Scaleform {
namespace GFx {
// A loaded Flash movie.  src: modding community (Buffout 4 PDB)
class Movie;
}
}

namespace UIUtils {
// UIUtils::CreateManagedString  // src: modding community (Buffout 4 PDB)
void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* out, const char* text);
}

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // The parts of the screen.  src: modding community (Buffout 4 PDB, name); values src: reasoned
    enum Element {
        ELEMENT_0,
        ELEMENT_1,
        ELEMENT_DISPLAY_TEXT,
        ELEMENT_3,
        ELEMENT_LIST
    };

    // TerminalMenu::SetElementVisibility  // src: modding community (Buffout 4 PDB)
    void SetElementVisibility(Element element, bool visible);

    // TerminalMenu::SetDisplayText  // src: modding community (Buffout 4 PDB)
    void SetDisplayText(const char* text);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;  // src: reasoned (+0x40)
    uint8_t pad048[0x118];  // src: reasoned (the list object starts at +0x160)
    BSGFxObject list;
};

// Puts the text on the screen; the text part is shown only when there is text.
void TerminalMenu::SetDisplayText(const char* apText)
{
    if (apText) {
        Scaleform::GFx::Value text;
        UIUtils::CreateManagedString(*uiMovie, &text, apText);
        menuObj.SetMember("displayText", text);
    }
    SetElementVisibility(ELEMENT_DISPLAY_TEXT, apText != 0);
}
}   // namespace ns_TerminalMenu_SetDisplayText

// @f4 0x140bc9fe0  game/interface/menus/TerminalMenu.cpp:2376
namespace ns_TerminalMenu_SetDisplayImage {
class BSFixedString {
  const char *pString;

public:
  unsigned int QLength() const;
  const char *QString() const;
  BSFixedString &operator=(const BSFixedString &aRhs);
  operator const char *() const { return QString(); }
};

class NiTexture {
public:
  virtual ~NiTexture();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  BSFixedString m_kName;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long lCount = _InterlockedDecrement(&m_uiRefCount);
    if (lCount == 0)
      DeleteThis();
  }
};


extern int BSTextureDB_Demand(char const *apNameText, NiPointer<NiTexture> &arResult,
                         bool abAllowSearch, bool abIsCubeMap,
                         unsigned int auiLoadLevel, bool abReplicateCubeMap,
                         bool abIsSRGB, bool aAllowDegrade);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *self, void *val, void *pobj);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *pData;
    const char *pString;
  };
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), Type(0) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }
  bool IsManagedValue() const { return (Type & 0x40) != 0; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, pData);
    pObjectInterface = 0;
  }
  void SetString(const char *s) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = 6;
    pString = s;
  }
  bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
  bool Invoke(const char *name, const Value *args, unsigned __int64 n) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, pData, 0, name,
                         const_cast<Value *>(args), n, IsDisplayObject());
  }
};

class BSScaleformExternalTexture {
public:
  bool LoadPNG(const BSFixedString &arTexturePath);
  bool SetTexture(NiTexture *apNewTexture);
  const char *GetTextureName() const;
  char data[24];
};

class TerminalMenu {
public:
  enum Element { ELEMENT_DISPLAY_IMAGE = 5 };
  char base[0x20];
  Value menuObj;
  char rest[0x220 - 0x40];
  BSScaleformExternalTexture DisplayImage;

  void SetElementVisibility(Element aeElement, bool abVisible);
  void SetDisplayImage(const BSFixedString &arstrFilePath);
};

// src: PC_PDB_2019 0x140bc9fe0
void TerminalMenu::SetDisplayImage(const BSFixedString &arstrFilePath) {
  bool bLoaded = false;
  if (arstrFilePath.QLength()) {
    if (arstrFilePath.QLength() > 3 &&
        !_stricmp("PNG", arstrFilePath + (arstrFilePath.QLength() - 3))) {
      bLoaded = DisplayImage.LoadPNG(arstrFilePath);
    } else {
      NiPointer<NiTexture> sptexture;
      if (BSTextureDB_Demand(arstrFilePath.QString(), sptexture, true, false, 0,
                        false, false, true) == 0 &&
          sptexture) {
        if (!sptexture->m_kName.QLength())
          sptexture->m_kName = arstrFilePath;
        DisplayImage.SetTexture(sptexture);
        bLoaded = true;
      }
    }
    if (bLoaded) {
      Value param;
      param.SetString(DisplayImage.GetTextureName());
      menuObj.Invoke("LoadDisplayImage", &param, 1);
    }
  }
  SetElementVisibility(ELEMENT_DISPLAY_IMAGE, bLoaded);
}
}   // namespace ns_TerminalMenu_SetDisplayImage

// @f4 0x140bca2c0  game/interface/menus/TerminalMenu.cpp:2430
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
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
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

    void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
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
        pObjectInterface->ObjectRelease(this, mValue.pData);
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
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The name of the movie function ("PushResponseLog").  src: reasoned
extern const char str_PushResponseLog[];

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // TerminalMenu::PushResponseLog  // src: modding community (Buffout 4 PDB)
    void PushResponseLog(const char* text, bool fromPlayer);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Adds a line to the terminal's response log.
void TerminalMenu::PushResponseLog(const char* text, bool fromPlayer)
{
    Scaleform::GFx::Value args[2];
    args[0].SetString(text);
    args[1].SetBoolean(fromPlayer);
    menuObj.Invoke(str_PushResponseLog, 0, args, 2);
}

// @f4 0x140bca390  game/interface/menus/TerminalMenu.cpp:2439
namespace ns_TerminalMenu_IsTextAnimating {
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
        VT_DisplayObject = 10,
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
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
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

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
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
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // TerminalMenu::IsTextAnimating  // src: modding community (Buffout 4 PDB)
    bool IsTextAnimating();

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Whether the terminal's text is still being typed out.  src: modding community (Buffout 4 PDB)
bool TerminalMenu::IsTextAnimating()
{
    Scaleform::GFx::Value gfxIsTextAnimating;
    menuObj.Invoke("IsTextAnimating", &gfxIsTextAnimating, 0, 0);
    return gfxIsTextAnimating.GetBool();
}
}   // namespace ns_TerminalMenu_IsTextAnimating

// @f4 0x140bca440  game/interface/menus/TerminalMenu.cpp:2453
namespace ns_TerminalMenu_GetSelectedIndex {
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
        VT_DisplayObject = 10,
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
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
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

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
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

};

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // TerminalMenu::GetSelectedIndex  // src: modding community (Buffout 4 PDB)
    int32_t GetSelectedIndex();

    uint8_t pad000[0x160];  // src: reasoned (the list object starts at +0x160)
    BSGFxObject list;
};

// The index of the selected line of the terminal's list.  src: modding community (Buffout 4 PDB)
int32_t TerminalMenu::GetSelectedIndex()
{
    Scaleform::GFx::Value selectedIndex;
    list.GetMember("selectedIndex", &selectedIndex);
    return selectedIndex.mValue.IValue;
}
}   // namespace ns_TerminalMenu_GetSelectedIndex

// @f4 0x140bcb060  game/interface/menus/TerminalMenu.cpp:2832
namespace ns_TerminalMenuButtons_ctor {
namespace Scaleform {
// A counted pointer of Scaleform.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* pObject;
};
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie scales to the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ScaleModeType {
        SM_NoScale = 0,
        SM_ShowAll = 1,
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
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

// What a menu does.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MENU_FLAGS : unsigned int {
    kMenuFlag_DontHideCursorWhenTopmost = 1 << 14,
};

class IMenu;

// The movie loader.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& arMovie, const char* apName, const char* apPath,
        Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};
// The movie loader singleton.  src: reasoned
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    uint8_t pad48[0x10];
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[0x14];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& arBar, const char* apName, HUDColorTypes aeColor);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> buttonHintBar;    // +88
    uint8_t pad90[0x50];
};

// The terminal reference, if a terminal is shown.  src: reasoned
extern void* TerminalMenuUtils_spTerminalRef;
// The alpha of the button bar.  src: reasoned
extern float real_3f800000;

// The button bar of the terminal menu.  src: PC_PDB_2019 (class name)
class TerminalMenuButtons : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    TerminalMenuButtons(const UIMessage& arMessage);
    virtual ~TerminalMenuButtons();
};

// Loads the terminal's button movie and sets up its button bar, when a terminal is shown.
// src: PC_PDB_2019 0x140bcb060
TerminalMenuButtons::TerminalMenuButtons(const UIMessage&)
{
    if (TerminalMenuUtils_spTerminalRef) {
        menuFlags |= kMenuFlag_DontHideCursorWhenTopmost;
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "TerminalButtons", "root1.TerminalMenuButtons_mc",
            Scaleform::GFx::Movie::SM_ShowAll, 0.0f);
        BSGFxObject::make_unique_ptr(buttonHintBar, menuObj);
        buttonHintBar->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
        shaderFXObjects.push_back(buttonHintBar.get());
        SetUpButtonBar(*buttonHintBar, "ButtonHintBar_mc", kGameplayHUDColor);
    }
}
}   // namespace ns_TerminalMenuButtons_ctor

// @f4 0x140bcb610  game/interface/menus/TerminalMenu.cpp:258
namespace ns_TerminalMenuUtils_StripCarriageReturns {
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const char* apString, size_t aLength);
};

namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    char* pBuffer;

    AutoScrapBuffer(size_t aSize, size_t aAlignment);
    ~AutoScrapBuffer() throw();
};
}

extern const char str_empty[];

namespace TerminalMenuUtils
{
void StripCarriageReturns(BSStringT<char, -1, DynamicMemoryManagementPol>& arString);
}

// src: PC_PDB_2019 0x140bcb610
void TerminalMenuUtils::StripCarriageReturns(BSStringT<char, -1, DynamicMemoryManagementPol>& arString)
{
    unsigned int length = arString.sLen == 0xFFFF ? (unsigned int)strlen(arString.pString) : arString.sLen;
    MemoryManager::AutoScrapBuffer buf((size_t)length + 1, 8);
    const char* source = arString.pString ? arString.pString : str_empty;
    char* dest = buf.pBuffer;
    if (source)
    {
        const char* p = source;
        while (p && *p)
        {
            if (*p != '\r')
                *dest++ = *p;
            p++;
        }
    }
    *dest = '\0';
    arString.Set(buf.pBuffer, 0);
}
}   // namespace ns_TerminalMenuUtils_StripCarriageReturns

// @f4 0x140bcb820  game/interface/menus/TerminalMenu.cpp:312
namespace ns_TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle {
// Holds a read lock for its scope.  src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }
    BSReadWriteLock* lock;
};

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kNOTE = 0x32,
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound names)
    void GetUniqueID(unsigned short& ausID, unsigned int& auiOwnerFormID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x10];
        Stack* nextStack;             // +10
        ExtraDataList* extra;         // +18
    };
    // src: PC_PDB_2019 (bound name)
    static BGSInventoryItem& GetScratchItem();

    // Visits each stack while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    __forceinline BSContainer::ForEachResult ForEachStack(F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (Stack* stack = stackData; result == BSContainer::kContinue && stack; stack = stack->nextStack) {
            result = functor(*stack);
        }
        return result;
    }

    TESBoundObject* object;           // +00
    Stack* stackData;                 // +08
};

// The engine's array of the items of an inventory.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    T* begin() const { return size == 0 ? 0 : data; }
    T* end() const { return size == 0 ? 0 : data + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

// The items of a reference.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryList {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem> data;  // +58
    uint8_t pad70[8];
    BSReadWriteLock rwLock;           // +78
};

struct _lambda_8ca1b96e2a1cb43473b02f641bed68ba_;

// The objects of a base form.  src: PC_PDB_2019 (class name)
class TESContainer {
public:
    // TESContainer::ForEachContainerObject<lambda>  // src: PC_PDB_2019 0x140bcffb0
    void ForEachContainerObject(_lambda_8ca1b96e2a1cb43473b02f641bed68ba_& functor);
};

class BGSNote;

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: the inventory at +F8)
class TESObjectREFR {
public:
    // TESObjectREFR::HasContainer  // src: PC_PDB_2019 0x1404011f0
    TESContainer* HasContainer();

    virtual ~TESObjectREFR();
    uint8_t pad08[0xf0];
    BGSInventoryList* inventoryList;  // +F8
    uint8_t pad100[0x940];
    BGSNote* currentHolotape;         // +A40  (on the player)  src: reasoned
};
// The player.  src: reasoned
extern TESObjectREFR* pPlayer_2;

// The terminal's reference, if a terminal is shown.  src: reasoned
extern TESObjectREFR* TerminalMenuUtils_spTerminalRef;
// The player.  src: reasoned
extern TESObjectREFR* pPlayer_2;

// The lambda that takes the first item of the terminal's inventory when it is a holotape, written as a class
// (lambda types cannot be named).  src: reasoned
struct FindHolotapeFunctor {
    BGSNote*& pterminalHolotape;
    unsigned short& arusCurrentHolotapeRefID;
    unsigned int& aruiCurrentHolotapeBaseID;
    BSPointerHandle<TESObjectREFR>& arhHolotapeOriginalRef;
    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        if (item.object && item.object->formType == kNOTE) {
            pterminalHolotape = reinterpret_cast<BGSNote*>(item.object);
            item.stackData->extra->GetUniqueID(arusCurrentHolotapeRefID, aruiCurrentHolotapeBaseID);
            ExtraDataList* extra = item.stackData->extra;
            arhHolotapeOriginalRef = extra->GetOriginalReference();
        }
        return BSContainer::kStop;
    }
};
// The lambda that checks each object of a base container, written as a class named after its type (lambda types
// cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_8ca1b96e2a1cb43473b02f641bed68ba_ {
    BGSInventoryItem& scratchItem;
    FindHolotapeFunctor& findHolotape;
};

// The menus' terminal helpers.  src: PC_PDB_2019 (namespace name)
namespace TerminalMenuUtils {
    // src: PC_PDB_2019 (bound name)
    BGSNote* GetCurrentHolotape(BSPointerHandle<TESObjectREFR>& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID,
        unsigned short& arusCurrentHolotapeRefID);
}

// Finds the holotape in the shown terminal (its first item, with the stack's unique ID and original reference), or
// else the player's current holotape.  src: PC_PDB_2019 0x140bcb820
BGSNote* TerminalMenuUtils::GetCurrentHolotape(BSPointerHandle<TESObjectREFR>& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID,
    unsigned short& arusCurrentHolotapeRefID)
{
    BGSNote* pterminalHolotape = 0;
    if (TerminalMenuUtils_spTerminalRef) {
        FindHolotapeFunctor findHolotape = { pterminalHolotape, arusCurrentHolotapeRefID, aruiCurrentHolotapeBaseID, arhHolotapeOriginalRef };
        BGSInventoryList* inventory = TerminalMenuUtils_spTerminalRef->inventoryList;
        if (inventory) {
            BSAutoReadLock lock(&inventory->rwLock);
            inventory->data.ForEach(findHolotape);
        } else {
            TESContainer* container = TerminalMenuUtils_spTerminalRef->HasContainer();
            if (container) {
                _lambda_8ca1b96e2a1cb43473b02f641bed68ba_ lambda = { BGSInventoryItem::GetScratchItem(), findHolotape };
                container->ForEachContainerObject(lambda);
            }
        }
    } else {
        pterminalHolotape = pPlayer_2->currentHolotape;
    }
    return pterminalHolotape;
}
}   // namespace ns_TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle

// @f4 0x140bcbdd0  game/interface/menus/TerminalMenu.cpp:525
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HackingGame_GenerateGameBoard {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140bcbdd0 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout names of the
// stand-in types; untouched ranges are gaps named by their offset)

enum LOCK_LEVEL
{
    LL_UNLOCKED = -1,
    LL_EASY = 0,
    LL_AVERAGE = 1,
    LL_HARD = 2,
    LL_VERYHARD = 3,
    LL_REQUIRES_KEY = 4,
    LL_INACCESSIBLE = 5,
    LL_TERMINAL = 6,
    LL_BARRED = 7,
    LL_CHAINED = 8,
    LL_COUNT = 9
};

class BGSInventoryList;


// src: PDB 1.10.155 (class TESBoundObject: its base and the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class TESObjectACTI: its base and the size, 0x148)
class TESObjectACTI : public TESBoundObject
{
public:
    unsigned char unknown068[0xe0];
};

// src: PDB 1.10.155 (class TESFurniture: its base and the size, 0x1a0)
class TESFurniture : public TESObjectACTI
{
public:
    struct EntryPointData;
    unsigned char unknown148[0x58];
};

// src: PDB 1.10.155 (class BGSTerminal: its base, GetHackDifficultyLockLevel and the size, 0x1e0)
class BGSTerminal : public TESFurniture
{
public:
    struct BodyTextItem;
    struct MenuItem;

    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* apRef);

    unsigned char unknown1a0[0x40];
};



namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};


// src: PDB 1.10.155 (FixedLengthMemoryManagementPol: the member buffer, the constructor, the
// destructor and Deallocate)
template <class T, int CAPACITY>
class FixedLengthMemoryManagementPol
{
protected:
    FixedLengthMemoryManagementPol() {}
    ~FixedLengthMemoryManagementPol() {}
    void Deallocate(T*& arpArray) { arpArray = 0; }

public:
    T pMemberString[CAPACITY];
};

// src: PDB 1.10.155 (DynamicMemoryManagementPol: Allocate and Deallocate)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T*& arpArray);
    void Deallocate(T*& arpArray)
    {
        delete[] arpArray;
        arpArray = 0;
    }
};

// src: PDB 1.10.155 (class template BSStringT over its memory policy: the members, the constructor,
// the destructor, QString and operator+=)
template <class T, int CAPACITY, template <class, int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            TMemoryPolicy<T, CAPACITY>::Deallocate(pString);
    }

    const T* QString() const { return pString ? pString : ""; }
    BSStringT& operator+=(const T* apString);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template BSStaticStringT and its constructor)
template <int CAPACITY>
class BSStaticStringT : public BSStringT<char, CAPACITY, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
};

namespace GamePlayFormulas
{
    unsigned int GetHackingWordLength(LOCK_LEVEL aeLockLevel, bool abHighEnd);
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int aMax);
}

namespace HackingGame
{
    // src: PDB 1.10.155 (struct WordMapping: the members, the size 0x10)
    struct WordMapping
    {
        BSFixedStringCS strWord;
        unsigned int uiPosition;
        bool bRemoved;
    };

    void Reset();
    void ChooseGameWords();

    template <int CAPACITY>
    void MakeHexString(unsigned __int64 auiMemAddress, BSStaticStringT<CAPACITY>& arStringOUT);
}

// src: PDB 1.10.155 (globals the shared map does not name, read and written through their addresses)
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;  // TerminalMenuUtils::spTerminalRef
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;  // TerminalMenuUtils::pTerminalObj
extern unsigned int HackingGame_uiWordSize;  // HackingGame::uiWordSize
extern BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator> HackingGame_GameWordMap;  // HackingGame::GameWordMap
extern BSStringT<char, -1, DynamicMemoryManagementPol> HackingGame_strGameBoard;  // HackingGame::strGameBoard
extern unsigned int uiGarbageSize;  // the function-local static uiGarbageSize
extern unsigned int S21_TerminalMenu;  // its guard
extern const char cGarbageChars[];  // the garbage characters

namespace HackingGame
{
    // src: PC_PDB_2019 0x140bcbdd0
    void GenerateGameBoard()
    {
        if ((S21_TerminalMenu & 1) == 0)
        {
            S21_TerminalMenu |= 1;
            uiGarbageSize = 30;
        }

        Reset();
        HackingGame_uiWordSize = GamePlayFormulas::GetHackingWordLength(
            TerminalMenuUtils_pTerminalObj->GetHackDifficultyLockLevel(TerminalMenuUtils_spTerminalRef),
            (TerminalMenuUtils_spTerminalRef->GetFormID() & 1) != 0);
        ChooseGameWords();

        unsigned __int64 uiSeed = reinterpret_cast<unsigned __int64>(static_cast<TESObjectREFR*>(TerminalMenuUtils_spTerminalRef));
        char strSmallBuffer[2] = { ' ', 0 };
        char strLargeBuffer[2] = { ' ', 0 };
        char tempChar[2] = "";
        unsigned int uiWordIndex = 0;
        BSStaticStringT<21> strboardPiece[16][2];

        unsigned int uiCol = 0;
        unsigned int uiCharIndex = 0;
        // Q14: the first board piece of the current column, kept for the bytes (the PDB lists no such local)
        BSStaticStringT<21>* pColPiece = &strboardPiece[0][0];
        while (uiCharIndex < 0x180)
        {
            for (unsigned int uiRow = 0; uiRow < 16; ++uiRow)
            {
                BSStaticStringT<21>& rPiece = pColPiece[uiRow * 2];
                MakeHexString<21>(uiSeed, rPiece);
                uiSeed += 12;
                rPiece += strSmallBuffer;

                for (unsigned int uiChar = 0; uiChar < 12; ++uiChar)
                {
                    // Q14: the board character, kept for the bytes (the PDB lists no such local)
                    char cChar;
                    if (uiWordIndex < HackingGame_GameWordMap.size)
                    {
                        if (uiCharIndex >= HackingGame_GameWordMap[uiWordIndex].uiPosition + HackingGame_uiWordSize)
                            ++uiWordIndex;
                        if (uiWordIndex < HackingGame_GameWordMap.size &&
                            HackingGame_GameWordMap[uiWordIndex].uiPosition <= uiCharIndex &&
                            uiCharIndex <= HackingGame_GameWordMap[uiWordIndex].uiPosition - 1 + HackingGame_uiWordSize)
                        {
                            // Q14: the chosen word's characters, kept for the bytes (the PDB lists no such local)
                            const char* pcWord = HackingGame_GameWordMap[uiWordIndex].strWord.QString();
                            cChar = pcWord[uiCharIndex - HackingGame_GameWordMap[uiWordIndex].uiPosition];
                        }
                        else
                            cChar = cGarbageChars[BSRandom::UnsignedInt(uiGarbageSize)];
                    }
                    else
                        cChar = cGarbageChars[BSRandom::UnsignedInt(uiGarbageSize)];
                    tempChar[0] = cChar;
                    rPiece += tempChar;
                    ++uiCharIndex;
                }
                rPiece += (uiCol == 1) ? "\n" : strLargeBuffer;
            }
            ++uiCol;
            ++pColPiece;
        }

        for (unsigned int uiRow = 0; uiRow < 16; ++uiRow)
            for (unsigned int uiCol = 0; uiCol < 2; ++uiCol)
                HackingGame_strGameBoard += strboardPiece[uiRow][uiCol].QString();
    }
}
}   // namespace ns_HackingGame_GenerateGameBoard
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bcc050  game/interface/menus/TerminalMenu.cpp:600
namespace ns_HackingGame_ChooseGameWords {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class ActorValueInfo;

class ActorValue {
public:
    char pad00[0x100];
    ActorValueInfo *pIntelligence;
};


class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};

struct PlayerCharacterBase {
    virtual ~PlayerCharacterBase();
    char pad08[0x50];
};

class PlayerCharacter : public PlayerCharacterBase, public ActorValueOwner {
};

namespace GamePlayFormulas {
unsigned GetHackingWordCount(float afPlayerIntelligence);
}

namespace BSRandom {
unsigned UnsignedInt(unsigned aMax);
}

namespace BSTArrayInternal {
void SwapElements(void *apBuffer1, void *apBuffer2, void *apBufferTemp, unsigned aiElemSize);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS &arOther);
    ~BSFixedStringCS();
    const char *QString() const;

private:
    const char *pData;
};



template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    struct iterator {
        T *cur;
        Page *page;
        iterator() {}
        iterator(T *c, Page *p) : cur(c), page(p) {}
        bool operator!=(const iterator &o) const { return cur != o.cur; }
        T &operator*() const { return *cur; }
        void operator++() {
            ++cur;
            if (cur >= page->items + N) {
                page = page->next;
                if (page)
                    cur = page->items;
            }
        }
    };

    BSTObjectArena() : head(0), tailNext(&head), tail(0), freePages(0), pEnd(0), pBegin(0), size(0) {}
    ~BSTObjectArena();

    void PopPage() {
        Page *n = head->next;
        if (head == tail) {
            pEnd = 0;
            pBegin = 0;
            tailNext = &head;
            tail = 0;
        } else {
            pBegin = n->items;
        }
        head->next = freePages;
        freePages = head;
        head = n;
    }
    T *EndCursor() {
        T *e = pEnd;
        if (tail && e >= tail->items + N) {
            Page *n = tail->next;
            if (n)
                e = n->items;
        }
        return e;
    }
    iterator end() { return iterator(EndCursor(), 0); }
    iterator begin() { return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head); }
    __forceinline void Clear() {
        for (; size; --size) {
            pBegin->~T();
            ++pBegin;
            if (pBegin >= head->items + N)
                PopPage();
        }
        while (head)
            PopPage();
        tailNext = &head;
        tail = 0;
        pEnd = 0;
        pBegin = 0;
    }
    __forceinline void Push(const T &arValue) {
        if (!tail || pEnd == tail->items + N) {
            Page *p = freePages;
            if (p)
                freePages = p->next;
            else
                p = static_cast<Page *>(this->Allocate(sizeof(Page)));
            if (p) {
                p->next = 0;
                *tailNext = p;
                tailNext = &p->next;
                tail = p;
            } else {
                tail = 0;
            }
            pEnd = reinterpret_cast<T *>(tail);
            if (!pBegin)
                pBegin = pEnd;
        }
        ++size;
        T *slot = pEnd++;
        new (slot) T(arValue);
    }

    Page *head;
    Page **tailNext;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
};

extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct HeapFunctor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
};

extern void ArrayBuildHeap_HackingGame(void *self, unsigned auiRoot, unsigned auiCount, void *arCompare);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T &operator[](unsigned auiIndex) { return static_cast<T *>(data)[auiIndex]; }
    void Add(const T &arItem) {
        unsigned uiCapacity = capacity;
        HeapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        unsigned uiIndex = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), uiCapacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (&static_cast<T *>(data)[uiIndex]) T(arItem);
    }
    template <class Compare>
    void Sort() {
        Compare aCompare;
        if (size > 1) {
            for (int i = (size >> 1) - 1; i >= 0; --i)
                ArrayBuildHeap_HackingGame(this, i, size, &aCompare);
            for (int i = size - 1; i > 0; --i) {
                char temp[sizeof(T)];
                BSTArrayInternal::SwapElements(&(*this)[0], &(*this)[i], temp, sizeof(T));
                ArrayBuildHeap_HackingGame(this, 0, i, &aCompare);
            }
        }
    }
};

namespace HackingGame {
struct WordBucket {
    unsigned __int64 uiID;
    BSTArray<BSFixedStringCS> DataA;
};

struct GameWord {
    GameWord(const BSFixedStringCS &arText, unsigned auiPosition) : Text(arText), uiPosition(auiPosition), bRemoved(false) {}
    BSFixedStringCS Text;
    unsigned uiPosition;
    bool bRemoved;
};

struct GameWordCompare {
};

void ParseDictionaryFile();
void ChooseGameWords();

inline unsigned CountMatches(const char *apWord, const char *apOther) {
    unsigned uiMatches = 0;
    if (apWord && apOther) {
        for (unsigned i = 0; apWord[i] && apOther[i]; ++i) {
            uiMatches += apWord[i] == apOther[i];
        }
    }
    return uiMatches;
}
}

extern PlayerCharacter *pPlayer_2;
extern unsigned HackingGame_uiWordSize;
extern BSTArray<HackingGame::WordBucket> HackingGame_AllWordsMap;
extern BSTArray<HackingGame::GameWord> HackingGame_GameWordMap;
extern unsigned HackingGame_uiPasswordIndex;

// src: PC_PDB_2019 0x140bcc050
void HackingGame::ChooseGameWords() {
    PlayerCharacter *pPlayer = pPlayer_2;
    ActorValueInfo *pIntelligence = BSTSingletonImplicit<ActorValue>::QInstance().pIntelligence;
    unsigned uiWordCount = GamePlayFormulas::GetHackingWordCount(pPlayer->GetActorValue(*pIntelligence));
    if (HackingGame_uiWordSize == 0 || uiWordCount == 0)
        return;
    if (HackingGame_AllWordsMap.size == 0)
        ParseDictionaryFile();
    unsigned uiBucket = 0xffffffff;
    for (unsigned i = 0; i < HackingGame_AllWordsMap.size && uiBucket == 0xffffffff; ++i) {
        if (HackingGame_AllWordsMap[i].uiID == HackingGame_uiWordSize)
            uiBucket = i;
    }
    if (uiBucket >= HackingGame_AllWordsMap.size)
        return;
    BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32> chosenWords;
    unsigned uiMaxTally = (uiWordCount - 2) / HackingGame_uiWordSize + 1;
    unsigned uiAttempts = 0;
    bool bDone = false;
    while (!bDone) {
        unsigned __int64 uiEndTime = GetTickCount64() + 100;
        while (chosenWords.size != uiWordCount && GetTickCount64() < uiEndTime) {
            chosenWords.Clear();
            WordBucket &bucket = HackingGame_AllWordsMap[uiBucket];
            for (unsigned i = 0; i < bucket.DataA.size; ++i) {
                unsigned j = BSRandom::UnsignedInt(bucket.DataA.size);
                if (i != j) {
                    const char **ppA = reinterpret_cast<const char **>(&bucket.DataA[i]);
                    const char **ppB = reinterpret_cast<const char **>(&bucket.DataA[j]);
                    const char *pTemp = *ppA;
                    *ppA = *ppB;
                    *ppB = pTemp;
                }
            }
            for (unsigned i = 0; chosenWords.size < uiWordCount && i < HackingGame_AllWordsMap[uiBucket].DataA.size; ++i) {
                unsigned char uctally[8];
                memset(uctally, 0, sizeof(uctally));
                bool bAdd = true;
                for (BSFixedStringCS &word : chosenWords) {
                    const char *pChosen = word.QString();
                    unsigned uiMatches = CountMatches(HackingGame_AllWordsMap[uiBucket].DataA[i].QString(), pChosen);
                    if (uiMatches == HackingGame_uiWordSize) {
                        bAdd = false;
                    } else if (chosenWords.size < uiWordCount - 1) {
                        if (uiMatches == 0 && BSRandom::UnsignedInt(10) >= uiAttempts)
                            bAdd = false;
                        else
                            bAdd = true;
                    } else if (uiMatches < 8 && ++uctally[uiMatches] > uiMaxTally) {
                        bAdd = false;
                    } else {
                        bAdd = true;
                    }
                }
                if (bAdd) {
                    BSFixedStringCS *pWords = static_cast<BSFixedStringCS *>(HackingGame_AllWordsMap[uiBucket].DataA.data);
                    chosenWords.Push(pWords[i]);
                }
            }
        }
        if (chosenWords.size == uiWordCount) {
            bDone = true;
        } else if (++uiAttempts == 10) {
            uiAttempts = 0;
            ++uiMaxTally;
            bDone = uiMaxTally > uiWordCount / 2;
        }
    }
    unsigned uiRange = 385 - HackingGame_uiWordSize;
    bool bFits = true;
    for (auto it = chosenWords.begin(), itEnd = chosenWords.end(); bFits && it != itEnd; ++it) {
        unsigned char ucTries = 0;
        unsigned uiPosition;
        do {
            bFits = true;
            uiPosition = BSRandom::UnsignedInt(uiRange);
            for (unsigned j = 0; bFits && j < HackingGame_GameWordMap.size; ++j) {
                unsigned uiOther = HackingGame_GameWordMap[j].uiPosition;
                int iLow = uiOther - HackingGame_uiWordSize - 2;
                bFits = static_cast<unsigned>(iLow < 0 ? 0 : iLow) > uiPosition || uiPosition > uiOther + HackingGame_uiWordSize + 2;
            }
        } while (!bFits && ucTries++ < 100);
        if (bFits)
            HackingGame_GameWordMap.Add(GameWord(*it, uiPosition));
    }
    HackingGame_GameWordMap.Sort<GameWordCompare>();
    HackingGame_uiPasswordIndex = BSRandom::UnsignedInt(HackingGame_GameWordMap.size);
}
}   // namespace ns_HackingGame_ChooseGameWords

// @f4 0x140bcc830  game/interface/menus/TerminalMenu.cpp:730
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HackingGame_ParseDictionaryFile {
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *current = ptr;
    if (current)
      current->release();
  }
  T *get() const { return ptr; }
  operator bool() const { return get() != 0; }
  T *operator->() const { return get(); }
};
namespace BSResource {
enum ErrorCode { kNone };
struct Info;
class StreamBase {
public:
  virtual ~StreamBase();
  virtual unsigned DoOpen();
  virtual void DoClose();
  virtual unsigned __int64 DoGetKey() const;
  virtual ErrorCode DoGetInfo(Info &);
  unsigned uiTotalSize;
  long uiFlags;
  unsigned GetSize() const { return uiTotalSize; }
  bool IsWritable() const { return (uiFlags & 1) != 0; }
  unsigned Open() {
    long previous;
    do {
      previous = uiFlags;
    } while (_InterlockedCompareExchange(&uiFlags, previous | 14, previous) !=
             previous);
    return DoOpen();
  }
  void release() {
    long value = uiFlags, next, previous;
    do {
      previous = value;
      next = previous - 0x1000;
      value = _InterlockedCompareExchange(&uiFlags, next, previous);
    } while (value != previous);
    if (!(next & 0xfffff000))
      delete this;
  }
};
class Stream : public StreamBase {
public:
  virtual ~Stream();
  virtual void DoClone();
  virtual unsigned DoRead(void *, size_t, size_t &);
  unsigned Read(void *out, size_t size, size_t &actual) {
    return IsWritable() ? 8 : DoRead(out, size, actual);
  }
};
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
} // namespace BSResource

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}
class BSFixedStringCS {
public:
  BSStringPool::Entry *pData;
  void swap(BSFixedStringCS &other) { std::swap(pData, other.pData); }
  explicit BSFixedStringCS(const char *);
  BSFixedStringCS(const BSFixedStringCS &);
  BSFixedStringCS(BSFixedStringCS &&);
  ~BSFixedStringCS();
  unsigned QLength() const;
  BSFixedStringCS &operator=(const BSFixedStringCS &);
};

namespace BSResource {
class Location;
extern ErrorCode GetOrCreateStream(const char *, StreamPtr &, bool, Location *);
} // namespace BSResource


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T *Buffer() { return static_cast<T *>(QBuffer()); }
  unsigned GetSize() const { return size; }
  T &GetAt(unsigned index) { return Buffer()[index]; }
  T *GetPointer(unsigned index) { return data ? Buffer() + index : 0; }
  T *begin() { return GetPointer(0); }
  void Swap(unsigned first, unsigned second) {
    (*this)[first].swap((*this)[second]);
  }
  T &operator[](unsigned i) { return GetAt(i); }
  void Clear() {
    T *word = begin();
    if (word) {
      for (unsigned i = 0, count = size; i < count; ++i)
        word[i].~T();
      Deallocate();
      size = 0;
    }
  }
  ~BSScrapArray() { Clear(); }
  void Add(T &&word) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      index =
          AddUninitialized(static_cast<const IAllocatorFunctor &>(allocator),
                           QAllocSize(), sizeof(T));
    }
    T *slot = Buffer() + index;
    if (slot)
      new (slot) T(std::move(word));
  }
};

struct CompareWordLengths {
  unsigned Length(const BSFixedStringCS &word) const { return word.QLength(); }
  __forceinline int operator()(const BSFixedStringCS &lhs,
                               const BSFixedStringCS &rhs) const {
    unsigned leftLength = Length(lhs);
    return static_cast<int>(leftLength - Length(rhs));
  }
};
template <typename T>
__forceinline void SiftDown(BSScrapArray<T> &words, unsigned root,
                            unsigned count, CompareWordLengths compare) {
  unsigned child = 2 * root + 1;
  T item = words[root];
  for (; child < count; child = 2 * root + 1) {
    if (child + 1 < count) {
      const T *first = words.begin();
      unsigned length = compare.Length(first[child]);
      if (static_cast<int>(length - compare.Length(words[child + 1])) < 0)
        ++child;
    }
    if (compare(words[child], item) < 0)
      break;
    const T &source = words[child];
    T &destination = words[root];
    destination = source;
    root = child;
  }
  words[root] = item;
}
template <typename T> __forceinline void HeapSort(BSScrapArray<T> &words) {
  if (words.GetSize() <= 1)
    return;
  for (int root = static_cast<int>(words.GetSize() / 2) - 1; root >= 0; --root)
    SiftDown(words, root, words.GetSize(), CompareWordLengths());
  for (int last = static_cast<int>(words.GetSize()) - 1; last > 0; --last) {
    words.Swap(0, last);
    SiftDown(words, 0, last, CompareWordLengths());
  }
}
namespace HackingGame {
class WordBucket {
public:
  size_t uiID;
  size_t GetID() const { return uiID; }
  BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> DataA;
};
} // namespace HackingGame
typedef BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator> WordBuckets;
extern WordBuckets HackingGame_AllWordsMap;
static inline HackingGame::WordBucket &GetBucket(unsigned index) {
  return static_cast<HackingGame::WordBucket *>(HackingGame_AllWordsMap.data)[index];
}
// The bucket operations receive the array as their first argument.
extern void BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Clear(WordBuckets *, bool);
extern unsigned BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Add_unsigned_int64(WordBuckets *, size_t);
extern unsigned
BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Add(BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> *,
              const BSFixedStringCS &);
namespace HackingGame {
// src: PC_PDB_2019 0x140bcc830
void ParseDictionaryFile() {
  char pfilename[260];
  strcpy_s(pfilename, sizeof(pfilename), "Interface\\FalloutDict.txt");
  BSResource::StreamPtr spstream;
  BSResource::GetOrCreateStream(pfilename, spstream, false, 0);
  if (!spstream || spstream->Open() != 0 || !spstream->GetSize())
    return;
  MemoryManager::AutoScrapBuffer buffer(spstream->GetSize() + 1, 8);
  char *buff = static_cast<char *>(buffer.pPtr);
  memset(buff, 0, spstream->GetSize() + 1);
  size_t uiread = 0;
  spstream->Read(buff, spstream->GetSize(), uiread);
  if (uiread != spstream->GetSize())
    return;
  BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Clear(&HackingGame_AllWordsMap, true);
  BSScrapArray<BSFixedStringCS> allWordsA;
  {
    unsigned length = static_cast<unsigned>(strlen(buff)) + 1;
    MemoryManager::AutoScrapBuffer copy(length, 8);
    char *text = static_cast<char *>(copy.pPtr);
    strcpy_s(text, length, buff);
    allWordsA.Clear();
    char *context = 0;
    for (char *word = strtok_s(text, " \r\n", &context); word;
         word = strtok_s(0, " \r\n", &context))
      allWordsA.Add(BSFixedStringCS(word));
  }
  HeapSort(allWordsA);
  unsigned bucket = 0;
  for (unsigned i = 0; i < allWordsA.GetSize(); ++i) {
    size_t len = allWordsA[i].QLength();
    if (!HackingGame_AllWordsMap.size || len != GetBucket(bucket).GetID())
      bucket = BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Add_unsigned_int64(&HackingGame_AllWordsMap, len);
    BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Add(&GetBucket(bucket).DataA, allWordsA[i]);
  }
}
} // namespace HackingGame
}   // namespace ns_HackingGame_ParseDictionaryFile
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bcce20  game/interface/menus/TerminalMenu.cpp:809
namespace ns_HackingGame_Update {
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
class TerminalMenu;
class TutorialEvent {
public:
  BSFixedString name;
  BGSMessage* data;
  TutorialEvent(const BSFixedString &n) : name(n), data(0) {}
};
enum UI_MESSAGE_TYPE { HideMenu = 3 };
class UIMessageQueue {
public:
  void AddMessage(const BSFixedString &, enum UI_MESSAGE_TYPE);
};
extern class BSFixedString const &InterfaceStrings_QTerminalMenu();
extern void HackingGame_UpdateSelectionData();
extern unsigned int HackingGame_ConvertCharIndex(unsigned int auiIndex);
extern char const *BSFixedStringCS_QString(BSFixedStringCS const *self);
extern void UIUtils_PlayMenuSound_char(char const *apSoundNameA);
extern void HackingGame_SetHighlight(int auiIndexMain, char const *apSelectionMain,
                          int auiIndexRunover, char const *apSelectionRunover);
extern void TerminalMenu_SetResponseText(TerminalMenu *self, char const *apText,
                          unsigned int auiHowLongMS);
extern bool TerminalMenu_IsTextAnimating(TerminalMenu *self);
extern void BSTEventSource_TutorialEvent_Notify(void *self, class TutorialEvent const &arEvent);
struct HackWord {
  BSFixedStringCS text;
  unsigned pos;
};
extern HackWord *HackingGame_GameWordMap;
extern unsigned char HackingGame_ucFlags;
extern unsigned __int64 HackingGame_uiLockout;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern unsigned HackingGame_uiCurWordIndex, HackingGame_GameWordMap_iSize, HackingGame_uiWordSize, HackingGame_uiCurIndex,
    HackingGame_uiBonusEndIndex;
extern char cselectionMain[13], cselectionRunover[13];
struct BSString {
  const char *pData;
  const char *c_str() const { return pData ? pData : ""; }
  char operator[](size_t i) const { return c_str()[i]; }
};
extern BSString HackingGame_strGameBoard;
extern TerminalMenu *HackingGame_pmenu;
struct ScriptEventSourceHolder {
  char sources[0x120];
  char tutorial;
};
extern ScriptEventSourceHolder *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
namespace HackingGame {
// src: PC_PDB_2019 0x140bcce20
void Update(unsigned __int64 auiTime) {
  if (HackingGame_ucFlags & 1) {
    if (HackingGame_ucFlags & 4) {
      if (!HackingGame_uiLockout)
        HackingGame_uiLockout = auiTime + 3000;
      if (auiTime > HackingGame_uiLockout) {
        UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings_QTerminalMenu(), HideMenu);
      }
    } else if (HackingGame_ucFlags & 2) {
      unsigned previous = HackingGame_uiCurWordIndex;
      int mainIndex, runover = -1;
      const char *response;
      HackingGame_UpdateSelectionData();
      if (HackingGame_uiCurWordIndex >= HackingGame_GameWordMap_iSize || previous != HackingGame_uiCurWordIndex) {
        if (HackingGame_uiCurWordIndex < HackingGame_GameWordMap_iSize) {
          const HackWord &selected = HackingGame_GameWordMap[HackingGame_uiCurWordIndex];
          mainIndex = HackingGame_ConvertCharIndex(selected.pos);
          response = BSFixedStringCS_QString(&selected.text);
          const HackWord &current = HackingGame_GameWordMap[HackingGame_uiCurWordIndex];
          unsigned next = (current.pos / 12 + 1) * 12;
          if (next - current.pos >= HackingGame_uiWordSize) {
            strcpy_s(cselectionMain,
                     strlen(BSFixedStringCS_QString(&HackingGame_GameWordMap[HackingGame_uiCurWordIndex].text)) +
                         1,
                     BSFixedStringCS_QString(&current.text));
          } else {
            memset(cselectionMain, 0, sizeof cselectionMain);
            memset(cselectionRunover, 0, sizeof cselectionRunover);
            unsigned count = next - current.pos;
            for (unsigned i = 0; i < HackingGame_uiWordSize; ++i) {
              if (i < count)
                cselectionMain[i] =
                    BSFixedStringCS_QString(&HackingGame_GameWordMap[HackingGame_uiCurWordIndex].text)[i];
              else
                cselectionRunover[i - count] =
                    BSFixedStringCS_QString(&HackingGame_GameWordMap[HackingGame_uiCurWordIndex].text)[i];
            }
            runover = HackingGame_ConvertCharIndex(next);
          }
          UIUtils_PlayMenuSound_char("UITerminalCharMultiple");
        } else {
          unsigned start = HackingGame_uiCurIndex;
          mainIndex = HackingGame_ConvertCharIndex(start);
          if (HackingGame_uiBonusEndIndex < 384) {
            memset(cselectionMain, 0, sizeof cselectionMain);
            memcpy_s(cselectionMain, sizeof cselectionMain,
                     &HackingGame_strGameBoard.c_str()[mainIndex],
                     HackingGame_uiBonusEndIndex - start + 1);
            UIUtils_PlayMenuSound_char("UITerminalCharMultiple");
          } else {
            cselectionMain[0] = HackingGame_strGameBoard[mainIndex];
            cselectionMain[1] = 0;
            UIUtils_PlayMenuSound_char("UITerminalCharSingle");
          }
          response = cselectionMain;
        }
        HackingGame_SetHighlight(mainIndex, cselectionMain, runover, cselectionRunover);
        TerminalMenu_SetResponseText(HackingGame_pmenu, response, 5000);
      }
      HackingGame_ucFlags &= ~2;
    }
  } else if (!TerminalMenu_IsTextAnimating(HackingGame_pmenu)) {
    HackingGame_ucFlags |= 3;
    BSTEventSource_TutorialEvent_Notify(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorial,
                  TutorialEvent(BSFixedString("HackingEntered")));
  }
}
} // namespace HackingGame
}   // namespace ns_HackingGame_Update

// @f4 0x140bcd3f0  game/interface/menus/TerminalMenu.cpp:965
namespace ns_HackingGame_SetHighlight {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs,
                    unsigned __int64 nargs, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };
    union ValueUnion {
        double NValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    void SetNumber(double num) { Type = VT_Number; mValue.NValue = num; }
    void SetString(const char* str) { Type = VT_String; mValue.pString = str; }
    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs,
                                        (Type & VTC_TypeMask) == VT_DisplayObject);
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

extern Scaleform::GFx::Value HackingGame_TerminalMenuObj;

namespace HackingGame {
void SetHighlight(int auiIndexMain, char const* apSelectionMain, int auiIndexRunover, char const* apSelectionRunover);
}

// src: PC_PDB_2019 0x140bcd3f0
void HackingGame::SetHighlight(int auiIndexMain, char const* apSelectionMain, int auiIndexRunover, char const* apSelectionRunover)
{
    Scaleform::GFx::Value params[4];
    params[0].SetNumber(auiIndexMain);
    params[1].SetString(apSelectionMain);
    params[2].SetNumber(auiIndexRunover);
    params[3].SetString(apSelectionRunover);
    HackingGame_TerminalMenuObj.Invoke("ShowHackingHighlight", 0, params, 4);
}
}   // namespace ns_HackingGame_SetHighlight

// @f4 0x140bcd500  game/interface/menus/TerminalMenu.cpp:984
namespace ns_HackingGame_MakeSelection {

template <int A, int B> class BSUntypedPointerHandle {
public:
  uint32_t uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() { this->uiHandle = 0; }
  BSPointerHandle(const BSPointerHandle &o) { this->uiHandle = o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR {
public:
  ObjectRefHandle GetHandle();
};
extern void TESObjectREFR_UnLock(TESObjectREFR *self);

class Actor {
public:
  void RewardExperience(float afAmount, bool abDirect, TESObjectREFR *apActionTarget, TESObjectWEAP *apKillWeapon);
};
class PlayerCharacter;
extern PlayerCharacter *pPlayer_2;
class PlayerCharacter : public Actor {
public:
  static PlayerCharacter *GetSingleton() { return pPlayer_2; }
  void LockOutOfTerminal(ObjectRefHandle ahTerminal);
};

enum LOCK_LEVEL { LOCK_LEVEL_VERY_EASY = 0, LOCK_LEVEL_EASY = 1, LOCK_LEVEL_AVERAGE = 2, LOCK_LEVEL_HARD = 3 };
enum DifficultyLevel { DIFFICULTY_VERY_EASY = 0, DIFFICULTY_EASY = 1, DIFFICULTY_NORMAL = 2, DIFFICULTY_HARD = 3, DIFFICULTY_VERY_HARD = 4 };

class BGSTerminal {
public:
  LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR *apRef);
};

namespace GamePlayFormulas {
enum ExperienceActivity { EXPERIENCE_HACK_COMPUTER = 1 };
float GetExperienceReward(ExperienceActivity aeActivity, DifficultyLevel aeDifficulty, float afXPBase);
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}
namespace TerminalHacked {
void NotifyOfTerminalHacked(ObjectRefHandle ahTerminal);
}
namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax);
}

class TerminalMenu {
public:
  enum Mode { MODE_HACKING_SUCCESS = 3 };
  void SetResponseText(const char *apText, unsigned int auiHowLongMS);
  void PushResponseLog(const char *apText, bool abPushResponseText);
  void SetMode(Mode aeNewMode);
  void SetDisplayText(const char *apText);
};

class BSFixedString {
public:
  const char *pData;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
class TutorialEvent {
public:
  BSFixedString name;
  BGSMessage* data;
  TutorialEvent(const BSFixedString &n) : name(n), data(0) {}
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};
struct ScriptEventSourceHolder {
  char sources[0x120];
  BSTEventSource<TutorialEvent> tutorial;
};
extern ScriptEventSourceHolder *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned int BGSStoryEventManager_AddEvent(BGSStoryEventManager *self, unsigned int auiIndex, const void *apEvent);
struct BGSHackTerminal;
extern void BGSHackTerminal_ctor(BGSHackTerminal *self, TESObjectREFR *apTerminal, unsigned int auiSuccess);
struct BGSHackTerminal {
  uint32_t hTerminal;
  unsigned int uiSuccess;
  BGSHackTerminal(TESObjectREFR *apTerminal, unsigned int auiSuccess) { BGSHackTerminal_ctor(this, apTerminal, auiSuccess); }
};
extern unsigned int BGSHackTerminal_uiIndex;

extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *self, void *val, void *pobj);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult, const char *name, void *pargs,
                          unsigned __int64 nargs, bool isdobj);

class Value {
public:
  enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_DisplayObject = 10, VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f };
  union ValueUnion {
    bool BValue;
    void *pData;
  };
  void *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }
  bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  bool Invoke(const char *name, const Value *args, unsigned __int64 n) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, 0, name, const_cast<Value *>(args), n, IsDisplayObject());
  }
};

struct BSString {
  char *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  unsigned int QLength() const {
    return static_cast<unsigned int>(sLen == 0xffff ? strlen(pString) : sLen);
  }
  const char *c_str() const { return pString ? pString : ""; }
};

extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  __forceinline void Add(const T &arItem) {
    struct AllocatorFunctor {
      const void *const *table;
      BSTArrayHeapAllocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned int index =
        AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, sizeof(T));
    if (index != ~0u)
      new (&static_cast<T *>(data)[index]) T(arItem);
  }
};

namespace HackingGame {
struct GameWord {
  BSFixedStringCS Text;
  unsigned int uiPosition;
  bool bRemoved;
};
void SetHighlight(int auiIndexMain, const char *apSelectionMain, int auiIndexRunover, const char *apSelectionRunover);
unsigned int CommonPositions(const char *apString1, const char *apString2);
inline unsigned int GetColNum(unsigned int auiIndex) {
  return auiIndex < 384 ? static_cast<unsigned int>(static_cast<float>(auiIndex) * 0.0026041667f * 2.0f) : 0xffffffff;
}
inline unsigned int GetRowNum(unsigned int auiIndex) {
  return auiIndex < 384 ? static_cast<unsigned int>(static_cast<float>(auiIndex % 192) * 0.0052083335f * 16.0f)
                        : 0xffffffff;
}
inline unsigned int ConvertCharIndex(unsigned int auiIndex) {
  return auiIndex + 7 + GetRowNum(auiIndex) * 28 - GetColNum(auiIndex) * 172;
}
void MakeSelection();
} // namespace HackingGame
extern void HackingGame_ResetGuesses();

extern BSTArray<HackingGame::GameWord> HackingGame_GameWordMap;
extern BSTArray<unsigned int> HackingGame_PastGuesses;
extern BSTArray<unsigned int> HackingGame_UsedBonuses;
extern BSString HackingGame_strGameBoard;
extern unsigned int HackingGame_uiCurIndex, HackingGame_uiWordSize;
extern unsigned int HackingGame_uiPasswordIndex, HackingGame_uiCurWordIndex, HackingGame_uiBonusEndIndex;
extern unsigned int HackingGame_uiNumGuesses;
extern unsigned char HackingGame_ucFlags;
extern PlayerCharacter *pPlayer_2;
extern TerminalMenu *HackingGame_pmenu;
extern BGSTerminal *TerminalMenuUtils_pTerminalObj;
extern TESObjectREFR *TerminalMenuUtils_spTerminalRef;
extern Value HackingGame_TerminalMenuObj;
extern Setting sHackingAccepted, sHackingLikeness, sHackingLockout, sHackingRejected, sHackingTriesReset, sHackingDudRemoved, sHackingError;

// src: PC_PDB_2019 0x140bcd500
void HackingGame::MakeSelection() {
  if (HackingGame_uiCurWordIndex < HackingGame_GameWordMap.size) {
    --HackingGame_uiNumGuesses;
    if (HackingGame_uiCurWordIndex == HackingGame_uiPasswordIndex) {
      HackingGame_pmenu->SetResponseText(sHackingAccepted.uValue.str, 5000);
      DifficultyLevel edifficulty = DIFFICULTY_EASY;
      switch (TerminalMenuUtils_pTerminalObj->GetHackDifficultyLockLevel(TerminalMenuUtils_spTerminalRef)) {
      case LOCK_LEVEL_VERY_EASY:
        edifficulty = DIFFICULTY_EASY;
        break;
      case LOCK_LEVEL_EASY:
        edifficulty = DIFFICULTY_NORMAL;
        break;
      case LOCK_LEVEL_AVERAGE:
        edifficulty = DIFFICULTY_HARD;
        break;
      case LOCK_LEVEL_HARD:
        edifficulty = DIFFICULTY_VERY_HARD;
        break;
      }
      PlayerCharacter::GetSingleton()->RewardExperience(
          GamePlayFormulas::GetExperienceReward(GamePlayFormulas::EXPERIENCE_HACK_COMPUTER, edifficulty, -1.0f), false,
          0, 0);
      UIUtils::PlayMenuSound("UITerminalPasswordGood");
      TESObjectREFR_UnLock(TerminalMenuUtils_spTerminalRef);
      SetHighlight(-1, 0, -1, 0);
      HackingGame_pmenu->SetMode(TerminalMenu::MODE_HACKING_SUCCESS);
      BGSHackTerminal hackevent(TerminalMenuUtils_spTerminalRef, 1);
      BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSHackTerminal_uiIndex, &hackevent);
      TerminalHacked::NotifyOfTerminalHacked(TerminalMenuUtils_spTerminalRef->GetHandle());
    } else {
      char pcmessageA[260];
      if (HackingGame_uiNumGuesses) {
        const char *panswer = HackingGame_GameWordMap[HackingGame_uiPasswordIndex].Text.QString();
        BSsprintf_char_uint64(pcmessageA, sizeof(pcmessageA), sHackingLikeness.uValue.str,
                      CommonPositions(HackingGame_GameWordMap[HackingGame_uiCurWordIndex].Text.QString(), panswer));
        HackingGame_PastGuesses.Add(HackingGame_uiCurWordIndex);
      } else {
        strcpy_s(pcmessageA, sizeof(pcmessageA), sHackingLockout.uValue.str);
        PlayerCharacter::GetSingleton()->LockOutOfTerminal(TerminalMenuUtils_spTerminalRef->GetHandle());
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorial.Notify(TutorialEvent(BSFixedString("TerminalLockout")));
        HackingGame_ucFlags |= 4;
      }
      UIUtils::PlayMenuSound("UITerminalPasswordBad");
      HackingGame_pmenu->PushResponseLog(sHackingRejected.uValue.str, true);
      HackingGame_pmenu->PushResponseLog(pcmessageA, false);
      HackingGame_TerminalMenuObj.Invoke("RemoveGuessBlock", 0, 0);
      BGSHackTerminal hackevent(TerminalMenuUtils_spTerminalRef, 0);
      BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSHackTerminal_uiIndex, &hackevent);
    }
  } else if (HackingGame_uiBonusEndIndex < 384) {
    if (!(HackingGame_ucFlags & 8) && BSRandom::UnsignedInt(4) == 0) {
      HackingGame_ResetGuesses();
      HackingGame_pmenu->PushResponseLog(sHackingTriesReset.uValue.str, true);
      HackingGame_ucFlags |= 8;
      Value param(true);
      HackingGame_TerminalMenuObj.Invoke("ShowHackingGuesses", &param, 1);
      UIUtils::PlayMenuSound("UITerminalPasswordHelpAttempts");
    } else {
      unsigned int uiword;
      do {
        uiword = BSRandom::UnsignedInt(HackingGame_GameWordMap.size);
      } while (uiword == HackingGame_uiPasswordIndex || HackingGame_GameWordMap[uiword].bRemoved);
      HackingGame_GameWordMap[uiword].bRemoved = true;
      for (unsigned int i = 0; i < HackingGame_uiWordSize; ++i) {
        unsigned __int64 uiindex = ConvertCharIndex(HackingGame_GameWordMap[uiword].uiPosition + i);
        if (HackingGame_strGameBoard.pString && uiindex < HackingGame_strGameBoard.QLength())
          HackingGame_strGameBoard.pString[uiindex] = '.';
      }
      HackingGame_pmenu->SetDisplayText(HackingGame_strGameBoard.c_str());
      HackingGame_TerminalMenuObj.Invoke("FinishAnimatingText", 0, 0);
      HackingGame_pmenu->PushResponseLog(sHackingDudRemoved.uValue.str, true);
      UIUtils::PlayMenuSound("UITerminalPasswordHelpDud");
    }
    HackingGame_UsedBonuses.Add(HackingGame_uiCurIndex);
    HackingGame_uiBonusEndIndex = 0xffffffff;
  } else {
    HackingGame_pmenu->PushResponseLog(sHackingError.uValue.str, true);
  }
}
}   // namespace ns_HackingGame_MakeSelection

// @f4 0x140bce460  game/interface/menus/TerminalMenu.cpp:2258
namespace ns_TerminalMenu_lambda_592d46bb_operator_call {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool aligned);

    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t alignment);
        ~AutoScrapBuffer();

        char* GetPtr() const { return static_cast<char*>(pData); }

        void* pData;
    };

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

// The shared empty string.
extern const char str_empty[];

class DynamicMemoryManagementPol {
public:
    static void Deallocate(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
};

template <class CharT, int MAXSIZE, class Policy>
class BSStringT {
public:
    BSStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}
    BSStringT(const CharT* text) : pString(nullptr), usLength(0), usMaxLength(0) { Set(text, 0); }
    ~BSStringT() {
        if (pString) {
            Policy::Deallocate(pString);
            pString = nullptr;
        }
    }

    bool Set(const CharT* text, uint64_t maxLength);

    const CharT* c_str() const { return pString ? pString : str_empty; }
    uint32_t GetLength() const { return usLength == 0xFFFF ? static_cast<uint32_t>(strlen(pString)) : usLength; }

    CharT* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {
public:
    BSString(const char* text) : BSStringT<char, -1, DynamicMemoryManagementPol>(text) {}
};

int FormatBSString(BSString* string, const char* format, ...);

namespace detail {
template <class CharT, bool CS>
class BSFixedString {
public:
    const CharT* pData;
};
}  // namespace detail

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

class TESObjectREFR;
class ExtraDataList;

class TESConditionItem;
class TESCondition {
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    TESConditionItem* pHead;
};


class ExtraTextDisplayData : public BSExtraData {
public:
    void ReplaceTagsInString(BSStringT<char, -1, DynamicMemoryManagementPol>& text) const;
};

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectREFR {
public:
    char pad000[0x100];
    BSTSmartPointer<ExtraDataList> extraList;
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

class PlayerCharacter : public TESObjectREFR {};


// The terminal reference the menu shows.
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;

namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
        bool PushBack(void* data, const Value& value);
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(const char* text) : pObjectInterface(nullptr), Type(VT_String) { mValue.pString = text; }
    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    bool SetMember(const char* name, const Value& value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        const char* pString;
        void* pData;
    } mValue;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateObject(Value* value, const char* className, const Value* args, uint32_t argCount);
};

}  // namespace GFx
}  // namespace Scaleform

class BGSTerminal {
public:
    class MenuItem {
    public:
        detail::BSFixedString<char, true> itemText;
        char pad08[0x10];
        TESCondition conditions;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 arg1, A2 arg2);
};

class TerminalMenu {
public:
    struct ListItem {
        char data[0x30];
    };

    char pad000[0x40];
    Scaleform::GFx::Movie* uiMovie;
    char pad048[0x158];
    BSTArray<ListItem, BSTArrayHeapAllocator> listItems;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// Copies a string without its carriage returns.
static void CopyWithoutCarriageReturns(char* out, const char* in) {
    for (; in && *in; ++in) {
        if (*in != '\r') {
            *out++ = *in;
        }
    }
    *out = '\0';
}

// Adds one menu entry to the terminal's item list when its conditions pass. The body of the functor TerminalMenu
// runs over a BGSTerminal's menu items; its real name is unknown (FUN_ placeholder).
struct TerminalMenuItemAdder {
    BSContainer::ForEachResult TerminalMenu_lambda_592d46bb_operator_call(const BGSTerminal::MenuItem& item) const;

    TerminalMenu* menu;
    Scaleform::GFx::Value* itemArray;
    const BGSTerminal** terminal;
};

BSContainer::ForEachResult TerminalMenuItemAdder::TerminalMenu_lambda_592d46bb_operator_call(const BGSTerminal::MenuItem& item) const {
    if (item.conditions.IsTrue(TerminalMenuUtils_spTerminalRef, pPlayer_2)) {
        Scaleform::GFx::Value obj;
        menu->uiMovie->CreateObject(&obj, nullptr, nullptr, 0);
        BSString itemtext(GetTextAfterLocalizationId(item.itemText));
        {
            MemoryManager::AutoScrapBuffer buffer(itemtext.GetLength() + sizeof(char), 8);
            CopyWithoutCarriageReturns(buffer.GetPtr(), itemtext.c_str());
            itemtext.Set(buffer.GetPtr(), 0);
        }
        if (TerminalMenuUtils_spTerminalRef) {
            BSExtraData* extra = GetTextDisplayDataExtraData(TerminalMenuUtils_spTerminalRef->extraList);
            if (extra) {
                static_cast<ExtraTextDisplayData*>(extra)->ReplaceTagsInString(itemtext);
            }
        }
        FormatBSString(&itemtext, "[%s]", itemtext.c_str());
        obj.SetMember("fullText", Scaleform::GFx::Value(itemtext.c_str()));
        obj.SetMember("text", Scaleform::GFx::Value(str_empty));
        itemArray->PushBack(obj);
        menu->listItems.Add<const BGSTerminal::MenuItem&, const BGSTerminal*>(item, *terminal);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TerminalMenu_lambda_592d46bb_operator_call

// @f4 0x140bcf380  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_HackingGame {
// A case-sensitive shared engine string.  src: modding community (BSFixedStringCS)
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);

    void* data;
};

// One entry of a string heap: a name ordered by its priority.  src: reasoned name
struct Unknown_Entry {
    BSFixedStringCS name;
    int32_t priority;
    bool flag;
};

// A binary max-heap of entries, ordered by priority.  src: reasoned name
class Unknown_Heap {
public:
    void ArrayBuildHeap_HackingGame(uint32_t index, uint32_t count);

    Unknown_Entry* entries;
};

// Moves the entry at index down the heap until neither child has a higher priority.
void Unknown_Heap::ArrayBuildHeap_HackingGame(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t hole = auiStart;
    uint32_t child = auiStart * 2 + 1;
    Unknown_Entry start(entries[auiStart]);
    while (child < auiEnd) {
        if (child + 1 < auiEnd && entries[child].priority - entries[child + 1].priority < 0) {
            ++child;
        }
        if (entries[child].priority - start.priority < 0) {
            break;
        }
        entries[hole] = entries[child];
        hole = child;
        child = child * 2 + 1;
    }
    entries[hole] = start;
}
}   // namespace ns_ArrayBuildHeap_HackingGame

// @f4 0x140bcf890  bscore/BSTArray.h:712
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0be2aa1e {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
// src: PDB 1.10.155 (enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x1400248f0); the game's code inlines it.// src: PDB 1.10.155 (members, the constructors and the destructor)
template <unsigned int Bits, unsigned int Mask>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

// src: PDB 1.10.155 (GetUniqueID and GetOriginalReference with their parameters), shared map names
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusRefID, unsigned int& aruiBaseID) const;
    ObjectHandle GetOriginalReference() const;
};

// src: PDB 1.10.155 (the first members up to the form type, which the function reads)
class TESBoundObject
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x12];
    uint8_t ucFormType;
};

class BGSNote : public TESBoundObject
{
};

// src: PDB 1.10.155 (member, GetPtr and the dereference of the smart pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, the nested stack data class with its members and QExtra); the body of QExtra is ours
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual void unknown000();

        ExtraDataList& QExtra() const { return *spExtra.GetPtr(); }

        unsigned int uiRefCount;
        uint8_t unknown00C[4];
        void* spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, the const begin and end and the member
// template ForEach with its parameter); the inline members with their bodies as the template defines them; an empty
// array gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const;
};

class GetCurrentHolotapeLambda
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject && arItem.pObject->ucFormType == 0x32)
        {
            pterminalHolotape = static_cast<BGSNote*>(arItem.pObject);
            arItem.spStackData->QExtra().GetUniqueID(arusCurrentHolotapeRefID, aruiCurrentHolotapeBaseID);
            arhHolotapeOriginalRef = arItem.spStackData->QExtra().GetOriginalReference();
        }
        return BSContainer::Stop;
    }

    BGSNote*& pterminalHolotape;
    unsigned short& arusCurrentHolotapeRefID;
    unsigned int& aruiCurrentHolotapeBaseID;
    ObjectHandle& arhHolotapeOriginalRef;
};

template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetCurrentHolotapeLambda>(
    const GetCurrentHolotapeLambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayConstIterator<BGSInventoryItem> it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0be2aa1e
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140bd00a0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0be2aa1e {
struct Manager;
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0be2aa1e(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_8ca1b96e(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0be2aa1e(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_8ca1b96e(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0be2aa1e

// @f4 0x140bd0130  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bab6dcab {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_4ef44d26(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_4ef44d26(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bab6dcab

// @f4 0x140bd0310  shared/extradata/ExtraDataList.h:1178
namespace ns_ExtraDataList_ForEachLinkedRef_lambda_8a3e806b {
struct HoldLock;
struct HoldNode;
struct HoldArgs
{
    void*     owner;
    HoldNode* node;
    uint8_t*  flag;
};

void BSReadWriteLock_LockForRead(HoldLock* lock);
void BSReadWriteLock_UnlockRead(HoldLock* lock);
HoldNode* BaseExtraList_GetExtraData(void* pool, uint8_t size);
void BSTArray_ForEach_lambda_9adff059(void* dest, HoldArgs* args);

struct HoldNode
{
    uint8_t unk00[0x18];
    uint8_t body;
};

struct HoldGuard
{
    HoldLock* l;
    HoldGuard(HoldLock* p) : l(p) { BSReadWriteLock_LockForRead(p); }
    ~HoldGuard() { if (l) BSReadWriteLock_UnlockRead(l); }
};

struct ExtraDataList
{
    uint8_t unk00[8];
    uint8_t pool;
    uint8_t unk09[0x17];
    uint8_t lock;

    void ExtraDataList_ForEachLinkedRef_lambda_8a3e806b(void* arg);
};

void ExtraDataList::ExtraDataList_ForEachLinkedRef_lambda_8a3e806b(void* arFunc)
{
    HoldNode* node;
    {
        HoldGuard guard(reinterpret_cast<HoldLock*>(&lock));
        node = BaseExtraList_GetExtraData(&pool, 0x50);
    }
    if (node)
    {
        uint8_t flag = 1;
        HoldArgs args;
        args.owner = arFunc;
        args.node = node;
        args.flag = &flag;
        BSTArray_ForEach_lambda_9adff059(&node->body, &args);
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRef_lambda_8a3e806b

// @f4 0x140bd1260  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_dtor {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The engine's ref-counted string handle, case-sensitive.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // BSFixedStringCS::~BSFixedStringCS  // src: PC_PDB_2019 0x141b427e0
    ~BSFixedStringCS();
    void* data;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x140bd1260
template <>
BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140bd25e0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class TerminalMenu : public IMenu {
public:
    // TerminalMenu::TerminalMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    TerminalMenu* TerminalMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pTerminalMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a TerminalMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<TerminalMenu, &g_pTerminalMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x268);  // sizeof(TerminalMenu)
    if (memory) {
        return static_cast<TerminalMenu*>(memory)->TerminalMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_CreateMenu

// @f4 0x140bd2660  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class TerminalMenuButtons : public IMenu {
public:
    // TerminalMenuButtons::TerminalMenuButtons(UIMessage&)  // src: modding community (Buffout 4 PDB)
    TerminalMenuButtons* TerminalMenuButtons_ctor(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pTerminalMenuButtonsName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a TerminalMenuButtons.  src: reasoned (the TMenuFactory shape; it constructs a TerminalMenuButtons)
template <>
IMenu* TMenuFactory<TerminalMenuButtons, &g_pTerminalMenuButtonsName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xE0);  // sizeof(TerminalMenuButtons)
    if (memory) {
        return static_cast<TerminalMenuButtons*>(memory)->TerminalMenuButtons_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_CreateMenu
