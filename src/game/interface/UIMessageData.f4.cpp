// Functions of game/interface/UIMessageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <memory>
#include <intrin.h>
#include "Setting.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <new>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/UI.h"
#include "types/UIMessage.h"
#include "types/IUIMessageData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x1412b9410  game/interface/UIMessageData.cpp:45
namespace ns_SendUIMessage_ShowFaderMenu {
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1 };

extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
    unsigned uiPrevious;
    explicit ScopedMemoryContext(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }
};

class IFadeDoneCallback {
public:
    virtual ~IFadeDoneCallback();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (!_InterlockedDecrement(&uiRefCount))
            delete this;
    }
};

struct CallbackPointer {
    IFadeDoneCallback *pObject;
    CallbackPointer(IFadeDoneCallback *apObject) : pObject(apObject) {}
    CallbackPointer &operator=(IFadeDoneCallback *apObject) {
        IFadeDoneCallback *old = pObject;
        if (apObject != old) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

class UIMessage {
public:
    void SetMenuAndType(const BSFixedString&, UI_MESSAGE_TYPE);
    virtual ~UIMessage();
protected:
    UIMessage();
public:
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

struct FaderData : public UIMessage {
    FaderData() : spCallback(0), uiDataFlags(0), fMinSeconds(0.0f), fFadeDuration(1.0f),
        cFadeType(6), bFadeIn(true), bBlackFade(true), bRemainVisible(false),
        bReserved(false), bBlockPlayerInput(true) {}
    CallbackPointer spCallback;
    unsigned int uiDataFlags;
    float fMinSeconds;
    float fFadeDuration;
    char cFadeType;
    bool bFadeIn;
    bool bBlackFade;
    bool bRemainVisible;
    bool bReserved;
    bool bBlockPlayerInput;
};

// The queue uses the 512-byte specialization, with the high capacity bit selecting inline storage.
class MessageStorage {
public:
    unsigned capacity;
    union {
        __declspec(align(8)) unsigned char localBuffer[512];
        std::unique_ptr<UIMessage>* heap;
    };
};
typedef BSTSmallArrayHeapAllocator<512> MessageAllocator;
typedef BSTArray<std::unique_ptr<UIMessage>, MessageStorage> MessageQueueArray;
class UIMessageQueue {
public:
    void* singleton;
    MessageQueueArray queue;
    BSSpinLock lock;
};

// UIMessageQueue::AddMessage<FaderData> takes the queue first and releases the incoming message under its lock.
// @f4-second-body 0x1412baa10
void UIMessageQueue_AddMessage_FaderData(UIMessageQueue* self, const BSFixedString& menu, UI_MESSAGE_TYPE type,
                   std::unique_ptr<FaderData>& message) {
    BSAutoLock<BSSpinLock> guard(self->lock);
    message->SetMenuAndType(menu, type);
    std::unique_ptr<UIMessage> item(message.release());
    MessageQueueArray& queue = self->queue;
    MessageStorage* storage = &queue;
    BSTArrayAllocatorFunctor<MessageAllocator> allocator(reinterpret_cast<MessageAllocator*>(storage));
    unsigned index = queue.AddUninitialized(allocator, queue.capacity & 0x7fffffff, sizeof(std::unique_ptr<UIMessage>));
    std::unique_ptr<UIMessage>* data = (queue.capacity & 0x80000000)
        ? reinterpret_cast<std::unique_ptr<UIMessage>*>(queue.localBuffer) : queue.heap;
    new (data + index) std::unique_ptr<UIMessage>(std::move(item));
}

extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
namespace InterfaceStrings { const BSFixedString& QFaderMenu(); }

namespace SendUIMessage {
// src: PC_PDB_2019 0x1412b9410
void ShowFaderMenu(bool abFadeOut, bool abBlackFade, float afFadeDuration, bool abRemainVisible,
                   float afMinSeconds, IFadeDoneCallback *apCallback, bool abBlockPlayerInput,
                   unsigned int aeDataFlags) {
    ScopedMemoryContext kContext(0x42);
    std::unique_ptr<FaderData> spMessage(new FaderData);
    FaderData *pdata = spMessage.get();
    bool& fadeIn = pdata->bFadeIn;
    bool& blackFade = pdata->bBlackFade;
    bool& remainVisible = pdata->bRemainVisible;
    fadeIn = !abFadeOut;
    blackFade = abBlackFade;
    remainVisible = abRemainVisible;
    pdata->fFadeDuration = afFadeDuration;
    pdata->fMinSeconds = afMinSeconds;
    pdata->spCallback = apCallback;
    pdata->bBlockPlayerInput = abBlockPlayerInput;
    pdata->uiDataFlags = aeDataFlags;
    UIMessageQueue *pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage_FaderData(pQueue, InterfaceStrings::QFaderMenu(), UI_MESSAGE_TYPE_SHOW, spMessage);
}
}
}   // namespace ns_SendUIMessage_ShowFaderMenu

// @f4 0x1412b9820  game/interface/UIMessageData.cpp:116
namespace ns_SendUIMessage_SendInventoryUpdateMessage {
// Record allocations made in this scope under the UI memory context.
class MemoryContextScope
{
public:
    void Enter(uint32_t context) { uiPrevious = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& ahHandle)
    {
        uint32_t uiIndex = ahHandle.iBits & 0x1fffffu;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        if (!(rEntry.uiBits & (1u << 26)) || ((ahHandle.iBits ^ rEntry.uiBits) & (31u << 21)) != 0)
            return false;
        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};

class TESBoundObject;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;

enum UI_MESSAGE_TYPE { kInventoryUpdate = 7 };
class UIMessage
{
public:
    virtual ~UIMessage();
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

class InventoryUpdateData : public UIMessage
{
public:
    ObjectRefHandle hInventoryRef;   // name is a guess
    const TESBoundObject* pUpdateObj;   // name is a guess
};

class UIMessageDataFactory
{
public:
    template <class T> static std::unique_ptr<T> CreateT();
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE, std::unique_ptr<T>&);
};


namespace InterfaceStrings { const BSFixedString& QTopMenu(); }

class InventoryUpdateEvent
{
public:
    ObjectRefHandle hInventoryRef;    // name is a guess
    bool bUpdate;                     // name is a guess
};

// The shared layout does not yet declare the Notify method.
// src: PC_PDB_2019 0x1412bbb70
template<class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, ::BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T>, ::BSTSingletonSDMOpStaticBuffer>
    {
    public:
        explicit EventSource(KillSDMEventSource*);
        BSTEventSource<T> source;
    };
};

typedef BSTGlobalEvent::EventSource<InventoryUpdateEvent> InventoryEventSource;
extern InventoryEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
extern InventoryEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;

namespace SendUIMessage
{
    // src: PC_PDB_2019 0x1412b9820
    void SendInventoryUpdateMessage(const ObjectRefHandle& ahInventoryRef, const TESBoundObject* apUpdateObj)
    {
        MemoryContextScope context;
        context.Enter(0x42);
        if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->QItemMenuOpen() && !InventoryUpdateData_bSuppressInventoryUpdateMessages &&
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(ahInventoryRef))
        {
            std::unique_ptr<InventoryUpdateData> pinvData = UIMessageDataFactory::CreateT<InventoryUpdateData>();
            ObjectRefHandle& ref = pinvData->hInventoryRef;
            const TESBoundObject*& obj = pinvData->pUpdateObj;
            ref = ahInventoryRef;
            obj = apUpdateObj;
            UIMessageQueue& queue = *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue.AddMessage(InterfaceStrings::QTopMenu(), kInventoryUpdate, pinvData);

            InventoryUpdateEvent event = { ahInventoryRef, true };
            if (!BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent)
                BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent) InventoryEventSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSDMEventSource);
            BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent->source.Notify(event);
        }
        context.Leave();
    }
}
}   // namespace ns_SendUIMessage_SendInventoryUpdateMessage

