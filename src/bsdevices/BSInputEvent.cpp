// Functions of bsdevices/BSInputEvent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <type_traits>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/FixedString.h"
#include "shared/Member28_Object.h"
#include "BSReadWriteLock.h"
#include "types/BSInputEventQueue.h"
#include "enums/INPUT_EVENT_TYPE.h"

// @f4 0x141b2cfe0  bsdevices/BSInputEvent.cpp:22
namespace ns_ButtonEvent_ctor_BSInputEvent {
struct ButtonEvent;
struct Arg1;

struct ButtonEvent
{
	void** pVtable;
	unsigned int eDevice;
	char pad0c[0x4];
	unsigned int eEventType;
	char pad14[0x10];
	unsigned int eHandled;
	Member28_Object k28;
	unsigned int iIDCode;
	unsigned char bDisabled;
	char pad35[0x3];
	unsigned int fValue;
	unsigned int fHeldDownSecs;
};

struct BSFixedString
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x18];
	unsigned int u24;
	BSFixedString k28;
	unsigned int u30;
	unsigned char u34;
	char pad35[0x3];
	unsigned int u38;
	unsigned int u3c;
};

extern void* ButtonEvent_vftable[];
void IDEvent_ctor();
void BSFixedString_operator_assign(void*, void*);

ButtonEvent* ButtonEvent_ctor_BSInputEvent(ButtonEvent* apThis, Arg1* arCopyEvent)
{
	IDEvent_ctor();
	apThis->eEventType = IET_BUTTON;
	apThis->pVtable = ButtonEvent_vftable;
	apThis->eDevice = arCopyEvent->u8;
	apThis->eHandled = arCopyEvent->u24;
	apThis->iIDCode = arCopyEvent->u30;
	apThis->fValue = arCopyEvent->u38;
	apThis->fHeldDownSecs = arCopyEvent->u3c;
	BSFixedString_operator_assign(&apThis->k28, &arCopyEvent->k28);
	apThis->bDisabled = (unsigned char)arCopyEvent->u34;
	return apThis;
}
}   // namespace ns_ButtonEvent_ctor_BSInputEvent

// @f4 0x141b2d050  bsdevices/BSInputEvent.cpp:41
namespace ns_ButtonEvent_Init {
struct ButtonEvent;

struct ButtonEvent
{
    uint8_t pad0[0x8];
    int eDevice; // +0x8
    int _DeviceID; // +0xc
    uint8_t pad10[0x14];
    int eHandled; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    int iIDCode; // +0x30
    unsigned char bDisabled; // +0x34
    uint8_t pad35[0x3];
    float fValue; // +0x38
    float fHeldDownSecs; // +0x3c
    void Init(int apArg2, int apArg3, int apArg4, float apArg5, float apArg6);
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*, int, int);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void ButtonEvent::Init(int aeDevice, int aDeviceID, int aiButtonID, float afValue, float afHeldDownSecs)
{
    eDevice = aeDevice;
    eHandled = 0;
    _DeviceID = aDeviceID;
    iIDCode = aiButtonID;
    fValue = afValue;
    fHeldDownSecs = afHeldDownSecs;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty, aDeviceID, aiButtonID);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&m28, BSFixedString_QEmptyString_empty);
    bDisabled = 0;
}
}   // namespace ns_ButtonEvent_Init

// @f4 0x141b2d0e0  bsdevices/BSInputEvent.cpp:58
namespace ns_MouseMoveEvent_Init {

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
void atexit_BSFixedString_QEmptyString_empty_address();
int atexit_atonexit(void (*cleanup)());
void BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign(FixedString* destination, const FixedString* source);

inline const FixedString* EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    return &BSFixedString_QEmptyString_empty;
}

struct MouseMoveEvent
{
    void* owner;
    uint32_t eDevice;
    uint32_t _DeviceID;
    std::aligned_storage<0x14, 4>::type requestState;
    uint32_t eHandled;
    FixedString name;
    uint32_t iIDCode;
    bool bDisabled;
    uint32_t iMouseInputX;
    uint32_t iMouseInputY;

