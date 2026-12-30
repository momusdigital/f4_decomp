// Functions of game/interface/hud/SendHUDMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/HUDPerkVaultBoyData.h"
#include "enums/BSContainer.h"
#include "enums/HUDDataClass.h"

// @f4 0x140ae1ff0  game/interface/hud/SendHUDMessage.cpp:210
namespace ns_SendHUDMessage_PushHudMode {
// src: reasoned name. The global the request goes to.
struct HandleQueueGlobal;
extern HandleQueueGlobal HUDCRC32_HDT_SET_MODE;  // the queue

// src: reasoned name. A 64-bit handle.
struct HUDModeType {
    uint64_t ModeString;  // 00
};

const HUDModeType* HUDMode_QInvalid();  // the empty handle
void GenerateHUDMessage_SendHUDMessage(HandleQueueGlobal* queue, bool add, HUDModeType* handle);  // queues the request

// src: reasoned name (one instance of a template). Queues an add request for the handle unless it is empty.
void SendHUDMessage_PushHudMode(HUDModeType* arHUDMode)
{
    if (arHUDMode->ModeString != HUDMode_QInvalid()->ModeString) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, true, arHUDMode);
    }
}
}   // namespace ns_SendHUDMessage_PushHudMode

// @f4 0x140ae2030  game/interface/hud/SendHUDMessage.cpp:217
namespace ns_SendHUDMessage_PopHudMode {
// src: reasoned name. The global the request goes to.
struct HandleQueueGlobal;
extern HandleQueueGlobal HUDCRC32_HDT_SET_MODE;  // the queue

// src: reasoned name. A 64-bit handle.
struct HUDModeType {
    uint64_t ModeString;  // 00
};

const HUDModeType* HUDMode_QInvalid();  // the empty handle
void GenerateHUDMessage_SendHUDMessage(HandleQueueGlobal* queue, bool add, HUDModeType* handle);  // queues the request

// src: reasoned name (one instance of a template). Queues a remove request for the handle unless it is empty.
void SendHUDMessage_PopHudMode(HUDModeType* arHUDMode)
{
    if (arHUDMode->ModeString != HUDMode_QInvalid()->ModeString) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, false, arHUDMode);
    }
}
}   // namespace ns_SendHUDMessage_PopHudMode

// @f4 0x140ae2070  game/interface/hud/SendHUDMessage.cpp:235
namespace ns_SendHUDMessage_SetHUDMode {
extern "C" void* HUDMode_QInvalid();
extern "C" void GenerateHUDMessage_SendHUDMessage(void* a, uint8_t b, void* c);
extern "C" char HUDCRC32_HDT_SET_MODE;

extern "C" void SendHUDMessage_SetHUDMode(void* arHUDMode, bool aPush)
{
    void* p = HUDMode_QInvalid();
    void* v = *reinterpret_cast<void**>(p);
    if (*reinterpret_cast<void**>(arHUDMode) != v) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, aPush, arHUDMode);
    }
}
}   // namespace ns_SendHUDMessage_SetHUDMode

// @f4 0x140ae20c0  game/interface/hud/SendHUDMessage.cpp:387
namespace ns_SendHUDMessage_OnPlayerReloaded {
class PlayerWeaponReloadEvent
{
public:
    PlayerWeaponReloadEvent(bool abStarted, bool abSuccess) throw() : bStarted(abStarted), bSuccess(abSuccess) {}

    bool bStarted;
    bool bSuccess;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

class BSTGlobalEvent
{
public:
    template <class Event>
    class EventSource
    {
    public:
        EventSource(void* owner) throw();
        static void* operator new(size_t, void* p) throw() { return p; }

