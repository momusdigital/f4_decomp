// Functions of bsmenu/components/BSGFxObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x1420f07f0  bsmenu/components/BSGFxObject.cpp:60
namespace ns_BSGFxObject_ctor_Movie_char {
namespace Scaleform {
namespace GFx {
class Movie;
class Value;
}
}
extern "C" bool Scaleform_GFx_Movie_GetVariable(const Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value,
                               const char* path);
namespace Scaleform {
namespace GFx {
class Value {
public:
    // Filled in place. A copy of a returned Value would be released with the temporary.
    Value(const Movie& movie, const char* path) : pObjectInterface(nullptr), Type(VT_Undefined) {
        Scaleform_GFx_Movie_GetVariable(movie, this, path);
    }
    ~Value();

private:
    enum ValueType { VT_Undefined = 0 };
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};


class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    BSGFxObject(const Scaleform::GFx::Movie& movie, const char* path);

};

// src: PC_PDB_2019 0x1420f07f0
BSGFxObject::BSGFxObject(const Scaleform::GFx::Movie& arParentMovie, const char* apPathToObject)
    : Value(arParentMovie, apPathToObject) {}
}   // namespace ns_BSGFxObject_ctor_Movie_char

// @f4 0x1420f08d0  bsmenu/components/BSGFxObject.cpp:77
namespace ns_BSGFxObject_CreateManagedString {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, __int64* pindex, unsigned long ucsCharacter);
int GetEncodeCharSize(unsigned long ucsCharacter);

// Decodes the next character without moving past a terminating null (Scaleform's inline from SF_UTF8Util.h)
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}
}

namespace GFx {
class Value;

class Movie {
public:
    void CreateString(Value* pvalue, const char* pstring);
};

class MovieImpl : public Movie {
};

// src: Scaleform GFx (Kernel/SF_GFx_Player.h): the object interface pointer, the type, the value, the aux data
class Value {
public:
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();

        MovieImpl* pMovieRoot;   // 0x08
    };

    enum ValueType {
        VT_Undefined = 0x00
    };

    union ValueUnion {
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}

    ObjectInterface* pObjectInterface;   // 0x00
    ValueType Type;                      // 0x08
    ValueUnion mValue;                   // 0x10
    unsigned __int64 DataAux;            // 0x18
};
}
}

// src: PC_PDB_2019 (BSGFxObject : Scaleform::GFx::Value)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    Scaleform::GFx::Value CreateManagedString(const char* apInputString);
};

// src: PC_PDB_2019 0x1420f08d0
Scaleform::GFx::Value BSGFxObject::CreateManagedString(const char* apInputString)
{
    Scaleform::GFx::Value kResult;
    const size_t uiLength = strlen(apInputString);
    int iSize = 0;
    bool bValidUTF8 = true;
    const char* pUTFTest = apInputString;
    if (pUTFTest) {
        int iCurrent = *pUTFTest;
        unsigned long uiChar = Scaleform::UTF8Util::DecodeNextChar(&pUTFTest);
        // Q14: the decoded character is tested before the source byte (the game's test order)
        if (!uiChar && iCurrent)
            bValidUTF8 = false;
        while (bValidUTF8 && uiChar) {
            if (uiChar == 0xfffd)
                bValidUTF8 = false;
            iCurrent = pUTFTest ? *pUTFTest : 0;
            uiChar = Scaleform::UTF8Util::DecodeNextChar(&pUTFTest);
            if (!uiChar && iCurrent)
                bValidUTF8 = false;
        }
    }
    if (!bValidUTF8) {
        // Not UTF-8: re-encode every byte as its own character.
        for (unsigned int i = 0; i < uiLength; ++i)
            iSize += Scaleform::UTF8Util::GetEncodeCharSize(apInputString[i] & 0xff);
        MemoryManager::AutoScrapBuffer UTFString(iSize + 1, 8);
        __int64 ioffset = 0;
        for (unsigned int i = 0; i < uiLength; ++i)
            Scaleform::UTF8Util::EncodeChar(static_cast<char*>(UTFString.pPtr), &ioffset, apInputString[i] & 0xff);
        static_cast<char*>(UTFString.pPtr)[iSize] = 0;
        pObjectInterface->pMovieRoot->CreateString(&kResult, static_cast<char*>(UTFString.pPtr));
    } else {
        pObjectInterface->pMovieRoot->CreateString(&kResult, apInputString);
    }
    return kResult;
}
}   // namespace ns_BSGFxObject_CreateManagedString