// @f4 0x1412b9970  game/interface/UIMessageData.cpp:227
namespace ns_SendUIRefHandleMessage {
namespace BSStringPool { struct Entry; }


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

enum UI_MESSAGE_TYPE
{
    kUnknown = 0
};

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t uiSize, uint32_t uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class UIMessage
{
public:
    virtual ~UIMessage();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown

protected:
    UIMessage();
};

class RefHandleUIData : public UIMessage
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory);

    RefHandleUIData() {}

    BSPointerHandle<TESObjectREFR> handle;
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1412b9970
void SendUIRefHandleMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, BSPointerHandle<TESObjectREFR> ahRef)
{
    MemoryContextScope kContext(0x42);

    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue)
    {
        RefHandleUIData* pRaw = new RefHandleUIData();
        pRaw->handle = ahRef;
        std::unique_ptr<RefHandleUIData> pdata(pRaw);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage<RefHandleUIData>(arMenuName, aeType, pdata);
    }
}
}   // namespace ns_SendUIRefHandleMessage

// @f4 0x1412b9a70  game/interface/UIMessageData.cpp:240
namespace ns_SendUITESFormMessage {
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_NONE = 0
};


class TESFormUIData;

class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend class TESFormUIData;
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class UIMessage {
public:
    virtual ~UIMessage();
    uint64_t fields08[2];
protected:
    UIMessage();
};