        char pad[0x10];
        BSTEventSource<Event> source;       // 0x10
    };
};

typedef BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> ReloadSource;

extern ReloadSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

namespace SendHUDMessage
{
    void OnPlayerReloaded();
}

// src: PC_PDB_2019 0x140ae20c0
void SendHUDMessage::OnPlayerReloaded()
{
    PlayerWeaponReloadEvent kEvent(true, true);
    ReloadSource* reg = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
    if (!reg)
    {
        reg = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent) ReloadSource(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = reg;
    }
    reg->source.Notify(kEvent);
}
}   // namespace ns_SendHUDMessage_OnPlayerReloaded

// @f4 0x140ae2110  game/interface/hud/SendHUDMessage.cpp:392
namespace ns_SendHUDMessage_OnPlayerSetWeaponState {
extern "C" void* pPlayer_2;
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent;
extern "C" void* BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(void* a, void* b);
extern "C" void BSTEventSource_PlayerSetWeaponStateEvent_Notify(void* a, void* b);

struct Cls {
    uint8_t unk00[0x134];
    uint32_t f134;
};

extern "C" void SendHUDMessage_OnPlayerSetWeaponState()
{
    Cls* p = static_cast<Cls*>(pPlayer_2);
    uint32_t v = (p->f134 >> 1) & 7;
    void* q = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
    struct {
        uint32_t value;
        uint8_t flag;
    } local;
    local.flag = 1;
    local.value = v;
    if (q == nullptr) {
        q = BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent, (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = q;
    }
    BSTEventSource_PlayerSetWeaponStateEvent_Notify((uint8_t*)q + 0x10, &local);
}
}   // namespace ns_SendHUDMessage_OnPlayerSetWeaponState

// @f4 0x140ae2180  game/interface/hud/SendHUDMessage.cpp:198
namespace ns_SendHUDMessage_AutoVanityMode {
extern uint8_t HUDCRC32_HDT_SET_MODE[];

void** HUDMode_QAutoVanity(); // current
void** HUDMode_QInvalid(); // previous
void   GenerateHUDMessage_SendHUDMessage(void* manager, bool flag, void** current);

// Notifies the manager when the current value changed.
void SendHUDMessage_AutoVanityMode(bool abStart)
{
    void** current = HUDMode_QAutoVanity();
    if (*current != *HUDMode_QInvalid())
    {
        GenerateHUDMessage_SendHUDMessage(HUDCRC32_HDT_SET_MODE, abStart, current);
    }
}
}   // namespace ns_SendHUDMessage_AutoVanityMode

// @f4 0x140ae21d0  game/interface/hud/SendHUDMessage.cpp:306
namespace ns_SendHUDMessage_SendFlashMeterMessage {
// src: reasoned name. The global the request goes to.
struct RequestQueueGlobal;
extern RequestQueueGlobal HUDCRC32_HDT_FLASH_METER;  // the queue

// src: reasoned name. An object with a 32-bit id at +0x14.
struct ActorValueInfo {
    char unk00[0x14];
    uint32_t iFormID;  // 14
};

void GenerateHUDMessage_uint(RequestQueueGlobal* queue, bool add, void* extra, uint32_t id);  // queues the request

// src: reasoned name (a forwarder). Queues an add request for the holder's id.
void SendHUDMessage_SendFlashMeterMessage(const ActorValueInfo& arActorValue)
{
    GenerateHUDMessage_uint(&HUDCRC32_HDT_FLASH_METER, true, 0, arActorValue.iFormID);
}
}   // namespace ns_SendHUDMessage_SendFlashMeterMessage

// @f4 0x140ae21f0  game/interface/hud/SendHUDMessage.cpp:335
namespace ns_SendHUDMessage_DisplayQuestStarted {

class TESQuest;
class HUDNotificationEvent;
class BSTGlobalEventEventSourceHUDNotificationEvent;
class BSTEventSourceHUDNotificationEvent;

extern "C" HUDNotificationEvent* HUDNotificationEvent_ctor_BSFixedString_TESQuest(HUDNotificationEvent* event, const BSFixedString& name, TESQuest& quest);
extern "C" BSTGlobalEventEventSourceHUDNotificationEvent* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(BSTGlobalEventEventSourceHUDNotificationEvent* source, void* owner);
extern "C" void BSTEventSource_HUDNotificationEvent_Notify(BSTEventSourceHUDNotificationEvent* source, const HUDNotificationEvent* event);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSFixedStringCS_dtor(BSFixedStringCS* str);

extern BSFixedString HUDCRC32_HDT_QUEST_ADDED;
extern BSTGlobalEventEventSourceHUDNotificationEvent BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEventEventSourceHUDNotificationEvent* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;

class HUDNotificationEvent
{
public:
    BSFixedString name;
    BSFixedStringCS text;
    uint8_t pad18[0x2C];
    bool valid;
};

class TESQuest
{
public:
    static void DisplayQuestStarted(TESQuest& arQuest);
};

// src: PC_PDB_2019 0x140ae21f0
void TESQuest::DisplayQuestStarted(TESQuest& arQuest)
{
    HUDNotificationEvent event;
    HUDNotificationEvent* result = HUDNotificationEvent_ctor_BSFixedString_TESQuest(&event, HUDCRC32_HDT_QUEST_ADDED, arQuest);
    if (!result->valid) {
        BSTGlobalEventEventSourceHUDNotificationEvent* source = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (!source) {
            source = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = source;
        }
        BSTEventSource_HUDNotificationEvent_Notify(reinterpret_cast<BSTEventSourceHUDNotificationEvent*>(reinterpret_cast<uint8_t*>(source) + 0x10), result);
    }
    *(reinterpret_cast<uint8_t*>(&event) + 0x38) = 0;
    BSFixedStringCS_dtor(reinterpret_cast<BSFixedStringCS*>(reinterpret_cast<uint8_t*>(&event) + 8));
    BSFixedString_dtor(&event.name);
}
}   // namespace ns_SendHUDMessage_DisplayQuestStarted

// @f4 0x140ae2270  game/interface/hud/SendHUDMessage.cpp:343
namespace ns_SendHUDMessage_DisplayQuestFailed {
extern "C" void* HUDCRC32_HDT_QUEST_FAILED;
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent;
extern "C" void* HUDNotificationEvent_ctor_BSFixedString_TESQuest(void* self, void* a, void* b);
extern "C" void* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* self, void* a);
extern "C" void BSTEventSource_HUDNotificationEvent_Notify(void* self, void* a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void SendHUDMessage_DisplayQuestFailed(void* arQuest)
{
    uint8_t buf[0x38];
    void* r = HUDNotificationEvent_ctor_BSFixedString_TESQuest(buf, &HUDCRC32_HDT_QUEST_FAILED, arQuest);
    if (*(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (p == nullptr) {
            p = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = p;
        }
        BSTEventSource_HUDNotificationEvent_Notify(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace ns_SendHUDMessage_DisplayQuestFailed

// @f4 0x140ae22f0  game/interface/hud/SendHUDMessage.cpp:352
namespace ns_SendHUDMessage_DisplayQuestComplete {
// The event record built on the stack by the constructor below (0x40 bytes).
// src: reasoned name
struct TempEvent {
    void* m_name;       // +0x00  interned string
    void* m_owner;      // +0x08  reference-counted string
    void* m_arg;        // +0x10
    void* m_field18;    // +0x18
    void* m_field20;    // +0x20
    uint32_t m_data[4]; // +0x28
    uint8_t m_enabled;  // +0x38
    uint8_t m_pad39[3];
    uint8_t m_ready;    // +0x3c
};

// Builds the event record at `self` and returns it.  src: reasoned name
extern "C" void* HUDNotificationEvent_ctor_TESQuest_XPChangeData(void* self, void* a, const void* b);

// Lazily builds the global event source.  src: reasoned name
extern "C" void* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* storage, void* manager);

// Adds the event to the source's pending list.  src: reasoned name
extern "C" void BSTEventSource_HUDNotificationEvent_Notify(void* list, void* event);

// Destroys a reference-counted string.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void* string);

// Destroys an interned string.  src: reasoned name
extern "C" void BSFixedString_dtor(void* string);

// Cached global event source.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
// Static storage of the global event source.  src: reasoned name
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent[];
// The engine's event manager.  src: reasoned name
extern "C" char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// Builds the event record and queues it on the global source unless the record
// says it is not ready.  src: reasoned name
void QueueEvent(void* arQuest, const void* arXPChangeData)
{
    TempEvent event;
    TempEvent* ev = (TempEvent*)HUDNotificationEvent_ctor_TESQuest_XPChangeData(&event, arQuest, arXPChangeData);

    if (!ev->m_ready) {
        void* source = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (source == NULL) {
            source = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = source;
        }
        BSTEventSource_HUDNotificationEvent_Notify((char*)source + 0x10, ev);
    }

    event.m_enabled = 0;
    BSFixedStringCS_dtor(&event.m_owner);
    BSFixedString_dtor(&event);
}
}   // namespace ns_SendHUDMessage_DisplayQuestComplete

// @f4 0x140ae2370  game/interface/hud/SendHUDMessage.cpp:360
extern "C" void* HUDCRC32_HDT_OBJECTIVE_ADDED;
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent;
extern "C" void* HUDNotificationEvent_ctor_BGSQuestObjective(void* self, void* a, void* b);
extern "C" void* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* self, void* a);
extern "C" void BSTEventSource_HUDNotificationEvent_Notify(void* self, void* a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void SendHUDMessage_DisplayObjectiveStarted(void* a)
{
    uint8_t buf[0x38];
    void* r = HUDNotificationEvent_ctor_BGSQuestObjective(buf, &HUDCRC32_HDT_OBJECTIVE_ADDED, a);
    if (*(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (p == nullptr) {
            p = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = p;
        }
        BSTEventSource_HUDNotificationEvent_Notify(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}

// @f4 0x140ae23f0  game/interface/hud/SendHUDMessage.cpp:367
namespace ns_SendHUDMessage_DisplayObjectiveFailed {
extern "C" void* HUDCRC32_HDT_OBJECTIVE_FAILED;
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent;
extern "C" void* HUDNotificationEvent_ctor_BGSQuestObjective(void* self, void* a, void* b);
extern "C" void* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* self, void* a);
extern "C" void BSTEventSource_HUDNotificationEvent_Notify(void* self, void* a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void SendHUDMessage_DisplayObjectiveFailed(void* arObjective)
{
    uint8_t buf[0x38];
    void* r = HUDNotificationEvent_ctor_BGSQuestObjective(buf, &HUDCRC32_HDT_OBJECTIVE_FAILED, arObjective);
    if (*(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (p == nullptr) {
            p = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = p;
        }
        BSTEventSource_HUDNotificationEvent_Notify(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace ns_SendHUDMessage_DisplayObjectiveFailed

// @f4 0x140ae2470  game/interface/hud/SendHUDMessage.cpp:374
namespace ns_SendHUDMessage_DisplayObjectiveComplete {
// The event record built on the stack by the constructor below (0x40 bytes).
// src: reasoned name
struct TempEvent {
    void* m_name;       // +0x00  interned string
    void* m_owner;      // +0x08  reference-counted string
    void* m_arg;        // +0x10
    void* m_field18;    // +0x18
    void* m_field20;    // +0x20
    uint32_t m_data[4]; // +0x28
    uint8_t m_enabled;  // +0x38
    uint8_t m_pad39[3];
    uint8_t m_ready;    // +0x3c
};

// The global event source that receives built events.  src: reasoned name
struct EventSource {
    uint8_t m_pad00[0x10];      // +0x00
    void* m_pPendingList;       // +0x10
};

// Builds the event record at `self` and returns it.  src: reasoned name
extern "C" void* HUDNotificationEvent_ctor_BGSQuestObjective(void* self, const void* a, void* b);

// Lazily builds the global event source.  src: reasoned name
extern "C" EventSource* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* storage, void* manager);

// Adds the event to the source's pending list.  src: reasoned name
extern "C" void BSTEventSource_HUDNotificationEvent_Notify(void* list, void* event);

// Destroys a reference-counted string.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void* string);

// Destroys an interned string.  src: reasoned name
extern "C" void BSFixedString_dtor(void* string);

// Cached global event source.  src: reasoned name
extern "C" EventSource* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
// Static storage of the global event source.  src: reasoned name
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent[];
// The engine's event manager.  src: reasoned name
extern "C" char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
// Name of the event this helper queues.  src: reasoned name
extern "C" char HUDCRC32_HDT_OBJECTIVE_COMPLETED[];

// Builds the event record and queues it on the global source unless the record
// says it is not ready.  src: reasoned name
void SendHUDMessage_DisplayObjectiveComplete(void* arObjective)
{
    TempEvent event;
    TempEvent* ev = (TempEvent*)HUDNotificationEvent_ctor_BGSQuestObjective(&event, HUDCRC32_HDT_OBJECTIVE_COMPLETED, arObjective);

    if (!ev->m_ready) {
        EventSource* source = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (source == NULL) {
            source = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = source;
        }
        BSTEventSource_HUDNotificationEvent_Notify(&source->m_pPendingList, ev);
    }

    event.m_enabled = 0;
    BSFixedStringCS_dtor(&event.m_owner);
    BSFixedString_dtor(&event);
}
}   // namespace ns_SendHUDMessage_DisplayObjectiveComplete

// @f4 0x140ae24f0  game/interface/hud/SendHUDMessage.cpp:382
namespace ns_SendHUDMessage_ShowDiscoveryNotification {
extern "C" void* HUDNotificationEvent_ctor_MapMarkerData(void* out, void* a2, void* a3);
extern "C" void* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* self, void* a2);
extern "C" void BSTEventSource_HUDNotificationEvent_Notify(void* self, void* a2);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent;

extern "C" void SendHUDMessage_ShowDiscoveryNotification(void* arMarkerData, void* arXPChangeData)
{
    uint8_t buf[0x40];
    void* result = HUDNotificationEvent_ctor_MapMarkerData(buf, arMarkerData, arXPChangeData);
    if (*(reinterpret_cast<uint8_t*>(result) + 0x3C) == 0) {
        void* global = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (global == nullptr) {
            global = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = global;
        }
        BSTEventSource_HUDNotificationEvent_Notify(reinterpret_cast<uint8_t*>(global) + 0x10, result);
    }
    buf[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace ns_SendHUDMessage_ShowDiscoveryNotification

// @f4 0x140ae2570  game/interface/hud/SendHUDMessage.cpp:280
namespace ns_SendHUDMessage_SetInsideMemoryHUDMode {
struct HUDMode;
HUDMode* HUDMode_QInsideMemory();
HUDMode* HUDMode_QInvalid();
void GenerateHUDMessage_SendHUDMessage(void* aGlobal, bool aInsideMemory, HUDMode* aMode);

extern unsigned char HUDCRC32_HDT_SET_MODE;

struct HUDFlags {
    bool insideMemory : 1;
};
struct HUDState {
    char unk000[0xdfc];
    HUDFlags flags;
    void SetInsideMemory(bool a) { flags.insideMemory = a; }
};
extern HUDState* pPlayer_2;

namespace SendHUDMessage {
// src: PC_PDB_2019 0x140ae2570
void SetInsideMemoryHUDMode(bool aInsideMemory)
{
    pPlayer_2->SetInsideMemory(aInsideMemory);
    HUDMode* mode = HUDMode_QInsideMemory();
    HUDMode* invalid = HUDMode_QInvalid();
    if (*reinterpret_cast<void* const*>(mode) != *reinterpret_cast<void* const*>(invalid)) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, aInsideMemory, mode);
    }
}
}
}   // namespace ns_SendHUDMessage_SetInsideMemoryHUDMode

// @f4 0x140ae25d0  game/interface/hud/SendHUDMessage.cpp:288
namespace ns_SendHUDMessage_SetCharGenHUDMode {
extern "C" void* nsHUDModes_GetCharGenHUDMode(int index);
extern "C" void* HUDMode_QInvalid();
extern "C" void GenerateHUDMessage_SendHUDMessage(void* a, bool b, void* c);
extern "C" void* pPlayer_2;
extern "C" uint8_t HUDCRC32_HDT_SET_MODE;

extern "C" void SendHUDMessage_SetCharGenHUDMode(unsigned int aCharGenMode)
{
    uint8_t* base = static_cast<uint8_t*>(pPlayer_2);
    *reinterpret_cast<int*>(base + 0xdf8) = aCharGenMode;

    void* p1 = nsHUDModes_GetCharGenHUDMode(1);
    void* q1 = HUDMode_QInvalid();
    if (*reinterpret_cast<void**>(p1) != *reinterpret_cast<void**>(q1)) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, aCharGenMode == 1, p1);
    }

    void* p2 = nsHUDModes_GetCharGenHUDMode(2);
    void* q2 = HUDMode_QInvalid();
    if (*reinterpret_cast<void**>(p2) != *reinterpret_cast<void**>(q2)) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, aCharGenMode == 2, p2);
    }

    void* p3 = nsHUDModes_GetCharGenHUDMode(3);
    void* q3 = HUDMode_QInvalid();
    if (*reinterpret_cast<void**>(p3) != *reinterpret_cast<void**>(q3)) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, aCharGenMode == 3, p3);
    }
}
}   // namespace ns_SendHUDMessage_SetCharGenHUDMode

// @f4 0x140ae2690  game/interface/hud/SendHUDMessage.cpp:273
extern "C" void* HUDMode_QPowerArmor();
extern "C" void* HUDMode_QInvalid();
extern "C" void GenerateHUDMessage_SendHUDMessage(void* a, uint8_t b, void* c);
extern "C" void* HUDCRC32_HDT_SET_MODE;

extern "C" void SendHUDMessage_SetPowerArmorMode(uint8_t flag)
{
    void* rbx = HUDMode_QPowerArmor();
    void* rax = HUDMode_QInvalid();
    void* rdx = *reinterpret_cast<void**>(rax);
    if (*reinterpret_cast<void**>(rbx) != rdx) {
        GenerateHUDMessage_SendHUDMessage(&HUDCRC32_HDT_SET_MODE, flag, rbx);
    }
}

// @f4 0x140ae26e0  game/interface/hud/SendHUDMessage.cpp:203
namespace ns_SendHUDMessage_ClearMessages {
struct OwnerData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ManagedObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FlagState {
    bool flag;
};

extern ManagedObject* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
extern OwnerData* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent;

ManagedObject* BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(const void* context, const void* data);
void BSTEventSource_ClearHUDMessagesEvent_Notify(const void* object, bool* flag);

void SendHUDMessage_ClearMessages()
{
    FlagState state = {};

    ManagedObject* object = BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
    if (!object)
    {
        object = BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = object;
    }

    BSTEventSource_ClearHUDMessagesEvent_Notify(&object->unk10, &state.flag);
}
}   // namespace ns_SendHUDMessage_ClearMessages

// @f4 0x140ae2730  game/interface/hud/SendHUDMessage.cpp:191
namespace ns_SendHUDMessage_UpdateHUDOpacity {
extern unsigned char HUDCRC32_HDT_UPDATE_HUD_OPACITY[];
void GenerateHUDMessage_uint(void*, int, int, int);

void SendHUDMessage_UpdateHUDOpacity()
{
    GenerateHUDMessage_uint(HUDCRC32_HDT_UPDATE_HUD_OPACITY, 0, 0, 0);
}
}   // namespace ns_SendHUDMessage_UpdateHUDOpacity

// @f4 0x140ae2750  game/interface/hud/SendHUDMessage.cpp:266
namespace ns_HUDMenuUtils_InitializeMarkerDistances {
extern int iMapMarkerFadeStartDistance_uValue_str;
extern int iMapMarkerFullAlphaDistance_uValue_str;
extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float HUDMarkerData_fMarkerFullAlphaDistanceSqr;

void HUDMenuUtils_InitializeMarkerDistances()
{
    int a = iMapMarkerFadeStartDistance_uValue_str;
    a = a * a;
    HUDMarkerData_fMarkerRevealDistSqr = (float)a;
    int b = iMapMarkerFullAlphaDistance_uValue_str;
    b = b * b;
    HUDMarkerData_fMarkerFullAlphaDistanceSqr = (float)b;
}
}   // namespace ns_HUDMenuUtils_InitializeMarkerDistances

// @f4 0x140ae2790  game/interface/hud/SendHUDMessage.cpp:246
namespace ns_HUDMenuUtils_CacheWorldToScreenMatrix {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

extern BSSpinLock HUDMenuUtils_slHUDCameraLock;
extern char HUDMenuUtils_CameraWorldToCam[0x40];
extern uint8_t HUDMenuUtils_bHaveCameraData;
extern uint32_t HUDMenuUtils_CameraPort;
extern uint32_t HUDMenuUtils_CameraPort_m_right;
extern uint32_t HUDMenuUtils_CameraPort_m_top;
extern uint32_t HUDMenuUtils_CameraPort_m_bottom;

struct NiCamera {
    uint64_t m_o00, m_o08, m_o10, m_o18, m_o20, m_o28, m_o30, m_o38;
    uint64_t m_o40, m_o48, m_o50, m_o58, m_o60, m_o68, m_o70, m_o78;
    uint64_t m_o80, m_o88, m_o90, m_o98, m_oa0, m_oa8, m_ob0, m_ob8;
    uint64_t m_oc0, m_oc8, m_od0, m_od8, m_oe0, m_oe8, m_of0, m_of8;
    uint64_t m_o100, m_o108, m_o110, m_o118;
    char m_o120[0x40];
    uint64_t m_o160, m_o168, m_o170, m_o178;
    uint32_t m_fMaxFarNearRatio;
    uint32_t m_kPort_m_left;
    uint32_t m_kPort_m_right;
    uint32_t m_kPort_m_top;
    uint32_t m_kPort_m_bottom;
};

void HUDMenuUtils_CacheWorldToScreenMatrix(NiCamera* apCamera) {
    if (!apCamera) {
        return;
    }
    HUDMenuUtils_slHUDCameraLock.Lock(0);
    memcpy_s(HUDMenuUtils_CameraWorldToCam, 0x40, apCamera->m_o120, 0x40);
    HUDMenuUtils_CameraPort = apCamera->m_kPort_m_left;
    HUDMenuUtils_CameraPort_m_right = apCamera->m_kPort_m_right;
    HUDMenuUtils_CameraPort_m_top = apCamera->m_kPort_m_top;
    HUDMenuUtils_CameraPort_m_bottom = apCamera->m_kPort_m_bottom;
    HUDMenuUtils_bHaveCameraData = 1;
    HUDMenuUtils_slHUDCameraLock.Unlock();
}
}   // namespace ns_HUDMenuUtils_CacheWorldToScreenMatrix

// @f4 0x140ae2840  game/interface/hud/SendHUDMessage.cpp:257
namespace ns_HUDMenuUtils_WorldPtToScreenPt3 {
extern uint8_t HUDMenuUtils_bHaveCameraData;
extern BSSpinLock HUDMenuUtils_slHUDCameraLock;
extern uint8_t HUDMenuUtils_CameraWorldToCam;
extern uint8_t HUDMenuUtils_CameraPort;
extern float real_3727c5ac;

void NiCamera_WorldPtToScreenPt3_NiRect(void* arg1, void* arg2, void* arg3, float* arg4, float* arg5, float* arg6, float arg7);

void HUDMenuUtils_WorldPtToScreenPt3(void* arWorldPt, float* arScreenPt)
{
    if (HUDMenuUtils_bHaveCameraData)
    {
        HUDMenuUtils_slHUDCameraLock.Lock(nullptr);
        NiCamera_WorldPtToScreenPt3_NiRect(&HUDMenuUtils_CameraWorldToCam, &HUDMenuUtils_CameraPort, arWorldPt, arScreenPt, arScreenPt + 1, arScreenPt + 2, real_3727c5ac);
        HUDMenuUtils_slHUDCameraLock.Unlock();
    }
}
}   // namespace ns_HUDMenuUtils_WorldPtToScreenPt3

// @f4 0x140ae2900  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool SendHUDMessage_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140ae2950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SendHUDMessage_lambda_4b841932_operator_call {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSModelDB;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char SendHUDMessage_lambda_4b841932_operator_call(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace ns_SendHUDMessage_lambda_4b841932_operator_call

// @f4 0x140ae29a0  game/interface/hud/SendHUDMessage.cpp:474
namespace ns_nsHUDNotifications_IsQuestNotification {
struct BSFixedString {
    const char* pData;
};

extern BSFixedString HUDCRC32_HDT_QUEST_ADDED;
extern BSFixedString HUDCRC32_HDT_QUEST_COMPLETED;
extern BSFixedString HUDCRC32_HDT_QUEST_FAILED;

bool nsHUDNotifications_IsQuestNotification(const BSFixedString& arType)
{
    const char* text = arType.pData;
    return text == HUDCRC32_HDT_QUEST_ADDED.pData ||
           text == HUDCRC32_HDT_QUEST_COMPLETED.pData ||
           text == HUDCRC32_HDT_QUEST_FAILED.pData;
}
}   // namespace ns_nsHUDNotifications_IsQuestNotification

// @f4 0x140ae29d0  game/interface/hud/SendHUDMessage.cpp:480
namespace ns_nsHUDNotifications_IsObjectiveNotification {
extern void* HUDCRC32_HDT_OBJECTIVE_ADDED;  // a wanted kind
extern void* HUDCRC32_HDT_OBJECTIVE_COMPLETED;  // a wanted kind
extern void* HUDCRC32_HDT_OBJECTIVE_FAILED;  // a wanted kind

// src: reasoned name. Whether the held kind is one of the three wanted kinds.
bool nsHUDNotifications_IsObjectiveNotification(void* const* arType)
{
    void* value = *arType;
    if (value == HUDCRC32_HDT_OBJECTIVE_ADDED || value == HUDCRC32_HDT_OBJECTIVE_COMPLETED || value == HUDCRC32_HDT_OBJECTIVE_FAILED) {
        return true;
    }
    return false;
}
}   // namespace ns_nsHUDNotifications_IsObjectiveNotification

// @f4 0x140ae2a00  game/interface/hud/SendHUDMessage.cpp:487
namespace ns_nsHUDNotifications_IsLocationDiscoveredNotification {
extern void *HUDCRC32_HDT_LOCATION_DISCOVERED;

bool nsHUDNotifications_IsLocationDiscoveredNotification(const void *arType) {
  return *reinterpret_cast<void *const *>(arType) == HUDCRC32_HDT_LOCATION_DISCOVERED;
}
}   // namespace ns_nsHUDNotifications_IsLocationDiscoveredNotification

// @f4 0x140ae2a20  game/interface/hud/SendHUDMessage.cpp:163
namespace ns_SendHUDMessage_RefreshMeters {
extern unsigned char HUDCRC32_HDT_REFRESH_METERS[];
void GenerateHUDMessage_uint(void*, int, int, int);

void SendHUDMessage_RefreshMeters()
{
    GenerateHUDMessage_uint(HUDCRC32_HDT_REFRESH_METERS, 0, 0, 0);
}
}   // namespace ns_SendHUDMessage_RefreshMeters

// @f4 0x140ae2a40  game/interface/hud/SendHUDMessage.cpp:185
extern unsigned char HUDCRC32_HDT_SHOW_HIT_MARKER[];
void GenerateHUDMessage_uint(void*, int, int, int);

void SendHUDMessage_ShowHitIndicator()
{
    GenerateHUDMessage_uint(HUDCRC32_HDT_SHOW_HIT_MARKER, 0, 0, 0);
}

// @f4 0x140ae2a60  game/interface/hud/SendHUDMessage.cpp:314
namespace ns_SendHUDMessage_SetForceShowMeter {
extern unsigned char HUDCRC32_HDT_SET_FORCE_SHOW_METER[];
void GenerateHUDMessage_uint(void*, void*, int, int);

void SendHUDMessage_SetForceShowMeter(int aeMeter, void* abShow)
{
    GenerateHUDMessage_uint(HUDCRC32_HDT_SET_FORCE_SHOW_METER, abShow, 0, aeMeter);
}
}   // namespace ns_SendHUDMessage_SetForceShowMeter

// @f4 0x140ae2a80  game/interface/hud/SendHUDMessage.cpp:404
namespace ns_SendHUDMessage_ShowStealthMeter {
extern char HUDCRC32_HDT_SHOW_STEALTH_METER[];
void GenerateHUDMessage_float(void*, unsigned int, unsigned __int64, float);

void SendHUDMessage_ShowStealthMeter(unsigned __int64 apText, float afPercent, bool abWarning)
{
	GenerateHUDMessage_float(HUDCRC32_HDT_SHOW_STEALTH_METER, (unsigned char)abWarning, apText, afPercent);
}
}   // namespace ns_SendHUDMessage_ShowStealthMeter

// @f4 0x140ae2aa0  game/interface/hud/SendHUDMessage.cpp:409
namespace ns_SendHUDMessage_HideStealthMeter {
extern unsigned char HUDCRC32_HDT_HIDE_STEALTH_METER[];
void GenerateHUDMessage_uint(void*, int, int, int);

void SendHUDMessage_HideStealthMeter()
{
    GenerateHUDMessage_uint(HUDCRC32_HDT_HIDE_STEALTH_METER, 0, 0, 0);
}
}   // namespace ns_SendHUDMessage_HideStealthMeter

// @f4 0x140ae2ac0  game/interface/hud/SendHUDMessage.cpp:414
namespace ns_SendHUDMessage_ShowLocationName {
class MessageQueue;

extern MessageQueue HUDCRC32_HDT_SHOW_LOCATION;  // the queue

void GenerateHUDMessage_uint(MessageQueue* queue, bool flag, const char* text, void* extra);  // posts one message

// src: reasoned name. Posts a non-empty text to the queue.
void SendHUDMessage_ShowLocationName(const char* apLocationName)
{
    if (apLocationName && *apLocationName) {
        GenerateHUDMessage_uint(&HUDCRC32_HDT_SHOW_LOCATION, true, apLocationName, 0);
    }
}
}   // namespace ns_SendHUDMessage_ShowLocationName

// @f4 0x140ae2af0  game/interface/hud/SendHUDMessage.cpp:467
namespace ns_SendHUDMessage_ShowRadioMessage {
extern "C" void* ShowHUDMessageEvent_ctor_char(void* self, void* a, uint32_t b, uint8_t c, uint8_t d, uint8_t e);
extern "C" void* BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(void* self, void* a);
extern "C" void BSTEventSource_ShowHUDMessageEvent_Notify(void* self, void* a);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent;

extern "C" void SendHUDMessage_ShowRadioMessage(void* apMessage)
{
    uint8_t buf[0x20];
    void* rbx = ShowHUDMessageEvent_ctor_char(buf, apMessage, 0, 1, 0, 1);
    void* rax = BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
    if (rax == nullptr) {
        rax = BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent, reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = rax;
    }
    BSTEventSource_ShowHUDMessageEvent_Notify(reinterpret_cast<uint8_t*>(rax) + 0x10, rbx);
    BSFixedString_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace ns_SendHUDMessage_ShowRadioMessage

// @f4 0x140ae2b70  game/interface/hud/SendHUDMessage.cpp:425
namespace ns_SendHUDMessage_ShowPerkVaultBoyOnHUD {
struct BGSSoundDescriptorForm {
    void* pData;
};

class BGSSoundDescriptorForm;
struct HUDPerkVaultBoyData {
    BGSSoundDescriptorForm swfName;
    void* soundForm;
    uint8_t pad28;
    uint8_t pad28_hi;
    uint8_t pad2A;
};

extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];

extern "C" void BSFixedString_ctor(void* str);
extern "C" void BSFixedString_dtor(void* str);
extern "C" void* BSFixedString_operator_assign(void* str, const void* other);
extern "C" void* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void* owner, void* arg);
extern "C" void BSTEventSource_HUDPerkVaultBoyData_Notify(void* source, const void* data);

struct BSFixedString {
    // src: PC_PDB_2019 0x140ae2b70
    static void ShowPerkVaultBoyOnHUD(const BGSSoundDescriptorForm& arPerkVaultBoySwfName, const BGSSoundDescriptorForm* apSoundForm);
};

void BSFixedString::ShowPerkVaultBoyOnHUD(const BGSSoundDescriptorForm& arPerkVaultBoySwfName, const BGSSoundDescriptorForm* apSoundForm)
{
    HUDPerkVaultBoyData perkVBData;
    BSFixedString_ctor(&perkVBData.swfName);
    perkVBData.soundForm = nullptr;
    perkVBData.pad28 = 0x0; perkVBData.pad28_hi = 0x0;
    perkVBData.pad2A = 0;
    BSFixedString_operator_assign(&perkVBData.swfName, &arPerkVaultBoySwfName);
    void* source = BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
    perkVBData.soundForm = (void*)apSoundForm;
    if (source == nullptr) {
        source = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = source;
    }
    BSTEventSource_HUDPerkVaultBoyData_Notify((uint8_t*)source + 0x10, &perkVBData);
    BSFixedString_dtor(&perkVBData.swfName);
}
}   // namespace ns_SendHUDMessage_ShowPerkVaultBoyOnHUD

// @f4 0x140ae2cf0  game/interface/hud/SendHUDMessage.cpp:451
namespace ns_SendHUDMessage_ShowFatigueWarningOnHUD {
// The lazily created singleton.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;

// The creation context.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// The creation lock.  src: reasoned name
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent;

// Creates the singleton.  src: reasoned name
extern "C" void* BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(void* a1, void* a2);

// Applies the value.  src: reasoned name
extern "C" void BSTEventSource_DisplayFatigueWarningEvent_Notify(void* a1, void* a2);

// Applies the value to the singleton.
// src: reasoned name
struct Flags
{
    unsigned char a;
    unsigned char b;
};

void SendHUDMessage_ShowFatigueWarningOnHUD()
{
    void* p = BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;
    Flags f;
    f.a = 1;
    f.b = 1;
    if (p == NULL)
    {
        p = BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = p;
    }
    BSTEventSource_DisplayFatigueWarningEvent_Notify((char*)p + 0x10, &f);
}
}   // namespace ns_SendHUDMessage_ShowFatigueWarningOnHUD

// @f4 0x140ae2d40  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t SendHUDMessage_lambda_1ebe2d6e_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::SendHUDMessage_lambda_1ebe2d6e_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}

// @f4 0x140ae2d70  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_SendHUDMessage_lambda_1ebe2d6e_helper_func_cdecl {

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t SendHUDMessage_lambda_1ebe2d6e_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias) {
        apAlias->UpdateFromExternalAlias();
    }
    return BSContainer::Continue;
}
}   // namespace ns_SendHUDMessage_lambda_1ebe2d6e_helper_func_cdecl

// @f4 0x140ae3240  game/interface/hud/SendHUDMessage.cpp:321
namespace ns_SendNotificationEvent {
struct Request {
    char prefix[0x3c];
    bool disabled;
};

struct Context {
    char prefix[0x10];
    char data;
};

extern Context* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Context* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern Context BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent;

Context* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(Context* object, void* context);
void BSTEventSource_HUDNotificationEvent_Notify(void* state, Request* request);

void SendNotificationEvent(Request* arEvent)
{
    if (!arEvent->disabled) {
        Context* context = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
        if (!context) {
            context = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
            BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = context;
        }
        BSTEventSource_HUDNotificationEvent_Notify(&context->data, arEvent);
    }
}
}   // namespace ns_SendNotificationEvent

// @f4 0x140ae32b0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool SendHUDMessage_lambda_33594da9_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140ae3330  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SendHUDMessage_lambda_7b1e95c9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool SendHUDMessage_lambda_7b1e95c9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_SendHUDMessage_lambda_7b1e95c9_operator_call

// @f4 0x140ae33c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SendHUDMessage_lambda_960bdbf7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SendHUDMessage_lambda_960bdbf7_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SendHUDMessage_lambda_960bdbf7_operator_call

// @f4 0x140ae3410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SendHUDMessage_lambda_960bdbf7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SendHUDMessage_lambda_960bdbf7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SendHUDMessage_lambda_960bdbf7_helper_func_cdecl

// @f4 0x140ae3490  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SendHUDMessage_lambda_ce000c75_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140ae34b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SendHUDMessage_lambda_ce000c75_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool SendHUDMessage_lambda_ce000c75_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SendHUDMessage_lambda_ce000c75_helper_func_cdecl

// @f4 0x140ae3610  bsmenu/IUIMessageData.h:32
namespace ns_UIMessageDataFactory_CreateT_HUDData {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 HUDData_ctor(unsigned __int64);

Object* UIMessageDataFactory_CreateT_HUDData(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = HUDData_ctor(r1);
	apThis->u0 = r2;
	return apThis;
	}
	apThis->u0 = 0;
	return apThis;
}
}   // namespace ns_UIMessageDataFactory_CreateT_HUDData

// @f4 0x140ae3680  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ClearHUDMessagesEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent;
Owner* BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_ClearHUDMessagesEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ClearHUDMessagesEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent)
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_ClearHUDMessagesEvent_Notify(&BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ClearHUDMessagesEvent

// @f4 0x140ae36d0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDNotificationEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent[];
Manager* BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDNotificationEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDNotificationEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDNotificationEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDNotificationEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_HUDNotificationEvent = manager;
    }
    BSTEventSource_HUDNotificationEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDNotificationEvent

// @f4 0x140ae3720  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoyData {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData;
Owner* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDPerkVaultBoyData_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDPerkVaultBoyData(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData)
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDPerkVaultBoyData_Notify(&BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoyData

// @f4 0x140ae3770  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ShowHUDMessageEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent;
Owner* BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_ShowHUDMessageEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ShowHUDMessageEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent)
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_ShowHUDMessageEvent_Notify(&BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowHUDMessageEvent

// @f4 0x140ae37c0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_DisplayFatigueWarningEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent[];
Manager* BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(void* storage, void* source);
void BSTEventSource_DisplayFatigueWarningEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_DisplayFatigueWarningEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = manager;
    }
    BSTEventSource_DisplayFatigueWarningEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_DisplayFatigueWarningEvent

// @f4 0x140ae3810  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerSetWeaponStateEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent;
Owner* BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerSetWeaponStateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerSetWeaponStateEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PlayerSetWeaponStateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerSetWeaponStateEvent

// @f4 0x140ae3860  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerWeaponReloadEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent[];
Manager* BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(void* storage, void* source);
void BSTEventSource_PlayerWeaponReloadEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_PlayerWeaponReloadEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = manager;
    }
    BSTEventSource_PlayerWeaponReloadEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerWeaponReloadEvent

// @f4 0x140ae3a40  game/interface/UIMessageData.h:69
namespace ns_HUDData_ctor {
extern "C" void UIMessage_ctor(void* self);
extern "C" void BSFixedString_ctor_char(void* self, int value);
extern "C" void BSFixedStringCS_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* HUDDataBase_vftable;
extern "C" void* HUDData_vftable;

struct HUDData {
    void* vtable;
    uint64_t Menu_pData;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t eClassType;
    uint8_t unk24[0x4];
    uint64_t String_pData;
    uint64_t FixedStringData_pData;
    uint32_t hPickRefFar_iBits;
    uint8_t bFlag;
    uint8_t unk3d[0x3];
    uint64_t unk40;
    uint32_t fValue;
};

extern "C" HUDData* HUDData_ctor(HUDData* self)
{
    UIMessage_ctor(self);
    self->vtable = &HUDDataBase_vftable;
    BSFixedString_ctor_char(&self->unk18, 0);
    self->vtable = &HUDData_vftable;
    self->eClassType = HUD_DATA;
    BSFixedStringCS_ctor(&self->String_pData);
    BSFixedString_ctor(&self->FixedStringData_pData);
    self->hPickRefFar_iBits = 0;
    self->unk40 = 0;
    self->bFlag = 0;
    self->fValue = 0;
    return self;
}
}   // namespace ns_HUDData_ctor

// @f4 0x140ae3aa0  game/interface/UIMessageData.h:53
// The base of every HUD data object.  src: RTTI (UIMessage)
class UIMessage {
public:
    void* m_vtable;   // +0x00
    char m_data[0x10];  // +0x08
};

// HUDDataBase vtable.  src: RTTI
extern "C" void* HUDDataBase_vftable[];

void UIMessage_ctor(void* self) throw();
void BSFixedString_ctor_char(void* self, const char* text) throw();

// A message that carries a HUD data base.  src: RTTI (HUDDataBase)
class HUDDataBase : public UIMessage {
public:
    HUDDataBase(int32_t type);
private:
    char m_name[0x08];  // +0x18  BSFixedString
    int32_t m_type;     // +0x20
};

HUDDataBase::HUDDataBase(int32_t type)
{
    UIMessage_ctor(this);
    *(void**)this = HUDDataBase_vftable;
    BSFixedString_ctor_char(m_name, 0);
    m_type = type;
}

// @f4 0x140ae3ae0  game/interface/hud/HUDEvents.h:180
namespace ns_HUDPerkVaultBoyData_ctor_SendHUDMessage {
// HUDPerkVaultBoyData::HUDPerkVaultBoyData — src: PC_PDB_2019 0x140ae3ae0
void BSFixedString_ctor(HUDPerkVaultBoyData* object);
HUDPerkVaultBoyData* HUDPerkVaultBoyData_ctor_SendHUDMessage(HUDPerkVaultBoyData* object) {
    BSFixedString_ctor(object);
    object->pSoundForm = 0;
    object->VATSCritAppliedAnim = false;
    object->VATSCritFilledAnim = false;
    HUDPerkVaultBoyData* result = object;
    result->DialogueSpeechChallengeAnim = false;
    return result;
}
}   // namespace ns_HUDPerkVaultBoyData_ctor_SendHUDMessage

// @f4 0x140ae3c50  game/interface/UIMessageData.h:70
namespace ns_HUDData_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void UIMessage_dtor(void* self);
extern "C" void* HUDData_vftable;
extern "C" void* IUIMessageData_vftable;

extern "C" void HUDData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &HUDData_vftable;
    BSFixedString_dtor(p + 0x30);
    BSFixedStringCS_dtor(p + 0x28);
    BSFixedString_dtor(p + 0x18);
    *reinterpret_cast<void**>(p) = &IUIMessageData_vftable;
    UIMessage_dtor(p);
}
}   // namespace ns_HUDData_dtor

