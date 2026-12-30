// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <type_traits>
#include <cstdint>
#include "Setting.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/HUDModes.h"
#include "shared/RolloverSuppressedEvent.h"
#include "shared/BlockPipboyOpeningEvent.h"
#include "TESObjectREFR.h"
#include "BSTEventSource.h"
#include "shared/BSInputEventUser.h"
#include "shared/InputEvent.h"
#include "BSHandleRefObject.h"
#include "shared/BGSObjectInstance.h"
#include "BSTEventSink.h"
#include "shared/HandleManager.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/TESContainerChangedEvent.h"
#include "types/IUIMessageData.h"
#include "types/QuickContainerStateRequiresUpdate.h"
#include "types/BSFixedStringCS.h"
#include "types/QuickContainerStateEvent.h"
#include "types/BGSInventoryItem.h"
#include "types/BSAnimationGraphEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a90fb0  game/interface/hud/HUDQuickContainerDataModel.cpp:1207
namespace ns_HUDQuickContainerDataModel_ProcessInputEventQueue {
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

// src: PC_PDB_2019 0x140a90fb0
// Lets the Pip-Boy open again, then hands every queued input event to the input user.
void HUDQuickContainerDataModel::ProcessInputEventQueue(const InputEvent* apQueueHead)
{
    BlockPipboyOpening.SetValue(false);
    for (const InputEvent* event = apQueueHead; event; event = event->next) {
        HandleInputEvent(event);
    }
}
}   // namespace ns_HUDQuickContainerDataModel_ProcessInputEventQueue

// @f4 0x140a91630  game/interface/hud/HUDQuickContainerDataModel.cpp:874
namespace ns_HUDQuickContainerDataModel_ProcessEvent_OpenContainerMenuEventData {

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

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};


struct HUDModeEvent;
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
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }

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

extern "C" UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// src: PC_PDB_2019 0x140a91630
BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(
    const OpenContainerMenuEventData& arEvent, BSTEventSource<OpenContainerMenuEventData>*)
{
    if (GetPipboyActive() || GetContainerMenuSuppressed(arEvent.hContainerRef))
        return kContinue;

    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString& menu = InterfaceStrings::QContainerMenu();
    if (!queue->HasMessage(menu, kShow)) {
        AutoMemContext memoryContext(kUIContext);
        if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager& memory = *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
            void* storage = memory.Allocate(sizeof(OpenContainerMenuMessage), 0, false);
            std::unique_ptr<OpenContainerMenuMessage> pdata(
                storage ? ::new (storage) OpenContainerMenuMessage(arEvent) : nullptr);
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            const BSFixedString& menu = InterfaceStrings::QContainerMenu();
            queue->AddMessage(menu, kShow, pdata);
        }
    }
    return kContinue;
}
}   // namespace ns_HUDQuickContainerDataModel_ProcessEvent_OpenContainerMenuEventData

// @f4 0x140a91760  game/interface/hud/HUDQuickContainerDataModel.cpp:900
namespace ns_HUDQuickContainerDataModel_ProcessEvent_TESContainerChangedEvent {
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
extern PlayerCharacter* pPlayer_2;
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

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
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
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
            unsigned playerID = pPlayer_2->iFormID;
            if (arEvent.uiOldContainerFormID == inventoryID || arEvent.uiNewContainerFormID == inventoryID ||
                arEvent.uiOldContainerFormID == playerID || arEvent.uiNewContainerFormID == playerID)
                InvInterface.QueueListUpdate();
        }
    }
    return kContinue;
}
}   // namespace ns_HUDQuickContainerDataModel_ProcessEvent_TESContainerChangedEvent

// @f4 0x140a91880  game/interface/hud/HUDQuickContainerDataModel.cpp:924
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

struct LocalS {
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

void HUDQuickContainerDataModel_ResetQuickContainerModelData(void*);
void BSTValueEventSource_QuickContainerStateEvent_ClearValue(void*);

uint32_t HUDQuickContainerDataModel_ProcessEvent_ClearQuickContainerEvent(LocalS* self) {
    LockGuard guard(&self->m_od8);
    HUDQuickContainerDataModel_ResetQuickContainerModelData(reinterpret_cast<char*>(self) - 0x30);
    BSTValueEventSource_QuickContainerStateEvent_ClearValue(&self->m_o10);
    return 0;
}

// @f4 0x140a91950  game/interface/hud/HUDQuickContainerDataModel.cpp:944
namespace ns_HUDQuickContainerDataModel_UpdateRolloverSuppressed {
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



class QuickContainerStateEvent;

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
}   // namespace ns_HUDQuickContainerDataModel_UpdateRolloverSuppressed

// @f4 0x140a92600  game/interface/hud/HUDQuickContainerDataModel.cpp:1513
namespace ns_HUDQuickContainerDataModel_BeforeOpeningAnotherMenu {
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



class QuickContainerStateEvent;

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

// src: PC_PDB_2019 0x140a92600
// Blocks the Pip-Boy from opening, resets the container data and clears the shown container state.
void HUDQuickContainerDataModel::BeforeOpeningAnotherMenu()
{
    BlockPipboyOpening.SetValue(true);
    ResetQuickContainerModelData();
    QuickContainerState.ClearValue();
}
}   // namespace ns_HUDQuickContainerDataModel_BeforeOpeningAnotherMenu

// @f4 0x140a926b0  game/interface/hud/HUDQuickContainerDataModel.cpp:1524
namespace ns_HUDQuickContainerDataModel_ResetQuickContainerModelData {

class TESObjectREFR {
public:
    void RemoveTemporaryInventoryItems();
    void DecRefCount() { handleObject.DecRefCount(); }

private:
    void* formBases[4];
    BSHandleRefObject handleObject;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

class ScopedContainerReference {
public:
    explicit ScopedContainerReference(const uint32_t& handle) {
        SmartPtr_14000ac90 result;
        result.object = nullptr;
        ResolveHandle_14000ac90(&handle, result);
        object = result.object;
    }
    ~ScopedContainerReference() { if (object) object->DecRefCount(); }
    TESObjectREFR* get() const { return object; }
    TESObjectREFR* operator->() const { return object; }

private:
    ScopedContainerReference(const ScopedContainerReference&);
    ScopedContainerReference& operator=(const ScopedContainerReference&);
    TESObjectREFR* object;
};

class BSFixedStringCS {
public:
    unsigned QLength() const;

private:
    const void* entry;
};

class HUDModeType;
namespace HUDMode {
const HUDModeType& QActivateTypeMode();
}
void SendHUDMessage_PopHudMode(const HUDModeType&);  // Remove the active HUD mode.

namespace UserEvents {
enum INPUT_CONTEXT_ID { kQuickContainer = 0x19, kQuickContainerAlternate = 0x1c };
}

class ControlMap {
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID);
};

class UI {
public:
    void OnEnterExitItemMenu(bool);
};

class InventoryUserUIInterface {
public:
    void Reset();

private:
    void* interfaceStorage[0x80 / sizeof(void*)];
};

class InventoryItemDisplayData;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

struct QuickContainerOpenState {
    bool open;
    unsigned char remainingState[7];
    mutable BSSpinLock lock;

