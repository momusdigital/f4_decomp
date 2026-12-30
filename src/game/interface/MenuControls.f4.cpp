// Functions of game/interface/MenuControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include <stdlib.h>
#include <type_traits>
#include "Setting.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/BSInputEventUser.h"
#include "shared/BlockPipboyOpeningEvent.h"
#include "NiPointer.h"
#include "types/BSInputEventReceiver.h"
#include "types/GFxConvertHandler.h"
#include "types/CameraZoomHandler.h"
#include "types/PipboyHandler.h"
#include "types/BSInputEnableLayer.h"
#include "types/ExtraDataList.h"
#include "types/BSAnimationGraphEvent.h"
#include "BSFixedString.h"
#include "types/MenuControls.h"

// @f4 0x1412a7b90  game/interface/MenuControls.cpp:87
namespace ns_MenuControls_dtor {
// src: PC_PDB_2019 0x1412a7b90
// MenuControls::~MenuControls() (Game/Interface/MenuControls.cpp): unregisters the input handlers, frees their list
// and clears the singleton instance.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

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
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class MenuControls;

extern MenuControls* BSTSingletonSDMBase_pinstanceS_MenuControls;   // MenuControls::pinstanceS


// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>: forgets the instance when destroyed)
struct MenuControlsSingleton
{
    ~MenuControlsSingleton() { BSTSingletonSDMBase_pinstanceS_MenuControls = 0; }

    void* pSingletonSDM;   // 10
};

// src: PC_PDB_2019 (MenuControls)
class DisconnectHandler;
class ClickHandler;
class QuickSaveLoadHandler;
class MenuOpenHandler;
class ScreenshotHandler;
class MenuControls : public BSInputEventReceiver, public MenuControlsSingleton
{
public:
    ~MenuControls();

    BSTArray<BSInputEventUser*, BSTArrayHeapAllocator> HandlersA;   // 18
    GFxConvertHandler* pConvertHandler;          // 30
    DisconnectHandler* pDisconnectHandler;       // 38
    ClickHandler* pClickHandler;            // 40
    QuickSaveLoadHandler* pQuickSaveLoadHandler;    // 48
    MenuOpenHandler* pMenuOpenHandler;         // 50
    ScreenshotHandler* pScreenshotHandler;       // 58
    CameraZoomHandler* pCameraZoomHandler;       // 60
    PipboyHandler* pPipboyHandler;           // 68

private:
    void UnregisterHandlers();
};

MenuControls::~MenuControls()
{
    UnregisterHandlers();
}
}   // namespace ns_MenuControls_dtor

// @f4 0x1412a7e40  game/interface/MenuControls.cpp:828


struct BGSAppPausedEvent;

// src: Bethesda's BSTGlobalEvent::EventSource<T> (constructor is a named function)
class BSTGlobalEvent
{
public:
    template <class T> class EventSource
    {
    public:
        EventSource(void* owner);
        uint8_t unk00[0x10];
        uint8_t sinks[8]; // 0x10
    };
};

typedef BSTGlobalEvent::EventSource<BGSAppPausedEvent> PausedSource;

extern PausedSource* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent; // the source, created on demand
extern uint8_t                 BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent[]; // its storage
extern uint8_t*                BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;   // the global event manager

void BSTEventSource_BGSAppPausedEvent_Notify(void* sinks, bool* paused);

void MenuControls::ForceResumeGame()
{
    PausedSource* source = BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
    bool paused = false;
    if (!source)
    {
        source = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent) PausedSource(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = source;
    }
    BSTEventSource_BGSAppPausedEvent_Notify(source->sinks, &paused);
}


// @f4 0x1412a7e90  game/interface/MenuControls.cpp:835
namespace ns_MenuControls_PerformInputProcessing {
class BSInputEventUser;
class CameraZoomHandler;

class InputEvent {
public:
    enum HANDLED_RESULT {
        kHandled_Continue = 0,
        kHandled_Continue2 = 1,
        kHandled_Stop = 2
    };

    virtual ~InputEvent();

    int eDevice;
    int _DeviceID;
    int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

class BSInputEventUser {
public:
    void HandleInputEvent(const InputEvent* apEvent) throw();
};

class CameraZoomHandler {
public:
    void UpdateTimer() throw();
};

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead) = 0;
};

class BSInputEventQueue {
public:
    void StartInputProcessing(BSInputEventReceiver& arReceiver) throw();
};

class FavoritesManager : public BSInputEventReceiver {
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apEntry) throw() : pEntry(apEntry) {}
    ~BSTArrayIterator() throw() {}

    T& operator*() const throw() { return *pEntry; }
    BSTArrayIterator& operator++() throw() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const throw() { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline iterator begin() throw()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return iterator(first);
    }

    __forceinline iterator end() throw()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return iterator(last);
    }
};