// @f4 0x140ae3ca0
namespace ns_HUDDataBase_dtor {
extern "C" {
    void BSFixedString_dtor(void* param);
    void UIMessage_dtor(void* param);
}

extern "C" {
    const void* IUIMessageData_vftable[];
}

void HUDDataBase_dtor(void* param) {
    BSFixedString_dtor((uint8_t*)param + 0x18);
    *(const void**)param = IUIMessageData_vftable;
    UIMessage_dtor(param);
}
}   // namespace ns_HUDDataBase_dtor

// @f4 0x140ae3e90
namespace ns_HUDData_scalar_deleting_dtor {
struct HUDData;

struct HUDData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IUIMessageData_vftable[];
extern unsigned char HUDData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);
void* UIMessage_dtor(void*);

void* HUDData_scalar_deleting_dtor(HUDData* apArg1, int apArg2)
{
    apArg1->m0 = HUDData_vftable;
    BSFixedString_dtor(&apArg1->m30);
    BSFixedStringCS_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m18);
    apArg1->m0 = IUIMessageData_vftable;
    UIMessage_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HUDData_scalar_deleting_dtor

// @f4 0x140ae3f20
extern "C" void BSFixedString_dtor(void* self);
extern "C" void UIMessage_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* IUIMessageData_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* HUDDataBase_scalar_deleting_dtor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x18);
    *reinterpret_cast<void**>(p) = &IUIMessageData_vftable;
    UIMessage_dtor(p);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
    return p;
}

