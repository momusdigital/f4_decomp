// src/f4staging/f4blk_140b70000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include <new>

// @f4 0x140b7b280
namespace f4m_140b7b280 {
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

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_UInt = 0x04,
        VT_String = 0x06,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, uint64_t auiNumArgs,
                    bool abIsDisplayObject);
        void ObjectRelease(Value* apValue, void* apObject);
    };

    Value() : pObjectInterface(NULL), Type(VT_Undefined) {}
    Value(unsigned int auiValue) : pObjectInterface(NULL), Type(VT_UInt) { mValue.UIValue = auiValue; }
    Value(const char* apString) : pObjectInterface(NULL), Type(VT_String) { mValue.pString = apString; }
    Value(bool abValue) : pObjectInterface(NULL), Type(VT_Boolean) { mValue.BValue = abValue; }
    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    void SetUInt(unsigned int auiValue) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = auiValue;
    }
    void SetString(const char* apString) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = apString;
    }
    void SetBoolean(bool abValue) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = abValue;
    }

    bool Invoke(const char* apName, Value* apResult, const Value* apArgs, uint64_t auiNumArgs) {
        return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiNumArgs, IsDisplayObject());
    }
    bool Invoke(const char* apName, const Value* apArgs, uint64_t auiNumArgs) {
        return Invoke(apName, NULL, apArgs, auiNumArgs);
    }

    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = NULL;
    }

    union ValueUnion {
        double NValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        void* pData;
        bool BValue;
    };

    ObjectInterface* pObjectInterface;  // 00
    ValueType Type;                     // 08
    ValueUnion mValue;                  // 10
    uint64_t DataAux;                   // 18
};

}  // namespace GFx
}  // namespace Scaleform

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Holds a read lock for the lifetime of the object.
class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject) {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }

    T* pObject;
};

class DynamicMemoryManagementPol;

inline void Free(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

template <class CharT, int MAX_LENGTH, class Policy>
class BSStringT {
public:
    ~BSStringT() {
        if (pString) {
            Free(pString);
            pString = 0;
        }
    }

    const CharT* c_str() const { return pString ? pString : ""; }

    CharT* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The small-buffer block of a BSTSmallArray: the items live in the local buffer until they outgrow it.
class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() {
        uiCapacity = 0;
        bLocal = 1;
    }

    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return kCore.bLocal ? static_cast<void*>(cBuffer) : pHeap; }
    void Deallocate() { kCore.Deallocate(); }

    BSTSmallArrayHeapAllocatorCore kCore;
    union {
        void* pHeap;
        char cBuffer[BUFFER_SIZE];
    };
};

void FUN_141b10d00(uint32_t* apSize);
void FUN_141b10fc0(uint32_t* apSize);

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}

    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    BSTArray() { FUN_141b10d00(&size); }
    ~BSTArray() {
        if (this->GetData()) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(&size);
    }

    T* GetItems() { return static_cast<T*>(this->GetData()); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDest) const;

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount) {
        T* pItem = GetItems() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pItem->~T();
            ++pItem;
        }
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser();
};

class MultiActivateManager {
public:
    enum BUTTON_INDEX {
        BUTTON_A,
        BUTTON_B,
        BUTTON_X,
        BUTTON_Y
    };

    // One activation choice shown on the menu.
    struct ButtonInfo {
        BSStringT<char, -1, DynamicMemoryManagementPol> strText;  // 00
        BSTSmartPointer<IMultiActivateUser> spUser;             // 10
        BUTTON_INDEX eButton;                                   // 18
        bool bEnabled;                                          // 1C
    };

    void SetButtonData(Scaleform::GFx::Value& arMenuObj) const;

    char cUnknown00[0x14];
    mutable BSReadWriteLock RWLock;              // 14
    char cUnknown1C[0x1c];
    BSTSmallArray<ButtonInfo, 4> ButtonsDataA;  // 38
};

