// Functions of game/interface/PipboyDataManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <new>
#include "TESForm.h"
#include "shared/Counts.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/PipboyDataGroup.h"
#include "types/PipboyDataManager.h"
#include "types/ActiveEffect.h"
#include "types/PipboyThrottleManager.h"

// @f4 0x140c05ae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyDataManager_lambda_3917b636_operator_call {
// src: modding community -- global handle-manager table
extern char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// src: modding community -- unregister a form handle from the manager
void BSResource_Streamer_RescheduleEntry_NiNode(char* manager, void* form, int handle);

class FormHandle {
public:
    int handle;
    bool PipboyDataManager_lambda_3917b636_operator_call(void** formOut);
};

bool FormHandle::PipboyDataManager_lambda_3917b636_operator_call(void** aHandle) {
    void* form = *aHandle;
    if (form) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, form, handle);
    }
    return false;
}
}   // namespace ns_PipboyDataManager_lambda_3917b636_operator_call

// @f4 0x140c05b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyDataManager_lambda_4b841932_operator_call {
struct QueuedObject
{
    const void* const* vtable;  // 00
    uint32_t refCount;  // 08
    volatile uint32_t flags;  // 0C (atomic state flags)

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ObjectQueue;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(ObjectQueue* queue, QueuedObject* object);

struct QueueOwner
{
    const void* const* vtable;  // 00

    // The pending-object queue at +0x100.
    ObjectQueue* GetQueue() { return reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

extern QueueOwner* BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct QueueVisitor
{
    bool PipboyDataManager_lambda_4b841932_operator_call(QueuedObject* const& object);
};

// Queues the object on the owner when it is waiting (state 1 or 2); always continues.
bool QueueVisitor::PipboyDataManager_lambda_4b841932_operator_call(QueuedObject* const& aHandle)
{
    QueuedObject* item = aHandle;
    QueueOwner* owner = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t state = item->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(owner->GetQueue(), item);
        // The state is read again once queued; the value is not used.
        item->GetState();
    }
    return true;
}
}   // namespace ns_PipboyDataManager_lambda_4b841932_operator_call

// @f4 0x140c05b80  game/interface/PipboyDataManager.cpp:64
namespace ns_PipboyDataManager_ctor {
// Builds a data manager: registers it as the singleton, creates its root object and, for each of its eleven data
// sections, a child value under a fixed key, then initialises the section with it and lists the sections.

// The heap allocator singleton and its initialisation state (2 once created).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);

// A value in the manager's tree (objects and arrays).
struct DataValue;

// An object value: a keyed set of child values.
struct PipboyObject
{
    uint64_t unk00[0x13];  // 00
};

// An array value.
struct DataArray
{
    uint64_t unk00[0x10];  // 00
};


struct PipboyDataManager
{
    void* unk000;                // 000
    PipboyObject RootObject;             // 008
    uint64_t section0[0x27];     // 0A0
    uint64_t section1[0x15];     // 1D8
    uint64_t section2[0x1b];     // 280
    uint64_t section3[0x33];     // 358
    uint64_t section4[0x1d];     // 4F0
    uint64_t section5[0x28];     // 5D8
    uint64_t section6[0x1b];     // 718
    uint64_t section7[0x47];     // 7F0
    uint64_t section8[0x16];     // A28
    uint64_t section9[0x21];     // AD8
    uint64_t section10[0x1c];    // BE0
    void* sections[11];          // CC0
    PipboyThrottleManager ThrottleManager;    // D18
};

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

extern BSFixedString PipboyDataManager_LogObjectKeySC;
extern BSFixedString PipboyDataManager_MapObjectKeySC;
extern BSFixedString PipboyDataManager_RadioObjectKeySC;
extern BSFixedString PipboyDataManager_QuestObjectKeySC;
extern BSFixedString PipboyDataManager_StatsObjectKeySC;
extern BSFixedString PipboyDataManager_PlayerInfoObjectKeySC;
extern BSFixedString PipboyDataManager_PlayerInventoryObjectKeySC;
extern BSFixedString PipboyDataManager_WorkshopObjectKeySC;
extern BSFixedString PipboyDataManager_PerksObjectKeySC;
extern BSFixedString PipboyDataManager_SpecialObjectKeySC;
extern BSFixedString PipboyDataManager_StatusObjectKeySC;

DataValue* PipboyObject_ctor(void* storage, PipboyObject* parent);
DataValue* PipboyArray_ctor(void* storage, PipboyObject* parent);
void PipboyObject_AddMember(PipboyObject* object, const BSFixedString* key, DataValue* value);
void PipboyStatsData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboySpecialData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyPerksData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyInventoryData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyQuestData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyWorkshopData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyLogData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyMapData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyRadioData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyPlayerInfoData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyStatusData_ctor(void* section, PipboyThrottleManager* events, DataValue* value);
void PipboyThrottleManager_ctor(PipboyThrottleManager* events);

static inline void* AllocateBlock(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

static inline DataValue* AddObject(PipboyDataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(PipboyObject));
    DataValue* value = storage ? PipboyObject_ctor(storage, &manager->RootObject) : 0;
    PipboyObject_AddMember(&manager->RootObject, key, value);
    return value;
}

static inline DataValue* AddArray(PipboyDataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(DataArray));
    DataValue* value = storage ? PipboyArray_ctor(storage, &manager->RootObject) : 0;
    PipboyObject_AddMember(&manager->RootObject, key, value);
    return value;
}

PipboyDataManager* PipboyDataManager_ctor(PipboyDataManager* manager)
{
    BSTSingletonSDMBase_pinstanceS_PipboyDataManager = manager;
    PipboyObject_ctor(&manager->RootObject, 0);

    PipboyStatsData_ctor(manager->section0, &manager->ThrottleManager, AddObject(manager, &PipboyDataManager_StatsObjectKeySC));
    PipboySpecialData_ctor(manager->section1, &manager->ThrottleManager, AddArray(manager, &PipboyDataManager_SpecialObjectKeySC));
    PipboyPerksData_ctor(manager->section2, &manager->ThrottleManager, AddArray(manager, &PipboyDataManager_PerksObjectKeySC));
    PipboyInventoryData_ctor(manager->section3, &manager->ThrottleManager, AddObject(manager, &PipboyDataManager_PlayerInventoryObjectKeySC));
    PipboyQuestData_ctor(manager->section4, &manager->ThrottleManager, AddArray(manager, &PipboyDataManager_QuestObjectKeySC));
    PipboyWorkshopData_ctor(manager->section5, &manager->ThrottleManager, AddArray(manager, &PipboyDataManager_WorkshopObjectKeySC));
    PipboyLogData_ctor(manager->section6, &manager->ThrottleManager, AddArray(manager, &PipboyDataManager_LogObjectKeySC));
    PipboyMapData_ctor(manager->section7, &manager->ThrottleManager, AddObject(manager, &PipboyDataManager_MapObjectKeySC));
    PipboyRadioData_ctor(manager->section8, &manager->ThrottleManager, AddArray(manager, &PipboyDataManager_RadioObjectKeySC));
    PipboyPlayerInfoData_ctor(manager->section9, &manager->ThrottleManager, AddObject(manager, &PipboyDataManager_PlayerInfoObjectKeySC));
    PipboyStatusData_ctor(manager->section10, &manager->ThrottleManager, AddObject(manager, &PipboyDataManager_StatusObjectKeySC));
    PipboyThrottleManager_ctor(&manager->ThrottleManager);

    manager->sections[0] = manager->section0;
    manager->sections[1] = manager->section1;
    manager->sections[2] = manager->section2;
    manager->sections[3] = manager->section3;
    manager->sections[4] = manager->section4;
    manager->sections[5] = manager->section5;
    manager->sections[6] = manager->section6;
    manager->sections[7] = manager->section7;
    manager->sections[8] = manager->section8;
    manager->sections[9] = manager->section9;
    manager->sections[10] = manager->section10;
    return manager;
}
}   // namespace ns_PipboyDataManager_ctor

// @f4 0x140c06150  game/interface/PipboyDataManager.cpp:79
namespace ns_PipboyDataManager_dtor {
struct PipboyDataManager;
struct Object2;

struct PipboyDataManager
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x97];
    unsigned char ma0;
    uint8_t pada1[0x137];
    void* m1d8;
    unsigned char m1e0;
    uint8_t pad1e1[0x57];
    unsigned char m238;
    uint8_t pad239[0x37];
    void* m270;
    uint8_t pad278[0x8];
    unsigned char m280;
    uint8_t pad281[0xd7];
    unsigned char m358;
    uint8_t pad359[0x197];
    void* m4f0;
    unsigned char m4f8;
    uint8_t pad4f9[0x57];
    unsigned char m550;
    uint8_t pad551[0x37];
    void* m588;
    void* m590;
    uint8_t pad598[0x18];
    unsigned char m5b0;
    uint8_t pad5b1[0x27];
    unsigned char m5d8;
    uint8_t pad5d9[0x13f];
    void* m718;
    unsigned char m720;
    uint8_t pad721[0x57];
    unsigned char m778;
    uint8_t pad779[0x37];
    void* m7b0;
    uint8_t pad7b8[0x10];
    unsigned char m7c8;
    uint8_t pad7c9[0x27];
    unsigned char m7f0;
    uint8_t pad7f1[0x237];
    void* ma28;
    unsigned char ma30;
    uint8_t pada31[0x57];
    unsigned char ma88;
    uint8_t pada89[0x37];
    void* mac0;
    void* mac8;
    uint8_t padad0[0x8];
    unsigned char mad8;
    uint8_t padad9[0x107];
    unsigned char mbe0;
    uint8_t padbe1[0x12f];
    unsigned char md10;
    uint8_t padd11[0x7];
    unsigned char md18;
};

struct Object2
{
    void* m0;
};

extern unsigned char PipboyDataGroup_vftable[];
extern unsigned char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern unsigned char BSTEventSink_TESTrackedStatsEvent_vftable[];
extern unsigned char BSTEventSink_TESQuestEvent_Event_vftable[];
extern unsigned char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern unsigned char BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable[];
extern unsigned char BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern void* imp_DeleteCriticalSection;
void PipboyDataGroup_Clear(void*);
void BSTEventSource_PipboyValueChangedEvent_dtor(void*);
void BSTScatterTableBase_dtor_BGSInstancedQuestObjective(void*);
void BSTScatterTableBase_dtor_BSFixedString_PipboyObject(void*);
void PipboyInventoryData_dtor(void*);
void PipboyMapData_dtor(void*);
void PipboyPerksData_dtor(void*);
void PipboyPlayerInfoData_dtor(void*);
void PipboyStatsData_dtor(void*);
void PipboyStatusData_dtor(void*);
void PipboyWorkshopData_dtor(void*);
void PipboyObject_dtor(void*);
void PipboyThrottleManager_dtor(void*);