// @f4 0x140ae3fb0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ClearHUDMessagesEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ClearHUDMessagesEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ClearHUDMessagesEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ClearHUDMessagesEvent_Notify

// @f4 0x140ae42b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDNotificationEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDNotificationEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDNotificationEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDNotificationEvent_Notify

// @f4 0x140ae45b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDPerkVaultBoyData_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDPerkVaultBoyData_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDPerkVaultBoyData_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_Notify

// @f4 0x140ae48b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ShowHUDMessageEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ShowHUDMessageEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ShowHUDMessageEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ShowHUDMessageEvent_Notify

// @f4 0x140ae4bb0  bscore/bstevent.h:207
namespace ns_BSTEventSource_DisplayFatigueWarningEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DisplayFatigueWarningEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DisplayFatigueWarningEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DisplayFatigueWarningEvent_Notify

// @f4 0x140ae4eb0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerSetWeaponStateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerSetWeaponStateEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_Notify

// @f4 0x140ae51b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerWeaponReloadEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerWeaponReloadEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerWeaponReloadEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerWeaponReloadEvent_Notify

// @f4 0x142a81e00  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SendHUDMessage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SendHUDMessage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SendHUDMessage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SendHUDMessage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SendHUDMessage

// @f4 0x142a81e30  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SendHUDMessage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SendHUDMessage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SendHUDMessage

