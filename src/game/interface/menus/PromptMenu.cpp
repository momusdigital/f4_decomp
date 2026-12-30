// Functions of game/interface/menus/PromptMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "shared/AllocatorStub.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RefObject.h"

// @f4 0x140ba8aa0  game/interface/menus/PromptMenu.cpp:29
extern float fPrompt_DurationSecs_uValue_str;
extern void BSFixedString_ctor(void* text);
extern void BSFixedStringCS_ctor(void* text);
struct PromptRequestReferenceCount
{
    unsigned int references;
    PromptRequestReferenceCount() : references(0) {}
};
class IPromptMenuRequest : public PromptRequestReferenceCount
{
public:
    IPromptMenuRequest();
    virtual ~IPromptMenuRequest();
    void* title;
    void* message;
    float timeout;
    bool active;
};
// src: RTTI IPromptMenuRequest identifies the initialized request interface.
IPromptMenuRequest::IPromptMenuRequest()
{
    BSFixedString_ctor(&title);
    BSFixedStringCS_ctor(&message);
    timeout = fPrompt_DurationSecs_uValue_str;
    active = false;
}

// @f4 0x140ba8af0  game/interface/menus/PromptMenu.cpp:34
namespace ns_IPromptMenuRequest_dtor {
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
extern char IPromptMenuRequest_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void IPromptMenuRequest_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x18) - 0x18)) = IPromptMenuRequest_vftable;
    BSFixedStringCS_dtor((self + 0x18));
    BSFixedString_dtor((self + 0x10));
}
}   // namespace ns_IPromptMenuRequest_dtor

// @f4 0x140ba8b30  game/interface/menus/PromptMenu.cpp:39
namespace nsLevelUpMenu {
class LevelUpPromptRequest;
}

bool IPromptMenuRequest_Continue(const nsLevelUpMenu::LevelUpPromptRequest*)
{
    return true;
}

// @f4 0x140ba9050  game/interface/menus/PromptMenu.cpp:140
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PromptMenu_AcquireRequestObject(char* self, char* arMessage)
{
    char* value1 = *reinterpret_cast<char**>(arMessage);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arMessage))[2](arMessage);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arMessage);
        char* result4 = (*reinterpret_cast<char* (***)(char*)>(arMessage))[2](arMessage);
        char* value5 = *reinterpret_cast<char**>((self + 0x100));
        char* value6 = *reinterpret_cast<char**>((result4 + 0x18));
        if (value6 != value5) {
            if (value6 != 0) {
                long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value6 + 0x8)));
            }
            *reinterpret_cast<char**>((self + 0x100)) = value6;
            if (value5 != 0) {
                long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value5 + 0x8)));
                if (interlockedDecrement == 0) {
                    char* value9 = *reinterpret_cast<char**>(value5);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
                }
            }
        }
    }
}

// @f4 0x140ba91d0  game/interface/menus/PromptMenu.cpp:182
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void PromptMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "getButtonFromUserEvent", 0);
}

// @f4 0x140ba9300  game/interface/menus/PromptMenu.cpp:209
struct PromptMenu;
class Arg1;
struct Type2_f0;

struct PromptMenu
{
	char pad00[0x51];
	unsigned char u51;
	char pad52[0x9e];
	Type2_f0* pf0;
};

class Arg1
{

public:
	virtual void V0();
	virtual unsigned char V1();
	char pad08[0x20];
	unsigned __int64 u28;
};

