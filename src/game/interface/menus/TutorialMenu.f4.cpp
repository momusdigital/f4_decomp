// Functions of game/interface/menus/TutorialMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSFixedString.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "TESForm.h"
#include "types/IUIMessageData.h"
#include "types/TESFullName.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x1412b5300  game/interface/menus/TutorialMenu.cpp:65
#pragma push_macro("SF_INLINE")
namespace ns_TutorialMenu_ProcessMessage {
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
        VT_Array = 9,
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
    bool IsArray() const { return GetType() == VT_Array; }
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
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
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

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};


// A message to a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 UIMessage)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString menu;           // +08
    UI_MESSAGE_TYPE type;         // +10
};



// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};


// The engine's string.  src: PC_PDB_2019 (class name and layout); member functions src: reasoned (the inlined code)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        C* string = pString;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
            pString = 0;
        }
    }
    const C* c_str() const { return pString ? pString : ""; }
    __forceinline unsigned int GetLength() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetAt(size_t index, C c)
    {
        if (pString && index < GetLength()) {
            pString[index] = c;
        }
    }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// The engine's string of chars.  src: PC_PDB_2019 (class name)
class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {
};



// The part of a form that has a description.  src: PC_PDB_2019 (class name)
class TESDescription {
public:
    // src: PC_PDB_2019 (bound name)
    void Get(BSString* text, TESForm* owner);
    uint8_t pad00[0x10];
};

// A message form.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 BGSMessage)
class BGSMessage {
public:
    virtual ~BGSMessage();
    uint8_t pad08[0x18];
    TESFullName fullName;        // +20
    TESDescription description;  // +30
};

// The data of a tutorial message.  src: reasoned
class TutorialMessageData : public IUIMessageData {
public:
    BGSMessage* message;   // +18
};

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 IMenu: menuObj at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The tutorial pop-up.  src: PC_PDB_2019 (class name)
class TutorialMenu : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
};

// Shows the tutorial pop-up: the message's name as the title and its description as the text (line breaks become
// spaces), then the button art.
// src: PC_PDB_2019 0x1412b5300
UI_MESSAGE_RESULTS TutorialMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.type) {
    case kMessage_Show:
        if (arMessage.QData() && menuObj.IsDisplayObject()) {
            BGSMessage* tutorial = static_cast<TutorialMessageData*>(arMessage.QData())->message;
            Scaleform::GFx::Value titleText;
            Scaleform::GFx::Value helpText;
            if (menuObj.GetMember("HelpTitle", &titleText) && menuObj.GetMember("HelpText", &helpText)) {
                BSString messtext;
                tutorial->description.Get(&messtext, 0);
                Scaleform::GFx::Value textString;
                textString.SetString(tutorial->fullName.GetFullName());
                titleText.Invoke("SetText", 0, &textString, 1);
                for (unsigned int i = 0; i < messtext.GetLength(); ++i) {
                    if (messtext.c_str()[i] == '\r') {
                        messtext.SetAt(i, ' ');
                    }
                }
                textString.SetString(messtext.c_str());
                helpText.SetMember("text", textString);
                menuObj.Invoke("ApplyButtonArt", 0, 0, 0);
            }
        } else {
            result = kMessageResult_Ignore;
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_TutorialMenu_ProcessMessage
#pragma pop_macro("SF_INLINE")

// @f4 0x1412b56f0  game/interface/menus/TutorialMenu.cpp:160
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TutorialMenu_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    bool Insert(uint32_t auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(auiIndex))
            return false;
        T* pItem = GetData() + auiIndex;
        new (pItem) T(arItem);
        return true;
    }

private:
    bool InsertUninitialized(uint32_t auiIndex)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::InsertUninitialized(functor, this->data, this->capacity, auiIndex, sizeof(T));
    }
};

// Inserts the item at its place in an array kept in ascending order; returns the index.
template <class T, class Allocator>
uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiIndex = (uint32_t)-1;
    if (arArray.size == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == (uint32_t)-1)
        {
            uint32_t uiMid = iLow + ((iHigh - iLow) >> 1);
            const T& rEntry = arArray.GetData()[uiMid];
            if (arItem <= rEntry)
            {
                if (rEntry > arItem)
                    iHigh = uiMid - 1;
                else
                    uiIndex = uiMid;
            }
            else
            {
                iLow = uiMid + 1;
            }
        }
        if (uiIndex == (uint32_t)-1)
            uiIndex = iLow;
    }
    if (uiIndex != (uint32_t)-1)
        arArray.Insert(uiIndex, arItem);
    return uiIndex;
}


class TutorialMenu
{
public:
    static void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// The tutorial pages already shown, kept sorted (a static array; its real name is unknown).
extern BSTArray<int, BSTArrayHeapAllocator> TutorialMenu_TutorialsShownA;

// src: PC_PDB_2019 0x1412b56f0
void TutorialMenu::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uiNumTutorialsShown = 0;
    uint32_t uipage = 0;
    apLoadGameBuffer->LoadDataEndian(&uiNumTutorialsShown, 4, 4);
    for (uint32_t i = 0; i < uiNumTutorialsShown; ++i)
    {
        apLoadGameBuffer->LoadDataEndian(&uipage, 4, 4);
        SortedInsert(TutorialMenu_TutorialsShownA, (int)uipage);
    }
}
}   // namespace ns_TutorialMenu_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142acf410  game/interface/menus/TutorialMenu.cpp:28
namespace ns_init_bShowTutorials {
// src: PC_PDB_2019 0x142acf410: bShowTutorials. One definition, two functions: its dynamic initializer 0x142acf410 and its atexit
// destructor 0x142bf5780.
SettingT<INISettingCollection> bShowTutorials("bShowTutorials:Interface", true);
}   // namespace ns_init_bShowTutorials

// @f4 0x142bf5780
// src: PC_PDB_2019 0x142acf410: bShowTutorials. One definition, two functions: its dynamic initializer 0x142acf410 and its atexit
// destructor 0x142bf5780.
SettingT<INISettingCollection> bShowTutorials("bShowTutorials:Interface", true);