class TESFormUIData : public UIMessage {
public:
    TESForm* pForm;

    TESFormUIData() : UIMessage() {}
    virtual ~TESFormUIData();

    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void operator delete(void*) {}
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arData);
};

extern "C" {
    extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
}

struct ScopedContextGuard {
    uint32_t oldContext;
    ScopedContextGuard(uint32_t newContext) : oldContext(etMemContextS) {
        etMemContextS = newContext;
    }
    ~ScopedContextGuard() {
        etMemContextS = oldContext;
    }
};

// src: PC_PDB_2019 0x1412b9a70
void SendUITESFormMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, TESForm* apForm) {
    ScopedContextGuard guard(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        TESFormUIData* pdata = new TESFormUIData();
        pdata->pForm = apForm;
        std::unique_ptr<TESFormUIData> ptr(pdata);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage<TESFormUIData>(arMenuName, aeType, ptr);
    }
}
}   // namespace ns_SendUITESFormMessage

// @f4 0x1412b9d30  game/interface/UIMessageData.cpp:144
namespace ns_DialogueMenuUtils_CloseMenu {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QDialogueMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& InterfaceStrings_QDialogueMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace DialogueMenuUtils {

// Asks the Dialogue Menu to close.  src: modding community (Buffout 4 PDB)
void CloseMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::InterfaceStrings_QDialogueMenu(), kHide);
}
}
}   // namespace ns_DialogueMenuUtils_CloseMenu

// @f4 0x1412b9da0  game/interface/UIMessageData.cpp:151
namespace ns_DialogueMenuUtils_SetLookingAtSpeaker {
// TLS index  // src: PDB 1.10.155
extern unsigned tls_index;

// Thread-local memory context tag at .tls + 0x9c0  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// MemoryManager::Instance static buffer and init fence  // src: PC_PDB_2019 0x1412b9da0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// UIMessageQueue singleton pointer  // src: PC_PDB_2019 0x1412b9da0
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// DialogueMenuUtils::DialogueMessageData vftable  // src: PDB 1.10.155
extern const void* DialogueMenuUtils_DialogueMessageData_vftable[];

struct BSFixedString;

namespace DialogueMenuUtils {
struct DialogueMessageData;
}

extern void UIMessage_ctor(UIMessage* aThis);
extern void* MemoryManager_Allocate(void* aBuffer, unsigned int aSize, unsigned int aAlign, bool aZeroInit);
extern void MemoryManager_UpdateInitState(void* aBuffer, unsigned* aFence);
extern void BSFixedString_ctor(BSFixedString* aThis);
extern void BSFixedString_operator_assign(BSFixedString* aThis, const BSFixedString* aSrc);
extern const BSFixedString* InterfaceStrings_QDialogueLookingAtSpeaker();
extern const BSFixedString* InterfaceStrings_QDialogueMenu();
extern void UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData(void* aQueue, const BSFixedString* aMenuName, unsigned int aType,
                          std::unique_ptr<DialogueMenuUtils::DialogueMessageData>* aData);

// src: PDB 1.10.155
struct BSFixedString {
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
};

// src: PDB 1.10.155
struct BSString {
    char* pData;
    uint16_t m_size;
    uint16_t m_bufLen;
    uint32_t pad_0c;
    BSString() : pData(nullptr), m_size(0), m_bufLen(0) {}
};



namespace DialogueMenuUtils {
// src: PDB 1.10.155
struct DialogueMessageData : IUIMessageData {
    uint8_t byButtonID;
    BSString strInfoText;
    BSFixedString strAction;
    uint8_t byChallengeDifficulty;
    bool bFlag;

    __forceinline DialogueMessageData()
        : byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false) {}
};
}  // namespace DialogueMenuUtils