struct Type2_f0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned char PromptMenu_ShouldHandleEvent(PromptMenu* apThis, Arg1* apArg1)
{
	if (apThis->u51)
	{
	if (apThis->pf0)
	{
	unsigned char r0 = apArg1->V1();
	if ((unsigned char)r0)
	{
	Type2_f0* pf02 = apThis->pf0;
	if (apArg1->u28 == apThis->pf0->u10)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}

// @f4 0x140ba9500  game/interface/menus/PromptMenu.cpp:241
extern "C" void* InterfaceStrings_QPromptMenu(void* self);
extern "C" void PromptMenu_UpdateVisibility(void* self);

extern "C" int PromptMenu_ProcessEvent(void* self, void** other)
{
    void* p = InterfaceStrings_QPromptMenu(self);
    void* value = *reinterpret_cast<void**>(p);
    if (*other != value) {
        PromptMenu_UpdateVisibility(reinterpret_cast<uint8_t*>(self) - 0xE0);
    }
    return 0;
}

// @f4 0x140ba9610  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PromptMenu_lambda_4bc8a9b2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PromptMenu_lambda_4bc8a9b2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PromptMenu_lambda_4bc8a9b2_operator_call

// @f4 0x140ba9690  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PromptMenu_lambda_5688f077_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PromptMenu_lambda_5688f077_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PromptMenu_lambda_5688f077_operator_call

// @f4 0x140ba9720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PromptMenu_lambda_a1cf9fd7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PromptMenu_lambda_a1cf9fd7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PromptMenu_lambda_a1cf9fd7_operator_call

// @f4 0x140ba9770  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PromptMenu_lambda_a1cf9fd7_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140ba97f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PromptMenu_lambda_cb9a9228_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PromptMenu_lambda_cb9a9228_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PromptMenu_lambda_cb9a9228_operator_call

// @f4 0x140ba9810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PromptMenu_lambda_cb9a9228_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PromptMenu_lambda_cb9a9228_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PromptMenu_lambda_cb9a9228_helper_func_cdecl

// @f4 0x140ba9930  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_36 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_36(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_36

// @f4 0x140ba9a10  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_PromptMenu_g_pPromptMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PromptMenu_g_pPromptMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PromptMenu creator with the UI, creating the UI on first use.  src: STRING "PromptMenu"
Registration* TMenuFactory_PromptMenu_g_pPromptMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PromptMenu", TMenuFactory_PromptMenu_g_pPromptMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_PromptMenu_g_pPromptMenuNameA_ctor

// @f4 0x140ba9aa0  game/interface/UIMessageData.h:103
extern uint8_t PromptMenuData_vftable[];
void UIMessage_ctor();

uint64_t * PromptMenuData_ctor(uint64_t *self,int64_t apRequestObj)

{
  UIMessage_ctor();
  *self = (uint64_t)PromptMenuData_vftable;
  self[3] = apRequestObj;
  if (apRequestObj != 0) {
        _InterlockedIncrement((long *)((int *)(apRequestObj + 8)));
  }
  return self;
}

// @f4 0x140ba9b00
namespace ns_PromptMenuData_dtor {
void UIMessage_dtor(char*);
extern char IUIMessageData_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PromptMenuData_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x18));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(self) = IUIMessageData_vftable;
    UIMessage_dtor(self);
}
}   // namespace ns_PromptMenuData_dtor

// @f4 0x140ba9b40  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_IPromptMenuRequest(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_IPromptMenuRequest(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140ba9bd0
namespace ns_IPromptMenuRequest_scalar_deleting_dtor {
struct IPromptMenuRequest;

struct IPromptMenuRequest
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IPromptMenuRequest_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*, int);

void* IPromptMenuRequest_scalar_deleting_dtor(IPromptMenuRequest* apArg1, int apArg2)
{
    apArg1->m0 = IPromptMenuRequest_vftable;
    BSFixedStringCS_dtor(&apArg1->m18, apArg2);
    BSFixedString_dtor(&apArg1->m10);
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
}   // namespace ns_IPromptMenuRequest_scalar_deleting_dtor