void PipboyDataManager_dtor(PipboyDataManager* apThis)
{
    Object2* cur;
    __int64 cur2 = 0xa;
    cur = (Object2*)&apThis->md10;
    do
    {
        PipboyDataGroup_Clear(cur->m0);
        cur = (Object2*)((uint8_t*)cur - 8);
        --cur2;
    } while (cur2 >= 0);
    PipboyThrottleManager_dtor(&apThis->md18);
    PipboyStatusData_dtor(&apThis->mbe0);
    PipboyPlayerInfoData_dtor(&apThis->mad8);
    (&apThis->mac8)[0] = BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable;
    void* vftable = PipboyDataGroup_vftable;
    (&apThis->mac0)[0] = BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable;
    (&apThis->ma28)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->ma88);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apThis->ma30);
    PipboyMapData_dtor(&apThis->m7f0);
    BSTScatterTableBase_dtor_BSFixedString_PipboyObject(&apThis->m7c8);
    (&apThis->m7b0)[0] = BSTEventSink_TESTrackedStatsEvent_vftable;
    (&apThis->m718)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->m778);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apThis->m720);
    PipboyWorkshopData_dtor(&apThis->m5d8);
    BSTScatterTableBase_dtor_BGSInstancedQuestObjective(&apThis->m5b0);
    (&apThis->m590)[0] = BSTEventSink_TESQuestEvent_Event_vftable;
    (&apThis->m588)[0] = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    (&apThis->m4f0)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->m550);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apThis->m4f8);
    PipboyInventoryData_dtor(&apThis->m358);
    PipboyPerksData_dtor(&apThis->m280);
    (&apThis->m270)[0] = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    (&apThis->m1d8)[0] = vftable;
    ((void (__stdcall *)(void*))imp_DeleteCriticalSection)(&apThis->m238);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apThis->m1e0);
    PipboyStatsData_dtor(&apThis->ma0);
    PipboyObject_dtor(&apThis->m8);
    BSTSingletonSDMBase_pinstanceS_PipboyDataManager = 0;
}
}   // namespace ns_PipboyDataManager_dtor

// @f4 0x140c06300  game/interface/PipboyDataManager.cpp:84
namespace ns_PipboyDataManager_Update {
struct PipboyObject;

// The virtual table of the sub-object at +8.  src: reasoned name
struct Sub8Vtbl
{
    void* m_pad0;               // +0x00
    void (*m_pfn8)(PipboyObject* self); // +0x08
};

// The sub-object at +8: a pod with a virtual table.  src: reasoned name
struct PipboyObject
{
    void** m_pVtbl;             // +0x00
};

// The object that owns the eleven per-slot things.  src: reasoned name
struct PipboyDataManager
{
    uint8_t m_unknown000[8];
    PipboyObject RootObject;                                // +0x008
    uint8_t m_unknown010[0xbe0 - 0x10];         // +0x010
    uint8_t m_subBe0[0xcc0 - 0xbe0];            // +0xbe0
    void* m_apSlots[11];                        // +0xcc0
    uint8_t m_subD18[8];                        // +0xd18
    void Update();
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

extern "C" void PipboyDataGroup_LockDataGroup(void* slot);
extern "C" void PipboyDataGroup_DispatchChanges(void* slot);
extern "C" void PipboyDataGroup_UnlockDataGroup(void* slot);
extern "C" void UI_BeginMenuStateChange(void* manager);
extern "C" void UI_EndMenuStateChange(void* manager);
extern "C" void PipboyStatusData_Update(void* object);
extern "C" void PipboyThrottleManager_Update(void* object);

// Tears down the eleven slots and the owned subsystems.  src: reasoned name
void PipboyDataManager::Update()
{
    for (int i = 0; i < 11; ++i)
        PipboyDataGroup_LockDataGroup(m_apSlots[i]);

    UI_BeginMenuStateChange(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    PipboyStatusData_Update(m_subBe0);
    PipboyThrottleManager_Update(m_subD18);

    for (int i = 0; i < 11; ++i)
        PipboyDataGroup_DispatchChanges(m_apSlots[i]);

    ((Sub8Vtbl*)RootObject.m_pVtbl)->m_pfn8(&RootObject);

    UI_EndMenuStateChange(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);

    for (int i = 0; i < 11; ++i)
        PipboyDataGroup_UnlockDataGroup(m_apSlots[i]);
}
}   // namespace ns_PipboyDataManager_Update

// @f4 0x140c063e0  game/interface/PipboyDataManager.cpp:141
namespace ns_PipboyDataManager_Clear {
class PipboyDataManager;
extern "C" void PipboyDataGroup_Clear(void* self);

extern "C" void PipboyDataManager_Clear(PipboyDataManager* self)
{
    int64_t count = 0xA;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xD10;
    do {
        PipboyDataGroup_Clear(*reinterpret_cast<void**>(p));
        p -= 8;
    } while (--count >= 0);
}
}   // namespace ns_PipboyDataManager_Clear

// @f4 0x140c06420  game/interface/PipboyDataManager.cpp:152
struct Vtbl {
    void* unk00;
    void (*func08)(void* self, uint8_t flag);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" void PipboyDataManager_Populate(void* self, uint8_t flag)
{
    Obj** arr = reinterpret_cast<Obj**>(reinterpret_cast<uint8_t*>(self) + 0xCC0);
    for (uint32_t i = 0; i < 0xB; ++i) {
        Obj* obj = arr[i];
        obj->vtable->func08(obj, flag);
    }
}

// @f4 0x140c06470  game/interface/PipboyDataManager.cpp:164
namespace ns_PipboyDataManager_IsDataAvailable {
struct PipboyDataManager;

struct PipboyDataManager
{
    uint8_t pad0[0xbe0];
    unsigned char mbe0; // +0xbe0
    void IsDataAvailable();
};

void PipboyStatusData_IsDataAvailable(void*);

void PipboyDataManager::IsDataAvailable()
{
    PipboyStatusData_IsDataAvailable(&mbe0);
}
}   // namespace ns_PipboyDataManager_IsDataAvailable

// @f4 0x140c06490  game/interface/PipboyDataManager.cpp:172
namespace ns_PipboyDataManager_IsReadOnly {
struct PipboyDataManager;

struct PipboyDataManager
{
    uint8_t pad0[0xbe0];
    unsigned char mbe0; // +0xbe0
    void IsReadOnly();
};

void PipboyStatusData_IsReadOnly(void*);

void PipboyDataManager::IsReadOnly()
{
    PipboyStatusData_IsReadOnly(&mbe0);
}
}   // namespace ns_PipboyDataManager_IsReadOnly

// @f4 0x140c064b0  game/interface/PipboyDataManager.cpp:109
namespace ns_PipboyDataManager_RegisterSink {
struct PipboyDataGroup
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct PipboyDataManager
{
    uint8_t unknown000[0xcc0];
    PipboyDataGroup* unknowncc0[0xb];
    void RegisterSink(uint64_t context, int index);
};

void BSTEventSource_PipboyValueChangedEvent_RegisterSink(uint8_t* field);

void PipboyDataManager::RegisterSink(uint64_t rSink, int aeGroup)
{
    if (aeGroup < ::PipboyDataManager::DATA_GROUP_COUNT)
        BSTEventSource_PipboyValueChangedEvent_RegisterSink(&unknowncc0[aeGroup]->unknown008);
}
}   // namespace ns_PipboyDataManager_RegisterSink

// @f4 0x140c064e0  game/interface/PipboyDataManager.cpp:121
namespace ns_PipboyDataManager_UnregisterSink {
struct PipboyDataGroup
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct PipboyDataManager
{
    uint8_t unknown000[0xcc0];
    PipboyDataGroup* unknowncc0[0xb];
    void UnregisterSink(uint64_t context, int index);
};

void BSTEventSource_PipboyValueChangedEvent_UnregisterSink(uint8_t* field);

void PipboyDataManager::UnregisterSink(uint64_t rSink, int aeGroup)
{
    if (aeGroup < ::PipboyDataManager::DATA_GROUP_COUNT)
        BSTEventSource_PipboyValueChangedEvent_UnregisterSink(&unknowncc0[aeGroup]->unknown008);
}
}   // namespace ns_PipboyDataManager_UnregisterSink

// @f4 0x140c06510  game/interface/PipboyDataManager.cpp:198
// Holds all eleven locks of the object while the second interface processes the request, then releases them.

struct Lock
{
	void PipboyDataGroup_LockDataGroup();
	void PipboyDataGroup_UnlockDataGroup();