// @f4 0x142a81e40  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a81e90  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SendHUDMessage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SendHUDMessage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SendHUDMessage);
}

// @f4 0x142a81ea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage

// @f4 0x142a81eb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SendHUDMessage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SendHUDMessage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SendHUDMessage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SendHUDMessage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SendHUDMessage

// @f4 0x142a81ec0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SendHUDMessage {
extern float DEG_1_SendHUDMessage;
extern float DEG_15_SendHUDMessage;

// Derives one global setting from another at startup.
void init_DEG_15_SendHUDMessage()
{
    DEG_15_SendHUDMessage = DEG_1_SendHUDMessage * 15.0f;
}
}   // namespace ns_init_DEG_15_SendHUDMessage

// @f4 0x142a81ee0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_SendHUDMessage;
extern float DEG_1_SendHUDMessage;

void init_DEG_1_SendHUDMessage()
{
    DEG_1_SendHUDMessage = DEG_TO_RAD_SendHUDMessage;
}

// @f4 0x142a81f00  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SendHUDMessage {
extern unsigned char EmptyIdentifierSC_SendHUDMessage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SendHUDMessage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SendHUDMessage, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SendHUDMessage

// @f4 0x142a81f10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SendHUDMessage {
extern float fHk2BSScaleSC_SendHUDMessage;
extern float fBS2HkScaleSC_SendHUDMessage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_SendHUDMessage()
{
    fBS2HkScaleSC_SendHUDMessage = 1.0f / fHk2BSScaleSC_SendHUDMessage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SendHUDMessage

// @f4 0x142a81f30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SendHUDMessage {
extern float DEG_15_SendHUDMessage;
extern float fMaxAngleToConsiderForwardC_SendHUDMessage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SendHUDMessage()
{
    fMaxAngleToConsiderForwardC_SendHUDMessage = DEG_15_SendHUDMessage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SendHUDMessage

// @f4 0x142a81f50  bspathfinding/MovementDefines.h:205
extern float DEG_1_SendHUDMessage;
extern float fSmallAngleS_SendHUDMessage;

void init_Movement_Constants_fSmallAngleS_SendHUDMessage()
{
    fSmallAngleS_SendHUDMessage = DEG_1_SendHUDMessage;
}

// @f4 0x142a81f70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SendHUDMessage {
extern float DEG_1_SendHUDMessage;
extern float fSmallAngleSpeedS_SendHUDMessage;

void init_Movement_Constants_fSmallAngleSpeedS_SendHUDMessage()
{
    fSmallAngleSpeedS_SendHUDMessage = DEG_1_SendHUDMessage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SendHUDMessage

// @f4 0x142a81f90  game/interface/hud/SendHUDMessage.cpp:62
extern uint32_t HUDMenuUtils_slHUDCameraLock_uiLockCount;

void init_HUDMenuUtils_slHUDCameraLock()
{
    HUDMenuUtils_slHUDCameraLock_uiLockCount = 0;
}

// @f4 0x142a81fa0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SendHUDMessage {
extern float fBS2HkScaleSC_SendHUDMessage;
extern float vBS2HkScaleSC_SendHUDMessage;
extern float vBS2HkScaleSC_m128_f32_1_SendHUDMessage;
extern float vBS2HkScaleSC_m128_f32_2_SendHUDMessage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_SendHUDMessage()
{
    vBS2HkScaleSC_SendHUDMessage = fBS2HkScaleSC_SendHUDMessage;
    vBS2HkScaleSC_m128_f32_1_SendHUDMessage = fBS2HkScaleSC_SendHUDMessage;
    vBS2HkScaleSC_m128_f32_2_SendHUDMessage = fBS2HkScaleSC_SendHUDMessage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SendHUDMessage

// @f4 0x142a81fd0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_SendHUDMessage;
extern float vHk2BSScaleSC_SendHUDMessage;
extern float vHk2BSScaleSC_m128_f32_1_SendHUDMessage;
extern float vHk2BSScaleSC_m128_f32_2_SendHUDMessage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_SendHUDMessage()
{
    vHk2BSScaleSC_SendHUDMessage = fHk2BSScaleSC_SendHUDMessage;
    vHk2BSScaleSC_m128_f32_1_SendHUDMessage = fHk2BSScaleSC_SendHUDMessage;
    vHk2BSScaleSC_m128_f32_2_SendHUDMessage = fHk2BSScaleSC_SendHUDMessage;
}

// @f4 0x142bcb4c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SendHUDMessage {
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SendHUDMessage

// @f4 0x142bcb520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SendHUDMessage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SendHUDMessage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SendHUDMessage

// @f4 0x142bcb530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SendHUDMessage

// @f4 0x142bcb540
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SendHUDMessage()
{
}
