// Functions of game/interface/hud/HUDEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "BSFixedString.h"

// @f4 0x140a2df00  game/interface/hud/HUDEvents.cpp:30
extern "C" void BSFixedString_ctor_char(void* self, const char* str);

struct Cls {
    void* field00;
    void* field08;
    uint8_t field10;
    uint8_t field11;
    uint8_t field12;
};

extern "C" Cls* ShowHUDMessageEvent_ctor_char(Cls* self, const char* a, const char* b, uint8_t c, uint8_t d, uint8_t e)
{
    BSFixedString_ctor_char(self, a);
    BSFixedString_ctor_char(&self->field08, b);
    self->field11 = d;
    self->field10 = c;
    self->field12 = e;
    return self;
}

// @f4 0x140a2df60  game/interface/hud/HUDEvents.cpp:37
namespace ns_ThrottleMessageData_ctor_BSFixedString {

void BSFixedString_ctor_2(BSFixedString* string, const char* text);  // BSFixedString's constructor from text
extern uint32_t uHUDMessageThrottleTimeMS_uValue_str;  // the current tick count, in milliseconds

// src: reasoned name. A named timer: its name, two times in seconds and a started flag.
struct ThrottleMessageData {
    BSFixedString MessageText;  // 00
    float ThrottleTimer_TimeRemaining;              // 08
    float ThrottleTimer_CountdownDuration;               // 0C
    bool ThrottleTimer_IsActive;             // 10
};

// src: reasoned name. Names the timer and starts it at the current time.
ThrottleMessageData* ThrottleMessageData_ctor_BSFixedString(ThrottleMessageData* timer, const char* arMessageText)
{
    BSFixedString_ctor_2(&timer->MessageText, arMessageText);
    float now = (float)(uint64_t)uHUDMessageThrottleTimeMS_uValue_str * 0.001f;
    timer->ThrottleTimer_IsActive = true;
    timer->ThrottleTimer_TimeRemaining = now;
    timer->ThrottleTimer_CountdownDuration = now;
    return timer;
}
}   // namespace ns_ThrottleMessageData_ctor_BSFixedString

// @f4 0x140a2dfb0  game/interface/hud/HUDEvents.cpp:44
namespace ns_ThrottleMessageData_ctor_uint {
// src: reasoned name. A name with a pair of equal floats and a flag.
struct ThrottleMessageData {
    void* MessageText;     // 00
    float ThrottleTimer_TimeRemaining;    // 08
    float ThrottleTimer_CountdownDuration;   // 0C
    bool ThrottleTimer_IsActive;   // 10
};

extern float real_3a83126f;  // the scale per unit

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name, scales the count into both floats and marks
// the value present; returns the object.
ThrottleMessageData* ThrottleMessageData_ctor_uint(ThrottleMessageData* object, const void* arMessageText, uint32_t aThrottleTime)
{
    BSFixedString_ctor_2(&object->MessageText, arMessageText);
    object->ThrottleTimer_IsActive = true;
    float scaled = static_cast<float>(aThrottleTime) * real_3a83126f;
    object->ThrottleTimer_TimeRemaining = scaled;
    object->ThrottleTimer_CountdownDuration = scaled;
    return object;
}
}   // namespace ns_ThrottleMessageData_ctor_uint

// @f4 0x140a2e010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDEvents_lambda_a23e9f01_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDEvents_lambda_a23e9f01_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDEvents_lambda_a23e9f01_operator_call

// @f4 0x140a2e090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDEvents_lambda_1ac5cfe5_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDEvents_lambda_1ac5cfe5_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDEvents_lambda_1ac5cfe5_operator_call

// @f4 0x140a2e120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDEvents_lambda_0bec3b8c_operator_call {
struct ResourceEntry
{
    void* unk00;
    uint32_t unk08;
    volatile uint32_t flags;

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ResourceLoader
{
    void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ResourceEntry* entry);
};

struct ResourceManager
{
    // The loader is embedded at +0x100; the fields before it are not used here.
    ResourceLoader* GetLoader() { return reinterpret_cast<ResourceLoader*>(reinterpret_cast<uint8_t*>(this) + 0x100); }

    // Hands the entry to the loader and returns the entry's resulting state.
    uint32_t Process(ResourceEntry* entry)
    {
        GetLoader()->BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(entry);
        return entry->GetState();
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct PendingVisitor
{
    bool HUDEvents_lambda_0bec3b8c_operator_call(ResourceEntry*& entry);
};

// Visitor step: entries in state 1 or 2 are handed to the manager's loader; always continues.
bool PendingVisitor::HUDEvents_lambda_0bec3b8c_operator_call(ResourceEntry*& aHandle)
{
    ResourceEntry* current = aHandle;
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t state = current->GetState();
    if (state == 0x10000000 || state == 0x20000000)
        manager->Process(current);
    return true;
}
}   // namespace ns_HUDEvents_lambda_0bec3b8c_operator_call

// @f4 0x140a2e170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDEvents_lambda_0bec3b8c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDEvents_lambda_0bec3b8c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDEvents_lambda_0bec3b8c_helper_func_cdecl

// @f4 0x140a2e1f0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDEvents_lambda_897fbd0c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140a2e210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDEvents_lambda_897fbd0c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDEvents_lambda_897fbd0c_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDEvents_lambda_897fbd0c_helper_func_cdecl

// @f4 0x142a79cb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDEvents[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDEvents()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDEvents, 0);
}

// @f4 0x142bc8930
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEvents()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