    bool IsOpen() const {
        BSAutoLock<BSSpinLock> guard(lock);
        return open;
    }
};

class HUDQuickContainerDataModel {
    void ResetQuickContainerModelData();

    void* modelStorage[0xd0 / sizeof(void*)];
    uint32_t containerHandle;
    uint32_t containerDetails[5];
    BSFixedStringCS alternateActivateButton;
    unsigned char modelFlags[0x0a];
    bool removeTemporaryItems;
    unsigned char remainingFlags[5];
    QuickContainerOpenState openState;
    unsigned char eventStorage[0xa0];
    InventoryUserUIInterface inventoryInterface;
    unsigned char inventoryModelStorage[0x40];
    InventoryItemDisplayData* selectedItem;
    uint32_t selectedIndex;
    uint32_t listState;
    uint16_t updateState;
    bool hasSelection;
};

// src: PC_PDB_2019 0x140a926b0
void HUDQuickContainerDataModel::ResetQuickContainerModelData()
{
    BSAutoLock<BSSpinLock> guard(openState.lock);
    if (openState.IsOpen()) {
        if (removeTemporaryItems) {
            const ScopedContainerReference reference(containerHandle);
            if (reference.get()) {
                reference->RemoveTemporaryInventoryItems();
            }
        }
        SendHUDMessage_PopHudMode(HUDMode::QActivateTypeMode());
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kQuickContainer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->OnEnterExitItemMenu(false);
        if (alternateActivateButton.QLength()) {
            BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kQuickContainerAlternate);
        }
    }
    selectedItem = nullptr;
    selectedIndex = 0;
    hasSelection = false;
    inventoryInterface.Reset();
}
}   // namespace ns_HUDQuickContainerDataModel_ResetQuickContainerModelData

