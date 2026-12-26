// src/f4staging/f4blk_140a90000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a91630
namespace f4m_140a91630 {
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum ContainerMenuMode {};
struct OpenContainerMenuEventData {
    ObjectRefHandle hContainerRef;
    ContainerMenuMode eMode;
    bool ContainerAnimatingOpen;
};

enum BSEventNotifyControl { kContinue };
template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

struct MenuOpenCloseEvent;
struct HUDModeEvent;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
struct MenuModeChangeEvent;

class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent> {
    virtual BSEventNotifyControl ProcessEvent(const OpenContainerMenuEventData& arEvent,
                                              BSTEventSource<OpenContainerMenuEventData>*);
    bool GetContainerMenuSuppressed(ObjectRefHandle container) const;
    bool GetPipboyActive() const;
};

enum UI_MESSAGE_TYPE { kShow = 1 };
enum MEM_CONTEXT { kUIContext = 0x42 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class MemoryManager {
    friend class HUDQuickContainerDataModel;

protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class UIMessage {
public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {
public:
    static void operator delete(void* storage);
};

class OpenContainerMenuMessage : public IUIMessageData {
public:
    explicit OpenContainerMenuMessage(const OpenContainerMenuEventData& event);
    virtual ~OpenContainerMenuMessage();

private:
    OpenContainerMenuEventData event;
};

namespace InterfaceStrings {
const BSFixedString& QContainerMenu();
}

class UIMessageQueue {
public:
    bool HasMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type) const;

    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* DAT_1458d0ac8;

// src: PC_PDB_2019 0x140a91630
BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(
    const OpenContainerMenuEventData& arEvent, BSTEventSource<OpenContainerMenuEventData>*)
{
    if (GetPipboyActive() || GetContainerMenuSuppressed(arEvent.hContainerRef))
        return kContinue;

    UIMessageQueue* queue = DAT_1458d0ac8;
    const BSFixedString& menu = InterfaceStrings::QContainerMenu();
    if (!queue->HasMessage(menu, kShow)) {
        AutoMemContext memoryContext(kUIContext);
        if (DAT_1458d0ac8) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager& memory = *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
            void* storage = memory.Allocate(sizeof(OpenContainerMenuMessage), 0, false);
            std::unique_ptr<OpenContainerMenuMessage> pdata(
                storage ? ::new (storage) OpenContainerMenuMessage(arEvent) : nullptr);
            UIMessageQueue* queue = DAT_1458d0ac8;
            const BSFixedString& menu = InterfaceStrings::QContainerMenu();
            queue->AddMessage(menu, kShow, pdata);
        }
    }
    return kContinue;
}
}   // namespace f4m_140a91630

// @f4 0x140a91760
namespace f4m_140a91760 {
enum BSEventNotifyControl { kContinue };
template<class T> class BSTEventSource;
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};

struct TESContainerChangedEvent {
    unsigned uiOldContainerFormID;
    unsigned uiNewContainerFormID;
};

template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {};
template<unsigned N> class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity;
    // Small arrays store their elements here until they outgrow the inline capacity.
    union { void* pHeapBuffer; char cLocalBuffer[N]; };
};
template<class T, unsigned N> class BSTSmallArray :
    public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

namespace BSStringPool { class Entry; }
class BSFixedStringCS { public: BSStringPool::Entry* pData; };
class InventoryItemDisplayData {
public:
    BSFixedStringCS name; // name inferred
    unsigned uiUnknown08, uiUnknown0C, uiUnknown10; // meaning unknown
    bool uiUnknown14, uiUnknown15, uiUnknown16, uiUnknown17; // meaning unknown
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;
struct QuickContainerStateData {
    BSTSmallArray<InventoryItemDisplayData,5> items; // name inferred
    ObjectHandle uiUnknown88, uiUnknown8C; // meaning unknown
    BSFixedStringCS uiUnknown90; // meaning unknown
    BSFixedString uiUnknown98; // meaning unknown
    BSFixedStringCS uiUnknownA0; // meaning unknown
    int uiUnknownA8, uiUnknownAC; // meaning unknown
    bool uiUnknownB0, uiUnknownB1, uiUnknownB2, uiUnknownB3; // meaning unknown
    bool uiUnknownB4, uiUnknownB5, uiUnknownB6, uiUnknownB7; // meaning unknown
};
template<class T> struct BSTOptional { T value; bool hasValue; };
struct ViewCasterData {
    unsigned uiUnknown00, uiUnknown04, uiUnknown08, uiUnknown0C; // meaning unknown
    uint64_t uiUnknown10, uiUnknown18; // meaning unknown
    unsigned uiUnknown20; // meaning unknown
};
struct ViewCasterUpdateData : ViewCasterData {
    bool uiUnknown28; // meaning unknown
    BSTOptional<unsigned> uiUnknown2C; // meaning unknown
};
class QuickContainerStateEvent { public: typedef QuickContainerStateData Value; };
class RolloverSuppressedEvent { public: typedef bool Value; };
class BlockPipboyOpeningEvent { public: typedef bool Value; };
class IsPipboyActiveEvent { public: typedef bool Value; };
class ViewCasterUpdateEvent { public: typedef ViewCasterUpdateData Value; };
template<class E> class BSTValueRequestEvent;
template<class E> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<E>&, BSTEventSource<BSTValueRequestEvent<E> >*);
    bool QHasValue() const { BSAutoLock<BSSpinLock> guard(lock); return data.hasValue; }
    BSTOptional<typename E::Value> data;
    mutable BSSpinLock lock;
};
template<class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
    BSEventNotifyControl ProcessEvent(const E&, BSTEventSource<E>*);
    struct BSTEventValueData { BSTOptional<typename E::Value> data; bool changed; };
    BSTEventValueData eventData;
    mutable BSSpinLock lock;
};

