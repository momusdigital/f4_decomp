// Functions of game/interface/menus/SleepWaitMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Form.h"
#include "MemoryManager.h"
#include "types/SleepWaitMenu.h"
#include "enums/BSContainer.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x1412b0aa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SleepWaitMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SleepWaitMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SleepWaitMenu_lambda_3917b636_operator_call

// @f4 0x1412b0af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SleepWaitMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SleepWaitMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SleepWaitMenu_lambda_4b841932_operator_call

// @f4 0x1412b0b40  game/interface/menus/SleepWaitMenu.cpp:57
namespace ns_HoursPassed_RegisterSink {
struct Object;
struct Owner;
Owner* HoursPassed_QEventSource(Object* object);
void BSTEventSource_HoursPassed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HoursPassed_RegisterSink(Object* apSink)
{
    BSTEventSource_HoursPassed_Event_RegisterSink(HoursPassed_QEventSource(apSink), apSink);
}
}   // namespace ns_HoursPassed_RegisterSink

// @f4 0x1412b0b70  game/interface/menus/SleepWaitMenu.cpp:62
extern void* HoursPassed_QEventSource();
extern void BSTEventSource_HoursPassed_Event_UnregisterSink(void* manager, void* object);
// src: reasoned name; forwards an object to a lazily initialized singleton manager.
void DispatchObjectToSingletonManager(void* object)
{
    BSTEventSource_HoursPassed_Event_UnregisterSink(HoursPassed_QEventSource(), object);
}

// @f4 0x1412b1380  game/interface/menus/SleepWaitMenu.cpp:259
namespace ns_SleepWaitMenu_OnButtonEventRelease {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
void SleepWaitMenu_OnAccept(char*);
char* UserEvents_QCancel();
char* InterfaceStrings_QSleepWaitMenu(char*);
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char atexit_UserEvents_QActivate_ActivateStr[];
extern char atexit_UserEvents_QAccept_AcceptStr[];
extern char* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern char* UserEvents_QActivate_ActivateStr;
extern char* UserEvents_QAccept_AcceptStr;
extern uint32_t UserEvents_QActivate_local_static_guard;
extern uint32_t UserEvents_QAccept_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool SleepWaitMenu_OnButtonEventRelease(char* self, char* arEventName)
{
    uint32_t value1 = UserEvents_QAccept_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QAccept_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QAccept_AcceptStr, "Accept");
        atexit_atonexit(atexit_UserEvents_QAccept_AcceptStr);
    }
    char* value6 = UserEvents_QAccept_AcceptStr;
    char* value7 = *reinterpret_cast<char**>(arEventName);
    if (value7 != value6) {
        uint32_t value8 = UserEvents_QActivate_local_static_guard;
        if ((value8 & 1) == 0) {
            uint32_t value9 = value8 | 1;
            UserEvents_QActivate_local_static_guard = value9;
            BSFixedString_ctor_char(&UserEvents_QActivate_ActivateStr, "Activate");
            atexit_atonexit(atexit_UserEvents_QActivate_ActivateStr);
        }
        char* value13 = UserEvents_QActivate_ActivateStr;
        char* value14 = *reinterpret_cast<char**>(arEventName);
        if (value14 != value13) {
            char* result16 = UserEvents_QCancel();
            char* value17 = *reinterpret_cast<char**>(result16);
            char* value18 = *reinterpret_cast<char**>(arEventName);
            if (value18 == value17) {
                char* value19 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                char* result20 = InterfaceStrings_QSleepWaitMenu(value17);
                UIMessageQueue_AddMessage(value19, result20, UIMT_HIDE);
                return true;
            }
            return false;
        }
        SleepWaitMenu_OnAccept(self);
        return true;
    }
    SleepWaitMenu_OnAccept(self);
    return true;
}
}   // namespace ns_SleepWaitMenu_OnButtonEventRelease

// @f4 0x1412b1470  game/interface/menus/SleepWaitMenu.cpp:233
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void SleepWaitMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "Accept", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "Cancel", 1);
}