// @f4 0x1420f0e30  bsmenu/components/BSGFxObject.cpp:144
namespace ns_BSGFxObject_GetMemberString {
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
    // BSGFxObject::GetMemberString  // src: modding community (Buffout 4 PDB)
    const char* GetMemberString(const char* name);
};

// Reads a string member of the object.  src: modding community (Buffout 4 PDB)
const char* BSGFxObject::GetMemberString(const char* apMemberName)
{
    Scaleform::GFx::Value value;
    GetMember(apMemberName, &value);
    return value.GetString();
}
}   // namespace ns_BSGFxObject_GetMemberString

// @f4 0x1420f1020  bsmenu/components/BSGFxObject.cpp:176
namespace ns_BSGFxObject_GetMemberFloat {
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::GetMemberFloat  // src: modding community (Buffout 4 PDB)
    float GetMemberFloat(const char* name);
};

// Reads a number member of the object as a float.  src: modding community (Buffout 4 PDB)
float BSGFxObject::GetMemberFloat(const char* apMemberName)
{
    Scaleform::GFx::Value gfxMember;
    GetMember(apMemberName, &gfxMember);
    float result;
    uint32_t type = gfxMember.Type & VTC_TypeMask;
    if (type == VT_Int) {
        result = static_cast<float>(gfxMember.mValue.IValue);
    } else if (type == VT_UInt) {
        result = static_cast<float>(gfxMember.mValue.UIValue);
    } else {
        result = static_cast<float>(gfxMember.mValue.NValue);
    }
    return result;
}
}   // namespace ns_BSGFxObject_GetMemberFloat

// @f4 0x1420f10c0  bsmenu/components/BSGFxObject.cpp:187
namespace ns_BSGFxObject_SetMemberString {
class BSGFxObject;

class ObjectInterface
{
public:
    bool SetMember(void* data, const char* name, const BSGFxObject& value, bool isDisplayObject);
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(BSGFxObject* value, void* data);
};

class BSGFxObject
{
public:
    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t unk0C;
    union
    {
        void* data;
        const char* string;
    } value;

    BSGFxObject(const char* text) : objectInterface(0), type(6)
    {
        value.string = text;
    }
    ~BSGFxObject()
    {
        if (IsManagedValue())
            objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, value.data);
    }

    bool IsManagedValue() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }

    bool SetMember(const char* name, const BSGFxObject& member) const
    {
        return objectInterface->SetMember(value.data, name, member, IsDisplayObject());
    }

    void BSGFxObject_SetMemberString(const char* name, const char* text);
};

void BSGFxObject::BSGFxObject_SetMemberString(const char* apMemberName, const char* apValue)
{
    SetMember(apMemberName, BSGFxObject(apValue));
}
}   // namespace ns_BSGFxObject_SetMemberString

// @f4 0x1420f1130  bsmenu/components/BSGFxObject.cpp:193
namespace ns_BSGFxObject_SetMemberBool {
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::SetMemberBool  // src: modding community (Buffout 4 PDB)
    void SetMemberBool(const char* name, bool value);
};

// Sets a member of the object.  src: modding community (Buffout 4 PDB)
void BSGFxObject::SetMemberBool(const char* apMemberName, bool aValue)
{
    SetMember(apMemberName, Scaleform::GFx::Value(aValue));
}
}   // namespace ns_BSGFxObject_SetMemberBool

// @f4 0x1420f11a0  bsmenu/components/BSGFxObject.cpp:199
namespace ns_BSGFxObject_SetMemberInt {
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::SetMemberInt  // src: modding community (Buffout 4 PDB)
    void SetMemberInt(const char* name, int32_t value);
};

// Sets a member of the object.  src: modding community (Buffout 4 PDB)
void BSGFxObject::SetMemberInt(const char* apMemberName, int32_t aValue)
{
    SetMember(apMemberName, Scaleform::GFx::Value(aValue));
}
}   // namespace ns_BSGFxObject_SetMemberInt