	uint64_t unk00;  // 00
};

class PrimaryBase
{
public:
	virtual void Unk00();
};

class SecondaryBase
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Process(void* a_request, bool a_flag);
};

class LockedProcessor : public PrimaryBase, public SecondaryBase
{
public:
	void PipboyDataManager_SerializeChanges(void* a_request, bool a_flag);

	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	uint64_t unk548;  // 548
	uint64_t unk550;  // 550
	uint64_t unk558;  // 558
	uint64_t unk560;  // 560
	uint64_t unk568;  // 568
	uint64_t unk570;  // 570
	uint64_t unk578;  // 578
	uint64_t unk580;  // 580
	uint64_t unk588;  // 588
	uint64_t unk590;  // 590
	uint64_t unk598;  // 598
	uint64_t unk5A0;  // 5A0
	uint64_t unk5A8;  // 5A8
	uint64_t unk5B0;  // 5B0
	uint64_t unk5B8;  // 5B8
	uint64_t unk5C0;  // 5C0
	uint64_t unk5C8;  // 5C8
	uint64_t unk5D0;  // 5D0
	uint64_t unk5D8;  // 5D8
	uint64_t unk5E0;  // 5E0
	uint64_t unk5E8;  // 5E8
	uint64_t unk5F0;  // 5F0
	uint64_t unk5F8;  // 5F8
	uint64_t unk600;  // 600
	uint64_t unk608;  // 608
	uint64_t unk610;  // 610
	uint64_t unk618;  // 618
	uint64_t unk620;  // 620
	uint64_t unk628;  // 628
	uint64_t unk630;  // 630
	uint64_t unk638;  // 638
	uint64_t unk640;  // 640
	uint64_t unk648;  // 648
	uint64_t unk650;  // 650
	uint64_t unk658;  // 658
	uint64_t unk660;  // 660
	uint64_t unk668;  // 668
	uint64_t unk670;  // 670
	uint64_t unk678;  // 678
	uint64_t unk680;  // 680
	uint64_t unk688;  // 688
	uint64_t unk690;  // 690
	uint64_t unk698;  // 698
	uint64_t unk6A0;  // 6A0
	uint64_t unk6A8;  // 6A8
	uint64_t unk6B0;  // 6B0
	uint64_t unk6B8;  // 6B8
	uint64_t unk6C0;  // 6C0
	uint64_t unk6C8;  // 6C8
	uint64_t unk6D0;  // 6D0
	uint64_t unk6D8;  // 6D8
	uint64_t unk6E0;  // 6E0
	uint64_t unk6E8;  // 6E8
	uint64_t unk6F0;  // 6F0
	uint64_t unk6F8;  // 6F8
	uint64_t unk700;  // 700
	uint64_t unk708;  // 708
	uint64_t unk710;  // 710
	uint64_t unk718;  // 718
	uint64_t unk720;  // 720
	uint64_t unk728;  // 728
	uint64_t unk730;  // 730
	uint64_t unk738;  // 738
	uint64_t unk740;  // 740
	uint64_t unk748;  // 748
	uint64_t unk750;  // 750
	uint64_t unk758;  // 758
	uint64_t unk760;  // 760
	uint64_t unk768;  // 768
	uint64_t unk770;  // 770
	uint64_t unk778;  // 778
	uint64_t unk780;  // 780
	uint64_t unk788;  // 788
	uint64_t unk790;  // 790
	uint64_t unk798;  // 798
	uint64_t unk7A0;  // 7A0
	uint64_t unk7A8;  // 7A8
	uint64_t unk7B0;  // 7B0
	uint64_t unk7B8;  // 7B8
	uint64_t unk7C0;  // 7C0
	uint64_t unk7C8;  // 7C8
	uint64_t unk7D0;  // 7D0
	uint64_t unk7D8;  // 7D8
	uint64_t unk7E0;  // 7E0
	uint64_t unk7E8;  // 7E8
	uint64_t unk7F0;  // 7F0
	uint64_t unk7F8;  // 7F8
	uint64_t unk800;  // 800
	uint64_t unk808;  // 808
	uint64_t unk810;  // 810
	uint64_t unk818;  // 818
	uint64_t unk820;  // 820
	uint64_t unk828;  // 828
	uint64_t unk830;  // 830
	uint64_t unk838;  // 838
	uint64_t unk840;  // 840
	uint64_t unk848;  // 848
	uint64_t unk850;  // 850
	uint64_t unk858;  // 858
	uint64_t unk860;  // 860
	uint64_t unk868;  // 868
	uint64_t unk870;  // 870
	uint64_t unk878;  // 878
	uint64_t unk880;  // 880
	uint64_t unk888;  // 888
	uint64_t unk890;  // 890
	uint64_t unk898;  // 898
	uint64_t unk8A0;  // 8A0
	uint64_t unk8A8;  // 8A8
	uint64_t unk8B0;  // 8B0
	uint64_t unk8B8;  // 8B8
	uint64_t unk8C0;  // 8C0
	uint64_t unk8C8;  // 8C8
	uint64_t unk8D0;  // 8D0
	uint64_t unk8D8;  // 8D8
	uint64_t unk8E0;  // 8E0
	uint64_t unk8E8;  // 8E8
	uint64_t unk8F0;  // 8F0
	uint64_t unk8F8;  // 8F8
	uint64_t unk900;  // 900
	uint64_t unk908;  // 908
	uint64_t unk910;  // 910
	uint64_t unk918;  // 918
	uint64_t unk920;  // 920
	uint64_t unk928;  // 928
	uint64_t unk930;  // 930
	uint64_t unk938;  // 938
	uint64_t unk940;  // 940
	uint64_t unk948;  // 948
	uint64_t unk950;  // 950
	uint64_t unk958;  // 958
	uint64_t unk960;  // 960
	uint64_t unk968;  // 968
	uint64_t unk970;  // 970
	uint64_t unk978;  // 978
	uint64_t unk980;  // 980
	uint64_t unk988;  // 988
	uint64_t unk990;  // 990
	uint64_t unk998;  // 998
	uint64_t unk9A0;  // 9A0
	uint64_t unk9A8;  // 9A8
	uint64_t unk9B0;  // 9B0
	uint64_t unk9B8;  // 9B8
	uint64_t unk9C0;  // 9C0
	uint64_t unk9C8;  // 9C8
	uint64_t unk9D0;  // 9D0
	uint64_t unk9D8;  // 9D8
	uint64_t unk9E0;  // 9E0
	uint64_t unk9E8;  // 9E8
	uint64_t unk9F0;  // 9F0
	uint64_t unk9F8;  // 9F8
	uint64_t unkA00;  // A00
	uint64_t unkA08;  // A08
	uint64_t unkA10;  // A10
	uint64_t unkA18;  // A18
	uint64_t unkA20;  // A20
	uint64_t unkA28;  // A28
	uint64_t unkA30;  // A30
	uint64_t unkA38;  // A38
	uint64_t unkA40;  // A40
	uint64_t unkA48;  // A48
	uint64_t unkA50;  // A50
	uint64_t unkA58;  // A58
	uint64_t unkA60;  // A60
	uint64_t unkA68;  // A68
	uint64_t unkA70;  // A70
	uint64_t unkA78;  // A78
	uint64_t unkA80;  // A80
	uint64_t unkA88;  // A88
	uint64_t unkA90;  // A90
	uint64_t unkA98;  // A98
	uint64_t unkAA0;  // AA0
	uint64_t unkAA8;  // AA8
	uint64_t unkAB0;  // AB0
	uint64_t unkAB8;  // AB8
	uint64_t unkAC0;  // AC0
	uint64_t unkAC8;  // AC8
	uint64_t unkAD0;  // AD0
	uint64_t unkAD8;  // AD8
	uint64_t unkAE0;  // AE0
	uint64_t unkAE8;  // AE8
	uint64_t unkAF0;  // AF0
	uint64_t unkAF8;  // AF8
	uint64_t unkB00;  // B00
	uint64_t unkB08;  // B08
	uint64_t unkB10;  // B10
	uint64_t unkB18;  // B18
	uint64_t unkB20;  // B20
	uint64_t unkB28;  // B28
	uint64_t unkB30;  // B30
	uint64_t unkB38;  // B38
	uint64_t unkB40;  // B40
	uint64_t unkB48;  // B48
	uint64_t unkB50;  // B50
	uint64_t unkB58;  // B58
	uint64_t unkB60;  // B60
	uint64_t unkB68;  // B68
	uint64_t unkB70;  // B70
	uint64_t unkB78;  // B78
	uint64_t unkB80;  // B80
	uint64_t unkB88;  // B88
	uint64_t unkB90;  // B90
	uint64_t unkB98;  // B98
	uint64_t unkBA0;  // BA0
	uint64_t unkBA8;  // BA8
	uint64_t unkBB0;  // BB0
	uint64_t unkBB8;  // BB8
	uint64_t unkBC0;  // BC0
	uint64_t unkBC8;  // BC8
	uint64_t unkBD0;  // BD0
	uint64_t unkBD8;  // BD8
	uint64_t unkBE0;  // BE0
	uint64_t unkBE8;  // BE8
	uint64_t unkBF0;  // BF0
	uint64_t unkBF8;  // BF8
	uint64_t unkC00;  // C00
	uint64_t unkC08;  // C08
	uint64_t unkC10;  // C10
	uint64_t unkC18;  // C18
	uint64_t unkC20;  // C20
	uint64_t unkC28;  // C28
	uint64_t unkC30;  // C30
	uint64_t unkC38;  // C38
	uint64_t unkC40;  // C40
	uint64_t unkC48;  // C48
	uint64_t unkC50;  // C50
	uint64_t unkC58;  // C58
	uint64_t unkC60;  // C60
	uint64_t unkC68;  // C68
	uint64_t unkC70;  // C70
	uint64_t unkC78;  // C78
	uint64_t unkC80;  // C80
	uint64_t unkC88;  // C88
	uint64_t unkC90;  // C90
	uint64_t unkC98;  // C98
	uint64_t unkCA0;  // CA0
	uint64_t unkCA8;  // CA8
	uint64_t unkCB0;  // CB0
	uint64_t unkCB8;  // CB8
	Lock* locks[11];  // CC0
};

void LockedProcessor::PipboyDataManager_SerializeChanges(void* a_request, bool a_flag)
{
	for (int32_t i = 0; i < 11; ++i)
		locks[i]->PipboyDataGroup_LockDataGroup();
	Process(a_request, a_flag);
	for (int32_t i = 0; i < 11; ++i)
		locks[i]->PipboyDataGroup_UnlockDataGroup();
}

// @f4 0x140c065b0  game/interface/PipboyDataManager.cpp:178
namespace ns_PipboyDataManager_LockData {
class PipboyDataManager;
extern "C" void PipboyDataGroup_LockDataGroup(void* ptr);

extern "C" void PipboyDataManager_LockData(PipboyDataManager* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        PipboyDataGroup_LockDataGroup(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace ns_PipboyDataManager_LockData

// @f4 0x140c065f0  game/interface/PipboyDataManager.cpp:187
namespace ns_PipboyDataManager_UnlockData {
class PipboyDataManager;
extern "C" void PipboyDataGroup_UnlockDataGroup(void* ptr);

extern "C" void PipboyDataManager_UnlockData(PipboyDataManager* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        PipboyDataGroup_UnlockDataGroup(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace ns_PipboyDataManager_UnlockData

// @f4 0x140c06730  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyDataManager_lambda_6c75599d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyDataManager_lambda_6c75599d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyDataManager_lambda_6c75599d_operator_call

// @f4 0x140c067b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyDataManager_lambda_b46a55ed_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyDataManager_lambda_b46a55ed_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyDataManager_lambda_b46a55ed_operator_call

// @f4 0x140c06840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyDataManager_lambda_e13de994_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyDataManager_lambda_e13de994_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyDataManager_lambda_e13de994_operator_call

// @f4 0x140c06860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyDataManager_lambda_e13de994_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyDataManager_lambda_e13de994_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyDataManager_lambda_e13de994_helper_func_cdecl

// @f4 0x140c068b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyDataManager_lambda_4b72feab_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyDataManager_lambda_4b72feab_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyDataManager_lambda_4b72feab_operator_call

// @f4 0x140c06900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyDataManager_lambda_4b72feab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyDataManager_lambda_4b72feab_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyDataManager_lambda_4b72feab_helper_func_cdecl

// @f4 0x140c06960  game/interface/PipboyObject.h:150
namespace ns_PipboyObject_CreateMember_PipboyArray {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint8_t a3, uint8_t a4);
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void* PipboyArray_ctor(void* self, void* a2);
extern "C" void PipboyObject_AddMember(void* self, void* a2, void* a3);
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

extern "C" void* PipboyObject_CreateMember_PipboyArray(void* self, void* arName)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, 0);
    void* obj;
    if (mem != nullptr) {
        obj = PipboyArray_ctor(mem, self);
    } else {
        obj = nullptr;
    }
    PipboyObject_AddMember(self, arName, obj);
    return obj;
}
}   // namespace ns_PipboyObject_CreateMember_PipboyArray

// @f4 0x140c069e0  game/interface/PipboyObject.h:150
namespace ns_PipboyObject_CreateMember_PipboyObject {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 PipboyObject_ctor(unsigned __int64, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 PipboyObject_CreateMember_PipboyObject(unsigned __int64 auiArg0, unsigned __int64 arName)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x98, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = PipboyObject_ctor(r1, auiArg0);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	PipboyObject_AddMember(auiArg0, arName, v0);
	return v0;
}
}   // namespace ns_PipboyObject_CreateMember_PipboyObject

// @f4 0x140c06a60  game/interface/PipboyDataManager.h:200
namespace ns_PipboyDataManager_ForEachDataGroup_lambda_1fad7721 {
extern "C" void PipboyDataGroup_DispatchChanges(void* ptr);

extern "C" void PipboyDataManager_ForEachDataGroup_lambda_1fad7721(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        PipboyDataGroup_DispatchChanges(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace ns_PipboyDataManager_ForEachDataGroup_lambda_1fad7721

// @f4 0x140c06aa0  game/interface/PipboyDataManager.h:200
namespace ns_PipboyDataManager_ForEachDataGroup_lambda_6c5ff0d6 {
void PipboyDataGroup_LockDataGroup(void* entry);

// src: reasoned
struct PipboyDataManager
{
    void PipboyDataManager_ForEachDataGroup_lambda_6c5ff0d6();

    uint8_t unk000[0xCC0];
    void*   entries[11]; // 0xCC0
};

// Runs the entry update on each of the eleven entries.
void PipboyDataManager::PipboyDataManager_ForEachDataGroup_lambda_6c5ff0d6()
{
    void** entry = entries;
    size_t count = 11;
    do
    {
        PipboyDataGroup_LockDataGroup(*entry);
        ++entry;
    } while (--count);
}
}   // namespace ns_PipboyDataManager_ForEachDataGroup_lambda_6c5ff0d6

// @f4 0x140c06ae0  game/interface/PipboyDataManager.h:200
namespace ns_PipboyDataManager_ForEachDataGroup_lambda_6fc0900b {
extern "C" void PipboyDataGroup_UnlockDataGroup(void* object);

// The owner keeps eleven object slots starting at +0xcc0.
// src: reasoned name
struct SlotOwner {
    char pad0[0xcc0];
    void* slots[0xb];  // +0xcc0
};

// Destroys every object slot.
// src: reasoned name
void DestroySlots(SlotOwner* self)
{
    void** slot = self->slots;
    uint64_t remaining = 0xb;
    do {
        PipboyDataGroup_UnlockDataGroup(*slot);
        ++slot;
    } while (--remaining);
}
}   // namespace ns_PipboyDataManager_ForEachDataGroup_lambda_6fc0900b

// @f4 0x140c06b20  game/interface/PipboyDataManager.h:200
struct Sub {
    void* vtable;
    void* unk08;
};

extern "C" void PipboyDataManager_ForEachDataGroup_lambda_f8f713aa(void* self, void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    Sub** arr = reinterpret_cast<Sub**>(p + 0xCC0);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    uint64_t count = 0xB;
    do {
        Sub* obj = *arr;
        uint8_t* sp = *reinterpret_cast<uint8_t**>(s);
        void** vt = *reinterpret_cast<void***>(obj);
        uint8_t value = *sp;
        typedef void (*Fn)(Sub*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj, value);
        ++arr;
    } while (--count);
}

// @f4 0x140c06b70  game/interface/PipboyDataManager.h:211
namespace ns_PipboyDataManager_ForEachDataGroupReverse_lambda_9c385617 {
// src: PDB 1.10.155

// src: PDB 1.10.155 - PipboyDataGroup::Clear
void PipboyDataGroup_Clear(PipboyDataGroup* apGroup);


// PipboyDataManager::ForEachDataGroupReverse<lambda>  // src: PDB 1.10.155
void PipboyDataManager_ForEachDataGroupReverse_lambda_9c385617(PipboyDataManager* apManager)
{
	for (int i = 10; i >= 0; --i)
	{
		PipboyDataGroup_Clear(apManager->DataGroups[i]);
	}
}
}   // namespace ns_PipboyDataManager_ForEachDataGroupReverse_lambda_9c385617

// @f4 0x140c06bb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PipboyInventoryData {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_PipboyInventoryData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PipboyInventoryData

// @f4 0x140c06c70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_PipboyObject {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_PipboyObject(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_PipboyObject

// @f4 0x140c06d30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_MagicItem_PipboyObject {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_MagicItem_PipboyObject(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MagicItem_PipboyObject

// @f4 0x140c06df0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSComponent {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSComponent(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSComponent

// @f4 0x140c06eb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_MapMarkerData {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_MapMarkerData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MapMarkerData

// @f4 0x140c06f70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSInstancedQuestObjective {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_BGSInstancedQuestObjective(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                aFunctor(table, table + 16);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSInstancedQuestObjective

// @f4 0x140c07030  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_PipboyObject {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_PipboyObject(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_PipboyObject

// @f4 0x140c070f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ActiveEffect {
struct PipboyObject;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
struct BSTSmartPointer
{
    T* ptr;
};

struct RefCounted
{
    void* vf0;
    long refCount;
};

struct BSTScatterTableEntry
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> key;
    PipboyObject* value;
    BSTScatterTableEntry* next;
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, int flags);

inline void PoolFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
}

struct BSTScatterTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    BSTScatterTableEntry* entries;
};

// src: PC_PDB_2019 0x140c070f0
void BSTScatterTableBase_KillTable_ActiveEffect(BSTScatterTable* table, void (*aFunctor)(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> const&, PipboyObject* const&), bool abFreeMemory)
{
    BSTScatterTableEntry* entry = table->entries;
    uint64_t zero = 0;
    bool freeMemory = abFreeMemory;
    void (*functor)(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> const&, PipboyObject* const&) = aFunctor;
    BSTScatterTable* self = table;

    if (entry != 0)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->next != (BSTScatterTableEntry*)zero)
                {
                    functor(entry->key, entry->value);
                    entry->next = (BSTScatterTableEntry*)zero;
                    RefCounted* ref = (RefCounted*)entry->key.ptr;
                    if (ref != 0)
                    {
                        if (_InterlockedDecrement(&ref->refCount) == 0)
                        {
                            delete reinterpret_cast<ActiveEffect*>(ref);
                        }
                    }
                }
                entry = (BSTScatterTableEntry*)((uint8_t*)entry + 0x18);
            } while (remaining != 0);
        }