struct InputModeState {
    char pad00[0x30];
    int iMode;
};

struct InputModeOwner {
    char pad00[0x18];
    InputModeState* pState;

    bool IsActive() const throw()
    {
        bool bActive = false;
        if (pState)
            bActive = pState->iMode != 0;
        return bActive;
    }
};

extern InputModeOwner* pMoviePlayer;
extern bool MenuOpenHandler_bMenuOpenedThisFrame;
extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

class GFxConvertHandler;
class DisconnectHandler;
class ClickHandler;
class QuickSaveLoadHandler;
class MenuOpenHandler;
class ScreenshotHandler;
class PipboyHandler;
class MenuControls : public BSInputEventReceiver {
public:
    void PerformInputProcessing(const InputEvent* apQueueHead) throw();

    void* pReceiverPad;
    void* pSingletonPad;
    BSTArray<BSInputEventUser*, BSTArrayHeapAllocator> HandlersA;
    GFxConvertHandler* pConvertHandler;
    DisconnectHandler* pDisconnectHandler;
    ClickHandler* pClickHandler;
    QuickSaveLoadHandler* pQuickSaveLoadHandler;
    MenuOpenHandler* pMenuOpenHandler;
    ScreenshotHandler* pScreenshotHandler;
    CameraZoomHandler* pCameraZoomHandler;
    PipboyHandler* pPipboyHandler;
};

// src: PC_PDB_2019 0x1412a7e90
void MenuControls::PerformInputProcessing(const InputEvent* apQueueHead) throw()
{
    MenuOpenHandler_bMenuOpenedThisFrame = false;
    InputModeOwner* pOwner = pMoviePlayer;
    bool bProcess = true;
    if (pOwner && pOwner->IsActive() && pOwner->pState->iMode != 2)
        bProcess = false;
    if (bProcess) {
        for (const InputEvent* pEvent = apQueueHead; pEvent; pEvent = pEvent->pNext) {
            for (BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>::iterator it = HandlersA.begin();
                 pEvent->eHandled != InputEvent::kHandled_Stop && it != HandlersA.end(); ++it)
                (*it)->HandleInputEvent(pEvent);
        }
        if (BSTSingletonSDMBase_pinstanceS_FavoritesManager)
            BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->StartInputProcessing(*BSTSingletonSDMBase_pinstanceS_FavoritesManager);
    }
    if (pCameraZoomHandler)
        pCameraZoomHandler->UpdateTimer();
}
}   // namespace ns_MenuControls_PerformInputProcessing

// @f4 0x1412a80f0  game/interface/MenuControls.cpp:690
namespace ns_MenuControls_RegisterHandlers {
// src: PC_PDB_2019 0x1412a80f0

extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = old; }
    uint32_t old;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline void push_back(T aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
    }
};

class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void*) {}

    bool inputEventHandlingEnabled;
};

class GFxConvertHandler : public BSInputEventUser { public: virtual ~GFxConvertHandler(); };
class DisconnectHandler : public BSInputEventUser { public: virtual ~DisconnectHandler(); };
class ClickHandler : public BSInputEventUser { public: virtual ~ClickHandler(); };
class QuickSaveLoadHandler : public BSInputEventUser { public: virtual ~QuickSaveLoadHandler(); };
class MenuOpenHandler : public BSInputEventUser { public: virtual ~MenuOpenHandler(); };
class ScreenshotHandler : public BSInputEventUser {
public:
    ScreenshotHandler() : screenshotQueued(0) {}
    virtual ~ScreenshotHandler();
    uint16_t screenshotQueued;
};
class CameraZoomHandler : public BSInputEventUser {
public:
    CameraZoomHandler() : fZoomDelta(0.0f), pCamera(0) {}
    virtual ~CameraZoomHandler();
    float fZoomDelta;
    BSInputEnableLayer* pCamera;
};

template <class T>
class BSTValueEventSink {
public:
    BSTValueEventSink();
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

class PipboyHandler : public BSInputEventUser {
public:
    PipboyHandler() : pipboyState(0) {}
    virtual ~PipboyHandler();
    uint16_t pipboyState;
    BSTValueEventSink<BlockPipboyOpeningEvent> blockSink;
};


class MenuControls : public BSInputEventReceiver {
public:
    void RegisterHandlers();

    __forceinline void AddHandler(BSInputEventUser* apHandler)
    {
        if (apHandler) {
            apHandler->inputEventHandlingEnabled = true;
            HandlersA.push_back(apHandler);
        }
    }