// @f4 0x1412b14b0  game/interface/menus/SleepWaitMenu.cpp:241
namespace ns_SleepWaitMenu_Call {
class BSFixedString;

// Arguments of a call from the menu's movie into code; the user data holds the function index given at registration.
struct Params {
    void* pRetVal;
    void* pMovie;
    void* pThis;
    void* pArgsWithThisRef;
    void* pArgs;
    uint32_t ArgCount;
    void* pUserData;

    uint32_t GetFunctionIndex() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pUserData)); }
};

struct UIMessageQueue {
    void UIMessageQueue_AddMessage(const BSFixedString& menuName, uint32_t message);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
const BSFixedString& InterfaceStrings_QSleepWaitMenu();

class SleepWaitMenu {
public:
    void Call(const Params& params);
    void SleepWaitMenu_OnAccept();
};

// Dispatches the menu's code functions by index: 0 runs the menu's handler, 1 queues message 3 (hide) for the menu.
void SleepWaitMenu::Call(const Params& params)
{
    switch (params.GetFunctionIndex()) {
    case 0:
        SleepWaitMenu_OnAccept();
        break;
    case 1: {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->UIMessageQueue_AddMessage(InterfaceStrings_QSleepWaitMenu(), UIMT_HIDE);
        break;
    }
    }
}
}   // namespace ns_SleepWaitMenu_Call

// @f4 0x1412b1650  game/interface/menus/SleepWaitMenu.cpp:339
struct Record
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int field20;
    unsigned short field24;
    unsigned char value;
};

// src: reasoned - copies a byte into the record and returns zero.
int CopyRecordByte(Record* record, const unsigned char* value)
{
    record->value = *value;
    return 0;
}

// @f4 0x1412b1660  game/interface/menus/SleepWaitMenu.cpp:328
namespace ns_SleepWaitMenu_UpdateCurrentTime {
struct SleepWaitMenu
{
    uint8_t pad0[0x20];
    void* MenuObj_pObjectInterface;
    int MenuObj_Type;
    uint8_t pad2c[0x4];
    void* MenuObj_mValue;
    void UpdateCurrentTime();
};

extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
void Calendar_GetTimeDateString(void*, void*, int, int) throw();
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, const char*, void*, __int64, unsigned char) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*) throw();

struct StackObj40
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;

    bool HasManagedValue() const throw()
    {
        return ((m8 >> 6) & 1) != 0;
    }

    ~StackObj40() throw()
    {
        if (HasManagedValue())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(m0, this, m10);
        }
    }
};

void SleepWaitMenu::UpdateCurrentTime()
{
    unsigned char dateString[272];
    if (((unsigned int)((MenuObj_Type & 0x8f) - 8)) <= 3)
    {
        Calendar_GetTimeDateString(BSTSingletonSDMBase_pinstanceS_Calendar, dateString, 0x104, 0);
        void* value2 = MenuObj_mValue;
        void* value3 = MenuObj_pObjectInterface;
        StackObj40 dateObj;
        dateObj.m0 = 0;
        dateObj.m10 = dateString;
        int value4 = MenuObj_Type;
        dateObj.m8 = 6;
        Scaleform_GFx_Value_ObjectInterface_Invoke(value3, value2, 0, "SetCurrentTime", &dateObj, 1, ((value4 & 0x8f) == 0xa));
    }
}
}   // namespace ns_SleepWaitMenu_UpdateCurrentTime

// @f4 0x1412b18d0  game/ai/AIProcess.h:1380
namespace ns_SleepWaitMenu_lambda_ce429ba9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int SleepWaitMenu_lambda_ce429ba9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_SleepWaitMenu_lambda_ce429ba9_operator_call