        if (freeMemory)
        {
            PoolFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->count = 0;
    }

    uint32_t value = table->count;
    table->unk08 = value;
    table->unk0c = value;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ActiveEffect

// @f4 0x140c071d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_PipboyObject {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_PipboyObject(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_PipboyObject

// @f4 0x140c07290  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_int {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedStringCS_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedStringCS_int(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedStringCS_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_int

// @f4 0x140c07350  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_TESObjectREFR {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedStringCS_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedStringCS_TESObjectREFR(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedStringCS_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_TESObjectREFR

// @f4 0x140c07410  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ENUM_FORM_ID_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_ENUM_FORM_ID_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c07510  bscore/BSTArray.inl:155
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_dtor {
struct PipboyObject;  // PipboyObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_PipboyObject_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PipboyObjectPtrArray::BSTArray_PipboyObject_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_dtor

// @f4 0x140c07a00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_PipboyInventoryData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_PipboyInventoryData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_PipboyInventoryData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_PipboyInventoryData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_PipboyInventoryData

// @f4 0x140c07ac0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_PipboyObject {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_PipboyObject(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_PipboyObject

// @f4 0x140c07b80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_MagicItem_PipboyObject {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_MagicItem_PipboyObject(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_MagicItem_PipboyObject

// @f4 0x140c07c40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSComponent {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSComponent(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSComponent(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSComponent(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSComponent

// @f4 0x140c07d00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_MapMarkerData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_MapMarkerData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_MapMarkerData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_MapMarkerData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_MapMarkerData

// @f4 0x140c07dc0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSInstancedQuestObjective {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_BGSInstancedQuestObjective(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSInstancedQuestObjective(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_BGSInstancedQuestObjective(entries, entries + 16);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSInstancedQuestObjective

// @f4 0x140c07e80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_PipboyObject {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_PipboyObject(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_BSPointerHandle_PipboyObject(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_PipboyObject(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_PipboyObject

// @f4 0x140c07f50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ActiveEffect {

struct ActiveEffect
{
    virtual void unk00(int flags) = 0;

    uint32_t uiRefCount;
    uint32_t refCount;
};

struct MapEntry
{
    ActiveEffect* value;
    uint64_t unk08;
    uint64_t unk10;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* allocator;
    MapEntry* buckets;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_ActiveEffect(MapEntry* entry, uint64_t* value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BSTScatterTableBase_dtor_ActiveEffect(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    BSTScatterTableKernel_NoOpFunctor_ActiveEffect(entry, &entry->unk08);
                    ActiveEffect* value = entry->value;
                    entry->unk10 = 0;
                    if (value != 0) {
                        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ActiveEffect

// @f4 0x140c08030  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_PipboyObject {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_PipboyObject(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_PipboyObject

// @f4 0x140c08100  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_int {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedStringCS_int(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_int

// @f4 0x140c081d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_TESObjectREFR {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedStringCS_TESObjectREFR(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_TESObjectREFR

// @f4 0x140c082a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c086f0
namespace ns_PipboyInventoryData_dtor {
void BSTScatterTableBase_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy(char*);
void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);
void BSTScatterTableBase_dtor_BGSComponent(char*);
void BSTScatterTableBase_dtor_PipboyInventoryData(char*);
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorEquipManagerEvent_Event_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable[];
extern char BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable[];
extern char BSTEventSink_InventoryInterface_FavoriteChangedEvent_vftable[];
extern char BSTEventSink_HolotapeStateChanged_Event_vftable[];
extern char BSTEventSink_BGSInventoryItemEvent_Event_vftable[];
extern char BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent_vftable[];
extern char BSTEventSink_PlayerDifficultySettingChanged_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryData_dtor(char* self)
{
    BSTScatterTableBase_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy((self + 0x170));
    char* value2 = *reinterpret_cast<char**>((self + 0x150));
    if (value2 != 0) {
        BSTArrayHeapAllocator_Deallocate((self + 0x150));
        *reinterpret_cast<uint32_t*>((self + 0x160)) = 0;
    }
    BSTArrayBase_dtor((self + 0x160));
    BSTArrayHeapAllocator_dtor((self + 0x150));
    BSTScatterTableBase_dtor_BGSComponent((self + 0x128));
    BSTScatterTableBase_dtor_PipboyInventoryData((self + 0xF8));
    *reinterpret_cast<char**>((self + 0xE0)) = BSTEventSink_PlayerDifficultySettingChanged_Event_vftable;
    *reinterpret_cast<char**>((self + 0xD8)) = BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent_vftable;
    *reinterpret_cast<char**>((self + 0xD0)) = BSTEventSink_BGSInventoryItemEvent_Event_vftable;
    *reinterpret_cast<char**>((self + 0xC8)) = BSTEventSink_HolotapeStateChanged_Event_vftable;
    *reinterpret_cast<char**>((self + 0xC0)) = BSTEventSink_InventoryInterface_FavoriteChangedEvent_vftable;
    *reinterpret_cast<char**>((self + 0xB8)) = BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable;
    *reinterpret_cast<char**>((self + 0xB0)) = BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable;
    *reinterpret_cast<char**>((self + 0xA8)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>((self + 0xA0)) = BSTEventSink_ActorEquipManagerEvent_Event_vftable;
    *reinterpret_cast<char**>((self + 0x98)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>(self) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyInventoryData_dtor

// @f4 0x140c08810
namespace ns_PipboyLogData_dtor {
extern "C" void BSTScatterTableBase_dtor_BSFixedString_PipboyObject(void* self);
extern "C" void BSTEventSource_PipboyValueChangedEvent_dtor(void* self);
extern "C" void* BSTEventSink_TESTrackedStatsEvent_vftable;
extern "C" void* PipboyDataGroup_vftable;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);

extern "C" void PipboyLogData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_BSFixedString_PipboyObject(p + 0xB0);
    *reinterpret_cast<void**>(p + 0x98) = &BSTEventSink_TESTrackedStatsEvent_vftable;
    *reinterpret_cast<void**>(p) = &PipboyDataGroup_vftable;
    DeleteCriticalSection(p + 0x60);
    BSTEventSource_PipboyValueChangedEvent_dtor(p + 8);
}
}   // namespace ns_PipboyLogData_dtor

// @f4 0x140c08860
namespace ns_PipboyMapData_dtor {
void BSTScatterTableBase_dtor_BSPointerHandle_PipboyObject(char*);
void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);
void BSTScatterTableBase_dtor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(char*);
void BSTScatterTableBase_dtor_MapMarkerData(char*);
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_TravelMarkerStateChange_Event_vftable[];
extern char BSTEventSink_PlayerUpdateEvent_vftable[];
extern char BSTEventSink_BGSActorCellEvent_vftable[];
extern char BSTEventSink_TESQuestEvent_Event_vftable[];
extern char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern char BSTEventSink_CustomMarkerUpdate_Event_vftable[];
extern char BSTEventSink_LocationMarkerArrayUpdate_Event_vftable[];
extern char BSTEventSink_LocalMapCameraUpdate_Event_vftable[];
extern char BSTEventSink_TESLocationClearedEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMapData_dtor(char* self)
{
    BSTScatterTableBase_dtor_BSPointerHandle_PipboyObject((self + 0x1B8));
    BSTScatterTableBase_dtor_BSPointerHandle_PipboyObject((self + 0x188));
    char* value3 = *reinterpret_cast<char**>((self + 0x168));
    if (value3 != 0) {
        BSTArrayHeapAllocator_Deallocate((self + 0x168));
        *reinterpret_cast<uint32_t*>((self + 0x178)) = 0;
    }
    BSTArrayBase_dtor((self + 0x178));
    BSTArrayHeapAllocator_dtor((self + 0x168));
    char* value8 = *reinterpret_cast<char**>((self + 0x150));
    if (value8 != 0) {
        BSTArrayHeapAllocator_Deallocate((self + 0x150));
        *reinterpret_cast<uint32_t*>((self + 0x160)) = 0;
    }
    BSTArrayBase_dtor((self + 0x160));
    BSTArrayHeapAllocator_dtor((self + 0x150));
    BSTScatterTableBase_dtor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR((self + 0x128));
    BSTScatterTableBase_dtor_MapMarkerData((self + 0xF8));
    *reinterpret_cast<char**>((self + 0xE0)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>((self + 0xD8)) = BSTEventSink_TESLocationClearedEvent_vftable;
    *reinterpret_cast<char**>((self + 0xD0)) = BSTEventSink_LocalMapCameraUpdate_Event_vftable;
    *reinterpret_cast<char**>((self + 0xC8)) = BSTEventSink_LocationMarkerArrayUpdate_Event_vftable;
    *reinterpret_cast<char**>((self + 0xC0)) = BSTEventSink_CustomMarkerUpdate_Event_vftable;
    *reinterpret_cast<char**>((self + 0xB8)) = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    *reinterpret_cast<char**>((self + 0xB0)) = BSTEventSink_TESQuestEvent_Event_vftable;
    *reinterpret_cast<char**>((self + 0xA8)) = BSTEventSink_BGSActorCellEvent_vftable;
    *reinterpret_cast<char**>((self + 0xA0)) = BSTEventSink_PlayerUpdateEvent_vftable;
    *reinterpret_cast<char**>((self + 0x98)) = BSTEventSink_TravelMarkerStateChange_Event_vftable;
    *reinterpret_cast<char**>(self) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyMapData_dtor

// @f4 0x140c089c0
namespace ns_PipboyPerksData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;

    void Destroy()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct PipboyPerksData
{
    void* vtable;
    uint8_t unk08[0x58];
    CRITICAL_SECTION criticalSection;
    uint8_t unk88[0x10];
    void* eventSinkVtable;
    uint8_t unkA0[8];
    HeapArray PerkChainRoots;
    HeapArray PerksArray;
};

void BSTEventSource_PipboyValueChangedEvent_dtor(void* subObject);

extern void* BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable[];
extern void* PipboyDataGroup_vftable[];
extern void (*imp_DeleteCriticalSection)(CRITICAL_SECTION*);

void PipboyPerksData_dtor(PipboyPerksData* obj)
{
    obj->PerksArray.Destroy();
    obj->PerkChainRoots.Destroy();
    obj->eventSinkVtable = BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable;
    obj->vtable = PipboyDataGroup_vftable;
    imp_DeleteCriticalSection(&obj->criticalSection);
    BSTEventSource_PipboyValueChangedEvent_dtor(&obj->unk08);
}
}   // namespace ns_PipboyPerksData_dtor

// @f4 0x140c08a80
namespace ns_PipboyPlayerInfoData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char BSTEventSink_PlayerActiveEffectChanged_Event_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorEquipManagerEvent_Event_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable[];
extern char BSTEventSink_BGSInventoryItemEvent_Event_vftable[];
extern char BSTEventSink_PlayerDifficultySettingChanged_Event_vftable[];
extern char BSTEventSink_PlayerUpdateEvent_vftable[];
extern char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern char BSTEventSink_LevelIncrease_Event_vftable[];
extern char BSTEventSink_PerkPointIncreaseEvent_vftable[];
extern char BSTEventSink_HourPassed_Event_vftable[];
extern char BSTEventSink_SPECIALMenuEvent_NameChangedEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyPlayerInfoData_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x60) + 0x98)) = BSTEventSink_PlayerDifficultySettingChanged_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x90)) = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x88)) = BSTEventSink_PlayerActiveEffectChanged_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x80)) = BSTEventSink_BGSInventoryItemEvent_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x78)) = BSTEventSink_PlayerUpdateEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x70)) = BSTEventSink_SPECIALMenuEvent_NameChangedEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x68)) = BSTEventSink_HourPassed_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x60)) = BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x58)) = BSTEventSink_PerkPointIncreaseEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x50)) = BSTEventSink_LevelIncrease_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x48)) = BSTEventSink_ActorEquipManagerEvent_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x40)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x38)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyPlayerInfoData_dtor

