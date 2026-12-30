// src/f4staging/f4blk_140bc0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bc87c0
namespace f4m_140bc87c0 {
class ExtraDataList;
class TerminalMenu;

namespace detail {
template <class Char, bool CaseSensitive> class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* buffer;
    };

    static MemoryManager& Instance();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class DynamicMemoryManagementPol {
public:
    static void Free(void* memory)
    {
        if (memory)
            MemoryManager::Instance().Deallocate(memory, false);
    }
};

extern const char DAT_142c4bb83[];

template <class Char, int StaticSize, class Policy> class BSStringT {
public:
    explicit BSStringT(const Char* text) : data(0), length(0), capacity(0) { Set(text); }
    ~BSStringT() { Policy::Free(data); }

    bool Set(const Char* text, size_t length = 0);
    size_t QLength() const { return length == 0xffff ? static_cast<unsigned int>(strlen(data)) : length; }
    const Char* c_str() const { return data ? data : DAT_142c4bb83; }

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class ExtraTextDisplayData : public BSExtraData {
public:
    void ReplaceTagsInString(BSString& text) const;
};

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

class ExtraDataList {
public:
    template <class T> T* GetByType() const;
};

template <> inline ExtraTextDisplayData* ExtraDataList::GetByType<ExtraTextDisplayData>() const
{
    return static_cast<ExtraTextDisplayData*>(GetTextDisplayDataExtraData(this));
}

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }

private:
    long refCount;
};

class TESObjectREFR {
public:
    void DecRefCount() { handleRef.DecRefCount(); }
    const ExtraDataList* GetExtraList() const { return extraData; }

    char formComponents[0x20];
    BSHandleRefObject handleRef;
    char referenceComponents[0xd0];
    ExtraDataList* extraData;
};

// Pointer layout used by the handle manager. Callers release acquired references.
template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}

    T* get() const { return pointer; }
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : bits(0) {}

private:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    T* Acquire();
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Handle> inline T* BSPointerHandle<T, Handle>::Acquire()
{
    NiPointer<T> reference;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, reference);
    return reference.get();
}

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count, bool displayObject);
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value(bool value) : objectInterface(0), type(kBoolean) { data.boolean = value; }
    Value(const char* value) : objectInterface(0), type(kString) { data.string = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        type = kUndefined;
    }

    const Value& operator=(const Value& rhs);
    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const
    {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) const
    {
        return objectInterface->SetMember(data.object, name, value, IsDisplayObject());
    }

protected:
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
    bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        objectInterface->ObjectRelease(this, data.object);
        objectInterface = 0;
    }

private:
    enum Type : unsigned int { kUndefined = 0, kBoolean = 2, kString = 6, kDisplayObject = 10, kTypeMask = 0x8f };
    ObjectInterface* objectInterface;
    Type type;
    union {
        void* object;
        bool boolean;
        const char* string;
    } data;
    uint64_t auxiliary;
};
}
}

class BGSLocalizedString {
public:
    void SetString(const char* text);
};

class BGSNote {
public:
    enum Type { kAudio = 1, kProgram = 3 };
    char formComponents[0x100];
    uint8_t type;
};

class PlayerCharacter {
public:
    bool IsHolotapePlaying(BGSNote* tape) const;
    bool PauseHolotape(BGSNote* tape);
};

class BSFixedString {
    const char* data;
};

class TerminalImage {
public:
    virtual ~TerminalImage();

    const BSFixedString& QTexturePath() const { return path; }

private:
    BSFixedString path;
};