struct AutoAllocTag {
    int saved;
    AutoAllocTag(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
    ~AutoAllocTag() { etMemContextS = saved; }
};

// DialogueMenuUtils::SetLookingAtSpeaker  // src: PC_PDB_2019 0x1412b9da0
namespace DialogueMenuUtils {
void SetLookingAtSpeaker(bool aFlag) {
    AutoAllocTag allocTag(0x42);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    DialogueMessageData* rawMsg = static_cast<DialogueMessageData*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false));
    if (rawMsg != nullptr) {
        UIMessage_ctor(rawMsg);
        new (rawMsg) DialogueMessageData();
    } else {
        rawMsg = nullptr;
    }

    std::unique_ptr<DialogueMessageData> pdata(rawMsg);
    BSFixedString_operator_assign(&rawMsg->strAction, InterfaceStrings_QDialogueLookingAtSpeaker());
    rawMsg->bFlag = aFlag;

    void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString* menuName = InterfaceStrings_QDialogueMenu();
    UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData(queue, menuName, UIMT_USER_EVENT, &pdata);
}
}  // namespace DialogueMenuUtils
}   // namespace ns_DialogueMenuUtils_SetLookingAtSpeaker

// @f4 0x1412b9ec0  game/interface/UIMessageData.cpp:161
namespace ns_DialogueMenuUtils_SetInDialogueCameraMode {
// TLS index  // src: PDB 1.10.155
extern unsigned tls_index;

// Thread-local memory context tag at .tls + 0x9c0  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// MemoryManager::Instance static buffer and init fence  // src: PC_PDB_2019 0x1412b9ec0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// UIMessageQueue singleton pointer  // src: PC_PDB_2019 0x1412b9ec0
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// DialogueMenuUtils::DialogueMessageData vftable  // src: PDB 1.10.155
extern const void* DialogueMenuUtils_DialogueMessageData_vftable[];

struct BSFixedString;

namespace DialogueMenuUtils {
struct DialogueMessageData;
}

extern void UIMessage_ctor(UIMessage* aThis);
extern void* MemoryManager_Allocate(void* aBuffer, unsigned int aSize, unsigned int aAlign, bool aZeroInit);
extern void MemoryManager_UpdateInitState(void* aBuffer, unsigned* aFence);
extern void BSFixedString_ctor(BSFixedString* aThis);
extern void BSFixedString_operator_assign(BSFixedString* aThis, const BSFixedString* aSrc);
extern const BSFixedString* InterfaceStrings_QDialogueInDialogueCamera();
extern const BSFixedString* InterfaceStrings_QDialogueMenu();
extern void UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData(void* aQueue, const BSFixedString* aMenuName, unsigned int aType,
                          std::unique_ptr<DialogueMenuUtils::DialogueMessageData>* aData);

// src: PDB 1.10.155
struct BSFixedString {
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
};

// src: PDB 1.10.155
struct BSString {
    char* pData;
    uint16_t m_size;
    uint16_t m_bufLen;
    uint32_t pad_0c;
    BSString() : pData(nullptr), m_size(0), m_bufLen(0) {}
};



namespace DialogueMenuUtils {
// src: PDB 1.10.155
struct DialogueMessageData : IUIMessageData {
    uint8_t byButtonID;
    BSString strInfoText;
    BSFixedString strAction;
    uint8_t byChallengeDifficulty;
    bool bFlag;

    __forceinline DialogueMessageData()
        : byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false) {}
};
}  // namespace DialogueMenuUtils

struct AutoAllocTag {
    int saved;
    AutoAllocTag(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
    ~AutoAllocTag() throw() { etMemContextS = saved; }
};

// DialogueMenuUtils::SetInDialogueCameraMode  // src: PC_PDB_2019 0x1412b9ec0
namespace DialogueMenuUtils {
void SetInDialogueCameraMode(bool aFlag) {
    AutoAllocTag allocTag(0x42);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    DialogueMessageData* rawMsg = static_cast<DialogueMessageData*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false));
    if (rawMsg != nullptr) {
        UIMessage_ctor(rawMsg);
        new (rawMsg) DialogueMessageData();
    } else {
        rawMsg = nullptr;
    }

    std::unique_ptr<DialogueMessageData> pdata(rawMsg);
    BSFixedString_operator_assign(&rawMsg->strAction, InterfaceStrings_QDialogueInDialogueCamera());
    rawMsg->bFlag = aFlag;