// @f4 0x1412b1900  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int SleepWaitMenu_lambda_8575f60f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x1412b1920  game/interface/menus/SleepWaitMenu.cpp:50
namespace ns_HoursPassed_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S20_SleepWaitMenu;
extern EventSource evtSource_SleepWaitMenu;
void atexit_HoursPassed_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* HoursPassed_QEventSource()
{
	if (!(S20_SleepWaitMenu & 1))
	{
		S20_SleepWaitMenu |= 1;
		evtSource_SleepWaitMenu.kLock.owningThread = 0;
		evtSource_SleepWaitMenu.kLock.lockCount = 0;
		(void)evtSource_SleepWaitMenu.kLock;
		InitArray(&evtSource_SleepWaitMenu.kSinks);
		InitArray(&evtSource_SleepWaitMenu.kPendingRegister);
		InitArray(&evtSource_SleepWaitMenu.kPendingUnregister);
		evtSource_SleepWaitMenu.ucNotifying = 0;
		atexit_atonexit(atexit_HoursPassed_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_SleepWaitMenu;
}
}   // namespace ns_HoursPassed_QEventSource

// @f4 0x1412b19c0  game/interface/menus/SleepWaitMenu.cpp:67
namespace ns_HoursPassed_NotifyOfHoursPassed {
char* HoursPassed_QEventSource();
void BSTEventSource_HoursPassed_Event_Notify(char*, uint8_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HoursPassed_NotifyOfHoursPassed(bool abSleeping)
{
    uint8_t out1;
    out1 = abSleeping;
    char* result1 = HoursPassed_QEventSource();
    BSTEventSource_HoursPassed_Event_Notify(result1, &out1);
}
}   // namespace ns_HoursPassed_NotifyOfHoursPassed

// @f4 0x1412b1a00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SleepWaitMenu_lambda_47ef62d3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SleepWaitMenu_lambda_47ef62d3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SleepWaitMenu_lambda_47ef62d3_operator_call

// @f4 0x1412b1a80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SleepWaitMenu_lambda_740dba3e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SleepWaitMenu_lambda_740dba3e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SleepWaitMenu_lambda_740dba3e_operator_call

// @f4 0x1412b1b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SleepWaitMenu_lambda_b5c52bef_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SleepWaitMenu_lambda_b5c52bef_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_SleepWaitMenu_lambda_b5c52bef_operator_call

// @f4 0x1412b1b60  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SleepWaitMenu_lambda_b5c52bef_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1412b1be0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SleepWaitMenu_lambda_9bbf6825_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SleepWaitMenu_lambda_9bbf6825_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SleepWaitMenu_lambda_9bbf6825_operator_call

// @f4 0x1412b1c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SleepWaitMenu_lambda_9bbf6825_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool SleepWaitMenu_lambda_9bbf6825_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SleepWaitMenu_lambda_9bbf6825_helper_func_cdecl

// @f4 0x1412b1c70  game/ai/AIProcess.h:1441
namespace ns_SleepWaitMenu_lambda_5e040b70_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int SleepWaitMenu_lambda_5e040b70_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_SleepWaitMenu_lambda_5e040b70_operator_call

// @f4 0x1412b1cb0  game/ai/AIProcess.h:1453
namespace ns_SleepWaitMenu_lambda_5dc8ed87_operator_call {
// One weapon equipped on an actor.  src: PDB 1.10.155
struct EquippedWeapon;

// The game's fixed-allocation array.  src: PDB 1.10.155
template <class T> struct BSScrapArray;

// BSTArray<EquippedWeapon, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(BSScrapArray<EquippedWeapon>* arArray, const EquippedWeapon* arEquippedWeapon);

// The functor the weapon walk fills; it owns the array the lambda appends to.  src: reasoned
struct EquippedWeaponCollector
{
    BSScrapArray<EquippedWeapon>* arEquippedWeaponArray;   // src: PDB 1.10.155
};

// The lambda's closure: it captures the collector functor by pointer.  src: reasoned
struct EquippedWeaponCollectorLambda
{
    const EquippedWeaponCollector* arFunctor;   // src: PDB 1.10.155
};

// <lambda_5dc8ed8761222225c1d82e55fdd552cb>::operator(): appends the weapon to the collector's array.  src: PDB 1.10.155
__int64 SleepWaitMenu_lambda_5dc8ed87_operator_call(const EquippedWeaponCollectorLambda* self, const EquippedWeapon* arEquippedItem)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(self->arFunctor->arEquippedWeaponArray, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_SleepWaitMenu_lambda_5dc8ed87_operator_call

// @f4 0x1412b1cf0  game/ai/AIProcess.h:1441
namespace ns_SleepWaitMenu_lambda_351f9c8f_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t SleepWaitMenu_lambda_351f9c8f_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_SleepWaitMenu_lambda_351f9c8f_operator_call

// @f4 0x1412b1d50  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HoursPassed_Event_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1412b1da0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HoursPassed_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HoursPassed_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HoursPassed_Event

// @f4 0x1412b1df0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HoursPassed_Event_ArrayEqualFunctor {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HoursPassed::Event>*, BSTEventSink<HoursPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkHoursPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkHoursPassed_Event* a, const BSTEventSinkHoursPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHoursPassed_EventPtrArray& arArray, BSTEventSinkHoursPassed_Event*& arValue, BSTEventSinkHoursPassed_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHoursPassed_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HoursPassed_Event_ArrayEqualFunctor

// @f4 0x1412b1e50  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HoursPassed_Event {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHoursPassed_EventPtrArray& arArray, BSTEventSinkHoursPassed_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHoursPassed_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HoursPassed_Event

// @f4 0x1412b1eb0  bscore/BSTGlobalEvent.h:58
struct RegistryEntry;
struct RegistryStorage;
struct RegistryKey;

struct Registry
{
    void* methods;
    void* owner;
    RegistryEntry* entries;
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
extern Registry* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern RegistryStorage BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent;

Registry* BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(RegistryStorage* storage, RegistryEntry** sourceEntries);
RegistryEntry* BSTEventSource_BGSAppPausedEvent_RegisterSink(RegistryEntry** entries, const RegistryKey* key);

RegistryEntry* BSTGlobalEvent_RegisterSink_BGSAppPausedEvent(const RegistryKey* key)
{
    Registry* registry = BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_BGSAppPausedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->entries);
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = registry;
    }

    return BSTEventSource_BGSAppPausedEvent_RegisterSink(&registry->entries, key);
}

// @f4 0x1412b1f20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x1412b1f70  bscore/bstevent.h:126
namespace ns_BSTEventSource_HoursPassed_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412B1F70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412B1F70();
};

// Starts unlocked with empty lists.
LockedLists1412B1F70::LockedLists1412B1F70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HoursPassed_Event_ctor

// @f4 0x1412b1fe0  bsmenu/tmenufactory.h:39
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_SleepWaitMenu_g_pSleepWaitMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SleepWaitMenu creator with the UI, creating the UI on first use.  src: STRING "SleepWaitMenu"
Registration* TMenuFactory_SleepWaitMenu_g_pSleepWaitMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "SleepWaitMenu", TMenuFactory_SleepWaitMenu_g_pSleepWaitMenuNameA_CreateMenu, argument);
    return registration;
}