// @f4 0x140a92810  game/interface/hud/HUDQuickContainerDataModel.cpp:1061
namespace ns_HUDQuickContainerDataModel_TakeSelectedItem {
class TESObjectREFR;
class TESForm;
class TESBoundObject;
class BGSInventoryInterface {
public:
  TESBoundObject *GetObjectA(const unsigned &) const throw();
  const BGSInventoryItem *RequestInventoryItem(const unsigned &) const throw();
  unsigned GetStealValue(const unsigned &, unsigned, TESObjectREFR *, int, bool) const throw();
};
class PlayerCharacter;
class Actor;
template <unsigned I, unsigned A>
class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class B>
class BSPointerHandle : public B {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &rhs) { this->bits = rhs.bits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;

struct RemoveItemData;
class TESForm {
public:
  struct Methods {
    void *formMethods[98];
    void (*HandleRemoveItemFromContainer)(TESBoundObject *, TESObjectREFR *);
    void *objectMethods[10];
    Handle *(*RemoveItem)(TESObjectREFR *, Handle *, RemoveItemData &);
    void *referenceMethods[88];
    void (*PlayPickUpSound)(PlayerCharacter *, TESBoundObject *, bool, bool);
    void *actorMethods[37];
    void (*PickUpObject)(PlayerCharacter *, TESObjectREFR *, int, bool);
  } *methods;
  char formData[0x1a - 8];
  unsigned char formType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESObjectREFR : public TESForm {
public:
  BSHandleRefObject handleRefObject;
  char referenceData[0xe0 - 0x30];
  TESBoundObject *objectReference;
  TESBoundObject *GetObjectReference() const { return objectReference; }
  TESForm *GetOwner() const throw();
  Handle GetHandle() throw();
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  struct ScopedInventoryChangeMessageContext {
    bool state[2];
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
template <class T>
class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  __forceinline ~NiPointer() throw() {
    if (ptr)
      ptr->handleRefObject.DecRefCount();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &, NiPointer<TESObjectREFR> &) throw();
extern PlayerCharacter *pPlayer_2;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern bool PlayerCharacter_ActivateReference(PlayerCharacter *, NiPointer<TESObjectREFR> &) throw();

template <class T, unsigned N>
class StackIndexStorage {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T *heap;
    T buffer[N];
  };
  const T *GetData() const { return local ? buffer : heap; }
};
class InventoryUserUIInterfaceEntry {
public:
  bool GetIsFeaturedItem() const throw();
  unsigned GetEntryCount() const throw();
  unsigned hInvHandle;
  StackIndexStorage<unsigned short, 4> usStackIndexA;
  BSTArrayBase indexCount;
  unsigned FirstStack() const { return usStackIndexA.GetData()[0]; }
};
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern bool InventoryUserUIUtils_FindDroppedItemReference_InventoryUserUIInterfaceEntry(TESObjectREFR &, const InventoryUserUIInterfaceEntry &, NiPointer<TESObjectREFR> &) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(StackIndexStorage<unsigned, 4> *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
struct SmallStackArray : StackIndexStorage<unsigned, 4>, BSTArrayBase {
  SmallStackArray() throw() {
    capacity = 0;
    local = 1;
    BSTArrayBase_ctor(this);
  }
  ~SmallStackArray() throw() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct RemoveItemData {
  SmallStackArray StackDataA;
  TESBoundObject *pObject;
  int iNumber;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
  RemoveItemData(TESBoundObject *obj, int n, unsigned reason, TESObjectREFR *dst) throw() : pObject(obj), iNumber(n), eReason(reason), pOtherContainer(dst), pDropLoc(0), pRotate(0) {}
};
struct DroppedStackVisitor {
  unsigned &count;
  RemoveItemData &data;
};
struct ContainerStackVisitor {
  RemoveItemData &data;
};
template <class Visitor>
struct SelectedStacks {
  const InventoryUserUIInterfaceEntry &entry;
  unsigned &itemStackID;
  unsigned &ourStackID;
  const Visitor &visitor;
};
extern void BGSInventoryItem_ForEachStack_lambda_9e6bff8b(const BGSInventoryItem *, const SelectedStacks<DroppedStackVisitor> &) throw();
extern void BGSInventoryItem_ForEachStack_lambda_49a499ea(const BGSInventoryItem *, const SelectedStacks<ContainerStackVisitor> &) throw();
inline void VisitSelectedStacks(const BGSInventoryItem *item, const SelectedStacks<DroppedStackVisitor> &stacks) { BGSInventoryItem_ForEachStack_lambda_9e6bff8b(item, stacks); }
inline void VisitSelectedStacks(const BGSInventoryItem *item, const SelectedStacks<ContainerStackVisitor> &stacks) { BGSInventoryItem_ForEachStack_lambda_49a499ea(item, stacks); }

template <class Visitor>
inline void ForEachEntryStack(const InventoryUserUIInterfaceEntry &entry, const Visitor &visitor) {
  const BGSInventoryItem *item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.hInvHandle);
  if (item) {
    unsigned itemStackID = 0, ourStackID = 0;
    SelectedStacks<Visitor> selected = {entry, itemStackID, ourStackID, visitor};
    VisitSelectedStacks(item, selected);
  }
}
extern void PlayerCharacter_AddPlayerAddItemEvent(PlayerCharacter *, TESObject *, TESForm *, TESObjectREFR *, int) throw();
namespace ChestLooted {
void NotifyOfChestLooted(Handle) throw();
}
namespace ItemSteal {
void NotifyOfItemSteal(unsigned) throw();
}
extern void Actor_StealAlarm(Actor *, TESObjectREFR *, BGSObjectInstance *, int, int, TESForm *, bool) throw();
extern void CloseContainer(TESObjectREFR &) throw();

struct QuickContainerStateData {
  char itemData[136];
  Handle hContainerRef;
  char names[32];
  int eMode;
  bool PerkButtonEnabled, IsNewContainer, AddedDroppedItems, IsLocked, ButtonAEnabled, ButtonXEnabled, RefreshContainerSize, ContainerActivated;
};
class InventoryUserUIInterface {
public:
  char state[96];
  BSTArrayHeapAllocator StackedEntriesA;
  BSTArrayBase count;
  unsigned arrayTail;
  bool bEntriesInvalid;
  const InventoryUserUIInterfaceEntry &GetEntry(int index) const {
    if (!bEntriesInvalid && index >= 0 && static_cast<unsigned>(index) < count.size)
      return static_cast<const InventoryUserUIInterfaceEntry *>(StackedEntriesA.data)[static_cast<unsigned>(index)];
    return InventoryUserUIInterface_INVALID_ENTRY;
  }
};
class HUDQuickContainerDataModel {
  char eventState[0x48];
  QuickContainerStateData QuickContainerState;
  char eventSinks[0x1b0 - 0x100];
  InventoryUserUIInterface InvInterface;
  char modes[0x274 - 0x230];
  int SelectedItemIndex;
  int TotalItemCount;
  int ExcludingMenusOpenCounter;
  bool RefreshContainerSize, ReceivedActivatePress, NextContainerActivated;
  void TakeSelectedItem();
};
// src: PC_PDB_2019 0x140a92810
void HUDQuickContainerDataModel::TakeSelectedItem() {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
  NiPointer<TESObjectREFR> spcontainer;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(QuickContainerState.hContainerRef, spcontainer);
  if (spcontainer.ptr && InvInterface.count.size > 0 && SelectedItemIndex >= 0) {
    bool stealing = QuickContainerState.eMode == 6 || QuickContainerState.eMode == 7;
    Actor *actor = spcontainer.ptr->formType == 0x41 ? static_cast<Actor *>(spcontainer.ptr) : 0;
    TESForm *owner = actor ? spcontainer.ptr->GetObjectReference() : spcontainer.ptr->GetOwner();
    const InventoryUserUIInterfaceEntry &entry = InvInterface.GetEntry(SelectedItemIndex);
    TESBoundObject *object = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(entry.hInvHandle);
    if (!QuickContainerState.ContainerActivated && !NextContainerActivated) {
      PlayerCharacter_ActivateReference(pPlayer_2, spcontainer);
      NextContainerActivated = true;
    }
    if (object) {
      entry.GetIsFeaturedItem();
      unsigned stealValue = 0;
      NiPointer<TESObjectREFR> spdroppedRef;
      if (QuickContainerState.AddedDroppedItems && InventoryUserUIUtils_FindDroppedItemReference_InventoryUserUIInterfaceEntry(*spcontainer.ptr, entry, spdroppedRef)) {
        RemoveItemData data(object, 1, 0, 0);
        unsigned uicount = 0;
        DroppedStackVisitor visitor = {uicount, data};
        ForEachEntryStack(entry, visitor);
        if (uicount) {
          pPlayer_2->methods->PickUpObject(pPlayer_2, spdroppedRef.ptr, uicount, true);
          data.iNumber = uicount;
          Handle removed;
          spcontainer.ptr->methods->RemoveItem(spcontainer.ptr, &removed, data);
        }
      } else {
        int reason = 5;
        if (stealing)
          reason = 1;
        else if (actor)
          reason = 6;
        PlayerCharacter_AddPlayerAddItemEvent(pPlayer_2, object, owner, spcontainer.ptr, reason);
        ChestLooted::NotifyOfChestLooted(spcontainer.ptr->GetHandle());
        RemoveItemData data(object, entry.GetEntryCount(), 4, pPlayer_2);
        ContainerStackVisitor visitor = {data};
        ForEachEntryStack(entry, visitor);
        if (stealing) {
          unsigned value = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetStealValue(entry.hInvHandle, entry.FirstStack(), spcontainer.ptr, data.iNumber, actor != 0);
          stealValue = value > 1 ? value : 1;
          ItemSteal::NotifyOfItemSteal(data.iNumber);
        }
        Handle removed;
        spcontainer.ptr->methods->RemoveItem(spcontainer.ptr, &removed, data);
        object->methods->HandleRemoveItemFromContainer(object, spcontainer.ptr);
        pPlayer_2->methods->PlayPickUpSound(pPlayer_2, object, true, false);
      }
      if (stealing && stealValue) {
        TESObjectREFR *container = spcontainer.ptr;
        PlayerCharacter *player = pPlayer_2;
        Actor_StealAlarm(player, container, 0, 0, stealValue, container->GetOwner(), true);
      }
    }
    if (InvInterface.count.size <= 1)
      CloseContainer(*spcontainer.ptr);
  }
}
}   // namespace ns_HUDQuickContainerDataModel_TakeSelectedItem

// @f4 0x140a93040  game/interface/hud/HUDQuickContainerDataModel.cpp:1382
namespace ns_HUDQuickContainerDataModel_NavigateUp {

namespace BSTGlobalEvent
{
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* manager);

		char pad[0x10];
		char sinks[0x20];
	};
}

extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct UpdateEvent
{
	bool a;
	bool b;
};

void BSTEventSource_QuickContainerStateRequiresUpdate_Notify(void* sinks, UpdateEvent* ev);

struct HUDQuickContainerDataModel
{
	char pad[0x270];
	int TopItemIndex;
	int SelectedItemIndex;
    void NavigateUp();
};

void HUDQuickContainerDataModel::NavigateUp()
{
	if (SelectedItemIndex > 0) {
		int c = SelectedItemIndex - 1;
		SelectedItemIndex = c;
		if (c < TopItemIndex)
			TopItemIndex = c;
		UpdateEvent ev;
		ev.a = true;
		ev.b = true;
		BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* src = BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
		if (!src) {
			src = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate) BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
			BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = src;
		}
		BSTEventSource_QuickContainerStateRequiresUpdate_Notify(src->pad + 0x10, &ev);
	}
}
}   // namespace ns_HUDQuickContainerDataModel_NavigateUp

// @f4 0x140a930b0  game/interface/hud/HUDQuickContainerDataModel.cpp:1325
namespace ns_HUDQuickContainerDataModel_NavigateDown {
class QuickContainerStateRequiresUpdate;

namespace BSTGlobalEvent
{
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* manager);