    void MouseMoveEvent_Init(int id, int first, int second);
};

void MouseMoveEvent::MouseMoveEvent_Init(int aDeviceID, int aiInputX, int aiInputY)
{
    eDevice = 1;
    _DeviceID = aDeviceID;
    eHandled = 0;
    iMouseInputX = aiInputX;
    iMouseInputY = aiInputY;
    BSFixedString_operator_assign(&name, EmptyString());
    bDisabled = false;
}
}   // namespace ns_MouseMoveEvent_Init

// @f4 0x141b2d160  bsdevices/BSInputEvent.cpp:74
namespace ns_CursorMoveEvent_Init {
extern const unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned BSFixedString_QEmptyString_local_static_guard;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void BSFixedString_operator_assign(void* aThis, const void* aOther);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_BSFixedString_QEmptyString_empty();

// CursorMoveEvent // src: PDB 1.10.155
struct CursorMoveEvent {
    void* vtable;
    int eDevice;
    int iDeviceID;
    char reserved0[0x14];
    int eHandled;
    char strUserEvent[0xc];
    bool bDisabled;
    char reserved1[3];
    int iCursorPosX;
    int iCursorPosY;
    void Init(int aDeviceID, int aiPosX, int aiPosY);
};

// CursorMoveEvent::Init // src: PDB 1.10.155
void CursorMoveEvent::Init(int aDeviceID, int aiPosX, int aiPosY)
{
    eDevice = 1;
    iDeviceID = aDeviceID;
    eHandled = 0;
    iCursorPosX = aiPosX;
    iCursorPosY = aiPosY;

    unsigned guard = BSFixedString_QEmptyString_local_static_guard;
    CursorMoveEvent* self = this;
    if ((guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&self->strUserEvent, BSFixedString_QEmptyString_empty);
    self->bDisabled = false;
}
}   // namespace ns_CursorMoveEvent_Init

// @f4 0x141b2d1e0  bsdevices/BSInputEvent.cpp:103
namespace ns_ThumbstickEvent_Init {
extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];

void BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign(FixedString* string, const FixedString* other);
int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();

// The empty name, built on first use and released at exit.
inline const FixedString* EmptyName()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    return &BSFixedString_QEmptyString_empty;
}

struct ThumbstickEvent
{
    uint64_t unknown00;
    uint32_t eDevice;      // 0x08
    uint32_t _DeviceID;        // 0x0c
    uint8_t unknown10[0x14];
    uint32_t eHandled;   // 0x24
    FixedString name;   // 0x28
    uint32_t iIDCode;    // 0x30
    bool bDisabled;       // 0x34
    float fXValue;        // 0x38
    float fYValue;     // 0x3c
    uint32_t ePrevDir;     // 0x40
    uint32_t eCurrDir;  // 0x44

    void ThumbstickEvent_Init(int eventID, uint32_t eventTarget, float eventStart, float eventDuration,
                       uint32_t eventFlags, uint32_t eventPriority);
};

// Sets the event up as a type 2 event with the given timing and an empty name.
void ThumbstickEvent::ThumbstickEvent_Init(int aDeviceID, uint32_t aeID, float afXValue, float afYValue,
                               uint32_t aePrevDirection, uint32_t aeCurrentDir)
{
    eDevice = 2;
    _DeviceID = aDeviceID;
    eHandled = 0;
    iIDCode = aeID;
    fXValue = afXValue;
    fYValue = afYValue;
    ePrevDir = aePrevDirection;
    eCurrDir = aeCurrentDir;
    BSFixedString_operator_assign(&name, EmptyName());
    bDisabled = false;
}
}   // namespace ns_ThumbstickEvent_Init

// @f4 0x141b2d2b0  bsdevices/BSInputEvent.cpp:131
namespace ns_KinectEvent_Init {
void BSFixedString_operator_assign(void* target, void* source);

struct KinectEvent {
    char unk00[0x24];
    unsigned int eHandled;  // 24
    char first[0xc];     // 28
    bool bDisabled;        // 34
    char unk35[3];
    char second[8];      // 38
    void Init(void* first, void* second);
};

// src: reasoned; resets the event value, copies both names (BSFixedString_operator_assign) and clears the handled flag. Name unknown.
void KinectEvent::Init(void* astrEventName, void* astrHeard)
{
    eHandled = 0;
    BSFixedString_operator_assign(this->first, astrEventName);
    BSFixedString_operator_assign(this->second, astrHeard);
    bDisabled = false;
}
}   // namespace ns_KinectEvent_Init