// @f4 0x140c08b50
namespace ns_PipboyQuestData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
void BSTScatterTableBase_dtor_BGSInstancedQuestObjective(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_TESQuestEvent_Event_vftable[];
extern char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyQuestData_dtor(char* self)
{
    BSTScatterTableBase_dtor_BGSInstancedQuestObjective((self + 0xC0));
    *reinterpret_cast<char**>((self + 0xA0)) = BSTEventSink_TESQuestEvent_Event_vftable;
    *reinterpret_cast<char**>((self + 0x98)) = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    *reinterpret_cast<char**>(self) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyQuestData_dtor

// @f4 0x140c08bb0
namespace ns_PipboyRadioData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable[];
extern char BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyRadioData_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x60) + 0x40)) = BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x38)) = BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyRadioData_dtor

// @f4 0x140c08c00
namespace ns_PipboySpecialData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboySpecialData_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x60) + 0x38)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboySpecialData_dtor

// @f4 0x140c08c40
namespace ns_PipboyStatsData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
void BSTScatterTableBase_dtor_MagicItem_PipboyObject(char*);
void BSTScatterTableBase_dtor_ActiveEffect(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char BSTEventSink_PlayerActiveEffectChanged_Event_vftable[];
extern char BSTEventSink_ConditionBoyEvent_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_BGSInventoryItemEvent_Event_vftable[];
extern char BSTEventSink_ActorItemEquipped_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyStatsData_dtor(char* self)
{
    BSTScatterTableBase_dtor_ActiveEffect((self + 0x110));
    BSTScatterTableBase_dtor_MagicItem_PipboyObject((self + 0xE0));
    *reinterpret_cast<char**>((self + 0xC0)) = BSTEventSink_BGSInventoryItemEvent_Event_vftable;
    *reinterpret_cast<char**>((self + 0xB8)) = BSTEventSink_ActorItemEquipped_Event_vftable;
    *reinterpret_cast<char**>((self + 0xB0)) = BSTEventSink_ConditionBoyEvent_vftable;
    *reinterpret_cast<char**>((self + 0xA8)) = BSTEventSink_PlayerActiveEffectChanged_Event_vftable;
    *reinterpret_cast<char**>((self + 0xA0)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>((self + 0x98)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(self) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyStatsData_dtor

// @f4 0x140c08ce0
namespace ns_PipboyStatusData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char BSTEventSink_MenuOpenCloseEvent_vftable[];
extern char BSTEventSink_VATSEvents_ModeChange_vftable[];
extern char BSTEventSink_UserEventEnabledEvent_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_PlayerLifeStateChanged_Event_vftable[];
extern char BSTEventSink_PlayerInDialogueChanged_Event_vftable[];
extern char BSTEventSink_LoadingStatusChanged_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyStatusData_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x60) + 0x68)) = BSTEventSink_UserEventEnabledEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x60)) = BSTEventSink_VATSEvents_ModeChange_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x58)) = BSTEventSink_LoadingStatusChanged_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x50)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x48)) = BSTEventSink_MenuOpenCloseEvent_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x40)) = BSTEventSink_PlayerInDialogueChanged_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) + 0x38)) = BSTEventSink_PlayerLifeStateChanged_Event_vftable;
    *reinterpret_cast<char**>(((self + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyStatusData_dtor

// @f4 0x140c08d60
namespace ns_PipboyWorkshopData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
void BSTScatterTableBase_dtor_uint_PipboyObject(char*);
void BSTScatterTableBase_dtor_BSFixedStringCS_int(char*);
void BSTScatterTableBase_dtor_BSFixedStringCS_TESObjectREFR(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_Workshop_WorkshopModeEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyWorkshopData_dtor(char* self)
{
    BSTScatterTableBase_dtor_BSFixedStringCS_TESObjectREFR((self + 0x118));
    BSTScatterTableBase_dtor_BSFixedStringCS_int((self + 0xE8));
    BSTScatterTableBase_dtor_uint_PipboyObject((self + 0xB8));
    *reinterpret_cast<char**>((self + 0xA0)) = BSTEventSink_Workshop_WorkshopModeEvent_vftable;
    *reinterpret_cast<char**>((self + 0x98)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(self) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((self + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((self + 0x8));
}
}   // namespace ns_PipboyWorkshopData_dtor

// @f4 0x140c08dd0
namespace ns_BSTEventSink_scalar_deleting_dtor_ActorValueEvents {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UActorValueChangedEvent@ActorValueEvents@@@@)
template <>
class BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorValueEvents::ActorValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorValueEvents::ActorValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ActorValueEvents::ActorValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ActorValueEvents

// @f4 0x140c08e20
namespace ns_BSTEventSink_BGSActorCellEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorCellEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorCellEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorCellEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSActorCellEvent_scalar_deleting_dtor

// @f4 0x140c08e70
namespace ns_BSTEventSink_scalar_deleting_dtor_FavoriteMgr_Events {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FavoriteMgr_Events {
    struct ComponentFavoriteEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UComponentFavoriteEvent@FavoriteMgr_Events@@@@)
template <>
class BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>* object, unsigned int flags)
{
    object->BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_FavoriteMgr_Events

// @f4 0x140c08ec0
namespace ns_BSTEventSink_ActorEquipManagerEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorEquipManagerEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorEquipManagerEvent@@@@)
template <>
class BSTEventSink<ActorEquipManagerEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorEquipManagerEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorEquipManagerEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorEquipManagerEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ActorEquipManagerEvent_Event_scalar_deleting_dtor

// @f4 0x140c08f10
namespace ns_BSTEventSink_ActorItemEquipped_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorItemEquipped {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorItemEquipped@@@@)
template <>
class BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorItemEquipped::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorItemEquipped::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorItemEquipped::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ActorItemEquipped_Event_scalar_deleting_dtor

// @f4 0x140c08f60
namespace ns_BSTEventSink_BGSInventoryItemEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BGSInventoryItemEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BGSInventoryItemEvent@@@@)
template <>
class BSTEventSink<BGSInventoryItemEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSInventoryItemEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSInventoryItemEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BGSInventoryItemEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSInventoryItemEvent_Event_scalar_deleting_dtor

// @f4 0x140c08fb0
namespace ns_BSTEventSink_CustomMarkerUpdate_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CustomMarkerUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CustomMarkerUpdate@@@@)
template <>
class BSTEventSink<CustomMarkerUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CustomMarkerUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CustomMarkerUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CustomMarkerUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_CustomMarkerUpdate_Event_scalar_deleting_dtor

// @f4 0x140c09000
namespace ns_BSTEventSink_HolotapeStateChanged_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace HolotapeStateChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HolotapeStateChanged@@@@)
template <>
class BSTEventSink<HolotapeStateChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<HolotapeStateChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<HolotapeStateChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<HolotapeStateChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_HolotapeStateChanged_Event_scalar_deleting_dtor

// @f4 0x140c09050
namespace ns_BSTEventSink_HourPassed_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace HourPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HourPassed@@@@)
template <>
class BSTEventSink<HourPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<HourPassed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<HourPassed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<HourPassed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_HourPassed_Event_scalar_deleting_dtor

// @f4 0x140c090a0
namespace ns_BSTEventSink_LevelIncrease_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace LevelIncrease {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LevelIncrease@@@@)
template <>
class BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LevelIncrease::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LevelIncrease::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LevelIncrease::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_LevelIncrease_Event_scalar_deleting_dtor

// @f4 0x140c090f0
namespace ns_BSTEventSink_LoadingStatusChanged_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace LoadingStatusChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LoadingStatusChanged@@@@)
template <>
class BSTEventSink<LoadingStatusChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LoadingStatusChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LoadingStatusChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LoadingStatusChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_LoadingStatusChanged_Event_scalar_deleting_dtor

// @f4 0x140c09140
namespace ns_BSTEventSink_LocalMapCameraUpdate_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace LocalMapCameraUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocalMapCameraUpdate@@@@)
template <>
class BSTEventSink<LocalMapCameraUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocalMapCameraUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocalMapCameraUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocalMapCameraUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_LocalMapCameraUpdate_Event_scalar_deleting_dtor