// @f4 0x1420f1280  bsmenu/components/BSGFxObject.cpp:211
namespace ns_BSGFxObject_SetMemberFloat {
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::SetMemberFloat  // src: modding community (Buffout 4 PDB)
    void SetMemberFloat(const char* name, float value);
};

// Sets a member of the object.  src: modding community (Buffout 4 PDB)
void BSGFxObject::SetMemberFloat(const char* apMemberName, float aValue)
{
    SetMember(apMemberName, Scaleform::GFx::Value(static_cast<double>(aValue)));
}
}   // namespace ns_BSGFxObject_SetMemberFloat

// @f4 0x1420f1300  bsmenu/components/BSGFxObject.cpp:218
namespace ns_BSGFxObject_GetElement {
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
        bool GetElement(void* data, uint32_t index, Value* value);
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
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    Value(const Value& other);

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
    // BSGFxObject::GetElement  // src: modding community (Buffout 4 PDB)
    Scaleform::GFx::Value GetElement(uint32_t index);
};

// Writes formatted text into a buffer.  src: modding community (Buffout 4 PDB)
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

// The format of an element's name ("%u").  src: reasoned
extern const char str_u[];

// An element of the object: from the array, or else the member named by the index.
Scaleform::GFx::Value BSGFxObject::GetElement(uint32_t index)
{
    Scaleform::GFx::Value result;
    if (IsArray()) {
        Value::GetElement(index, &result);
    } else {
        char name[11];
        FormatTextBuffer(name, sizeof(name), str_u, index);
        GetMember(name, &result);
    }
    return result;
}
}   // namespace ns_BSGFxObject_GetElement

// @f4 0x1420f13b0  bsmenu/components/BSGFxObject.cpp:381
namespace ns_BSGFxObject_AcquireFlashObjectByMemberName {
int FormatTextBuffer(char* a_buffer, unsigned __int64 a_size, const char* a_format, ...);

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kTypeMask = 0x8F,
        kDisplayObject = 0x0A,
        kManagedBit = 0x40
    };

    Value() : objectInterface(0), type(0) {}
    Value(const Value& other);
    ~Value();
    Value& operator=(const Value& other);

    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};
} }

void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(Scaleform::GFx::Value::ObjectInterface* objectInterface, void* data, const char* name, Scaleform::GFx::Value* result, bool isDisplayObject);

inline Scaleform::GFx::Value::Value(const Value& other) :
    objectInterface(0),
    type(other.type),
    value(other.value),
    dataAux(other.dataAux)
{
    if (other.IsManaged()) {
        objectInterface = other.objectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(objectInterface, this, value.data);
    }
}

inline Scaleform::GFx::Value::~Value()
{
    if (IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, value.data);
        objectInterface = 0;
    }
}

inline Scaleform::GFx::Value& Scaleform::GFx::Value::operator=(const Value& other)
{
    if (this != &other) {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, value.data);
            objectInterface = 0;
        }
        type = other.type;
        value = other.value;
        dataAux = other.dataAux;
        if (other.IsManaged()) {
            objectInterface = other.objectInterface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(objectInterface, this, value.data);
        }
    }
    return *this;
}

// Walks a dotted member path (for example "a.b.c") starting at root and returns the final member.
Scaleform::GFx::Value BSGFxObject_AcquireFlashObjectByMemberName(const Scaleform::GFx::Value& arFlashObject, const char* apRelativePathToMember)
{
    Scaleform::GFx::Value result;
    Scaleform::GFx::Value gfxParent(arFlashObject);
    char szWritableBuffer[260];
    FormatTextBuffer(szWritableBuffer, 260, "%s.", apRelativePathToMember);
    char* pContext = 0;
    for (char* token = strtok_s(szWritableBuffer, ".", &pContext); token; token = strtok_s(0, ".", &pContext)) {
        Scaleform_GFx_Value_ObjectInterface_GetMember(gfxParent.objectInterface, gfxParent.value.data, token, &result, gfxParent.IsDisplayObject());
        gfxParent = result;
    }
    return result;
}
}   // namespace ns_BSGFxObject_AcquireFlashObjectByMemberName