template<class E> class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<E>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
class InvInterfaceStateChangeEvent;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    void QueueListUpdate();
    ObjectHandle hInventoryRef;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};
class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter* DAT_145aa4388;
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BSInputEventUser { public: virtual ~BSInputEventUser(); bool uiUnknown08; /* meaning unknown */ };
class MenuOpenCloseEvent;
struct HUDModeEvent;
struct OpenContainerMenuEventData;
struct ClearQuickContainerEvent;
class MenuModeChangeEvent;
class HUDQuickContainerDataModel : public BSInputEventUser, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<HUDModeEvent>, public BSTEventSink<OpenContainerMenuEventData>,
    public BSTEventSink<TESContainerChangedEvent>, public BSTEventSink<ClearQuickContainerEvent>,
    public BSTEventSink<MenuModeChangeEvent> {
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent&, BSTEventSource<TESContainerChangedEvent>*);
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    InventoryUserUIInterface InvInterface;
};

// src: PC_PDB_2019 0x140a91760
BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const TESContainerChangedEvent& arEvent,
    BSTEventSource<TESContainerChangedEvent>*)
{
    BSAutoLock<BSSpinLock> guard(QuickContainerState.lock);
    if (QuickContainerState.QHasValue()) {
        ObjectHandle handle = InvInterface.hInventoryRef;
        NiPointer<TESObjectREFR> spinventory;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spinventory);
        if (spinventory) {
            unsigned inventoryID = spinventory->iFormID;
            unsigned playerID = DAT_145aa4388->iFormID;
            if (arEvent.uiOldContainerFormID == inventoryID || arEvent.uiNewContainerFormID == inventoryID ||
                arEvent.uiOldContainerFormID == playerID || arEvent.uiNewContainerFormID == playerID)
                InvInterface.QueueListUpdate();
        }
    }
    return kContinue;
}
}   // namespace f4m_140a91760

// @f4 0x140a91880
namespace f4m_140a91880 {
struct LockGuard {
    BSSpinLock* target;
    LockGuard(BSSpinLock* lock) : target(lock) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
};

struct S_140a91880 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint64_t m_o38;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint64_t m_o60;
    uint64_t m_o68;
    uint64_t m_o70;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint64_t m_o98;
    uint64_t m_oa0;
    uint64_t m_oa8;
    uint64_t m_ob0;
    uint64_t m_ob8;
    uint64_t m_oc0;
    uint64_t m_oc8;
    uint64_t m_od0;
    BSSpinLock m_od8;
};

void FUN_140a926b0(void*);
void FUN_140aa1640(void*);

uint32_t FUN_140a91880(S_140a91880* a1) {
    LockGuard guard(&a1->m_od8);
    FUN_140a926b0(reinterpret_cast<char*>(a1) - 0x30);
    FUN_140aa1640(&a1->m_o10);
    return 0;
}
}   // namespace f4m_140a91880

// @f4 0x140a91950
namespace f4m_140a91950 {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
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

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    void ClearValue();
    __forceinline void SetValue(const bool& a_value)
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        const bool changed = !(OptionalValue == a_value);
        if (changed & changed) {
            OptionalValue = a_value;
            BroadcastEvent();
        }
    }

    uint64_t unk00;
    BSTValueOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;                    // +0x0c
};

class InputEvent {
public:
    uint8_t unk00[0x18];
    InputEvent* next;   // +0x18
};

class BSInputEventUser {
public:
    void HandleInputEvent(const InputEvent* a_event);

    uint8_t unk00[0x10];
};

struct HUDModes {
    uint8_t ValidHUDModesA[0x18];           // BSTArray<HUDModeType>
    uint32_t ePowerArmorHUDVisibilityRule;  // +0x18
    bool bCanBeVisible;                     // +0x1c
};

class QuickContainerStateEvent;
class RolloverSuppressedEvent;
class BlockPipboyOpeningEvent;

class HUDQuickContainerDataModel : public BSInputEventUser {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);

private:
    void UpdateRolloverSuppressed();
    void BeforeOpeningAnotherMenu();
    void ResetQuickContainerModelData();

public:

    uint8_t unk010[0x30];
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;   // +0x40
    uint8_t unk058[0xb8];
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;     // +0x110
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;     // +0x128
    uint8_t unk140[0xf0];
    HUDModes ValidHUDModes;                                              // +0x230
    uint8_t unk250[0x2c];
    int ExcludingMenusOpenCounter;                                       // +0x27c
};

// src: PC_PDB_2019 0x140a91950
// The item roll-over is suppressed while an excluding menu is open or the HUD cannot be visible.
void HUDQuickContainerDataModel::UpdateRolloverSuppressed()
{
    const bool suppressed = ExcludingMenusOpenCounter > 0 || !ValidHUDModes.bCanBeVisible;
    RolloverSuppressed.SetValue(suppressed);
}
}   // namespace f4m_140a91950