// @f4 0x140c09190
namespace ns_BSTEventSink_LocationMarkerArrayUpdate_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace LocationMarkerArrayUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocationMarkerArrayUpdate@@@@)
template <>
class BSTEventSink<LocationMarkerArrayUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocationMarkerArrayUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocationMarkerArrayUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocationMarkerArrayUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_LocationMarkerArrayUpdate_Event_scalar_deleting_dtor

// @f4 0x140c091e0
namespace ns_BSTEventSink_PlayerCharacterQuestEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PlayerCharacterQuestEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerCharacterQuestEvent@@@@)
template <>
class BSTEventSink<PlayerCharacterQuestEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerCharacterQuestEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerCharacterQuestEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerCharacterQuestEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PlayerCharacterQuestEvent_Event_scalar_deleting_dtor

// @f4 0x140c09230
namespace ns_BSTEventSink_PlayerDifficultySettingChanged_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PlayerDifficultySettingChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerDifficultySettingChanged@@@@)
template <>
class BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerDifficultySettingChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerDifficultySettingChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerDifficultySettingChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PlayerDifficultySettingChanged_Event_scalar_deleting_dtor

// @f4 0x140c09280
namespace ns_BSTEventSink_PlayerInDialogueChanged_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PlayerInDialogueChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerInDialogueChanged@@@@)
template <>
class BSTEventSink<PlayerInDialogueChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerInDialogueChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerInDialogueChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerInDialogueChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PlayerInDialogueChanged_Event_scalar_deleting_dtor

// @f4 0x140c092d0
namespace ns_BSTEventSink_PlayerLifeStateChanged_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PlayerLifeStateChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerLifeStateChanged@@@@)
template <>
class BSTEventSink<PlayerLifeStateChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerLifeStateChanged::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerLifeStateChanged::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerLifeStateChanged::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PlayerLifeStateChanged_Event_scalar_deleting_dtor

// @f4 0x140c09320
namespace ns_BSTEventSink_TESQuestEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TESQuestEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TESQuestEvent@@@@)
template <>
class BSTEventSink<TESQuestEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESQuestEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESQuestEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<TESQuestEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_TESQuestEvent_Event_scalar_deleting_dtor

// @f4 0x140c09370
namespace ns_BSTEventSink_TravelMarkerStateChange_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TravelMarkerStateChange {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TravelMarkerStateChange@@@@)
template <>
class BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TravelMarkerStateChange::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TravelMarkerStateChange::Event>* object, unsigned int flags)
{
    object->BSTEventSink<TravelMarkerStateChange::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_TravelMarkerStateChange_Event_scalar_deleting_dtor

// @f4 0x140c093c0
namespace ns_BSTEventSink_scalar_deleting_dtor_InventoryInterface {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace InventoryInterface {
    struct FavoriteChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UFavoriteChangedEvent@InventoryInterface@@@@)
template <>
class BSTEventSink<InventoryInterface::FavoriteChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InventoryInterface::FavoriteChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InventoryInterface::FavoriteChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<InventoryInterface::FavoriteChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_InventoryInterface

// @f4 0x140c09410
namespace ns_BSTEventSink_SPECIALMenuEvent_NameChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace SPECIALMenuEvent {
    struct NameChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UNameChangedEvent@SPECIALMenuEvent@@@@)
template <>
class BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SPECIALMenuEvent::NameChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<SPECIALMenuEvent::NameChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_SPECIALMenuEvent_NameChangedEvent_scalar_deleting_dtor

// @f4 0x140c09460
namespace ns_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPerkEntryUpdatedEvent@PerkValueEvents@@@@)
template <>
class BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_scalar_deleting_dtor

// @f4 0x140c094b0
namespace ns_BSTEventSink_PerkPointIncreaseEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PerkPointIncreaseEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPerkPointIncreaseEvent@@@@)
template <>
class BSTEventSink<PerkPointIncreaseEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkPointIncreaseEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkPointIncreaseEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PerkPointIncreaseEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PerkPointIncreaseEvent_scalar_deleting_dtor

// @f4 0x140c09500
namespace ns_BSTEventSink_PerkValueEvents_PerkValueChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PerkValueEvents {
    struct PerkValueChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPerkValueChangedEvent@PerkValueEvents@@@@)
template <>
class BSTEventSink<PerkValueEvents::PerkValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkValueEvents::PerkValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkValueEvents::PerkValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PerkValueEvents::PerkValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PerkValueEvents_PerkValueChangedEvent_scalar_deleting_dtor

// @f4 0x140c09550
namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyFrequencyDetectionEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace RadioManager {
    struct PipboyFrequencyDetectionEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyFrequencyDetectionEvent@RadioManager@@@@)
template <>
class BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>* object, unsigned int flags)
{
    object->BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyFrequencyDetectionEvent

// @f4 0x140c095a0
namespace ns_BSTEventSink_RadioManager_PipboyRadioTuningEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace RadioManager {
    struct PipboyRadioTuningEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyRadioTuningEvent@RadioManager@@@@)
template <>
class BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<RadioManager::PipboyRadioTuningEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<RadioManager::PipboyRadioTuningEvent>* object, unsigned int flags)
{
    object->BSTEventSink<RadioManager::PipboyRadioTuningEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_RadioManager_PipboyRadioTuningEvent_scalar_deleting_dtor

// @f4 0x140c095f0
namespace ns_BSTEventSink_PlayerUpdateEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PlayerUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPlayerUpdateEvent@@@@)
template <>
class BSTEventSink<PlayerUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PlayerUpdateEvent_scalar_deleting_dtor

