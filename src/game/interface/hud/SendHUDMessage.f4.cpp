// Functions of game/interface/hud/SendHUDMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <memory>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ae1e90  game/interface/hud/SendHUDMessage.cpp:460
namespace ns_SendHUDMessage_ShowHUDMessage {
struct OwnerData;

// src: PC_PDB_2019 0x140ae1e90
struct BSFixedString {
    void* data;
    ~BSFixedString();
};

struct Output {
    BSFixedString first;
    BSFixedString second;
    uint64_t unk10;
    uint64_t unk18;
};

extern OwnerData* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" {
    extern uint8_t* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
    extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent;
}

void* ShowHUDMessageEvent_ctor_char(Output* output, void* arg1, void* arg2, uint8_t arg3, uint8_t arg4, uint8_t zero);
uint8_t* BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(uint8_t* context, uint8_t* source);
void BSTEventSource_ShowHUDMessageEvent_Notify(uint8_t* target, void* value);

void SendHUDMessage_ShowHUDMessage(void* apcMessageA, void* apcSoundA, bool abThrottle, bool abWarning)
{
    Output output;
    void* value = ShowHUDMessageEvent_ctor_char(&output, apcMessageA, apcSoundA, abThrottle, abWarning, 0);
    uint8_t* instance = BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
    if (!instance) {
        instance = BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent, (*reinterpret_cast<uint8_t**>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer)) + 0x10);
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = instance;
    }
    BSTEventSource_ShowHUDMessageEvent_Notify(instance + 0x10, value);
}
}   // namespace ns_SendHUDMessage_ShowHUDMessage

// @f4 0x140ae1f10  game/interface/hud/SendHUDMessage.cpp:178
namespace ns_SendHUDMessage_ShowHUD {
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
    // InterfaceStrings::QHUDMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QHUDMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace SendHUDMessage {

// Asks the HUDMenu to open.  src: modding community (Buffout 4 PDB)
void ShowHUD()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QHUDMenu(), kShow);
}
}
}   // namespace ns_SendHUDMessage_ShowHUD

// @f4 0x140ae1f80  game/interface/hud/SendHUDMessage.cpp:168
namespace ns_SendHUDMessage_CloseHUD {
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
    // InterfaceStrings::QHUDMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QHUDMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace SendHUDMessage {

// Asks the HUDMenu to close.  src: modding community (Buffout 4 PDB)
void CloseHUD()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QHUDMenu(), kHide);
}
}
}   // namespace ns_SendHUDMessage_CloseHUD

// @f4 0x140ae2c10  game/interface/hud/SendHUDMessage.cpp:434
namespace ns_SendHUDMessage_ShowVATSCritAppliedAnimation {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// BSFixedString's default constructor (the empty string), not bound by name in the symbol map.
void* BSFixedString_ctor(BSFixedString* a_string);

// The event sent below: a name and two flags after a pointer.
struct Event
{
	BSFixedString name;  // 00
	void* unk08;         // 08
	bool flag10;         // 10
	bool flag11;         // 11
	bool flag12;         // 12
};

// The event source the event goes to, created on first use.
struct EventSource
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* sinks;  // 10
};

struct SourceOwner
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData;
extern SourceOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventSource* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void* a_storage, void* a_owner);
void BSTEventSource_HUDPerkVaultBoyData_Notify(void* a_sinks, Event* a_event);

// Sends an event with an empty name and the first flag set to the event source (created on first use).
void SendHUDMessage_ShowVATSCritAppliedAnimation()
{
	Event perkVBData;
	BSFixedString_ctor(&perkVBData.name);
	perkVBData.unk08 = 0;
	perkVBData.flag11 = false;
	perkVBData.flag12 = false;
	perkVBData.flag10 = true;
	EventSource* source = BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
	if (!source) {
		source = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
		BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = source;
	}
	BSTEventSource_HUDPerkVaultBoyData_Notify(&source->sinks, &perkVBData);
}
}   // namespace ns_SendHUDMessage_ShowVATSCritAppliedAnimation

