// Functions of game/interface/menus/MultiActivateMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include <memory>
#include "shared/BSInputEventUser.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSReadWriteLock.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSTArrayIterator.h"
#include "shared/NiColor.h"
#include "shared/BSStringT.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTEventSource.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/PickRefUpdateEvent.h"
#include "types/IMultiActivateUser.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/ControlMap.h"
#include "types/MenuCursor.h"
#include "types/CompanionMenuEnabled.h"
#include "types/BGSEntryPointFunctionDataActivateChoice.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140b7a8a0  game/interface/menus/MultiActivateMenu.cpp:95
namespace ns_MultiActivateManager_ctor {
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
    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);

// The count of an object that is shared.  src: PC_PDB_2019 (struct name)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};
// A counted pointer.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject) {
            _InterlockedIncrement(&pObject->uiRefCount);
        }
    }
    T* pObject;
};
// A dynamic array on the heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    // Adds an element made from a value.  src: reasoned
    template <class V>
    void PushBack(V aValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t uiIndex = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            new (static_cast<T*>(allocator.data) + uiIndex) T(aValue);
        }
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A dynamic array with room for N elements in place.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T, unsigned int N>
class BSTSmallArray {
public:
    BSTSmallArray() : uiCapacityAndLocal(0x80000000) { BSTArrayBase_ctor(&base); }
    uint32_t uiCapacityAndLocal;
    uint32_t uiPad04;
    union {
        T* pData;
        uint8_t kLocal[N * sizeof(T)];
    };
    BSTArrayBase base;
};

// Something the multi-activate prompt asks about.  src: PC_PDB_2019 (class name and bases)
class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser() {}
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};
// The listener for the activate choices.  src: PC_PDB_2019 (class name and bases); layout src: reasoned
class ActivateChoiceListener : public IMultiActivateUser {
public:
    ActivateChoiceListener() : uiChoice(0) {}
    virtual ~ActivateChoiceListener();
    BSTSmallArray<uint32_t, 8> kChoices;   // +10
    uint32_t uiChoice;                     // +40
};
// The listener for the companion choices.  src: PC_PDB_2019 (class name and bases); layout src: reasoned
class CompanionListener : public IMultiActivateUser {
public:
    // src: PC_PDB_2019 (bound name)
    CompanionListener();
    uint8_t pad10[0x20];
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
class MultiActivateUseRolloverEvent;
// The menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> kMenuOpenCloseSource;   // +18
};
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
// Keeps the latest value of an event and sends it to whoever asks.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSource();
    uint64_t pad00[3];
};

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_MultiActivateManager = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
};

// Asks the listeners when one activation can do several things.  src: PC_PDB_2019 (class name, bases, field names
// and types)
class MultiActivateManager : public BSTSingletonSDM<MultiActivateManager>, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PickRefUpdateEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    MultiActivateManager();

    // One button of the prompt.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ButtonInfo {
        uint64_t pad00[4];
    };

    BSReadWriteLock RWLock;                                                // +14
    BSTArray<BSTSmartPointer<IMultiActivateUser> > UsersList;             // +20
    BSTSmallArray<ButtonInfo, 4> ButtonsDataA;                             // +38
    BSTValueEventSource<MultiActivateUseRolloverEvent> UseRollover;       // +C8
    bool ButtonsActive;                                                    // +E0
    bool ButtonsDirty;                                                     // +E1
};

// Registers for menu events and adds the activate-choice and companion listeners.  src: PC_PDB_2019 0x140b7a8a0
MultiActivateManager::MultiActivateManager() : ButtonsActive(false), ButtonsDirty(false)
{
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->kMenuOpenCloseSource.RegisterSink(this);
    UsersList.PushBack((new ActivateChoiceListener));
    UsersList.PushBack((new CompanionListener));
}
}   // namespace ns_MultiActivateManager_ctor

// @f4 0x140b7aaa0  game/interface/menus/MultiActivateMenu.cpp:105
namespace ns_MultiActivateManager_dtor {
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData()
    {
        return (capacityAndFlags & 0x80000000) ? local : heap;
    }