// @f4 0x140ba9c40
extern "C" void PromptMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *PromptMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::PromptMenu_scalar_deleting_dtor(unsigned int flag)
{
    PromptMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140ba9c80
namespace ns_PromptMenuData_scalar_deleting_dtor {
struct PromptMenuData;
struct IPromptMenuRequest;

struct PromptMenuData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    IPromptMenuRequest* spRequestObj; // +0x18
};

struct IPromptMenuRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IUIMessageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_dtor(void*);

void* PromptMenuData_scalar_deleting_dtor(PromptMenuData* apArg1, int apArg2)
{
    if (apArg1->spRequestObj != 0)
    {
        IPromptMenuRequest* value = apArg1->spRequestObj;
        if (_InterlockedDecrement((long*)&apArg1->spRequestObj->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace ns_PromptMenuData_scalar_deleting_dtor

// @f4 0x140ba9d10  bscore/BSTValueEvent.h:218
// src: PDB 1.10.155

extern "C" void BSFixedStringCS_ctor_2(void* dst, const void* src);
extern "C" void BSFixedString_ctor_2(void* dst, const void* src);

struct StrA {
    uint64_t val;
    void CopyFrom(const StrA& o) { BSFixedStringCS_ctor_2(this, &o); }
};
struct StrB {
    uint64_t val;
    void CopyFrom(const StrB& o) { BSFixedString_ctor_2(this, &o); }
};

struct EvData {
    StrA a;
    StrB b;
    bool bValid;
    uint8_t f11;
    uint16_t f12;
    uint32_t f14;
    uint8_t bFlag;
    uint8_t f19;
    uint16_t f1a;
    uint32_t f1c;

    EvData() : bValid(false) {}
    EvData(const EvData& o) : bValid(false) {
        if (o.bValid) {
            a.CopyFrom(o.a);
            b.CopyFrom(o.b);
            bValid = true;
        }
        bFlag = o.bFlag;
    }
};

struct Sink {
    uint64_t vft;
    EvData data;
    mutable BSSpinLock lock;

    EvData CopyEventData() const;
};

EvData Sink::CopyEventData() const {
    BSAutoLock<BSSpinLock> guard(lock);
    return data;
}

// @f4 0x140ba9e50  bscore/BSTValueEvent.h:256
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a latch byte at +0x20 under its spin lock at +0x28.
struct LockedLatch_28_20 {
    char unk000[0x20];
    bool latch;  // 20
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool BSTValueEventSink_SaveLoadMessageStringEvent_GetEventReceived(LockedLatch_28_20* owner, int32_t mode)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (mode == 1) {
        owner->latch = false;
    }
    return latched;
}

// @f4 0x142a8a0c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PromptMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PromptMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PromptMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PromptMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PromptMenu

// @f4 0x142a8a0f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PromptMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8a100  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8a150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu

// @f4 0x142a8a160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu

// @f4 0x142a8a170  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PromptMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PromptMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PromptMenu, 0);
}

// @f4 0x142a8a260  game/interface/menus/PromptMenu.cpp:23
namespace ns_init_g_PromptMenuFactory {
struct Menu;
struct MenuContext;
struct MenuRegistry;
struct MenuRegistryStorage;

typedef Menu* (*MenuCreator)(const MenuContext&);
typedef void (*MenuInitializer)(Menu&);

extern MenuRegistry* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuRegistryStorage BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
void UI_RegisterMenu(MenuRegistry* registry, const char* name, MenuCreator create, MenuInitializer initialize);
Menu* TMenuFactory_PromptMenu_g_pPromptMenuNameA_CreateMenu(const MenuContext& context);

void init_g_PromptMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PromptMenu", TMenuFactory_PromptMenu_g_pPromptMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PromptMenuFactory

// @f4 0x142bcfbc0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PromptMenu()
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

// @f4 0x142bcfc20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PromptMenu

// @f4 0x142bcfc30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PromptMenu

// @f4 0x142bcfcc0
namespace ns_atexit_PromptMenu_Call_strtemp {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* strtemp;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_PromptMenu_Call_strtemp()
{
    void* rbx = strtemp;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        strtemp = 0;
    }
}
}   // namespace ns_atexit_PromptMenu_Call_strtemp