    void* singletonPad;
    BSTArray<BSInputEventUser*, BSTArrayHeapAllocator> HandlersA;
    GFxConvertHandler* pConvertHandler;
    DisconnectHandler* pDisconnectHandler;
    ClickHandler* pClickHandler;
    QuickSaveLoadHandler* pQuickSaveLoadHandler;
    MenuOpenHandler* pMenuOpenHandler;
    ScreenshotHandler* pScreenshotHandler;
    CameraZoomHandler* pCameraZoomHandler;
    PipboyHandler* pPipboyHandler;
};

void MenuControls::RegisterHandlers()
{
    MemoryContextScope scope(0x42);
    pConvertHandler = new GFxConvertHandler;
    pDisconnectHandler = new DisconnectHandler;
    pClickHandler = new ClickHandler;
    pQuickSaveLoadHandler = new QuickSaveLoadHandler;
    pMenuOpenHandler = new MenuOpenHandler;
    pScreenshotHandler = new ScreenshotHandler;
    pCameraZoomHandler = new CameraZoomHandler;
    pPipboyHandler = new PipboyHandler;
    AddHandler(pConvertHandler);
    AddHandler(pDisconnectHandler);
    AddHandler(pClickHandler);
    AddHandler(pQuickSaveLoadHandler);
    AddHandler(pMenuOpenHandler);
    AddHandler(pScreenshotHandler);
    AddHandler(pCameraZoomHandler);
    AddHandler(pPipboyHandler);
}
}   // namespace ns_MenuControls_RegisterHandlers

// @f4 0x1412a9780  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct BGSAppPausedEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BGSAppPausedEvent>* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;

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
    class EventSource<BGSAppPausedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BGSAppPausedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = static_cast<BSTGlobalEvent::EventSource<BGSAppPausedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BGSAppPausedEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor

// @f4 0x1412aa5e0  game/interface/MenuControls.cpp:517
namespace ns_PipboyHandler_GetPipboyBlocked {
// src: PC_PDB_2019 0x1412aa5e0 (PipboyHandler::GetPipboyBlocked)
// src: PDB 1.10.155 (class, struct, member, method and virtual names and layouts; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41d40, 0x141b41e60; src: PDB 1.10.155 (member)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

extern unsigned int S20_MenuControls;  // blockPipboy's guard bit
extern BSFixedString blockPipboy;  // blockPipboy (src: PDB 1.10.155)
void atexit_lambda_d145360e_operator_blockPipboy();                // blockPipboy's destructor, run at exit


// src: PDB 1.10.155 (policy tag template parameter and BSTSmartPointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member, operator->)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (the destructor in slot 0, GetGraphVariableImpl in slot 21, GetGraphVariable); the other slots by offset
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;

    bool GetGraphVariable(const BSFixedString& arVariable, bool& arbOut) const { return GetGraphVariableImpl(arVariable, arbOut); }
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155 (bases, IsDead in slot 192, spExtraList at +0x100; the other slots by offset)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;

    uint8_t DoFailedToLoadGraph[0xB0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
};

extern NiPointer<PlayerCharacter> pPlayer_2;  // pPlayer (src: PDB 1.10.155)

// src: PDB 1.10.155 (class template BSTOptional: members, constructors, QValue, QHasValue)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            new (&AlignedBuffer) T(arOther.QValue());
            hasValue = true;
        }
    }

    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    bool QHasValue() const { return hasValue; }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;  // 00
    bool hasValue;                                  // 01
};


// src: PDB 1.10.155 (class template BSTValueEventSink: base, nested BSTEventValueData, CopyEventData, members)
template <class TEvent>
class BSTValueEventSink : public BSTEventSink<TEvent>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<bool> OptionalValue;   // 00
        bool EventReceived;                // 02
    };

    BSTEventValueData CopyEventData() const
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return EventDataStruct;
    }

    BSTEventValueData EventDataStruct;  // 08
    mutable BSSpinLock DataLock;        // 0c
};


// src: PDB 1.10.155 (struct, base, members, GetPipboyBlocked)
struct PipboyHandler : public BSInputEventUser
{
protected:
    bool GetPipboyBlocked() const;

public:
    bool bButtonHoldDebounce;                                       // 10
    bool bPressRegistered;                                          // 11
    BSTValueEventSink<BlockPipboyOpeningEvent> BlockPipboyOpening;  // 18
};