		char pad[0x10];
		char sinks[0x20];
	};
}

extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct UpdateEvent
{
	bool a;
	bool b;
};

void BSTEventSource_QuickContainerStateRequiresUpdate_Notify(void* sinks, UpdateEvent* ev);

struct HUDQuickContainerDataModel
{
	char pad[0x270];
	int TopItemIndex;          // 0x270
	int SelectedItemIndex;       // 0x274
	int TotalItemCount;          // 0x278
    void NavigateDown();
};

void HUDQuickContainerDataModel::NavigateDown()
{
	int last = TotalItemCount - 1;
	if (SelectedItemIndex < last) {
		int selected = SelectedItemIndex + 1;
		SelectedItemIndex = selected;
		int visible = (TopItemIndex + 4 >= last) + 4;
		if (TotalItemCount < visible)
			visible = TotalItemCount;
		int top = selected - visible + 1;
		if (TopItemIndex < top)
			TopItemIndex = top;
		UpdateEvent ev;
		ev.a = true;
		ev.b = true;
		BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* src = BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
		if (!src) {
			src = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate) BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
			BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = src;
		}
		BSTEventSource_QuickContainerStateRequiresUpdate_Notify(src->pad + 0x10, &ev);
	}
}
}   // namespace ns_HUDQuickContainerDataModel_NavigateDown

// @f4 0x140a93220  game/interface/hud/HUDQuickContainerDataModel.cpp:1363
namespace ns_HUDQuickContainerDataModel_GetContainerMenuSuppressed {
// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return iHandle == other.iHandle; }
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};

// The state of the HUD's quick container view.  src: PC_PDB_2019 (struct name); layout src: reasoned (the container
// at +38, 0x68 bytes)
struct QuickContainerStateEvent {
    uint8_t pad00[0x38];
    BSPointerHandle<TESObjectREFR> containerRef;   // +38
    uint32_t pad3C;
    void* pad40[5];
};
// A value that may be unset.  src: PC_PDB_2019 (class name); layout src: reasoned (the value, then the flag)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};
// An event source that keeps its last value.  src: PC_PDB_2019 (class name); layout src: reasoned (the optional
// value at +58, its lock at +C8)
template <class T>
class BSTValueEventSource {
public:
    // Whether a value is set, under the lock.  src: reasoned
    bool HasValue() const
    {
        BSAutoLock<BSSpinLock> locker(dataLock);
        return optionalValue.hasValue;
    }
    uint8_t pad00[0x58];
    BSTOptional<T> optionalValue;    // +58
    mutable BSSpinLock dataLock;     // +C8
};

// The data of the quick container view in the HUD.  src: PC_PDB_2019 (class name and field names)
class HUDQuickContainerDataModel {
private:
    // src: PC_PDB_2019 (bound name)
    bool GetContainerMenuSuppressed(BSPointerHandle<TESObjectREFR> ahContainerRef) const;

public:
    virtual ~HUDQuickContainerDataModel();
    uint8_t pad08[0x38];
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;   // +40
};

// Tells whether the container menu is held back for a container: while the quick container view shows it.
// src: PC_PDB_2019 0x140a93220
bool HUDQuickContainerDataModel::GetContainerMenuSuppressed(BSPointerHandle<TESObjectREFR> ahContainerRef) const
{
    BSAutoLock<BSSpinLock> locker(QuickContainerState.dataLock);
    return QuickContainerState.HasValue() &&
           QuickContainerState.optionalValue.value.containerRef == ahContainerRef;
}
}   // namespace ns_HUDQuickContainerDataModel_GetContainerMenuSuppressed

// @f4 0x140a93640  game/interface/hud/HUDQuickContainerDataModel.cpp:429
namespace ns_HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESObjectREFR;

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetAshPileRef();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static bool IsAshPile(const TESForm& arForm);

    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

// Where the reference comes from: its handle and (offset 0x38, not in the shared headers yet) whether it has one.
struct RefSource
{
    BSPointerHandle<TESObjectREFR> hRef;

    bool QHasRef() const { return *(reinterpret_cast<const char*>(this) + 0x38) != 0; }
};

// The source's handle, looked up the first time it is asked for.
struct LazyRefHandle
{
    BSPointerHandle<TESObjectREFR> Get()
    {
        if (!bResolved)
        {
            hRef = pSource->QHasRef() ? pSource->hRef : BSUntypedPointerHandle_21_5_hNull;
            bResolved = true;
        }
        return hRef;
    }

    BSPointerHandle<TESObjectREFR> hRef;
    bool bResolved;
    const RefSource* pSource;
};

// A lambda in HUDQuickContainerDataModel.cpp capturing the lazy handle by reference: the container the quick-container
// menu shows, or the ash pile a disintegrated container left behind.
struct QuickContainerRefLambda
{
    BSPointerHandle<TESObjectREFR> operator()() const;

    LazyRefHandle& rkRef;
};

// src: PC_PDB_2019 0x140a93640
BSPointerHandle<TESObjectREFR> QuickContainerRefLambda::operator()() const
{
    BSPointerHandle<TESObjectREFR> hContainer = rkRef.Get();
    NiPointer<TESObjectREFR> spcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainer, spcontainer);
    if (!spcontainer)
        hContainer = BSUntypedPointerHandle_21_5_hNull;
    else if (TESObjectREFR::IsAshPile(*spcontainer) && spcontainer->QExtraList()->GetAshPileRef().kHandle.uiHandle)
        hContainer = spcontainer->QExtraList()->GetAshPileRef();
    return hContainer;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call