// Passes every button (index, text, enabled state) to the menu's SetButtonData.
// src: PC_PDB_2019 0x140b7b280
void MultiActivateManager::SetButtonData(Scaleform::GFx::Value& arMenuObj) const {
    BSTSmallArray<ButtonInfo, 4> buttonDataCopyA;
    {
        BSAutoReadLock lock(&RWLock);
        ButtonsDataA.CopyTo(buttonDataCopyA);
    }
    for (const ButtonInfo& button : buttonDataCopyA) {
        Scaleform::GFx::Value params[3] = {static_cast<unsigned int>(button.eButton), button.strText.c_str(),
                                           button.bEnabled};
        arMenuObj.Invoke("SetButtonData", params, 3);
    }
}
}   // namespace f4m_140b7b280

// @f4 0x140b7b4d0
namespace f4m_140b7b4d0 {
struct BSReadWriteLock_140b7b4d0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140b7b4d0
{
    explicit BSAutoWriteLock_140b7b4d0(BSReadWriteLock_140b7b4d0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140b7b4d0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140b7b4d0* lock;
};

class Listener_140b7b4d0
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void Notify(uint32_t index);
};

struct Entry_140b7b4d0
{
    char pad00[0x10];
    Listener_140b7b4d0* listener;     // 0x10
    char pad18[0x4];
    uint8_t enabled;                  // 0x1c
    char pad1d[0x3];
};

class Owner_140b7b4d0
{
public:
    void FUN_140b7b4d0(uint32_t index);

    char pad00[0x14];
    BSReadWriteLock_140b7b4d0 lock;   // 0x14
    char pad1c[0x38 - 0x1c];
    uint32_t capacity;                // 0x38: high bit set = stored inline
    char pad3c[0x4];
    union
    {
        Entry_140b7b4d0* heap;
        char local[1];
    };                                // 0x40
    char pad48[0xc0 - 0x48];
    uint32_t size;                    // 0xc0
    char padc4[0xe0 - 0xc4];
    uint8_t active;                   // 0xe0
    uint8_t locked;                   // 0xe1

    Entry_140b7b4d0* GetData() { return (capacity & 0x80000000) ? (Entry_140b7b4d0*)local : heap; }
};

void Owner_140b7b4d0::FUN_140b7b4d0(uint32_t index)
{
    BSAutoWriteLock_140b7b4d0 guard(&lock);
    if (active && !locked && index < size)
    {
        Entry_140b7b4d0* entry = &GetData()[index];
        if (entry->enabled && entry->listener)
            entry->listener->Notify(index);
    }
}
}   // namespace f4m_140b7b4d0