bool PipboyHandler::GetPipboyBlocked() const
{
    char paState = pPlayer_2->spExtraList->GetPowerArmorState();
    auto checkGraph = []() -> bool {
        bool bblockPipboy = false;
        // The lambda's function-local static BSFixedString "bBlockPipboy" (src: PDB 1.10.155 for the static and its
        // destructor), written out as the compiler generates it because the human static cannot bind.
        if ((S20_MenuControls & 1) == 0)
        {
            S20_MenuControls |= 1;
            new (&blockPipboy) BSFixedString("bBlockPipboy");
            atexit(atexit_lambda_d145360e_operator_blockPipboy);
        }
        return pPlayer_2->GetGraphVariable(blockPipboy, bblockPipboy) && bblockPipboy;
    };
    auto checkEvent = [this]() -> bool {
        BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData blockPipboyEvent = BlockPipboyOpening.CopyEventData();
        if (blockPipboyEvent.OptionalValue.QHasValue() && blockPipboyEvent.OptionalValue.QValue())
            return true;
        return false;
    };
    return pPlayer_2->IsDead(false) || (paState != 0 && paState != 2 && paState != 7) || checkGraph() || checkEvent();
}
}   // namespace ns_PipboyHandler_GetPipboyBlocked

// @f4 0x1412aa710  game/interface/MenuControls.cpp:151
namespace ns_GFxConvertHandler_HandleDirectionalEvent {
// The thread's memory context (placeholder name, as in Setting.h).
extern __declspec(thread) uint32_t etMemContextS;

// Files allocations made in its scope under a memory context.
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocatorContext() { etMemContextS = saved; }

    uint32_t saved;
};

namespace Scaleform {
    struct Key {
        enum Code {
            Left = 37,
            Up = 38,
            Right = 39,
            Down = 40,
            Escape = 229
        };
    };
    namespace GFx {
        class Event {
        public:
            enum EventType {
                KeyDown = 5,
                KeyUp = 6
            };
        };
        class KeyEvent;
    }
}


class BSGFxEventBuffer {
public:
    Scaleform::GFx::KeyEvent* GetKeyEvent(Scaleform::GFx::Event::EventType type, Scaleform::Key::Code code,
                                          unsigned char ascii, unsigned long wcharCode, unsigned char keyboardIndex);
};

namespace InterfaceStrings {
    const BSFixedString& QTopMenu();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& menu, Scaleform::GFx::Event* event);
};

extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;

enum DIRECTION_VAL {
    DIRECTION_NONE,
    DIRECTION_UP,
    DIRECTION_RIGHT,
    DIRECTION_DOWN,
    DIRECTION_LEFT
};

class GFxConvertHandler {
public:
    void HandleDirectionalEvent(DIRECTION_VAL direction, bool pressed);
};

// src: PC_PDB_2019 0x1412aa710
void GFxConvertHandler::HandleDirectionalEvent(DIRECTION_VAL aeDir, bool abPressed)
{
    AllocatorContext context(66);

    Scaleform::Key::Code code = Scaleform::Key::Escape;
    Scaleform::GFx::Event::EventType type = abPressed ? Scaleform::GFx::Event::KeyDown : Scaleform::GFx::Event::KeyUp;
    switch (aeDir) {
    case DIRECTION_UP:
        code = Scaleform::Key::Up;
        break;
    case DIRECTION_RIGHT:
        code = Scaleform::Key::Right;
        break;
    case DIRECTION_DOWN:
        code = Scaleform::Key::Down;
        break;
    case DIRECTION_LEFT:
        code = Scaleform::Key::Left;
        break;
    }

    Scaleform::GFx::KeyEvent* event = BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetKeyEvent(type, code, 0, 0, 0);
    if (event) {
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), (Scaleform::GFx::Event*)event);
    }
}
}   // namespace ns_GFxConvertHandler_HandleDirectionalEvent

// @f4 0x142bf5090
// src: PC_PDB_2019 0x142ace570: fFavoritesGamepadDelay. One definition, two functions: its dynamic initializer 0x142ace570 and its atexit
// destructor 0x142bf5090.
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);

// @f4 0x142bf50d0
// src: PC_PDB_2019 0x142ace5e0: fKeyboardRepeatDelay_G. One definition, two functions: its dynamic initializer 0x142ace5e0 and its atexit
// destructor 0x142bf50d0.
SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);

// @f4 0x142bf5110
// src: PC_PDB_2019 0x142ace650: fKeyboardRepeatRate_G. One definition, two functions: its dynamic initializer 0x142ace650 and its atexit
// destructor 0x142bf5110.
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);

// @f4 0x142bf5150
// src: PC_PDB_2019 0x142ace700: fPermitPipboyInvocationTimer. One definition, two functions: its dynamic initializer 0x142ace700 and its atexit
// destructor 0x142bf5150.
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);

// @f4 0x142bf5190
// src: PC_PDB_2019 0x142ace770: fPipboyLightDelay. One definition, two functions: its dynamic initializer 0x142ace770 and its atexit
// destructor 0x142bf5190.
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
