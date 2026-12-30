// Functions of game/interface/menus/PipboyPlayerInfoMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <cstring>
#include "MemoryManager.h"
#include "shared/PipboyPrimitiveValue.h"

// @f4 0x140b9d860  game/interface/menus/PipboySubMenu.h:127
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_char {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* BSFixedStringCS_QString() const;
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<char>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<char>* GetPrimitiveMember(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, char>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<char>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.BSFixedStringCS_QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_char

// @f4 0x140b9d8f0  game/interface/menus/PipboySubMenu.h:127
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_int {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* BSFixedStringCS_QString() const;
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<int>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<int32_t>* GetPrimitiveMember(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, int32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<int32_t>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.BSFixedStringCS_QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_int

// @f4 0x140b9d980  game/interface/menus/PipboySubMenu.h:127
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_double_float {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* BSFixedStringCS_QString() const;
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* GetPrimitiveMember(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// PipboySubMenu::UpdateSimpleDataEntry<double,float>: copies a primitive member of the Pipboy data into a field of the menu's object.
// src: modding community (Buffout 4 PDB)
void PipboySubMenu_UpdateSimpleDataEntry_double_float(PipboyObject* apDataSource, const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse,
                                                 Scaleform::GFx::Value& rValueToModify)
{
    PipboyPrimitiveValue<float>* member = apDataSource->GetPrimitiveMember(aKeyToUse);
    rValueToModify.SetMember(aScaleformKeyToUse.BSFixedStringCS_QString(), Scaleform::GFx::Value(static_cast<double>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_double_float