    union
    {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.GetData())
        {
            DestructItems(0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    __forceinline void clear()
    {
        T* pItems = (T*)allocator.data;
        if (pItems)
        {
            uint32_t uiCount = base.size;
            for (uint32_t i = 0; i < uiCount; i++)
                pItems[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;

private:
    void DestructItems(uint32_t uiStart, uint32_t uiCount);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pPtr;
};

class IMultiActivateUser
{
public:
    virtual ~IMultiActivateUser();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

typedef BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> MultiActivateUserPtr;

template <>
BSTArray<MultiActivateUserPtr, BSTArrayHeapAllocator>::~BSTArray();

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);

    char sourceState[0x58];
};

class MenuOpenCloseEvent;
struct PickRefUpdateEvent;

class UI
{
public:
    char uiState[0x18];
    BSTEventSource<MenuOpenCloseEvent> MenuOpenCloseSource;
};

class PickRefEventOwner
{
public:
    char ownerState[0x5d0];
    BSTEventSource<PickRefUpdateEvent> PickRefUpdateSource;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PickRefEventOwner* pPlayer_2;

class EventSource
{
public:
    ~EventSource();

    char sourceState[0x18];
};


class MultiActivateManager;
extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;

struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
struct BSTSingletonSDMBase
{
};

template <class T, class Op>
class BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_MultiActivateManager = 0; }
};

class MultiActivateManager :
    public BSTSingletonSDM<MultiActivateManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PickRefUpdateEvent>
{
public:
    struct ButtonInfo
    {
        char buttonState[0x20];
    };

    virtual ~MultiActivateManager();
    virtual int ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* apSource);
    virtual int ProcessEvent(const PickRefUpdateEvent& arEvent, BSTEventSource<PickRefUpdateEvent>* apSource);

    BSReadWriteLock RWLock;
    BSTArray<MultiActivateUserPtr, BSTArrayHeapAllocator> UsersList;
    BSTSmallArray<ButtonInfo, 4> ButtonsDataA;
    EventSource UseRollover;
    bool ButtonsActive;
    bool ButtonsDirty;
};

// src: PC_PDB_2019 0x140b7aaa0
MultiActivateManager::~MultiActivateManager()
{
    UsersList.clear();

    UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (pUI)
        pUI->MenuOpenCloseSource.UnregisterSink(this);

    PickRefEventOwner* pOwner = pPlayer_2;
    if (pOwner)
        pOwner->PickRefUpdateSource.UnregisterSink(this);
}
}   // namespace ns_MultiActivateManager_dtor

// @f4 0x140b7b280  game/interface/menus/MultiActivateMenu.cpp:214
namespace ns_MultiActivateManager_SetButtonData {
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
    void* GetData() { return kCore.bLocal ? cBuffer : pHeap; }
    void Deallocate() { kCore.Deallocate(); }

    BSTSmallArrayHeapAllocatorCore kCore;
    union {
        void* pHeap;
        char cBuffer[BUFFER_SIZE];
    };
};

void BSTArrayBase_ctor(uint32_t* apSize);
void BSTArrayBase_dtor(uint32_t* apSize);


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    BSTArray() { BSTArrayBase_ctor(&size); }
    ~BSTArray() {
        if (this->GetData()) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(&size);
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
}   // namespace ns_MultiActivateManager_SetButtonData

// @f4 0x140b7b4d0  game/interface/menus/MultiActivateMenu.cpp:229
namespace ns_MultiActivateManager_OnButtonRelease {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

class IMultiActivateUser
{
public:
    virtual void V0();
    virtual void UpdatePickRef();
    virtual void PopulateData();
    virtual void Notify(uint32_t index);
};

struct Entry
{
    char pad00[0x10];
    IMultiActivateUser* listener;     // 0x10
    char pad18[0x4];
    uint8_t enabled;                  // 0x1c
    char pad1d[0x3];
};

class MultiActivateManager
{
public:
    void MultiActivateManager_OnButtonRelease(uint32_t index);

    char pad00[0x14];
    BSReadWriteLock RWLock;   // 0x14
    char pad1c[0x38 - 0x1c];
    uint32_t capacity;                // 0x38: high bit set = stored inline
    char pad3c[0x4];
    union
    {
        Entry* ButtonsDataA_ExtendedBuffer_Core_Buffer;
        char local[1];
    };                                // 0x40
    char pad48[0xc0 - 0x48];
    uint32_t ButtonsDataA_iSize;                    // 0xc0
    char padc4[0xe0 - 0xc4];
    uint8_t ButtonsActive;                   // 0xe0
    uint8_t ButtonsDirty;                   // 0xe1