// @f4 0x140a96590  game/interface/InventoryUserUIInterface.h:311
namespace ns_HUDQuickContainerDataModel_lambda_1fa819fc_operator_call {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The core of BSTSmallArrayHeapAllocator<8>: the capacity, a "local storage" bit, then the heap block or the
// local items.  src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown_SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_SmallFunctor {
    const void* const* vtable;
    Unknown_SmallAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_SmallAllocator* allocator) throw();

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.
struct Unknown_IndexArray {
    Unknown_IndexArray()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_IndexArray()
    {
        if (allocator.local || allocator.data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(&allocator.data);
        } else {
            pData = static_cast<uint16_t*>(allocator.data);
        }
        return pData;
    }

    void Add(const uint16_t& item)
    {
        Unknown_SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    Unknown_SmallAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
Unknown_IndexArray* BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(Unknown_IndexArray* array, const Unknown_IndexArray& aCopy);

// src: f4decomp_symbols.json
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& other) const;
};

// A BSTSmartPointer<ExtraDataList>.
class Unknown_ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pointer; }
    ExtraDataList* operator->() const { return pointer; }

    ExtraDataList* pointer;
};

// A stack of an inventory item: its extra data at 0x18.  src: PC_PDB_2019 (BGSInventoryItem::Stack)
class Unknown_Stack {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown_ExtraPtr extra;
};

// One entry of the list being built: a stack and the indices that share its extra data.
struct Unknown_EntryInfo {
    const Unknown_Stack* stack;
    Unknown_IndexArray indices;
};

// A position in the list.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EntryInfo* item) : item(item) {}
    Unknown_EntryInfo& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EntryInfo* item;
};

// A BSScrapArray of entries.
struct Unknown_EntryArray {
    Unknown_Iterator begin()
    {
        Unknown_EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_EntryInfo*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    void Add(const Unknown_EntryInfo& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_EntryInfo));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_EntryInfo* slot = static_cast<Unknown_EntryInfo*>(allocator.data) + index;
            if (slot) {
                slot->stack = item.stack;
                BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(&slot->indices, item.indices);
            }
        }
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

class TESObject;

// src: f4decomp_symbols.json
class TESContainer {
public:
    static bool IsGold(const TESObject* apObject);
};

// An inventory item: its object first.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESObject* object;
};

namespace InventoryUserUIUtils {
// src: f4decomp_symbols.json
bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}

// Whether the item can be listed at the index: when it is valid there, or when it is gold.
inline bool CanShow(const BGSInventoryItem& arItem, uint16_t auiIndex)
{
    return InventoryUserUIUtils::IsValidItem(arItem, auiIndex) || TESContainer::IsGold(arItem.object);
}

// The lambda's captures, all by reference.
struct Unknown_Lambda {
    uint32_t HUDQuickContainerDataModel_lambda_1fa819fc_operator_call(const Unknown_Stack& arStack) const;

    Unknown_EntryArray* entries;
    uint16_t* index;
    void* unk10;
    BGSInventoryItem* item;
};

// Adds the index of the stack to every entry whose extra data the comparison does not reject; when there is none
// and the item is valid at that index (or is gold), starts a new entry for the stack. Moves on to the next index.
// src: PC_PDB_2019 0x140a96590
uint32_t Unknown_Lambda::HUDQuickContainerDataModel_lambda_1fa819fc_operator_call(const Unknown_Stack& arStack) const
{
    bool found = false;
    for (auto& entry : *entries) {
        if (!arStack.extra->CompareListForUI(*entry.stack->extra)) {
            entry.indices.Add(*index);
            found = true;
        }
    }
    if (!found) {
        if (CanShow(*item, *index)) {
            Unknown_EntryInfo newEntryInfo;
            newEntryInfo.stack = &arStack;
            newEntryInfo.indices.Add(*index);
            entries->Add(newEntryInfo);
        }
    }
    ++*index;
    return BSContainer::Continue;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_1fa819fc_operator_call

// @f4 0x140a96890  game/interface/InventoryUserUIInterface.h:300
namespace ns_InventoryUserUIInterface_AddEntries_lambda_c8b619b8 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};



class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};



class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

class InventoryUserUIUtils
{
public:
    class ItemSorter;
};
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_c8b619b893f782d645518415d4445507> validation lambda.
class lambda_c8b619b893f782d645518415d4445507;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_6e1e06659427c058fd2796349d0fbc26>;
// HUDQuickContainerDataModel_lambda_6e1e0665_operator_call is its operator().
struct EntryVisitor;
BSContainer::ForEachResult HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_c8b619b893f782d645518415d4445507& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140a96890
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_c8b619b893f782d645518415d4445507& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_c8b619b8