// @f4 0x140b7b6e0
namespace f4m_140b7b6e0 {
struct BSReadWriteLock
{
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140b7b6e0
{
    explicit BSAutoWriteLock_140b7b6e0(BSReadWriteLock* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140b7b6e0() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct UseRolloverSource_140b7b6e0
{
    void FUN_140b7d3e0() throw();       // BroadcastEvent
    char pad00[0xc];
    uint8_t pending;                    // 0x0c
    char pad0d[3];
    BSSpinLock lock;                    // 0x10
};

void FUN_140aa1be0(void* array, uint32_t start, uint32_t count) throw();   // ButtonInfo DestructItems

struct ButtonInfo_140b7b6e0 { char data[0x20]; };

struct ButtonsArray_140b7b6e0
{
    uint32_t capacity;                  // 0x00 (top bit: local storage)
    union
    {
        ButtonInfo_140b7b6e0* heap;
        ButtonInfo_140b7b6e0 local[4];
    };
    uint32_t size;
    char pad[4];

    ButtonInfo_140b7b6e0* Data() { return (capacity & 0x80000000) ? local : heap; }
    void Clear()
    {
        if (Data())
        {
            FUN_140aa1be0(this, 0, size);
            size = 0;
        }
    }
};

class MultiActivateManager
{
public:
    void ClearButtons();

    char pad00[0x14];
    BSReadWriteLock RWLock;             // 0x14
    char pad1c[0x38 - 0x1c];
    ButtonsArray_140b7b6e0 ButtonsDataA;    // 0x38
    UseRolloverSource_140b7b6e0 UseRollover; // 0xc8
    bool ButtonsActive;                 // 0xe0
    bool ButtonsDirty;                  // 0xe1
};

// src: PC_PDB_2019 0x140b7b6e0
void MultiActivateManager::ClearButtons()
{
    BSAutoWriteLock_140b7b6e0 writeLock(&RWLock);
    {
        BSAutoLock<BSSpinLock> spinLock(UseRollover.lock);
        if (UseRollover.pending)
            UseRollover.pending = 0;
        UseRollover.FUN_140b7d3e0();
    }
    ButtonsActive = false;
    ButtonsDirty = true;
    ButtonsDataA.Clear();
}
}   // namespace f4m_140b7b6e0

// @f4 0x140b7b7b0
namespace f4m_140b7b7b0 {
class BSReadWriteLock {
public:
    void UnlockWrite();

    uint32_t writerThread;
    volatile long lockValue;
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct WriteGuard {
    explicit WriteGuard(BSReadWriteLock* target) : lock(target) { FUN_141b109b0(target); }
    ~WriteGuard() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct ItemSet;
struct Item;
bool FUN_140b7c060(ItemSet* set, Item* item);
void FUN_140b7c270(Item* item, ItemSet* set);

struct LockedSet {
    bool FUN_140b7b7b0(Item* item);

    uint8_t unk00[0x14];
    BSReadWriteLock lock;
    uint8_t unk1c[0x1c];
    uint8_t set[8];
};

// Adds the item under the write lock; false when it was already present.
bool LockedSet::FUN_140b7b7b0(Item* item) {
    WriteGuard guard(&lock);
    ItemSet* items = reinterpret_cast<ItemSet*>(set);
    bool added;
    if (!FUN_140b7c060(items, item)) {
        FUN_140b7c270(item, items);
        added = true;
    } else {
        added = false;
    }
    return added;
}
}   // namespace f4m_140b7b7b0

// @f4 0x140b7b820
namespace f4m_140b7b820 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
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
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QMultiActivateMenu();
}

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_MultiActivate = 15,
    };
}
// The map of the game's controls.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The mouse cursor of the menus.  src: PC_PDB_2019 (class name)
class MenuCursor {
public:
    // src: PC_PDB_2019 (bound name)
    void ForceCenterCursor();
};
// The menu cursor singleton.  src: PC_PDB_2019 (MenuCursor* pinstanceS)
extern MenuCursor* DAT_145a67210;

// Whether the menus use the cursor.  src: reasoned
extern bool DAT_143805f68;

// The menu that picks one of several things to activate.  src: PC_PDB_2019 (class name)
class MultiActivateMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    MultiActivateMenu(const UIMessage& arMessage);
    virtual ~MultiActivateMenu();
};

// Builds the multi-activate menu: the cursor, centred when the menus use it; its movie, input context and shaded
// filter holder.
// src: PC_PDB_2019 0x140b7b820
MultiActivateMenu::MultiActivateMenu(const UIMessage&)
{
    menuFlags |= 0x8800;
    if (DAT_143805f68) {
        menuFlags |= 0x400;
        DAT_145a67210->ForceCenterCursor();
    }
    inputContext = 15;
    const char* name = InterfaceStrings::QMultiActivateMenu().QString();
    DAT_1458de410->LoadMovie(*this, uiMovie, name, "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    DAT_1459da210->PushInputContext(UserEvents::kContext_MultiActivate);
    BSGFxObject::make_unique_ptr(filterHolder, menuObj);
    filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(filterHolder.get());
}
}   // namespace f4m_140b7b820