// @f4 0x141b2d3a0  bsdevices/BSInputEvent.cpp:311

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedReadLock
{
    ScopedReadLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};


struct BSInputEventReceiver
{
    uint64_t unk00;
    uint32_t uiCurrInputTimeCount;
};

void BSInputEventQueue::RestartTimeCount(BSInputEventReceiver& output)
{
    ScopedReadLock lock((void*)&InputLock);

    output.uiCurrInputTimeCount = uiEventTimeCounter;
}


// @f4 0x141b2d3f0  bsdevices/BSInputEvent.cpp:146
namespace ns_BSInputEventQueue_AddButtonEvent {
struct Cmd { void ButtonEvent_Init(unsigned int, unsigned int, unsigned int, float, float); };
struct BSInputEventQueue {
    void* vt; char pool[8];
    Cmd* BSInputEventQueue_GetCachedEvent_ButtonEvent(unsigned int, void*, unsigned char);
    void BSInputEventQueue_PushOntoInputQueue(Cmd*);
    void BSInputEventQueue_AddButtonEvent(unsigned int a, int b, int c, float d, float e);
};
void BSInputEventQueue::BSInputEventQueue_AddButtonEvent(unsigned int aeDevice, int aDeviceID, int aiButtonID, float afValue, float afHeldDownSecs) {
    Cmd* cmd = BSInputEventQueue_GetCachedEvent_ButtonEvent(IET_BUTTON, pool, 0x1e);
    if (cmd) {
        cmd->ButtonEvent_Init(aeDevice, aDeviceID, aiButtonID, afValue, afHeldDownSecs);
        BSInputEventQueue_PushOntoInputQueue(cmd);
    }
}
}   // namespace ns_BSInputEventQueue_AddButtonEvent

// @f4 0x141b2d490  bsdevices/BSInputEvent.cpp:159
namespace ns_BSInputEventQueue_AddCharEvent {
extern "C" void* BSInputEventQueue_GetCachedEvent_CharacterEvent(void* self, uint32_t a, void* b, uint8_t c);
extern "C" void BSInputEventQueue_PushOntoInputQueue(void* self, void* node);

struct BSInputEventQueue {
    uint8_t unk00[0x788];
    uint8_t unk788;
};

struct Node {
    uint8_t unk00[8];
    uint32_t f08;
    uint8_t unk0c[0x18];
    uint32_t f24;
    uint32_t f28;
};

extern "C" void BSInputEventQueue_AddCharEvent(BSInputEventQueue* self, uint32_t auiChar)
{
    Node* node = static_cast<Node*>(BSInputEventQueue_GetCachedEvent_CharacterEvent(self, 3, &self->unk788, 0xF));
    if (node != nullptr) {
        node->f28 = auiChar;
        node->f08 = 0;
        node->f24 = 0;
        BSInputEventQueue_PushOntoInputQueue(self, node);
    }
}
}   // namespace ns_BSInputEventQueue_AddCharEvent

// @f4 0x141b2d4e0  bsdevices/BSInputEvent.cpp:192
namespace ns_BSInputEventQueue_AddMouseMoveEvent {
class BSInputEventQueue;
extern "C" void* BSInputEventQueue_GetCachedEvent_MouseMoveEvent(void* self, uint32_t a2, void* a3, uint8_t a4);
extern "C" void MouseMoveEvent_Init(void* self, uint32_t a2, uint32_t a3, uint32_t a4);
extern "C" void BSInputEventQueue_PushOntoInputQueue(void* self, void* a2);

extern "C" void BSInputEventQueue_AddMouseMoveEvent(BSInputEventQueue* self, int aDeviceID, int aiInputX, int aiInputY)
{
    void* result = BSInputEventQueue_GetCachedEvent_MouseMoveEvent(self, IET_MOUSE_MOVE, (uint8_t*)self + 0xa58, 3);
    if (result != nullptr) {
        MouseMoveEvent_Init(result, aDeviceID, aiInputX, aiInputY);
        BSInputEventQueue_PushOntoInputQueue(self, result);
    }
}
}   // namespace ns_BSInputEventQueue_AddMouseMoveEvent