// @f4 0x140c09640
namespace ns_BSTEventSink_TESLocationClearedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct TESLocationClearedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLocationClearedEvent@@@@)
template <>
class BSTEventSink<TESLocationClearedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLocationClearedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLocationClearedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLocationClearedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_TESLocationClearedEvent_scalar_deleting_dtor

// @f4 0x140c09690
namespace ns_BSTEventSink_TESTrackedStatsEvent_scalar_deleting_dtor {
struct TESTrackedStatsEvent;
struct MemoryManager;
struct TrackedStatsEventSink;

struct TrackedStatsSinkVTable
{
    TrackedStatsEventSink* (*destroy)(TrackedStatsEventSink* sink, uint32_t flags);
    uint32_t (*process)(TrackedStatsEventSink* sink, const TESTrackedStatsEvent& event, void* source);
};

struct TrackedStatsEventSink
{
    const TrackedStatsSinkVTable* vtable;
};

extern const TrackedStatsSinkVTable BSTEventSink_TESTrackedStatsEvent_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

TrackedStatsEventSink* BSTEventSink_TESTrackedStatsEvent_scalar_deleting_dtor(TrackedStatsEventSink* sink, uint32_t flags)
{
    sink->vtable = &BSTEventSink_TESTrackedStatsEvent_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESTrackedStatsEvent_scalar_deleting_dtor

// @f4 0x140c096e0
namespace ns_BSTEventSink_Workshop_WorkshopModeEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct WorkshopModeEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UWorkshopModeEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::WorkshopModeEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::WorkshopModeEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::WorkshopModeEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::WorkshopModeEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_WorkshopModeEvent_scalar_deleting_dtor

// @f4 0x140c09730
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PipboyInventoryData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_PipboyInventoryData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PipboyInventoryData

// @f4 0x140c09780
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PipboyObject_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_PipboyObject_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PipboyObject_BSTScatterTableDefaultKVStorage

// @f4 0x140c097d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicItem_PipboyObject {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_MagicItem_PipboyObject(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicItem_PipboyObject

// @f4 0x140c09820
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSComponent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSComponent(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSComponent

// @f4 0x140c09870
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MapMarkerData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_MapMarkerData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MapMarkerData

// @f4 0x140c098c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSInstancedQuestObjective {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSInstancedQuestObjective(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSInstancedQuestObjective

// @f4 0x140c09910
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_PipboyObject {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_PipboyObject(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_PipboyObject

// @f4 0x140c09960
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ActiveEffect {
struct Object;
struct ActiveEffect;

struct Object
{
    ActiveEffect* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct ActiveEffect
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_ActiveEffect(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m0 != 0)
    {
        ActiveEffect* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ActiveEffect

// @f4 0x140c099e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_PipboyObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_PipboyObject(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_PipboyObject

// @f4 0x140c09a40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_int(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_int

// @f4 0x140c09aa0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_TESObjectREFR(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_TESObjectREFR

// @f4 0x140c09b00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c09b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_Clear {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PipboyObjectPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_Clear

// @f4 0x140c09b80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PipboyInventoryData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PipboyInventoryData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PipboyInventoryData

// @f4 0x140c09bc0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_PipboyObject(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140c09c00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicItem_PipboyObject {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_MagicItem_PipboyObject(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicItem_PipboyObject

// @f4 0x140c09c40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSComponent {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSComponent(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSComponent

// @f4 0x140c09c80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_MapMarkerData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_MapMarkerData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_MapMarkerData

// @f4 0x140c09cc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSInstancedQuestObjective {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSInstancedQuestObjective(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSInstancedQuestObjective

// @f4 0x140c09d00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_PipboyObject {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_PipboyObject(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_PipboyObject

// @f4 0x140c09d40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ActiveEffect {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ActiveEffect(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ActiveEffect

// @f4 0x140c09d80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_PipboyObject {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_PipboyObject(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_PipboyObject

// @f4 0x140c09dc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_int {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_int(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_int

// @f4 0x140c09e00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_TESObjectREFR {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_TESObjectREFR(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_TESObjectREFR

// @f4 0x140c09e40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ENUM_FORM_ID_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ENUM_FORM_ID_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c09f70  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyInventoryData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PipboyInventoryData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyInventoryData

// @f4 0x140c09f80  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_PipboyObject

// @f4 0x140c09f90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject

// @f4 0x140c09fa0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSComponent {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSComponent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSComponent

// @f4 0x140c09fb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_MapMarkerData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MapMarkerData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MapMarkerData

// @f4 0x140c09fc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSInstancedQuestObjective {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSInstancedQuestObjective()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSInstancedQuestObjective

// @f4 0x140c09fd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_PipboyObject {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_PipboyObject()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_PipboyObject

// @f4 0x140c09fe0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ActiveEffect {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ActiveEffect()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ActiveEffect

// @f4 0x140c09ff0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject

// @f4 0x140c0a000  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int

// @f4 0x140c0a010  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_TESObjectREFR

// @f4 0x140c0a020  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c0a030  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_int_PipboyInventoryData_ItemEntry_QKey(void* object)
{
    return object;
}

// @f4 0x140c0a040  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_unsigned_int_PipboyObject_QKey(void* object)
{
    return object;
}

// @f4 0x140c0a050  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_MagicItem_PipboyObject_QKey(void* object)
{
    return object;
}

// @f4 0x140c0a060  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_BGSComponent_PipboyObject_QKey(void* object)
{
    return object;
}

// @f4 0x140c0a070  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_TESQuest(void* object)
{
    return object;
}

// @f4 0x140c0a080  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_ActiveEffect(void* object)
{
    return object;
}

// @f4 0x140c0a090  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_BSFixedString_PipboyObject_QKey(void* object)
{
    return object;
}

// @f4 0x140c0a0a0  bscore/BSTScatterTable.h:1615
// Returns the object it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_int(void* object)
{
    return object;
}

// @f4 0x140c0a0b0  bscore/BSTScatterTable.h:1615
// Returns the object it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSFixedStringCS_TESObjectREFR(void* object)
{
    return object;
}

// @f4 0x140c0a0c0  bscore/BSTScatterTable.h:77
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey_PipboyInventoryData(void* object)
{
    return object;
}

// @f4 0x140c0a0d0  bscore/BSTScatterTable.h:77
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_uint_PipboyObject(void* object)
{
    return object;
}

// @f4 0x140c0a0e0  bscore/BSTScatterTable.h:77
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_MagicItem(void* object)
{
    return object;
}

// @f4 0x140c0a0f0  bscore/BSTScatterTable.h:77
// src: reasoned name: returns the identical pointer value.
void *IdentityValue(void *value) { return value; }

// @f4 0x140c0a100  bscore/BSTScatterTable.h:77
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_BGSInstancedQuestObjective(void* object)
{
    return object;
}

// @f4 0x140c0a110  bscore/BSTScatterTable.h:77
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_ActiveEffect(void* object)
{
    return object;
}

// @f4 0x140c0a120  bscore/BSTScatterTable.h:77
// Returns the object it was given; no other state is read.
void* BSTScatterTableEntry_QKey_BSFixedString_PipboyObject(void* object)
{
    return object;
}

// @f4 0x140c0a130  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void *BSTScatterTableEntry_QKey_BSFixedStringCS_int(void *value)
{
    return value;
}

// @f4 0x140c0a140  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void *BSTScatterTableEntry_QKey_BSFixedStringCS_TESObjectREFR(void *value)
{
    return value;
}

// @f4 0x140c0a150  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void *BSTScatterTableEntry_ENUM_FORM_ID_ENUM_FORM_ID_BSTSetKeyValuePolicy_QKey(void *value)
{
    return value;
}

// @f4 0x140c0a160  bscore/bstset.h:32
// Returns its argument unchanged.
void *BSTSetKeyValuePolicy_ENUM_FORM_ID_ENUM_FORM_ID_QKey(void *value)
{
    return value;
}

// @f4 0x140c0a170  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_int_PipboyInventoryData_ItemEntry_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_int_PipboyInventoryData_ItemEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_int_PipboyInventoryData_ItemEntry_QValue

// @f4 0x140c0a180  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_PipboyObject_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_PipboyObject_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_PipboyObject_QValue

// @f4 0x140c0a190  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_MagicItem_PipboyObject_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_MagicItem_PipboyObject_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_MagicItem_PipboyObject_QValue

// @f4 0x140c0a1a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BGSComponent_PipboyObject_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BGSComponent_PipboyObject_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSComponent_PipboyObject_QValue

// @f4 0x140c0a1b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESQuest {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableDefaultKVStorage_QValue_TESQuest(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESQuest

// @f4 0x140c0a1c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_ActiveEffect {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_ActiveEffect(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_ActiveEffect

// @f4 0x140c0a1d0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_PipboyObject_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_PipboyObject_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_PipboyObject_QValue

// @f4 0x140c0a1e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFixedStringCS_int {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSFixedStringCS_int(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFixedStringCS_int

// @f4 0x140c0a1f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFixedStringCS_TESObjectREFR {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSFixedStringCS_TESObjectREFR(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFixedStringCS_TESObjectREFR

// @f4 0x140c0a200  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_PipboyInventoryData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_PipboyInventoryData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_PipboyInventoryData

// @f4 0x140c0a210  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint_PipboyObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint_PipboyObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_PipboyObject

// @f4 0x140c0a220  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_MagicItem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_MagicItem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_MagicItem

// @f4 0x140c0a230  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSComponent {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSComponent(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSComponent

// @f4 0x140c0a240  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSInstancedQuestObjective {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableEntry_QValue_BGSInstancedQuestObjective(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSInstancedQuestObjective

// @f4 0x140c0a250  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ActiveEffect {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_ActiveEffect(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ActiveEffect

// @f4 0x140c0a260  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_PipboyObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedString_PipboyObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_PipboyObject

// @f4 0x140c0a270  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedStringCS_int {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedStringCS_int(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedStringCS_int

// @f4 0x140c0a280  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedStringCS_TESObjectREFR {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedStringCS_TESObjectREFR(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedStringCS_TESObjectREFR

// @f4 0x140c0a290  bscore/BSTScatterTable.h:78
// Returns its argument unchanged.
void *BSTScatterTableEntry_QValue_ENUM_FORM_ID_BSTSetKeyValuePolicy(void *value)
{
    return value;
}

// @f4 0x140c0a2a0  bscore/bstset.h:33
// Returns its argument unchanged.
void *BSTSetKeyValuePolicy_ENUM_FORM_ID_ENUM_FORM_ID_QValue(void *value)
{
    return value;
}

// @f4 0x140c0a2b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PipboyValueChangedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PipboyValueChangedEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_PipboyValueChangedEvent_RegisterSink

// @f4 0x140c0a460  bscore/bstevent.h:166
namespace ns_BSTEventSource_PipboyValueChangedEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PipboyValueChangedEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_PipboyValueChangedEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PipboyValueChangedEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_PipboyValueChangedEvent_UnregisterSink

// @f4 0x142a8e8e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyDataManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyDataManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyDataManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyDataManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyDataManager

// @f4 0x142a8e910  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyDataManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8e920  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8e970  game/interface/PipboyDataManager.cpp:31
namespace ns_init_PipboyDataManager_LogObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_LogObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_LogObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLogFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_LogObjectKeySC, "Log");
    atexit_atonexit(atexit_PipboyDataManager_LogObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_LogObjectKeySC

// @f4 0x142a8e9a0  game/interface/PipboyDataManager.cpp:32
namespace ns_init_PipboyDataManager_MapObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_MapObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_MapObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMapFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_MapObjectKeySC, "Map");
    atexit_atonexit(atexit_PipboyDataManager_MapObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_MapObjectKeySC

// @f4 0x142a8ea00  game/interface/PipboyDataManager.cpp:39
namespace ns_init_PipboyDataManager_PerksObjectKeySC {
struct BSFixedString;
extern BSFixedString PipboyDataManager_PerksObjectKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyDataManager_PerksObjectKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "Perks" string and schedules its release.  src: STRING "Perks"
int init_PipboyDataManager_PerksObjectKeySC()
{
    BSFixedString_ctor_char(&PipboyDataManager_PerksObjectKeySC, "Perks");
    return atexit_atonexit(atexit_PipboyDataManager_PerksObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_PerksObjectKeySC

// @f4 0x142a8ea30  game/interface/PipboyDataManager.cpp:36
namespace ns_init_PipboyDataManager_PlayerInfoObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_PlayerInfoObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_PlayerInfoObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializePlayerInfoFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_PlayerInfoObjectKeySC, "PlayerInfo");
    atexit_atonexit(atexit_PipboyDataManager_PlayerInfoObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_PlayerInfoObjectKeySC

// @f4 0x142a8ea60  game/interface/PipboyDataManager.cpp:37
namespace ns_init_PipboyDataManager_PlayerInventoryObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_PlayerInventoryObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_PlayerInventoryObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInventoryFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_PlayerInventoryObjectKeySC, "Inventory");
    atexit_atonexit(atexit_PipboyDataManager_PlayerInventoryObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_PlayerInventoryObjectKeySC

// @f4 0x142a8ea90  game/interface/PipboyDataManager.cpp:34
namespace ns_init_PipboyDataManager_QuestObjectKeySC {
struct BSFixedString;
extern BSFixedString PipboyDataManager_QuestObjectKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyDataManager_QuestObjectKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "Quests" string and schedules its release.  src: STRING "Quests"
int init_PipboyDataManager_QuestObjectKeySC()
{
    BSFixedString_ctor_char(&PipboyDataManager_QuestObjectKeySC, "Quests");
    return atexit_atonexit(atexit_PipboyDataManager_QuestObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_QuestObjectKeySC

// @f4 0x142a8eac0  game/interface/PipboyDataManager.cpp:33
namespace ns_init_PipboyDataManager_RadioObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_RadioObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_RadioObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadioFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_RadioObjectKeySC, "Radio");
    atexit_atonexit(atexit_PipboyDataManager_RadioObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_RadioObjectKeySC

// @f4 0x142a8eaf0  game/interface/PipboyDataManager.cpp:40
namespace ns_init_PipboyDataManager_SpecialObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_SpecialObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_SpecialObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSpecialFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_SpecialObjectKeySC, "Special");
    atexit_atonexit(atexit_PipboyDataManager_SpecialObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_SpecialObjectKeySC

// @f4 0x142a8eb20  game/interface/PipboyDataManager.cpp:35
namespace ns_init_PipboyDataManager_StatsObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_StatsObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_StatsObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStatsFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_StatsObjectKeySC, "Stats");
    atexit_atonexit(atexit_PipboyDataManager_StatsObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_StatsObjectKeySC

// @f4 0x142a8eb50  game/interface/PipboyDataManager.cpp:41
namespace ns_init_PipboyDataManager_StatusObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_StatusObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_StatusObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStatusFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_StatusObjectKeySC, "Status");
    atexit_atonexit(atexit_PipboyDataManager_StatusObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_StatusObjectKeySC

// @f4 0x142a8eb80  game/interface/PipboyDataManager.cpp:38
namespace ns_init_PipboyDataManager_WorkshopObjectKeySC {
class BSFixedString;

extern BSFixedString PipboyDataManager_WorkshopObjectKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyDataManager_WorkshopObjectKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopFixedString()
{
    BSFixedString_ctor_char(&PipboyDataManager_WorkshopObjectKeySC, "Workshop");
    atexit_atonexit(atexit_PipboyDataManager_WorkshopObjectKeySC);
}
}   // namespace ns_init_PipboyDataManager_WorkshopObjectKeySC

// @f4 0x142a8ebb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyDataManager {
extern float DEG_1_PipboyDataManager;
extern float DEG_15_PipboyDataManager;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyDataManager()
{
    DEG_15_PipboyDataManager = DEG_1_PipboyDataManager * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyDataManager

// @f4 0x142a8ebd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyDataManager {
extern float DEG_TO_RAD_PipboyDataManager;
extern float DEG_1_PipboyDataManager;

void init_DEG_1_PipboyDataManager()
{
    DEG_1_PipboyDataManager = DEG_TO_RAD_PipboyDataManager;
}
}   // namespace ns_init_DEG_1_PipboyDataManager

// @f4 0x142a8ebf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyDataManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyDataManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyDataManager, 0);
}

// @f4 0x142a8ec00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyDataManager {
extern float fHk2BSScaleSC_PipboyDataManager;
extern float fBS2HkScaleSC_PipboyDataManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyDataManager()
{
    fBS2HkScaleSC_PipboyDataManager = 1.0f / fHk2BSScaleSC_PipboyDataManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyDataManager

// @f4 0x142a8ec20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyDataManager {
extern float DEG_15_PipboyDataManager;
extern float fMaxAngleToConsiderForwardC_PipboyDataManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyDataManager()
{
    fMaxAngleToConsiderForwardC_PipboyDataManager = DEG_15_PipboyDataManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyDataManager

// @f4 0x142a8ec40  bspathfinding/MovementDefines.h:205
extern float DEG_1_PipboyDataManager;
extern float fSmallAngleS_PipboyDataManager;

void init_Movement_Constants_fSmallAngleS_PipboyDataManager()
{
    fSmallAngleS_PipboyDataManager = DEG_1_PipboyDataManager;
}

// @f4 0x142a8ec60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyDataManager {
extern float DEG_1_PipboyDataManager;
extern float fSmallAngleSpeedS_PipboyDataManager;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyDataManager()
{
    fSmallAngleSpeedS_PipboyDataManager = DEG_1_PipboyDataManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyDataManager

// @f4 0x142a8ec80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyDataManager {
extern float fBS2HkScaleSC_PipboyDataManager;
extern float vBS2HkScaleSC_PipboyDataManager;
extern float vBS2HkScaleSC_m128_f32_1_PipboyDataManager;
extern float vBS2HkScaleSC_m128_f32_2_PipboyDataManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyDataManager()
{
    vBS2HkScaleSC_PipboyDataManager = fBS2HkScaleSC_PipboyDataManager;
    vBS2HkScaleSC_m128_f32_1_PipboyDataManager = fBS2HkScaleSC_PipboyDataManager;
    vBS2HkScaleSC_m128_f32_2_PipboyDataManager = fBS2HkScaleSC_PipboyDataManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyDataManager

// @f4 0x142a8ecb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyDataManager {
extern float fHk2BSScaleSC_PipboyDataManager;
extern float vHk2BSScaleSC_PipboyDataManager;
extern float vHk2BSScaleSC_m128_f32_1_PipboyDataManager;
extern float vHk2BSScaleSC_m128_f32_2_PipboyDataManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyDataManager()
{
    vHk2BSScaleSC_PipboyDataManager = fHk2BSScaleSC_PipboyDataManager;
    vHk2BSScaleSC_m128_f32_1_PipboyDataManager = fHk2BSScaleSC_PipboyDataManager;
    vHk2BSScaleSC_m128_f32_2_PipboyDataManager = fHk2BSScaleSC_PipboyDataManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyDataManager

// @f4 0x142bd2420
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

// @f4 0x142bd2480
namespace ns_atexit_PipboyDataManager_LogObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_LogObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_LogObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_LogObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_LogObjectKeySC

// @f4 0x142bd2490
namespace ns_atexit_PipboyDataManager_MapObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_MapObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_MapObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_MapObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_MapObjectKeySC

// @f4 0x142bd24d0
namespace ns_atexit_PipboyDataManager_PerksObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_PerksObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_PerksObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_PerksObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_PerksObjectKeySC

// @f4 0x142bd24e0
namespace ns_atexit_PipboyDataManager_PlayerInfoObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_PlayerInfoObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_PlayerInfoObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_PlayerInfoObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_PlayerInfoObjectKeySC

// @f4 0x142bd24f0
namespace ns_atexit_PipboyDataManager_PlayerInventoryObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_PlayerInventoryObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_PlayerInventoryObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_PlayerInventoryObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_PlayerInventoryObjectKeySC

// @f4 0x142bd2500
namespace ns_atexit_PipboyDataManager_QuestObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_QuestObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_QuestObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_QuestObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_QuestObjectKeySC

// @f4 0x142bd2510
namespace ns_atexit_PipboyDataManager_RadioObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_RadioObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_RadioObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_RadioObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_RadioObjectKeySC

// @f4 0x142bd2520
namespace ns_atexit_PipboyDataManager_SpecialObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_SpecialObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_SpecialObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_SpecialObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_SpecialObjectKeySC

// @f4 0x142bd2530
namespace ns_atexit_PipboyDataManager_StatsObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_StatsObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_StatsObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_StatsObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_StatsObjectKeySC

// @f4 0x142bd2540
namespace ns_atexit_PipboyDataManager_StatusObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_StatusObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_StatusObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_StatusObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_StatusObjectKeySC

// @f4 0x142bd2550
namespace ns_atexit_PipboyDataManager_WorkshopObjectKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDataManager_WorkshopObjectKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyDataManager_WorkshopObjectKeySC() { BSFixedString_dtor(&PipboyDataManager_WorkshopObjectKeySC); }
}   // namespace ns_atexit_PipboyDataManager_WorkshopObjectKeySC