// @f4 0x1412b2060  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHoursPassed_EventPtrArray::BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x1412b20d0
namespace ns_BSTEventSource_HoursPassed_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HoursPassed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_HoursPassed_Event_dtor

// @f4 0x1412b21c8
struct SleepWaitMenuPrimaryBase {
    virtual ~SleepWaitMenuPrimaryBase();
    char pad[0xd8];
};

struct SleepWaitMenuSecondaryBase {
    virtual ~SleepWaitMenuSecondaryBase();
};



template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<SleepWaitMenu>();

// @f4 0x1412b21e0
namespace ns_BSTEventSink_BGSAppPausedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSAppPausedEvent;

// src: RTTI (BSTEventSink<BGSAppPausedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSAppPausedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSAppPausedEvent>::BSTEventSink_BGSAppPausedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSAppPausedEvent_scalar_deleting_dtor

// @f4 0x1412b2230
extern "C" void SleepWaitMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *SleepWaitMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::SleepWaitMenu_scalar_deleting_dtor(unsigned int flag)
{
    SleepWaitMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x1412b2270  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkHoursPassed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHoursPassed_EventPtrArray::Add(BSTEventSinkHoursPassed_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHoursPassed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHoursPassed_Event**>(data)[index]) BSTEventSinkHoursPassed_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_Add

// @f4 0x1412b22d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HoursPassed {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHoursPassed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHoursPassed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_HoursPassed

// @f4 0x1412b2310  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHoursPassed_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x1412b23c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_HoursPassed {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_HoursPassed()
{
}
}   // namespace ns_BSTArray_DestructItems_HoursPassed