// @f4 0x141b2d560  bsdevices/BSInputEvent.cpp:207
struct BSInputEventQueue_AddCursorMoveEvent_Entry
{
    void CursorMoveEvent_Init(int32_t a, int32_t b, int32_t c); // sets the entry's values
};

// Reasoned: takes a type-2 entry from the pool at 0xb18, fills it in and queues it.
struct BSInputEventQueue_AddCursorMoveEvent_Queue
{
    BSInputEventQueue_AddCursorMoveEvent_Entry* BSInputEventQueue_GetCachedEvent_CursorMoveEvent(int32_t type, void* pool, uint8_t flags);
    void                 BSInputEventQueue_PushOntoInputQueue(BSInputEventQueue_AddCursorMoveEvent_Entry* entry);
    void                 BSInputEventQueue_AddCursorMoveEvent(int32_t a, int32_t b, int32_t c);

    uint8_t unk000[0xb18];
    uint8_t pool[8]; // 0xb18
};

void BSInputEventQueue_AddCursorMoveEvent_Queue::BSInputEventQueue_AddCursorMoveEvent(int32_t a, int32_t b, int32_t c)
{
    BSInputEventQueue_AddCursorMoveEvent_Entry* entry = BSInputEventQueue_GetCachedEvent_CursorMoveEvent(IET_CURSOR_MOVE, pool, 3);
    if (entry)
    {
        entry->CursorMoveEvent_Init(a, b, c);
        BSInputEventQueue_PushOntoInputQueue(entry);
    }
}

// @f4 0x141b2d5e0  bsdevices/BSInputEvent.cpp:177
namespace ns_BSInputEventQueue_AddThumbstickEvent {
struct BSInputEventQueue {
    uint8_t unk00[0xbd8];
    uint8_t unkBD8[8];
    void AddThumbstickEvent(int a, int b, float x, float y, int c, int d);
};

struct Item;

Item* BSInputEventQueue_GetCachedEvent_ThumbstickEvent(BSInputEventQueue* owner, int type, void* container, uint8_t flags);
void ThumbstickEvent_Init(Item* item, int a, int b, float x, float y, int c, int d);
void BSInputEventQueue_PushOntoInputQueue(BSInputEventQueue* owner, Item* item);

void BSInputEventQueue::AddThumbstickEvent(int aDeviceID, int aeID, float afXValue, float afYValue, int aePrevDir, int aeCurrDir)
{
    Item* item = BSInputEventQueue_GetCachedEvent_ThumbstickEvent(this, IET_THUMBSTICK, unkBD8, 6);
    if (item)
    {
        ThumbstickEvent_Init(item, aDeviceID, aeID, afXValue, afYValue, aePrevDir, aeCurrDir);
        BSInputEventQueue_PushOntoInputQueue(this, item);
    }
}
}   // namespace ns_BSInputEventQueue_AddThumbstickEvent

// @f4 0x141b2d690  bsdevices/BSInputEvent.cpp:222
namespace ns_BSInputEventQueue_AddConnectEvent {
// src: RTTI (DeviceConnectEvent); fields from the queue code that fills and links them
class DeviceConnectEvent {
public:
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    DeviceConnectEvent* next;
    uint32_t timeCode;
    uint32_t handled;
    bool connected;
};

struct DeviceConnectEventPool {
    DeviceConnectEvent first;
};

struct BSInputEventQueue {
    DeviceConnectEvent* GetCachedEvent(uint32_t eventType, DeviceConnectEventPool* pool, uint8_t poolSize);
    void BSInputEventQueue_PushOntoInputQueue(DeviceConnectEvent* event);
    void AddConnectEvent(uint32_t device, int32_t deviceID, bool connected);

