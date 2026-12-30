// src/f4staging/f4blk_140bc0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"

// @f4 0x140bce460
namespace f4m_140bce460 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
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
extern const char DAT_142c4bb83[];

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

    const CharT* c_str() const { return pString ? pString : DAT_142c4bb83; }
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

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

class TESObjectREFR;
class ExtraDataList;

class TESCondition {
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    void* pHead;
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
extern PlayerCharacter* DAT_145aa4388;

class PlayerCharacter : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The terminal reference the menu shows.
extern NiPointer<TESObjectREFR> DAT_145a68e40;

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
    void FUN_1420ff480(Value* value, const char* className, const Value* args, uint32_t argCount);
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
    BSContainer::ForEachResult FUN_140bce460(const BGSTerminal::MenuItem& item) const;

    TerminalMenu* menu;
    Scaleform::GFx::Value* itemArray;
    const BGSTerminal** terminal;
};

BSContainer::ForEachResult TerminalMenuItemAdder::FUN_140bce460(const BGSTerminal::MenuItem& item) const {
    if (item.conditions.IsTrue(DAT_145a68e40, DAT_145aa4388)) {
        Scaleform::GFx::Value entry;
        menu->uiMovie->FUN_1420ff480(&entry, nullptr, nullptr, 0);
        BSString text(GetTextAfterLocalizationId_1401b2e10(item.itemText));
        {
            MemoryManager::AutoScrapBuffer buffer(text.GetLength() + sizeof(char), 8);
            CopyWithoutCarriageReturns(buffer.GetPtr(), text.c_str());
            text.Set(buffer.GetPtr(), 0);
        }
        if (DAT_145a68e40) {
            BSExtraData* extra = GetTextDisplayDataExtraData(DAT_145a68e40->extraList);
            if (extra) {
                static_cast<ExtraTextDisplayData*>(extra)->ReplaceTagsInString(text);
            }
        }
        FormatBSString(&text, "[%s]", text.c_str());
        entry.SetMember("fullText", Scaleform::GFx::Value(text.c_str()));
        entry.SetMember("text", Scaleform::GFx::Value(DAT_142c4bb83));
        itemArray->PushBack(entry);
        menu->listItems.Add<const BGSTerminal::MenuItem&, const BGSTerminal*>(item, *terminal);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140bce460