// @f4 0x140a96980  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_OpenContainerMenuMessage {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct UIMessage {
    virtual ~UIMessage();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct UIMessageQueue {
    char field_000[8];
    SmallArray MessagesA;
    BSSpinLock lock;
    void AddMessage(void* source, int count, UIMessage** objectSlot);
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(UIMessage* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void UIMessageQueue::AddMessage(void* arMenu, int aeType, UIMessage** aspMessage)
{
    SpinLockGuard guard(&lock);
    UIMessage_SetMenuAndType(*aspMessage, arMenu, aeType);
    UIMessage* object = *aspMessage;
    *aspMessage = 0;
    SmallArray* array = &MessagesA;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    UIMessage** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<UIMessage**>(&array->allocator.localData) : static_cast<UIMessage**>(array->allocator.heapData);
    UIMessage** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_OpenContainerMenuMessage

// @f4 0x140a98770  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6e1e0665 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6e1e0665(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_8fb24c64(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6e1e0665(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_8fb24c64(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6e1e0665

// @f4 0x140a98800  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_HealthiestBatteryCollector {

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
void BSTArray_ForEach_HealthiestBatteryCollector(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c6d52081(Manager* manager, Pair* pair);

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
        BSTArray_ForEach_HealthiestBatteryCollector(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_c6d52081(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_HealthiestBatteryCollector

// @f4 0x140a9a300  bscore/BSTArray.inl:102
namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// An item shown in an inventory list.  src: f4decomp_symbols.json (InventoryItemDisplayData copy constructor)
class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(const InventoryItemDisplayData& aCopy);

    void* ItemName_pData;
    void* unk08;
    void* unk10;
};

// A BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >.  src: PC_PDB_2019 0x140a9a300
class Unknown_Array {
public:
    InventoryItemDisplayData* Data() const
    {
        InventoryItemDisplayData* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<InventoryItemDisplayData*>(const_cast<uint8_t*>(local));
        } else {
            pData = static_cast<InventoryItemDisplayData*>(heap);
        }
        return pData;
    }
    const InventoryItemDisplayData* begin() const
    {
        const InventoryItemDisplayData* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    const InventoryItemDisplayData* end() const
    {
        const InventoryItemDisplayData* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(InventoryItemDisplayData));
    }

    void Add(const InventoryItemDisplayData& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(InventoryItemDisplayData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) InventoryItemDisplayData(item);
        }
    }

    // Builds the array as a copy of another.
    Unknown_Array* BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel(const Unknown_Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[120];
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel(const Unknown_Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (const InventoryItemDisplayData* it = aCopy.begin(), *last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel

// @f4 0x140a9b970  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct OpenContainerMenuEventData;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<OpenContainerMenuEventData>* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<OpenContainerMenuEventData> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<OpenContainerMenuEventData> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = static_cast<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<OpenContainerMenuEventData>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor

// @f4 0x140a9ba20  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class BlockPipboyOpeningEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent

// @f4 0x140a9bad0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class IsPipboyActiveEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor

// @f4 0x140a9bb80  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class RolloverSuppressedEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent

// @f4 0x140a9bc30  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class BlockPipboyOpeningEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BlockPipboyOpeningEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BlockPipboyOpeningEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = static_cast<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor

// @f4 0x140a9bce0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class IsPipboyActiveEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<IsPipboyActiveEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<IsPipboyActiveEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<IsPipboyActiveEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = static_cast<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<IsPipboyActiveEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor

// @f4 0x140a9bd90  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class QuickContainerStateRequiresUpdate;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<QuickContainerStateRequiresUpdate> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<QuickContainerStateRequiresUpdate> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = static_cast<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor

// @f4 0x140a9be40  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<RolloverSuppressedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<RolloverSuppressedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<RolloverSuppressedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = static_cast<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<RolloverSuppressedEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor

// @f4 0x140a9e1a0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_02b2de47_operator_call {
// src: PC_PDB_2019 0x140a9e1a0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PDB 1.10.155 (class, virtual destructor): BSIntrusiveRefCounted base sits at 0x8 in this class
class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
};

// src: PDB 1.10.155 (policy, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, constructors, destructor and assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr)
            RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            if (arspOther.pPtr)
                RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            if (pOldPtr)
                RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};


// src: PDB 1.10.155 (class template, members, constructors, destructor, QString and assignment;
// Set is bound in the shared symbol map at 0x140044040)
template <class TChar, int TLength, class TPolicy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }

    const TChar* QString() const { return pString ? pString : ""; }
    // Q14: in the original build BSStringT::Set's template body is visible and does not modify sibling locals
    __declspec(noalias) bool Set(const TChar* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    TChar* pString;               // 00
    unsigned short sLen;          // 08
    unsigned short sMaxLen;       // 0a
};

// src: PDB 1.10.155 (small-array heap allocator core)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        else
            return Buffer.pExternal;
    }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (buffer union and accessors)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the allocator and BSTArrayBase)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace MultiActivateManager
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum BUTTON_INDEX
    {
        BTN_A = 0,
        BTN_B = 1,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X = 2,
        BTN_Y = 3,
        BTN_COUNT = 4
    };

    // src: PDB 1.10.155 (struct and its members)
    struct ButtonInfo
    {
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;                                  // 00
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;     // 10
        BUTTON_INDEX eButtonIndex;                                                                // 18
        bool IsEnabled;                                                                           // 1c
    };
}

// src: PDB 1.10.155 (class template, buffer, flag and accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<double, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class TFunctor> class BSTCachedCalculation;

// Closure for the lambda in HUDQuickContainerDataModel.cpp capturing multiActivateButtonsA.
// src: PDB 1.10.155 (lambda capture and call operator)
class lambda_02b2de47ee87a9e4f40fbd9985f7b425
{
public:
    MultiActivateManager::ButtonInfo operator()() const { return multiActivateButtonsA[MultiActivateManager::BTN_SECONDARYACTIVATE]; }

    BSTSmallArray<MultiActivateManager::ButtonInfo, 4>& multiActivateButtonsA; // 00
};

// src: PC_PDB_2019 0x140a9e1a0 (call operator); src: PDB 1.10.155 (template instance and functor member)
template <>
class BSTCachedCalculation<lambda_02b2de47ee87a9e4f40fbd9985f7b425> : protected BSTOptional<MultiActivateManager::ButtonInfo>
{
public:
    MultiActivateManager::ButtonInfo& operator()();

    lambda_02b2de47ee87a9e4f40fbd9985f7b425 Functor; // 28
};

// src: PC_PDB_2019 0x140a9e1a0
MultiActivateManager::ButtonInfo& BSTCachedCalculation<lambda_02b2de47ee87a9e4f40fbd9985f7b425>::operator()()
{
    if (!QHasValue()) SetValue(Functor());
    return QValue();
}
}   // namespace ns_BSTCachedCalculation_lambda_02b2de47_operator_call