    DeviceConnectEventPool* GetConnectEvents()
    {
        return reinterpret_cast<DeviceConnectEventPool*>(reinterpret_cast<uint8_t*>(this) + 0xd88);
    }
};

// Takes a free device-connect event (type 5) from the three-entry pool, fills it and queues it.
void BSInputEventQueue::AddConnectEvent(uint32_t aeDevice, int32_t aDeviceID, bool abConnected)  // src: reasoned name
{
    DeviceConnectEvent* event = GetCachedEvent(IET_DEVICE_CONNECT, GetConnectEvents(), 3);
    if (event) {
        event->device = aeDevice;
        event->deviceID = aDeviceID;
        event->connected = abConnected;
        event->handled = 0;
        BSInputEventQueue_PushOntoInputQueue(event);
    }
}
}   // namespace ns_BSInputEventQueue_AddConnectEvent

// @f4 0x141b2d700  bsdevices/BSInputEvent.cpp:232
namespace ns_BSInputEventQueue_AddKinectEvent {
struct BSInputEventQueue;
struct Result0;

struct KinectEvent
{
	char data[0x8];
};

struct BSInputEventQueue
{
	char pad00[0xe18];
	KinectEvent ke18;
    void AddKinectEvent(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

struct Member28_Result0
{
	char data[0xc];
};

struct Member38_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
	Member28_Result0 k28;
	unsigned char u34;
	char pad35[0x3];
	Member38_Result0 k38;
};

Result0* BSInputEventQueue_GetCachedEvent_KinectEvent(BSInputEventQueue*, unsigned int, void*, unsigned char);
void BSFixedString_operator_assign(void*, unsigned __int64);
void BSInputEventQueue_PushOntoInputQueue(BSInputEventQueue*, Result0*);

void BSInputEventQueue::AddKinectEvent(unsigned __int64 astrEventName, unsigned __int64 astrHeard)
{
	Result0* kinectEvent = BSInputEventQueue_GetCachedEvent_KinectEvent(this, IET_KINECT, &ke18, 3);
	if (kinectEvent)
	{
	kinectEvent->u24 = 0;
	BSFixedString_operator_assign(&kinectEvent->k28, astrEventName);
	BSFixedString_operator_assign(&kinectEvent->k38, astrHeard);
	kinectEvent->u34 = 0;
	BSInputEventQueue_PushOntoInputQueue(this, kinectEvent);
	}
}
}   // namespace ns_BSInputEventQueue_AddKinectEvent

// @f4 0x141b2d790  bsdevices/BSInputEvent.cpp:273
namespace ns_BSInputEventQueue_GetQueueHead {
struct InputEvent {
    uint8_t pad0[0x18];
    InputEvent* pNext;
    uint32_t uiCount;
};

void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);

struct ReadGuard {
    void* pLock;

    ReadGuard(void* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadGuard() { if (pLock) BSReadWriteLock_UnlockRead(pLock); }
};

struct BSInputEventQueue {
    char pad0[0xed8];
    char lock;
    InputEvent* pQueueHead;
    InputEvent* pQueueTail;
    uint32_t uiCount;