    void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString* menuName = InterfaceStrings_QDialogueMenu();
    UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData(queue, menuName, UIMT_USER_EVENT, &pdata);
}
}  // namespace DialogueMenuUtils
}   // namespace ns_DialogueMenuUtils_SetInDialogueCameraMode

// @f4 0x1412b9fe0  game/interface/UIMessageData.cpp:175
namespace ns_DialogueMenuUtils_SetButtonText {
class BSFixedString;
class BSString;
namespace InterfaceStrings { BSFixedString const & QDialogueMenu(); }
namespace InterfaceStrings { BSFixedString const & QDialogueSetButtonText(); }
void DialogueMenuUtils_SetButtonText(uint8_t a1,uint8_t *a2,uint8_t a3, bool a4);
class BSString {
public:
    bool Set(char const *, unsigned __int64);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) uint32_t etMemContextS;

void UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData(uint8_t *, uint8_t *, uint32_t, uint8_t *);
uint8_t * UIMessageDataFactory_CreateT_DialogueMenuUtils_DialogueMessageData(uint8_t *);
uint8_t * BSFixedString_operator_assign(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void DialogueMenuUtils_SetButtonText(uint8_t byButtonID,uint8_t *astrButtonText,uint8_t abyChallengeValue, bool abAlreadySaid)
{
    struct { uint8_t *v; } w_self;
    uint64_t *v2;
    uint8_t *v3;
    char *v4;
    uint64_t *pdata [2];

    MemoryContextScope ctx0(0x42);
    if ((byButtonID < 4) && (abyChallengeValue < 8)) {
        UIMessageDataFactory_CreateT_DialogueMenuUtils_DialogueMessageData ((uint8_t *)pdata);
        v2 = pdata[0];
        v4 = "";
        if (*(char **)astrButtonText != (char *)0x0) {
            v4 = *(char **)astrButtonText;
        }
        ((BSString *)((uint8_t *)(pdata[0] + 4)))->Set((char const *)(v4), 0);
        *(uint8_t *)(v2 + 3) = byButtonID;
        v3 = ((uint8_t *)&(InterfaceStrings::QDialogueSetButtonText()));
        BSFixedString_operator_assign((uint8_t *)(v2 + 6),v3);
        *(uint8_t *)(v2 + 7) = abyChallengeValue;
        *(bool *)((int64_t)v2 + 0x39) = abAlreadySaid;
        w_self.v = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        v3 = ((uint8_t *)&(InterfaceStrings::QDialogueMenu()));
        UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData (w_self.v,v3,UIMT_USER_EVENT, (uint8_t *)pdata);
        if (pdata[0] != (uint64_t *)0x0) {
            (*(void (**)(uint64_t *, uint64_t))*pdata[0])(pdata[0],1);
        }
    }
    return;
}
}   // namespace ns_DialogueMenuUtils_SetButtonText

// @f4 0x1412ba0f0  game/interface/UIMessageData.cpp:194
namespace ns_DialogueMenuUtils_ShowButtons {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

enum UI_MESSAGE_TYPE { kDialogueUpdate = 6 };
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
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};


template <class Char, int BufferSize, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}
    ~BSStringT();

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace DialogueMenuUtils {
class DialogueMessageData : public IUIMessageData {
public:
    DialogueMessageData() : buttonIndex(0), buttonType(0), enabled(false) {}
    virtual ~DialogueMessageData();

    unsigned char buttonIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> buttonText;
    BSFixedString command;
    unsigned char buttonType;
    bool enabled;
};

void ShowButtons();
}

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace InterfaceStrings {
const BSFixedString& QDialogueShowButtons();
const BSFixedString& QDialogueMenu();
}

// src: PC_PDB_2019 0x1412ba0f0
void DialogueMenuUtils::ShowButtons()
{
    AutoMemContext context(kUIContext);
    std::unique_ptr<DialogueMessageData> pdata(new DialogueMessageData);
    pdata->command = InterfaceStrings::QDialogueShowButtons();
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString& menu = InterfaceStrings::QDialogueMenu();
    queue->AddMessage(menu, kDialogueUpdate, pdata);
}
}   // namespace ns_DialogueMenuUtils_ShowButtons

// @f4 0x1412ba200  game/interface/UIMessageData.cpp:204
namespace ns_DialogueMenuUtils_HideButtons {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

enum UI_MESSAGE_TYPE { kDialogueUpdate = 6 };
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
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};