// @f4 0x140aa0840  bscore/BSTArray.inl:584
namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_Add_HUDQuickContainerDataModel_2 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<120 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class InventoryItemDisplayData {
public:
    // src: PC_PDB_2019
    InventoryItemDisplayData(const InventoryItemDisplayData& other);

    uint64_t ItemName_pData;
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 0x140aa0840
template <>
uint32_t BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120 >>::Add(const InventoryItemDisplayData& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(InventoryItemDisplayData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<InventoryItemDisplayData*>(GetData()) + index) InventoryItemDisplayData(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_Add_HUDQuickContainerDataModel_2

// @f4 0x140aa0ed0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_QuickContainerStateEvent_BroadcastEvent {
class BSFixedString { public: ~BSFixedString(); const char* data; };
class BSFixedStringCS { public: ~BSFixedStringCS(); const char* data; };

struct SmallArr {
    ~SmallArr() { Clear(); }
    void Clear();
    uint8_t unk[0x90];
};

struct CopyObject {
    CopyObject(const CopyObject& a_other);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    SmallArr items;   // +0x00
    BSFixedStringCS name;        // +0x90
    BSFixedString text;          // +0x98
    BSFixedStringCS extra;       // +0xa0
    uint8_t unka8[0x10];
};

class QuickContainerStateEvent {
public:
    QuickContainerStateEvent() : hasValue(false) {}
    explicit QuickContainerStateEvent(const CopyObject& a_data) : hasValue(false)
    {
        new (storage) CopyObject(a_data);
        hasValue = true;
    }
    ~QuickContainerStateEvent()
    {
        if (hasValue) {
            reinterpret_cast<CopyObject*>(storage)->~CopyObject();
        }
    }

    uint64_t storage[sizeof(CopyObject) / 8];
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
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

extern BSTGlobalEvent::EventSource<QuickContainerStateEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

inline BSTEventSource<QuickContainerStateEvent>* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent) BSTGlobalEvent::EventSource<QuickContainerStateEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    return &BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    uint64_t value[sizeof(CopyObject) / 8];   // +0x08
    bool hasValue;                            // +0xc0
    uint8_t padc1[7];
    BSSpinLock lock;                          // +0xc8
};

// src: PC_PDB_2019 0x140aa0ed0
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<QuickContainerStateEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource()->Notify(QuickContainerStateEvent(*reinterpret_cast<const CopyObject*>(value)));
    } else {
        GetEventSource()->Notify(QuickContainerStateEvent());
    }
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_BroadcastEvent

// @f4 0x140aa1470  bscore/BSTArray.inl:1188
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear {
// src: PC_PDB_2019 0x140aa1470
// void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the entries (small array, then inventory handle) and,
// when asked, frees the heap block.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is InventoryInterface_Handle_dtor)
struct Handle
{
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_dtor();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140aa1640  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_QuickContainerStateEvent_ClearValue {
class BSFixedString { public: ~BSFixedString(); const char* data; };
class BSFixedStringCS { public: ~BSFixedStringCS(); const char* data; };

struct SmallArr {
    ~SmallArr() { Clear(); }
    void Clear();
    uint8_t unk[0x90];
};

struct CopyObject {
    CopyObject(const CopyObject& a_other);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    SmallArr items;   // +0x00
    BSFixedStringCS name;        // +0x90
    BSFixedString text;          // +0x98
    BSFixedStringCS extra;       // +0xa0
    uint8_t unka8[0x10];
};

class QuickContainerStateEvent;

template <class T>
struct BSTOptional {
    void Reset()
    {
        if (hasValue) {
            reinterpret_cast<T*>(storage)->~T();
            hasValue = false;
        }
    }

    uint64_t storage[sizeof(T) / 8];
    bool hasValue;
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    void ClearValue();

    uint64_t unk00;
    BSTOptional<CopyObject> OptionalValue;   // +0x08
    BSSpinLock DataLock;                     // +0xc8
};

// src: PC_PDB_2019 0x140aa1640
// Destroys the held value (if any), marks it empty and broadcasts, under the lock.
template <>
void BSTValueEventSource<QuickContainerStateEvent>::ClearValue()
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    OptionalValue.Reset();
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_ClearValue

// @f4 0x140aa17c0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData_CopyEventDataAction {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (static_cast<void*>(acStorage)) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

class __declspec(align(8)) ViewCasterUpdateState {
public:
    bool bData28;
    BSTOptional<uint32_t> optData2C;
};

class ViewCasterUpdateEvent {
public:
    uint32_t uiData00;
    uint32_t uiData04;
    uint32_t uiData08;
    uint32_t uiData0C;
    uint64_t uiData10;
    uint64_t uiData18;
    uint32_t uiData20;
    ViewCasterUpdateState kState;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};


template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;  // +0x08
    BSSpinLock kLock;              // +0x50
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<ViewCasterUpdateEvent>::BSTEventValueData BSTValueEventSink<ViewCasterUpdateEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (eActionFlag & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (eActionFlag & kCopyEventData_ClearEvent) && kEventData.optEvent.bHasValue)
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData_CopyEventDataAction

// @f4 0x140aa1c90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_InventoryUserUIInterfaceEntry_HUDQuickContainerDataModel {
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void InventoryInterface_Handle_dtor();
    public:
        ~Handle() { InventoryInterface_Handle_dtor(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140aa1c90
void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InventoryUserUIInterfaceEntry();
}
}   // namespace ns_BSTArray_DestructItems_InventoryUserUIInterfaceEntry_HUDQuickContainerDataModel

// @f4 0x140aa3dc0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_QuickContainerStateEvent_ProcessEvent {
extern "C" {
    void __fastcall BSFixedString_dtor(void* s); // ??1BSFixedString@@QEAA@XZ
    void __fastcall BSFixedStringCS_dtor(void* s); // ??1BSFixedStringCS@@QEAA@XZ
    void __fastcall BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* arr); // ?Clear@LocalSmallArr@@QEAAXXZ
}

struct SmallArr {
    uint8_t data[0x90];
    inline ~SmallArr() { BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(this); }
};

struct BSFixedString {
    const char* data;
    inline ~BSFixedString() { BSFixedString_dtor(this); }
};

struct BSFixedStringCS {
    const char* data;
    inline ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct QuickContainerStateData {
    SmallArr arr;
    BSFixedStringCS m_90;
    BSFixedString m_98;
    BSFixedStringCS m_a0;
    uint8_t unk1[0x10];

    QuickContainerStateData() {}
    QuickContainerStateData(const QuickContainerStateData& o);
};

struct OptionalStateData {
    uint8_t valBuf[sizeof(QuickContainerStateData)];
    bool bSet;
    uint8_t unk0[7];

    inline QuickContainerStateData* ptr() { return reinterpret_cast<QuickContainerStateData*>(valBuf); }
    inline ~OptionalStateData() {
        if (bSet) {
            ptr()->~QuickContainerStateData();
        }
    }
};

struct Sink {
    virtual void v0();
    virtual uint32_t ReceiveEvent(const void* ev, void* src);
};

struct QuickContainerSource {
    uint64_t unk0;
    QuickContainerStateData m_08;
    uint8_t m_c0;
    uint8_t unk1[7];
    BSSpinLock m_c8;

    uint32_t ProcessEvent(Sink** ppSink);
};

// src: PC_PDB_2019 0x140aa3dc0
uint32_t QuickContainerSource::ProcessEvent(Sink** arEvent) {
    BSAutoLock<BSSpinLock> guard(m_c8);
    Sink* sink = *arEvent;
    if (m_c0) {
        OptionalStateData ev;
        ev.bSet = false;
        new (ev.ptr()) QuickContainerStateData(m_08);
        ev.bSet = true;
        sink->ReceiveEvent(&ev, nullptr);
    } else {
        OptionalStateData ev;
        ev.bSet = false;
        sink->ReceiveEvent(&ev, nullptr);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_ProcessEvent

// @f4 0x140aa5f10  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_QuickContainerStateEvent_SetValue {

struct SmallArr {
    ~SmallArr() { Clear(); }
    void Clear();
    uint8_t unk[0x90];
};

struct QuickContainerStateData {
    QuickContainerStateData(const QuickContainerStateData& a_other);
    QuickContainerStateData& operator=(const QuickContainerStateData& a_rhs);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    SmallArr items;   // +0x00
    BSFixedStringCS name;        // +0x90
    BSFixedString text;          // +0x98
    BSFixedStringCS extra;       // +0xa0
    uint8_t unka8[0x10];
};


template <class T>
struct BSTOptional {
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            *reinterpret_cast<T*>(storage) = a_value;
        } else {
            new (storage) T(a_value);
            hasValue = true;
        }
        return *this;
    }

    uint64_t storage[sizeof(T) / 8];
    bool hasValue;
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    void SetValue(const QuickContainerStateData& arValue);

    uint64_t unk00;
    BSTOptional<QuickContainerStateData> OptionalValue;   // +0x08
    BSSpinLock DataLock;                                  // +0xc8
};

// src: PC_PDB_2019 0x140aa5f10
// Copies the new value in (assigning over the old one or constructing it fresh) and broadcasts it, under the lock.
template <>
void BSTValueEventSource<QuickContainerStateEvent>::SetValue(const QuickContainerStateData& arValue)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    OptionalValue = arValue;
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_SetValue

// @f4 0x140aa6030  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_BlockPipboyOpeningEvent_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_SetValueIfDifferent

// @f4 0x140aa6170  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_RolloverSuppressedEvent_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_RolloverSuppressedEvent_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_RolloverSuppressedEvent_SetValueIfDifferent

// @f4 0x142a80d30  game/interface/hud/HUDQuickContainerDataModel.cpp:59
namespace ns_init_uQCInventorySortThreshold {
// src: PC_PDB_2019 0x142a80d30: uQCInventorySortThreshold. One definition, two functions: its dynamic initializer 0x142a80d30 and its atexit
// destructor 0x142bcabf0.
SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);
}   // namespace ns_init_uQCInventorySortThreshold

// @f4 0x142bcabf0
// src: PC_PDB_2019 0x142a80d30: uQCInventorySortThreshold. One definition, two functions: its dynamic initializer 0x142a80d30 and its atexit
// destructor 0x142bcabf0.
SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);

// @f4 0x140a92350  game/interface/hud/HUDQuickContainerDataModel.cpp:1395
namespace ns_HUDQuickContainerDataModel_OnActivate {

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class TESBoundObject {};
class TESFurniture : public TESBoundObject {
public:
    enum WorkbenchType : unsigned char { kPowerArmor = 8 };
    bool IsWorkbench(const class TESObjectREFR* reference) const;

    unsigned char furnitureData[0x178];
    WorkbenchType workbenchType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    int GetInventoryCount(bool includeEquipped, bool includeQuestObjects) const;
    bool IsFurniture() const;
    bool IsActivationBlocked() const;
    void DisableInputForPlayer(const char* origin, unsigned int flags);

    TESBoundObject* GetObjectReference() const { return baseObject; }
    unsigned char referenceData[0xb0];
    TESBoundObject* baseObject;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
    bool ActivatePickRef();
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

template <class T>
struct NiPointer {
    ~NiPointer() {
        if (ptr)
            ptr->DecRef();
    }

    operator bool() const { return ptr != nullptr; }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* get() const { return ptr; }

    T* ptr;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& reference);
extern PlayerCharacter* pPlayer_2;

class BGSSoundDescriptorForm;
struct Cached140c8e910;
Cached140c8e910* GetCached140c8e910();
namespace UIUtils {
void PlayMenuSound(const BGSSoundDescriptorForm* sound, bool playImmediately);
}

class TESObjectCELL;
class TESWorldSpace;

namespace Workshop {
struct ContextData {
    ContextData(const Actor& actor);

    float position[3];
    float rotation[3];
    unsigned int referenceHandle;
    TESObjectCELL* parentCell;
    TESWorldSpace* worldSpace;
};
void ToggleWorkshopMode(const ContextData& context, TESObjectREFR* reference);
}

namespace PowerArmor {
bool ReferenceHasBattery(TESObjectREFR& reference);
}

enum QuickContainerMode {
    kLoot,
    kInteraction,
    kPowerArmor,
    kFurniture,
    kWorkshop,
    kWorkbench,
    kSteal,
    kStealPowerArmor,
};

class HUDQuickContainerDataModel {
    void OnActivate();
    void TakeSelectedItem();
    void BeforeOpeningAnotherMenu();
    void TransferBestPowerArmorBattery(TESObjectREFR& reference);

    unsigned char modelData[0xd0];
    unsigned int containerHandle;
    unsigned char targetData[0x20];
    QuickContainerMode mode;
    unsigned char inputData[4];
    bool powerArmorQuickContainerEnabled;
};

// src: PC_PDB_2019 0x140a92350
void HUDQuickContainerDataModel::OnActivate() {
    SmartPtr_14000ac90 spcontainerRef = {NULL};
    ResolveHandle_14000ac90(&containerHandle, spcontainerRef);
    // The resolver returns a held reference; the smart pointer takes over that hold.
    const NiPointer<TESObjectREFR> container = {spcontainerRef.ptr};
    switch (mode) {
    case kLoot:
    case kSteal:
        if (container && container->GetInventoryCount(true, false) > 0)
            TakeSelectedItem();
        else
            UIUtils::PlayMenuSound(reinterpret_cast<const BGSSoundDescriptorForm*>(GetCached140c8e910()), true);
        break;
    case kWorkshop: {
        BeforeOpeningAnotherMenu();
        const Workshop::ContextData workshopContext(*pPlayer_2);
        Workshop::ToggleWorkshopMode(workshopContext, container.get());
        break;
    }
    case kInteraction:
    case kFurniture:
    case kWorkbench: {
        BeforeOpeningAnotherMenu();
        if (!powerArmorQuickContainerEnabled) {
            pPlayer_2->ActivatePickRef();
            break;
        }
        const TESFurniture* furniture = container && container->IsFurniture()
            ? static_cast<const TESFurniture*>(container->GetObjectReference())
            : NULL;
        if (furniture && furniture->IsWorkbench(NULL) && furniture->workbenchType == TESFurniture::kPowerArmor)
            pPlayer_2->DisableInputForPlayer("PowerArmorQuickContainerMenu", 0x924);
        pPlayer_2->ActivatePickRef();
        break;
    }
    case kPowerArmor:
    case kStealPowerArmor:
        if (container && !container->IsActivationBlocked()) {
            if (!PowerArmor::ReferenceHasBattery(*container) && PowerArmor::ReferenceHasBattery(*pPlayer_2)) {
                TransferBestPowerArmorBattery(*container);
            } else {
                BeforeOpeningAnotherMenu();
                pPlayer_2->ActivatePickRef();
            }
        }
        break;
    }
}
}   // namespace ns_HUDQuickContainerDataModel_OnActivate