    InputEvent* BSInputEventQueue_GetQueueHead(uint32_t& arTimeCount);
};

static inline bool ShouldAdvance(InputEvent* cur, uint32_t* time) {
    return cur != 0 && cur->uiCount < *time;
}

InputEvent* BSInputEventQueue::BSInputEventQueue_GetQueueHead(uint32_t& arTimeCount) {
    ReadGuard guard(&lock);

    InputEvent* cur = pQueueHead;
    while (ShouldAdvance(cur, &arTimeCount))
        cur = cur->pNext;

    arTimeCount = uiCount;

    return cur;
}
}   // namespace ns_BSInputEventQueue_GetQueueHead

// @f4 0x141b2d810  bsdevices/BSInputEvent.cpp:244
namespace ns_BSInputEventQueue_PushOntoInputQueue {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct InputEvent {
    uint8_t unk00[0x0c];
    uint32_t _DeviceID;
    uint8_t unk10[8];
    InputEvent* pNext;
    uint32_t uiTimeCode;
};

struct BSInputEventQueue {
    uint8_t unk00[0xed8];
    BSReadWriteLock lock;
    InputEvent* pQueueHead;
    InputEvent* pQueueTail;
    uint32_t uiEventTimeCounter;
    void PushOntoInputQueue(InputEvent* node);
};

extern "C" {
extern uint8_t bUseDebugGamepad_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
void ControlMap_MapToUserEvent(void* p, InputEvent* node);
}

void BSInputEventQueue::PushOntoInputQueue(InputEvent* apEvent) {
    AutoWriteLock guard(&lock);
    if (!pQueueHead) {
        pQueueHead = apEvent;
    }
    if (pQueueTail) {
        pQueueTail->pNext = apEvent;
    }
    pQueueTail = apEvent;
    apEvent->uiTimeCode = uiEventTimeCounter++;
    apEvent->pNext = 0;
    if (!bUseDebugGamepad_uValue_str || apEvent->_DeviceID != 1) {
        ControlMap_MapToUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, apEvent);
    }
}
}   // namespace ns_BSInputEventQueue_PushOntoInputQueue