    Entry* GetData() { return (capacity & 0x80000000) ? (Entry*)local : ButtonsDataA_ExtendedBuffer_Core_Buffer; }
};

void MultiActivateManager::MultiActivateManager_OnButtonRelease(uint32_t aIndex)
{
    BSAutoWriteLock guard(&RWLock);
    if (ButtonsActive && !ButtonsDirty && aIndex < ButtonsDataA_iSize)
    {
        Entry* entry = &GetData()[aIndex];
        if (entry->enabled && entry->listener)
            entry->listener->Notify(aIndex);
    }
}
}   // namespace ns_MultiActivateManager_OnButtonRelease

// @f4 0x140b7b6e0  game/interface/menus/MultiActivateMenu.cpp:242
namespace ns_MultiActivateManager_ClearButtons {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct UseRolloverSource
{
    void BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent() throw();       // BroadcastEvent
    char pad00[0xc];
    uint8_t pending;                    // 0x0c
    char pad0d[3];
    BSSpinLock lock;                    // 0x10
};

void BSTArray_DestructItems_MultiActivateManager(void* array, uint32_t start, uint32_t count) throw();   // ButtonInfo DestructItems

struct LocalButtonInfo { char data[0x20]; };

struct ButtonsArray
{
    uint32_t capacity;                  // 0x00 (top bit: local storage)
    union
    {
        LocalButtonInfo* heap;
        LocalButtonInfo local[4];
    };
    uint32_t size;
    char pad[4];

    LocalButtonInfo* Data() { return (capacity & 0x80000000) ? local : heap; }
    void Clear()
    {
        if (Data())
        {
            BSTArray_DestructItems_MultiActivateManager(this, 0, size);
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
    ButtonsArray ButtonsDataA;    // 0x38
    UseRolloverSource UseRollover; // 0xc8
    bool ButtonsActive;                 // 0xe0
    bool ButtonsDirty;                  // 0xe1
};

// src: PC_PDB_2019 0x140b7b6e0
void MultiActivateManager::ClearButtons()
{
    BSAutoWriteLock writeLock(&RWLock);
    {
        BSAutoLock<BSSpinLock> spinLock(UseRollover.lock);
        if (UseRollover.pending)
            UseRollover.pending = 0;
        UseRollover.BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent();
    }
    ButtonsActive = false;
    ButtonsDirty = true;
    ButtonsDataA.Clear();
}
}   // namespace ns_MultiActivateManager_ClearButtons

// @f4 0x140b7b7b0  game/interface/menus/MultiActivateMenu.cpp:260
namespace ns_MultiActivateManager_SetButtonArrayIfDifferent {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct WriteGuard {
    explicit WriteGuard(BSReadWriteLock* target) : lock(target) { BSReadWriteLock_LockForWrite(target); }
    ~WriteGuard() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct ItemSet;
struct Item;
bool UIUtils_ArraysEqual_MultiActivateManager(ItemSet* set, Item* item);
void BSTArray_CopyTo_MultiActivateManager(Item* item, ItemSet* set);

struct MultiActivateManager {
    bool MultiActivateManager_SetButtonArrayIfDifferent(Item* item);