class BGSTerminal {
public:
    struct MenuItem {
        enum Flag { kReturnToTop = 1, kRefreshList = 2, kSubmenu = 4, kDisplayText = 8, kDisplayImage = 16 };
        const void* conditions;
        const void* responseText;
        union {
            BGSTerminal* submenu;
            const detail::BSFixedString<char, true>* text;
            const TerminalImage* image;
        };
        const void* entryText;
        uint16_t id;
        uint8_t flags;
    };
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value);
    unsigned int QSize() const { return size; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

enum UI_MESSAGE_TYPE { kHide = 3 };
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

namespace InterfaceStrings {
const BSFixedString& QTerminalMenu();
}

namespace UIUtils {
void PlayMenuSound(const char* eventName);
}

namespace TerminalMenuUtils {
BGSTerminal* GetTopLevel();
const char* GetLoginScreenText();
BGSNote* GetCurrentHolotape(ObjectRefHandle& tapeHandle, unsigned int& ownerID, unsigned short& uniqueID);
}

namespace HackingGame {
void GenerateGameBoard();
}

namespace TESObjectREFR_Events {
void SendHolotapePlay(TESObjectREFR* tape, TESObjectREFR* terminal, unsigned int ownerID, unsigned short uniqueID);
}

extern TerminalMenu* DAT_145a68c30;
extern BGSTerminal* DAT_145a68c38;
extern BGSTerminal* DAT_145a68d48;
extern NiPointer<TESObjectREFR> DAT_145a68e40;
extern UIMessageQueue* DAT_1458d0ac8;
extern const char* DAT_143730b20;
extern Scaleform::GFx::Value DAT_145a68e60;
extern BSString DAT_145a68ee0;
extern PlayerCharacter* DAT_145aa4388;
extern const char* DAT_143731b58;
extern const char* DAT_143731b70;
extern BGSLocalizedString DAT_145a68e18;
extern const char* DAT_143731ba0;

namespace TerminalMenuUtils {
inline void CopyWithoutCarriageReturns(char* destination, const char* source)
{
    if (source) {
        do {
            const char character = *source;
            if (!character)
                break;
            if (character != '\r')
                *destination++ = character;
        } while (++source);
    }
    *destination = '\0';
}

inline void StripCarriageReturns(BSString& text)
{
    MemoryManager::AutoScrapBuffer scratch(text.QLength() + 1, 8);
    CopyWithoutCarriageReturns(static_cast<char*>(scratch.buffer), text.c_str());
    text.Set(static_cast<const char*>(scratch.buffer));
}

inline void PrepareTextForDisplay(BSString& text)
{
    StripCarriageReturns(text);
    if (!DAT_145a68e40)
        return;

    const ExtraDataList* extraData = DAT_145a68e40->GetExtraList();
    if (ExtraTextDisplayData* displayData = extraData->GetByType<ExtraTextDisplayData>())
        displayData->ReplaceTagsInString(text);
}
}

class TerminalMenu {
public:
    enum Mode {
        kDefault = 0,
        kHacking = 1,
        kLogin = 2,
        kMenu = 3,
        kText = 4,
        kImage = 5,
        kHolotape = 6,
        kWaitingForResponse = 7,
        kModeCount = 8
    };

    enum Element { kHeader = 0, kWelcome = 1, kBody = 2 };

    void SetMode(Mode nextMode);
    unsigned int GetSelectedIndex() const;
    void PopulateList();
    void SetHeaderText();
    void SetResponseText(const char* response, unsigned int duration);
    void SetWelcomeText();
    void SetDisplayText(const char* text);
    void SetDisplayImage(const BSFixedString& path);
    void ActivateList(bool active);
    void SetElementVisibility(Element element, bool visible);
    void UpdateBackButtonText();

private:
    struct ListItem {
        const BGSTerminal::MenuItem* item;
        const BGSTerminal* owner;
    };

    char menuInterfaces[0x20];
    Scaleform::GFx::Value root;
    char menuMovieState[0x160];
    BSTArray<ListItem> menuItems;
    char responseHistory[0x18];
    BSTArray<BGSTerminal*> terminalHistory;
    char actionState[0x58];
    Mode mode;
    char timers[0x1e];
    bool skipProgramLoadDelay;
};

// src: terminal menu symbol, corroborated by the mode transitions
void TerminalMenu::SetMode(Mode nextMode)
{
    switch (nextMode) {
    case kMenu:
        switch (mode) {
        case kMenu:
        case kWaitingForResponse: {
            const unsigned int itemCount = menuItems.QSize();
            if (GetSelectedIndex() < itemCount) {
                const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
                if ((item->flags & BGSTerminal::MenuItem::kSubmenu) && item->submenu) {
                    BGSTerminal* submenu = item->submenu;
                    terminalHistory.Add(DAT_145a68c38);
                    DAT_145a68c38 = submenu;
                    PopulateList();
                } else if (item->flags & BGSTerminal::MenuItem::kReturnToTop) {
                    if (DAT_145a68d48) {
                        UIMessageQueue* queue = DAT_1458d0ac8;
                        queue->AddMessage(InterfaceStrings::QTerminalMenu(), kHide);
                    } else {
                        DAT_145a68c38 = TerminalMenuUtils::GetTopLevel();
                        terminalHistory.Clear();
                        PopulateList();
                    }
                } else if (item->flags & BGSTerminal::MenuItem::kRefreshList) {
                    PopulateList();
                }
            }
            break;
        }
        case kDefault:
        case kHacking:
        case kLogin:
        case kHolotape:
            switch (mode) {
            case kHacking: {
                Scaleform::GFx::Value displayMode(false);
                root.Invoke("SetDisplayMode", 0, &displayMode, 1);
                break;
            }
            case kLogin:
                SetResponseText(0, 5000);
                break;
            case kHolotape:
                SetHeaderText();
                break;
            }
            SetWelcomeText();
            PopulateList();
            break;
        default:
            UIUtils::PlayMenuSound("UITerminalCharEnter");
            SetResponseText(0, 5000);
            PopulateList();
            break;
        }
        break;
    case kText: {
        const unsigned int itemCount = menuItems.QSize();
        if (GetSelectedIndex() < itemCount) {
            const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
            if ((item->flags & BGSTerminal::MenuItem::kDisplayText) && item->text) {
                const char* localizedText = GetTextAfterLocalizationId_1401b2e10(*item->text);
                if (localizedText) {
                    BSString text(localizedText);
                    TerminalMenuUtils::PrepareTextForDisplay(text);
                    SetDisplayText(text.c_str());
                    ActivateList(false);
                }
            }
        }
        break;
    }
    case kImage: {
        const unsigned int itemCount = menuItems.QSize();
        if (GetSelectedIndex() < itemCount) {
            const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
            if ((item->flags & BGSTerminal::MenuItem::kDisplayImage) && item->image) {
                SetDisplayImage(item->image->QTexturePath());
                ActivateList(false);
            }
        }
        break;
    }
    case kWaitingForResponse:
        ActivateList(false);
        break;
    case kHacking:
        root.SetMember("welcomeText", DAT_143730b20);
        ActivateList(false);
        DAT_145a68c30 = this;
        DAT_145a68e60 = root;
        HackingGame::GenerateGameBoard();
        {
            Scaleform::GFx::Value displayMode(true);
            root.Invoke("SetDisplayMode", 0, &displayMode, 1);
        }
        SetDisplayText(DAT_145a68ee0.c_str());
        break;
    case kHolotape: {
        ObjectRefHandle tapeHandle;
        unsigned int ownerID = 0;
        unsigned short uniqueID = 0;
        BGSNote* tape = TerminalMenuUtils::GetCurrentHolotape(tapeHandle, ownerID, uniqueID);
        if (tape) {
            if (tape->type == BGSNote::kAudio && DAT_145aa4388->IsHolotapePlaying(tape)) {
                DAT_145a68e18.SetString(DAT_145aa4388->PauseHolotape(tape) ? DAT_143731b70 : DAT_143731b58);
                nextMode = kMenu;
            } else {
                if (tape->type == BGSNote::kProgram && DAT_145a68c38)
                    terminalHistory.Add(DAT_145a68c38);
                UIUtils::PlayMenuSound("UITerminalHolotapeProgramLoad");
                SetElementVisibility(kHeader, false);
                SetElementVisibility(kWelcome, false);
                SetElementVisibility(kBody, false);
                ActivateList(false);
                SetResponseText(DAT_143731ba0, skipProgramLoadDelay ? 0 : 2000);
                TESObjectREFR* tapeRef = tapeHandle.Acquire();
                TESObjectREFR_Events::SendHolotapePlay(tapeRef, DAT_145a68e40.get(), ownerID, uniqueID);
                if (tapeRef)
                    tapeRef->DecRefCount();
            }
        }
        if (nextMode == kMenu)
            PopulateList();
        break;
    }
    case kLogin:
        SetElementVisibility(kWelcome, false);
        ActivateList(false);
        SetDisplayText(TerminalMenuUtils::GetLoginScreenText());
        break;
    }

    if (nextMode < kModeCount) {
        mode = nextMode;
        UpdateBackButtonText();
    }
}
}   // namespace f4m_140bc87c0