// @f4 0x1412b23d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHoursPassed_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHoursPassed_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412b2400  bscore/bstevent.h:207
namespace ns_BSTEventSource_HoursPassed_Event_Notify {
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

    void BSTEventSource_HoursPassed_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HoursPassed_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HoursPassed_Event_Notify

// @f4 0x1412b2710  bscore/bstevent.h:131
namespace ns_BSTEventSource_BGSAppPausedEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BGSAppPausedEvent_RegisterSink

// @f4 0x1412b28c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_HoursPassed_Event_RegisterSink {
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
void BSTEventSource_HoursPassed_Event_RegisterSink(RegistrationLists* lists, void* pSink)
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
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_HoursPassed_Event_RegisterSink

// @f4 0x1412b2a70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArrayBase_MoveItems(uint32_t* count, void* data, uint32_t index, uint32_t endIndex, uint32_t moveCount,
                   uint32_t elementSize);

struct PointerArray
{
    void** entries;
    uint8_t reserved[8];
    uint32_t count;

    void BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t removeCount);
};

// Removes removeCount elements starting at index, shifting the elements behind them down.
void PointerArray::BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t behind = count - aiIndex - aiHowMany;
    uint32_t moveCount = behind < aiHowMany ? behind : aiHowMany;
    BSTArrayBase_MoveItems(&count, entries, aiIndex, count - moveCount, moveCount, 8);
    count -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1412b2ad0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BGSAppPausedEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BGSAppPausedEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_BGSAppPausedEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSAppPausedEvent_UnregisterSink

// @f4 0x1412b2c70  bscore/bstevent.h:166
namespace ns_BSTEventSource_HoursPassed_Event_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_HoursPassed_Event_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_HoursPassed_Event_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_HoursPassed_Event_UnregisterSink

// @f4 0x142acec70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SleepWaitMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SleepWaitMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SleepWaitMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SleepWaitMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SleepWaitMenu

// @f4 0x142aceca0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SleepWaitMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142acecb0  bscore/bstsingleton.h:138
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

// @f4 0x142aced00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu

// @f4 0x142aced10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu

// @f4 0x142aced20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu

// @f4 0x142aced30  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SleepWaitMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SleepWaitMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SleepWaitMenu);
}

// @f4 0x142aced40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SleepWaitMenu {
extern float DEG_1_SleepWaitMenu;
extern float real_41700000;
extern float DEG_15_SleepWaitMenu;

void init_DEG_15_SleepWaitMenu()
{
	DEG_15_SleepWaitMenu = real_41700000 * DEG_1_SleepWaitMenu;
}
}   // namespace ns_init_DEG_15_SleepWaitMenu

// @f4 0x142aced60  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SleepWaitMenu {
extern float DEG_TO_RAD_SleepWaitMenu;
extern float DEG_1_SleepWaitMenu;

void init_DEG_1_SleepWaitMenu()
{
    DEG_1_SleepWaitMenu = DEG_TO_RAD_SleepWaitMenu;
}
}   // namespace ns_init_DEG_1_SleepWaitMenu

// @f4 0x142aced80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SleepWaitMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SleepWaitMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SleepWaitMenu, 0);
}

// @f4 0x142aced90  bshavok/bhkconvert.h:58
extern const float real_3f800000;
extern float fHk2BSScaleSC_SleepWaitMenu;
extern float fBS2HkScaleSC_SleepWaitMenu;

// Initializes the cached scale from the configured divisor.
void init_bhkConvert_fBS2HkScaleSC_SleepWaitMenu()
{
    fBS2HkScaleSC_SleepWaitMenu = real_3f800000 / fHk2BSScaleSC_SleepWaitMenu;
}