    uint8_t unk00[0x14];
    BSReadWriteLock lock;
    uint8_t unk1c[0x1c];
    uint8_t set[8];
};

// Adds the item under the write lock; false when it was already present.
bool MultiActivateManager::MultiActivateManager_SetButtonArrayIfDifferent(Item* arButtonsA) {
    WriteGuard guard(&lock);
    ItemSet* items = reinterpret_cast<ItemSet*>(set);
    bool added;
    if (!UIUtils_ArraysEqual_MultiActivateManager(items, arButtonsA)) {
        BSTArray_CopyTo_MultiActivateManager(arButtonsA, items);
        added = true;
    } else {
        added = false;
    }
    return added;
}
}   // namespace ns_MultiActivateManager_SetButtonArrayIfDifferent

// @f4 0x140b7b820  game/interface/menus/MultiActivateMenu.cpp:271
namespace ns_MultiActivateMenu_ctor {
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
            new (&data[index]) T(item);
        }
        return index;
    }
};

class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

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
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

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
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// The menu cursor singleton.  src: PC_PDB_2019 (MenuCursor* pinstanceS)
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;

// Whether the menus use the cursor.  src: reasoned
extern bool bUseDialogueCursor_uValue_str;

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
    if (bUseDialogueCursor_uValue_str) {
        menuFlags |= 0x400;
        BSTSingletonSDMBase_pinstanceS_MenuCursor->ForceCenterCursor();
    }
    inputContext = 15;
    const char* name = InterfaceStrings::QMultiActivateMenu().QString();
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, name, "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kContext_MultiActivate);
    BSGFxObject::make_unique_ptr(filterHolder, menuObj);
    filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
    shaderFXObjects.push_back(filterHolder.get());
}
}   // namespace ns_MultiActivateMenu_ctor

// @f4 0x140b7c160  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_MultiActivateManager {
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ButtonText;
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(ButtonText*, const char*, size_t);

template<> class BSStringT<char, -1, DynamicMemoryManagementPol> {
public:
    const char* c_str() const { return pString ? pString : ""; }
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, other.c_str(), 0);
    }
    char* pString;
    unsigned short sLen, sMaxLen;
};

class IMultiActivateUser {
public:
    virtual ~IMultiActivateUser();
    long refCount;
};
class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->refCount);
    }
};
class MultiActivateManager {
public:
    struct ButtonInfo {
        ButtonText TextStr;
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;
        unsigned eButtonIndex;
        bool IsEnabled;
    };
};
template<unsigned N> class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity;
    union { void* heap; unsigned char local[N]; };
    void* GetData() { return capacity & 0x80000000 ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

typedef MultiActivateManager::ButtonInfo Button;

template<> template<>
// src: PC_PDB_2019 0x140b7c160
void BSTArray<Button, BSTSmallArrayHeapAllocator<128> >::ConstructItems<const Button&>(
    unsigned aiStartIndex, unsigned aiCount, const Button& aP0) {
    Button* next = static_cast<Button*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Button(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_MultiActivateManager

// @f4 0x140b7c910  game/interface/CompanionListener.h:23
namespace ns_CompanionListener_ctor {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    explicit BSTOptional(const T& a_value) : hasValue(false) { *this = a_value; }
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};



template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}


extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

template <class E>
inline BSTEventSource<BSTValueRequestEvent<E> >* GetValueRequestSource();

template <>
inline BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled> >* GetValueRequestSource<CompanionMenuEnabled>()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled) BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled> >(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    return &BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled->source;
}

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    explicit BSTValueEventSource(const bool& arValue) : OptionalValue(arValue)
    {
        DataLock.owningThread = 0;
        DataLock.lockCount = 0;
        DataLock;   // the game reads the new lock back once (its count is volatile)
        GetValueRequestSource<E>()->RegisterSink(this);
        BroadcastEvent();
    }
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;               // +0x0c
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser() {}
};

class CompanionListener : public IMultiActivateUser {
public:
    CompanionListener();
    virtual ~CompanionListener();

    const char* pCommandText;                            // +0x10
    BSTValueEventSource<CompanionMenuEnabled> _IsEnabled;  // +0x18
};

// src: PC_PDB_2019 0x140b7c910
// No command text yet; the "companion menu enabled" value starts as false and is broadcast at once.
CompanionListener::CompanionListener() : pCommandText(0), _IsEnabled(false)
{
}
}   // namespace ns_CompanionListener_ctor

// @f4 0x140b7ccd0  game/ai/ActivateChoiceListener.h:27
namespace ns_ActivateChoiceListener_dtor {
// src: PC_PDB_2019 0x140b7ccd0

void BSTArrayBase_dtor(BSTArrayBase* array);

// Small-buffer allocator: the high bit of the capacity word marks the inline buffer as in use.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    void* GetData() { return (capacity & 0x80000000) ? (void*)&heapData : heapData; }

    uint32_t capacity;
    union {
        void* heapData;
        void* localData[4];
    };
};


// BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4>
struct ActivateChoiceArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~ActivateChoiceArray()
    {
        if (GetData()) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class IMultiActivateUser {
public:
    virtual ~IMultiActivateUser() {}
    void* activateTarget;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
    virtual ~ActivateChoiceListener();

    ActivateChoiceArray ActivateChoiceListA;
    float SkipDefaultChoice;
};

ActivateChoiceListener::~ActivateChoiceListener()
{
}
}   // namespace ns_ActivateChoiceListener_dtor

// @f4 0x140b7d0c0
namespace ns_ActivateChoiceListener_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140b7d0c0
// Game/Interface/Menus/MultiActivateMenu.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? acLocal : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};



class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser() {}
};

class ActivateChoiceListener : public IMultiActivateUser
{
public:
    virtual ~ActivateChoiceListener() {}

    BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4> ActivateChoiceListA;
    float SkipDefaultChoice;
};

// ActivateChoiceListener::`scalar deleting destructor'
void* ActivateChoiceListener_scalar_deleting_dtor(ActivateChoiceListener* p, unsigned int uiFlags)
{
    p->ActivateChoiceListener::~ActivateChoiceListener();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_ActivateChoiceListener_scalar_deleting_dtor

// @f4 0x140b7d3e0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent {
// BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent: under the object's spin lock, sends an event to the event source (created on first use): the value
// and true when the object's flag is set, otherwise just false. The object, the event and the event source are
// private stand-ins in own words; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Event
{
    Event() : active(false) {}
    Event(uint32_t value, bool active) : value(value), active(active) {}

    uint32_t value;
    bool active;
};

struct EventDispatcher
{
    void BSTEventSource_MultiActivateUseRolloverEvent_Notify(const Event* event);   // sends the event
};

struct EventSource
{
    uint8_t unknown000[0x10];
    EventDispatcher dispatcher;
};

struct Owner;

struct OwnerHolder
{
    uint8_t unknown000[0x10];
    Owner* owner;
};

extern OwnerHolder* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent[];          // the event source's storage
extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;       // the event source, once created
EventSource* BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->owner);
    return BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
}

struct Notifier
{
    void BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.BSTEventSource_MultiActivateUseRolloverEvent_Notify(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.BSTEventSource_MultiActivateUseRolloverEvent_Notify(&event);
    }
}
}   // namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent

// @f4 0x140b7d530  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_CompanionMenuEnabled_ClearValue {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(Owner* self);

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSTValueEventSource_CompanionMenuEnabled_ClearValue(Owner* self)
{
    Locker locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(self);
}
}   // namespace ns_BSTValueEventSource_CompanionMenuEnabled_ClearValue

// @f4 0x140b7d670  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_CreateMenu {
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
class MultiActivateMenu : public IMenu {
public:
    // MultiActivateMenu::MultiActivateMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    MultiActivateMenu* MultiActivateMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pMultiActivateMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a MultiActivateMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<MultiActivateMenu, &g_pMultiActivateMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xE0);  // sizeof(MultiActivateMenu)
    if (memory) {
        return static_cast<MultiActivateMenu*>(memory)->MultiActivateMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_CreateMenu

// @f4 0x140b7da40  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_CompanionMenuEnabled_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent {
    uint8_t value;
    bool valid;

    ValueEvent() : valid(false) {}
    explicit ValueEvent(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink {
    virtual ~ValueSink();
    virtual int ProcessEvent(const ValueEvent& event, void* source);
};

struct ValueSource {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int BSTValueEventSource_CompanionMenuEnabled_ProcessEvent(ValueSource* self, ValueSink** arEvent)
{
    LockScope guard(&self->lock);
    ValueSink* target = *arEvent;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_CompanionMenuEnabled_ProcessEvent

// @f4 0x140b7dae0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class MultiActivateUseRolloverEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<MultiActivateUseRolloverEvent> {
    typedef uint32_t Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<MultiActivateUseRolloverEvent>::ProcessEvent(const BSTValueRequestEvent<MultiActivateUseRolloverEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<MultiActivateUseRolloverEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<MultiActivateUseRolloverEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<MultiActivateUseRolloverEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_ProcessEvent