template <class Char, int BufferSize, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}
    ~BSStringT();

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace DialogueMenuUtils {
class DialogueMessageData : public IUIMessageData {
public:
    DialogueMessageData() : buttonIndex(0), buttonType(0), enabled(false) {}
    virtual ~DialogueMessageData();

    unsigned char buttonIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> buttonText;
    BSFixedString command;
    unsigned char buttonType;
    bool enabled;
};

void HideButtons();
}

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace InterfaceStrings {
const BSFixedString& QDialogueHideButtons();
const BSFixedString& QDialogueMenu();
}

// src: PC_PDB_2019 0x1412ba200
void DialogueMenuUtils::HideButtons()
{
    AutoMemContext context(kUIContext);
    std::unique_ptr<DialogueMessageData> pdata(new DialogueMessageData);
    pdata->command = InterfaceStrings::QDialogueHideButtons();
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString& menu = InterfaceStrings::QDialogueMenu();
    queue->AddMessage(menu, kDialogueUpdate, pdata);
}
}   // namespace ns_DialogueMenuUtils_HideButtons

// @f4 0x1412ba310  game/interface/UIMessageData.cpp:214
namespace ns_DialogueMenuUtils_ShowSpeechChallengeAnim {
// The engine's interned string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// The Vault-Boy animation the HUD plays.  src: PC_PDB_2019
struct HUDPerkVaultBoyData {
    HUDPerkVaultBoyData() : pSoundForm(0), VATSCritAppliedAnim(false), VATSCritFilledAnim(false), DialogueSpeechChallengeAnim(false) {}

    BSFixedString SwfName;              // 00
    const BGSSoundDescriptorForm* pSoundForm;             // 08
    bool VATSCritAppliedAnim;           // 10
    bool VATSCritFilledAnim;            // 11
    bool DialogueSpeechChallengeAnim;   // 12
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// The list every global event source registers in.  src: PC_PDB_2019
class BSTGlobalEvent {
public:
    template <class Event>
    class EventSource {
    public:
        EventSource(void* apList);

        uint64_t unk00;
        uint64_t unk08;
        BSTEventSource<Event> Source;   // 10
    };

    uint64_t unk00;
    uint64_t unk08;
    char EventSourceList[0x10];   // 10
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;                                       // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;    // the event's source, once made
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];                                                // its storage

namespace DialogueMenuUtils {

// src: PC_PDB_2019 0x1412ba310
void ShowSpeechChallengeAnim()
{
    MemoryContextScope context(0x42);
    HUDPerkVaultBoyData perkVBData;
    perkVBData.DialogueSpeechChallengeAnim = true;
    if (!BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData)
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = new (BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData) BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceList);
    BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->Source.Notify(perkVBData);
}

}
}   // namespace ns_DialogueMenuUtils_ShowSpeechChallengeAnim

// @f4 0x1412baa10  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_FaderData {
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
void UIMessageQueue_AddMessage_FaderData(UIMessageQueue* self, void* arMenu, int aeType, UIMessage** aspMessage)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*aspMessage, arMenu, aeType);
    UIMessage* object = *aspMessage;
    *aspMessage = 0;
    SmallArray* array = &self->MessagesA;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    UIMessage** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<UIMessage**>(&array->allocator.localData) : static_cast<UIMessage**>(array->allocator.heapData);
    UIMessage** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_FaderData

// @f4 0x1412bab00  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData {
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
void UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData(UIMessageQueue* self, void* arMenu, int aeType, UIMessage** aspMessage)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*aspMessage, arMenu, aeType);
    UIMessage* object = *aspMessage;
    *aspMessage = 0;
    SmallArray* array = &self->MessagesA;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    UIMessage** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<UIMessage**>(&array->allocator.localData) : static_cast<UIMessage**>(array->allocator.heapData);
    UIMessage** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_DialogueMenuUtils_DialogueMessageData