// @f4 0x142acedb0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SleepWaitMenu {
extern float DEG_15_SleepWaitMenu;
extern float fMaxAngleToConsiderForwardC_SleepWaitMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SleepWaitMenu()
{
    fMaxAngleToConsiderForwardC_SleepWaitMenu = DEG_15_SleepWaitMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SleepWaitMenu

// @f4 0x142acedd0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SleepWaitMenu {
extern float DEG_15_SleepWaitMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_SleepWaitMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SleepWaitMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_SleepWaitMenu = DEG_15_SleepWaitMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SleepWaitMenu

// @f4 0x142acedf0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SleepWaitMenu {
extern float DEG_1_SleepWaitMenu;
extern float fSmallAngleS_SleepWaitMenu;

void init_Movement_Constants_fSmallAngleS_SleepWaitMenu()
{
    fSmallAngleS_SleepWaitMenu = DEG_1_SleepWaitMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SleepWaitMenu

// @f4 0x142acee10  bspathfinding/MovementDefines.h:208
extern float DEG_1_SleepWaitMenu;
extern float fSmallAngleSpeedS_SleepWaitMenu;

void init_Movement_Constants_fSmallAngleSpeedS_SleepWaitMenu()
{
    fSmallAngleSpeedS_SleepWaitMenu = DEG_1_SleepWaitMenu;
}

// @f4 0x142acee30  game/interface/menus/SleepWaitMenu.cpp:33
namespace ns_init_g_SleepWaitMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_SleepWaitMenu_g_pSleepWaitMenuNameA_CreateMenu();

uint64_t init_g_SleepWaitMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "SleepWaitMenu", (void*)&TMenuFactory_SleepWaitMenu_g_pSleepWaitMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_SleepWaitMenuFactory

// @f4 0x142aceed0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SleepWaitMenu {
extern float fBS2HkScaleSC_SleepWaitMenu;
extern float vBS2HkScaleSC_SleepWaitMenu;
extern float vBS2HkScaleSC_m128_f32_1_SleepWaitMenu;
extern float vBS2HkScaleSC_m128_f32_2_SleepWaitMenu;

void init_bhkConvert_vBS2HkScaleSC_SleepWaitMenu()
{
	vBS2HkScaleSC_SleepWaitMenu = fBS2HkScaleSC_SleepWaitMenu;
	vBS2HkScaleSC_m128_f32_1_SleepWaitMenu = fBS2HkScaleSC_SleepWaitMenu;
	vBS2HkScaleSC_m128_f32_2_SleepWaitMenu = fBS2HkScaleSC_SleepWaitMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SleepWaitMenu

// @f4 0x142acef00  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_SleepWaitMenu {
extern float fHk2BSScaleSC_SleepWaitMenu;
extern float vHk2BSScaleSC_SleepWaitMenu;
extern float vHk2BSScaleSC_m128_f32_1_SleepWaitMenu;
extern float vHk2BSScaleSC_m128_f32_2_SleepWaitMenu;

void init_bhkConvert_vHk2BSScaleSC_SleepWaitMenu()
{
	vHk2BSScaleSC_SleepWaitMenu = fHk2BSScaleSC_SleepWaitMenu;
	vHk2BSScaleSC_m128_f32_1_SleepWaitMenu = fHk2BSScaleSC_SleepWaitMenu;
	vHk2BSScaleSC_m128_f32_2_SleepWaitMenu = fHk2BSScaleSC_SleepWaitMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SleepWaitMenu

// @f4 0x142bf5370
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

// @f4 0x142bf53d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SleepWaitMenu

// @f4 0x142bf53e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SleepWaitMenu

// @f4 0x142bf53f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SleepWaitMenu

// @f4 0x142bf5400
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SleepWaitMenu()
{
}

// @f4 0x142bf5410
namespace ns_atexit_HoursPassed_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_HoursPassed(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_SleepWaitMenu;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_SleepWaitMenu;
extern ElementArray evtSource_pSinksA_pBuffer_SleepWaitMenu;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_HoursPassed(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_HoursPassed_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_SleepWaitMenu);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_SleepWaitMenu);
    DestroyArray(&evtSource_pSinksA_pBuffer_SleepWaitMenu);
}
}   // namespace ns_atexit_HoursPassed_anonymous_namespace_QEventSource_evtSource