// @f4 0x140ae2c80  game/interface/hud/SendHUDMessage.cpp:442
namespace ns_SendHUDMessage_ShowVATSCritBarFilledAnimation {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// BSFixedString's default constructor (the empty string), not bound by name in the symbol map.
void* BSFixedString_ctor(BSFixedString* a_string);

// The event sent below: a name and two flags after a pointer.
struct Event
{
	BSFixedString name;  // 00
	void* unk08;         // 08
	bool flag10;         // 10
	bool flag11;         // 11
	bool flag12;         // 12
};

// The event source the event goes to, created on first use.
struct EventSource
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* sinks;  // 10
};

struct SourceOwner
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData;
extern SourceOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventSource* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void* a_storage, void* a_owner);
void BSTEventSource_HUDPerkVaultBoyData_Notify(void* a_sinks, Event* a_event);

// Sends an event with an empty name and the second flag set to the event source (created on first use).
void SendHUDMessage_ShowVATSCritBarFilledAnimation()
{
	Event perkVBData;
	BSFixedString_ctor(&perkVBData.name);
	perkVBData.unk08 = 0;
	perkVBData.flag10 = false;
	perkVBData.flag11 = true;
	perkVBData.flag12 = false;
	EventSource* source = BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
	if (!source) {
		source = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
		BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = source;
	}
	BSTEventSource_HUDPerkVaultBoyData_Notify(&source->sinks, &perkVBData);
}
}   // namespace ns_SendHUDMessage_ShowVATSCritBarFilledAnimation

// @f4 0x140ae3120  game/interface/hud/SendHUDMessage.cpp:146
namespace ns_GenerateHUDMessage_uint {
// src: PC_PDB_2019 0x140ae3120

struct TlsScopeGuard {
    uint32_t saved;
    TlsScopeGuard(uint32_t val) : saved(etMemContextS) { etMemContextS = val; }
    ~TlsScopeGuard() { etMemContextS = saved; }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitState);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    static MemoryManager* GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* data;
};

namespace InterfaceStrings {
    const BSFixedString& QHUDMenu();
}

enum UI_MESSAGE_TYPE {
    kUIMessage_0 = 0
};

class HUDData {
public:
    HUDData();
    virtual ~HUDData();

    uint64_t Menu_pData;
    uint64_t f10;
    BSFixedString Type;        // +0x18
    uint64_t f20[3];           // +0x20..+0x37
    uint32_t hPickRefFar_iBits;              // +0x38
    bool bFlag;                // +0x3c
    unsigned int uiValue;      // +0x40
    unsigned int uiValue2;     // +0x44
    float fValue;              // +0x48
    uint32_t pad4C;            // +0x4c
};

class UIMessageQueue {
public:
    template <typename T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace {

// src: PC_PDB_2019 0x140ae3120
void GenerateHUDMessage(
    const BSFixedString& arType,
    bool abFlag,
    unsigned int auiValue,
    unsigned int auiValue2)
{
    TlsScopeGuard guard(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        void* pMem = MemoryManager::GetSingleton()->Allocate(sizeof(HUDData), 0, false);
        HUDData* pRaw = pMem ? new (pMem) HUDData() : 0;
        std::unique_ptr<HUDData> phudData(pRaw);
        pRaw->Type = arType;
        pRaw->bFlag = abFlag;
        pRaw->uiValue = auiValue;
        pRaw->uiValue2 = auiValue2;
        UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        pQueue->AddMessage(InterfaceStrings::QHUDMenu(), kUIMessage_0, phudData);
    }
}

} // namespace
}   // namespace ns_GenerateHUDMessage_uint

// @f4 0x140ae3520  bsmenu/UIMessageQueue.h:69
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

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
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
void UIMessageQueue_AddMessage_HUDData(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