// @f4 0x1412babf0  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_LoadingMenuData {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct UIMessageQueue {
    char field_000[8];
    SmallArray MessagesA;
    BSSpinLock lock;
    void AddMessage(void* source, int count, Object** objectSlot);
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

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
void UIMessageQueue::AddMessage(void* arMenu, int aeType, Object** aspMessage)
{
    SpinLockGuard guard(&lock);
    UIMessage_SetMenuAndType(*aspMessage, arMenu, aeType);
    Object* object = *aspMessage;
    *aspMessage = 0;
    SmallArray* array = &MessagesA;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_LoadingMenuData

// @f4 0x1412bace0  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_RefHandleUIData {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct UIMessageQueue {
    char field_000[8];
    SmallArray MessagesA;
    BSSpinLock lock;
    void AddMessage(void* source, int count, Object** objectSlot);
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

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
void UIMessageQueue::AddMessage(void* arMenu, int aeType, Object** aspMessage)
{
    SpinLockGuard guard(&lock);
    UIMessage_SetMenuAndType(*aspMessage, arMenu, aeType);
    Object* object = *aspMessage;
    *aspMessage = 0;
    SmallArray* array = &MessagesA;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_RefHandleUIData

// @f4 0x1412badd0  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_TESFormUIData {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct UIMessageQueue {
    char field_000[8];
    SmallArray MessagesA;
    BSSpinLock lock;
    void AddMessage(void* source, int count, Object** objectSlot);
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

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
void UIMessageQueue::AddMessage(void* arMenu, int aeType, Object** aspMessage)
{
    SpinLockGuard guard(&lock);
    UIMessage_SetMenuAndType(*aspMessage, arMenu, aeType);
    Object* object = *aspMessage;
    *aspMessage = 0;
    SmallArray* array = &MessagesA;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_TESFormUIData

// @f4 0x1412baf60  bsmenu/IUIMessageData.h:32
namespace ns_UIMessageDataFactory_CreateT_DialogueMenuUtils_DialogueMessageData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* DialogueMenuUtils_DialogueMessageData_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void UIMessage_ctor(void* message);
void BSFixedString_ctor(void* string);

struct UIMessageBase {
    const void* const* vtable;
    BSFixedString menu;
    uint32_t type;

    UIMessageBase() { UIMessage_ctor(this); }
};

struct MessageFlag {
    bool value;

    MessageFlag() : value(false) {}
};

struct UIMessageDataBase : UIMessageBase {
    MessageFlag unk18;
};

// src: RTTI (DialogueMenuUtils::DialogueMessageData)
struct DialogueMessageData : UIMessageDataBase {
    void* unk20;
    uint32_t unk28;
    BSFixedString text;
    uint8_t unk38;
    uint8_t unk39;

    DialogueMessageData()
    {
        vtable = DialogueMenuUtils_DialogueMessageData_vftable;
        unk20 = 0;
        unk28 = 0;
        BSFixedString_ctor(&text);
        unk38 = 0;
        unk39 = 0;
    }
};

struct DialogueMessagePtr {
    DialogueMessageData* object;

    DialogueMessagePtr(DialogueMessageData* data) : object(data) {}
};

// Creates an empty dialogue message on the default heap.
DialogueMessagePtr UIMessageDataFactory_CreateT_DialogueMenuUtils_DialogueMessageData()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(DialogueMessageData), 0, false);
    return DialogueMessagePtr(memory ? new (memory) DialogueMessageData() : 0);
}
}   // namespace ns_UIMessageDataFactory_CreateT_DialogueMenuUtils_DialogueMessageData

// @f4 0x1412bb4a0  game/interface/UIMessageData.h:350
namespace ns_DialogueMenuUtils_DialogueMessageData_ctor {
// src: PC_PDB_2019 0x1412bb4a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class UIMessage
{
protected:
    UIMessage();
    virtual ~UIMessage();
    uint8_t pad08[0x10];
};

class IUIMessageData : public UIMessage
{
public:
    IUIMessageData() : UIMessage() {}


};

struct BSStringT_char_1_DynamicMemoryManagementPol
{
    BSStringT_char_1_DynamicMemoryManagementPol() : unk00(0), unk08(0) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    uint8_t data[0x8];
};

namespace DialogueMenuUtils {
class DialogueMessageData : public IUIMessageData
{
public:
    DialogueMessageData();

    unsigned char byButtonID;   // 18
    BSStringT_char_1_DynamicMemoryManagementPol strInfoText;   // 20 BSStringT<char,-1,DynamicMemoryManagementPol>
    BSFixedString strAction;   // 30
    unsigned char byChallengeDifficulty;   // 38
    bool bFlag;   // 39
};
}


DialogueMenuUtils::DialogueMessageData::DialogueMessageData()
    : IUIMessageData(), byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false)
{
}
}   // namespace ns_DialogueMenuUtils_DialogueMessageData_ctor