// @f4 0x141b2d8b0  bsdevices/BSInputEvent.h:312
namespace ns_BSInputEventQueue_GetCachedEvent_ButtonEvent {

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d8b0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t aeType, InputEvent* aArrayHeadA, uint8_t aCacheSize) {
    InputEvent* result = aArrayHeadA;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= aCacheSize) {
            break;
        }
        result = &aArrayHeadA[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == aeType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_ButtonEvent

// @f4 0x141b2d9b0  bsdevices/BSInputEvent.h:312
namespace ns_BSInputEventQueue_GetCachedEvent_CharacterEvent {

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0xc];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2d9b0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t aeType, InputEvent* aArrayHeadA, uint8_t aCacheSize) {
    InputEvent* result = aArrayHeadA;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= aCacheSize) {
            break;
        }
        result = &aArrayHeadA[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == aeType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_CharacterEvent

// @f4 0x141b2dac0  bsdevices/BSInputEvent.h:312
namespace ns_BSInputEventQueue_GetCachedEvent_CursorMoveEvent {

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2dac0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t aeType, InputEvent* aArrayHeadA, uint8_t aCacheSize) {
    InputEvent* result = aArrayHeadA;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= aCacheSize) {
            break;
        }
        result = &aArrayHeadA[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == aeType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_CursorMoveEvent

// @f4 0x141b2dbc0  bsdevices/BSInputEvent.h:312
namespace ns_BSInputEventQueue_GetCachedEvent_DeviceConnectEvent {
enum INPUT_EVENT_TYPE {
    INPUT_EVENT_TYPE_BUTTON = 0
};

// src: PC_PDB_2019 (InputEvent: queued events are chained through pNext; a cached event is free while its
// timestamp is -1)
class InputEvent {
public:
    virtual ~InputEvent();
    uint8_t unk08[8];
    INPUT_EVENT_TYPE eEventType;   // 10
    InputEvent* pNext;             // 18
    int iTimeCode;                 // 20
};

// src: PC_PDB_2019 (0x30 bytes)
class DeviceConnectEvent : public InputEvent {
public:
    bool bConnected;   // 28
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    // src: BSReadWriteLock::LockForWrite
    void BSReadWriteLock_LockForWrite();
    // src: BSReadWriteLock::UnlockWrite
    void BSReadWriteLock_UnlockWrite();

    uint32_t uiWriterThread;
    volatile int32_t uiLock;
};

// Holds a read-write lock for writing while in scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->BSReadWriteLock_UnlockWrite();
    }
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (layout, 0xef8 bytes)
class BSInputEventQueue {
public:
    DeviceConnectEvent* GetCachedEvent(INPUT_EVENT_TYPE aeType, DeviceConnectEvent* const aArrayHeadA,
                                       unsigned char aCacheSize);

    uint8_t unk000[0xed8];
    BSReadWriteLock InputLock;   // ed8
    InputEvent* pQueueHead;      // ee0
    InputEvent* pQueueTail;      // ee8
    unsigned int uiEventTimeCounter;
};

// Returns a free event from the cache array; when all of them are in use, takes the oldest queued event of the
// same type out of the queue and reuses it.
// src: PC_PDB_2019 0x141b2dbc0
DeviceConnectEvent* BSInputEventQueue::GetCachedEvent(INPUT_EVENT_TYPE aeType,
                                                                          DeviceConnectEvent* const aArrayHeadA,
                                                                          unsigned char aCacheSize)
{
    DeviceConnectEvent* event = aArrayHeadA;
    unsigned char i = 1;
    while (event && event->iTimeCode != -1 && i < aCacheSize)
        event = &aArrayHeadA[i++];
    if (!event || event->iTimeCode != -1) {
        BSAutoWriteLock lock(&InputLock);
        InputEvent* found = 0;
        InputEvent* previous = 0;
        InputEvent* current = pQueueHead;
        while (!found && current) {
            if (current->eEventType == aeType && current->iTimeCode != -1) {
                found = current;
            } else {
                previous = current;
                current = current->pNext;
            }
        }
        if (found) {
            if (previous)
                previous->pNext = found->pNext;
            if (found == pQueueHead)
                pQueueHead = pQueueHead->pNext;
            if (found == pQueueTail)
                pQueueTail = previous;
            found->iTimeCode = -1;
            found->pNext = 0;
            event = (DeviceConnectEvent*)found;
        }
    }
    return event;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_DeviceConnectEvent

// @f4 0x141b2dcd0  bsdevices/BSInputEvent.h:312
namespace ns_BSInputEventQueue_GetCachedEvent_KinectEvent {
class BSReadWriteLock
{
public:
    uint32_t writerThread;
    uint32_t lockCount;

    void BSReadWriteLock_LockForWrite();
    void UnlockWrite();
};

struct WriteLockScope
{
    BSReadWriteLock* lock;
};

struct InputEvent
{
    const void* const* vtable;
    uint32_t device;
    int32_t deviceID;
    uint32_t eventType;
    uint32_t unk14;
    InputEvent* next;
    uint32_t timeCode;
    uint32_t handled;
};

struct KinectEvent : InputEvent
{
    uint64_t strUserEvent_pData;
    uint64_t unk30;
    uint64_t strHeard_pData;
};

struct BSInputEventQueue
{
    uint8_t unk000[0xed8];
    BSReadWriteLock inputLock;
    InputEvent* queueHead;
    InputEvent* queueTail;

    KinectEvent* BSInputEventQueue_GetCachedEvent_KinectEvent(uint32_t eventType, KinectEvent* cache, uint8_t cacheSize);
};

KinectEvent* BSInputEventQueue::BSInputEventQueue_GetCachedEvent_KinectEvent(uint32_t aeType, KinectEvent* aArrayHeadA, uint8_t aCacheSize)
{
    KinectEvent* result = aArrayHeadA;
    uint8_t index = 1;
    while (result && result->timeCode != 0xFFFFFFFF)
    {
        if (index >= aCacheSize)
            break;
        result = &aArrayHeadA[index++];
    }
    if (result && result->timeCode == 0xFFFFFFFF)
        return result;

    WriteLockScope scope = {&inputLock};
    scope.lock->BSReadWriteLock_LockForWrite();
    InputEvent* current = queueHead;
    InputEvent* found = 0;
    InputEvent* previous = 0;
    while (!found && current)
    {
        if (current->eventType == aeType && current->timeCode != 0xFFFFFFFF)
        {
            found = current;
        }
        else
        {
            previous = current;
            current = current->next;
        }
    }
    if (found)
    {
        if (previous)
            previous->next = found->next;
        if (found == queueHead)
            queueHead = queueHead->next;
        if (found == queueTail)
            queueTail = previous;
        found->timeCode = 0xFFFFFFFF;
        found->next = 0;
        result = static_cast<KinectEvent*>(found);
    }
    if (scope.lock)
        scope.lock->UnlockWrite();
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_KinectEvent

// @f4 0x141b2ddd0  bsdevices/BSInputEvent.h:312
namespace ns_BSInputEventQueue_GetCachedEvent_MouseMoveEvent {

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x1c];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ddd0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t aeType, InputEvent* aArrayHeadA, uint8_t aCacheSize) {
    InputEvent* result = aArrayHeadA;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= aCacheSize) {
            break;
        }
        result = &aArrayHeadA[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == aeType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_MouseMoveEvent

// @f4 0x141b2ded0  bsdevices/BSInputEvent.h:312
namespace ns_BSInputEventQueue_GetCachedEvent_ThumbstickEvent {

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
}

struct AutoWriteLock {
    BSReadWriteLock* lock;
    AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct InputEvent {
    uint8_t pad00[0x10];
    uint32_t eventType;
    uint32_t pad14;
    InputEvent* next;
    int32_t state;
    uint8_t pad24[0x24];
};

struct BSInputEventQueue {
    uint8_t pad00[0xed8];
    BSReadWriteLock rwLock;
    InputEvent* head;
    InputEvent* tail;

    InputEvent* GetCachedEvent(uint32_t eventType, InputEvent* cache, uint8_t count);
};

// Finds an available cached input event or reclaims a matching entry from the active queue.
// src: PC_PDB_2019 0x141b2ded0
InputEvent* BSInputEventQueue::GetCachedEvent(uint32_t aeType, InputEvent* aArrayHeadA, uint8_t aCacheSize) {
    InputEvent* result = aArrayHeadA;
    uint8_t idx = 1;
    while (result && result->state != -1) {
        if (idx >= aCacheSize) {
            break;
        }
        result = &aArrayHeadA[idx++];
    }
    if (!result || result->state != -1) {
        AutoWriteLock guard(&rwLock);
        InputEvent* cur = head;
        InputEvent* found = 0;
        InputEvent* prev = 0;
        while (!found && cur) {
            if (cur->eventType == aeType && cur->state != -1) {
                found = cur;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found) {
            if (prev) {
                prev->next = found->next;
            }
            if (found == head) {
                head = head->next;
            }
            if (found == tail) {
                tail = prev;
            }
            found->state = -1;
            found->next = 0;
            result = found;
        }
    }
    return result;
}
}   // namespace ns_BSInputEventQueue_GetCachedEvent_ThumbstickEvent

// @f4 0x142aed700  bsdevices/BSInputEvent.cpp:15
namespace ns_init_IDEvent_DisabledEventSC {
class BSFixedString;

extern BSFixedString IDEvent_DisabledEventSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IDEvent_DisabledEventSC();
extern int atexit_atonexit(void (*cleanup)());

void init_IDEvent_DisabledEventSC()
{
    BSFixedString_ctor_char(&IDEvent_DisabledEventSC, "DISABLED");
    atexit_atonexit(atexit_IDEvent_DisabledEventSC);
}
}   // namespace ns_init_IDEvent_DisabledEventSC

// @f4 0x142aed730  bsdevices/BSInputEvent.cpp:14
namespace ns_init_IDEvent_UnmappedEventSC {
class BSFixedString;

extern BSFixedString IDEvent_UnmappedEventSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IDEvent_UnmappedEventSC();

// src: The initializer's string literal supplies the name.
void InitializeUnmappedFixedString()
{
    BSFixedString_ctor_char(&IDEvent_UnmappedEventSC, "Unmapped");
    atexit_atonexit(atexit_IDEvent_UnmappedEventSC);
}
}   // namespace ns_init_IDEvent_UnmappedEventSC

// @f4 0x142bfd9f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IDEvent_DisabledEventSC;
void BSFixedString_dtor(void *object);

void atexit_IDEvent_DisabledEventSC() { BSFixedString_dtor(&IDEvent_DisabledEventSC); }

// @f4 0x142bfda00
namespace ns_atexit_IDEvent_UnmappedEventSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IDEvent_UnmappedEventSC;
void BSFixedString_dtor(void *object);

void atexit_IDEvent_UnmappedEventSC() { BSFixedString_dtor(&IDEvent_UnmappedEventSC); }
}   // namespace ns_atexit_IDEvent_UnmappedEventSC
