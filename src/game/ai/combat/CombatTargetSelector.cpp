// Functions of game/ai/combat/CombatTargetSelector in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "shared/CombatObjectBase.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/Member20_Object.h"
#include "shared/Member28_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Registrant.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/CombatController.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatState.h"
#include "types/CombatGroup.h"
#include "types/CombatInventory.h"
#include "types/CombatUnreachableTargetAddedEvent.h"

// @f4 0x1410a29e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetSelector_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatTargetSelector_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatTargetSelector_lambda_3917b636_operator_call

// @f4 0x1410a2a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetSelector_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetSelector_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTargetSelector_lambda_4b841932_operator_call

// @f4 0x1410a2a80  game/ai/combat/CombatTargetSelector.cpp:117
namespace ns_CombatTargetSelector_ctor {
// CombatTargetSelector constructor: an NiRefObject base construction followed by the derived setup.
// src: RTTI (vtable symbols ??_7NiRefObject@@6B@ and ??_7CombatTargetSelector@@6B@)

extern "C" void CombatController_AddTargetSelector(void* owner, void* value);
extern "C" long NiRefObject_ms_uiObjects;
extern "C" char NiRefObject_vftable;
extern "C" char CombatTargetSelector_vftable;

// Install a vtable pointer for an object and keep its address for the registration that follows.
inline void SetVTable(void* volatile* slot, void* vt, void* self) {
    *slot = vt;
    (void)self;
}

struct CombatTargetSelector {
    void* volatile vtable;
    long refCount;
    void* volatile field10;
    volatile int field18;
    volatile int field1C;
    volatile int field20;

    CombatTargetSelector(void* arg, int value);
};

CombatTargetSelector::CombatTargetSelector(void* apCombatController, int aePriority) {
    vtable = (void*)&NiRefObject_vftable;
    refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    field10 = apCombatController;
    SetVTable(&vtable, (void*)&CombatTargetSelector_vftable, this);
    field18 = 0;
    field1C = aePriority;
    field20 = 1;
    CombatController_AddTargetSelector(field10, this);
}
}   // namespace ns_CombatTargetSelector_ctor

// @f4 0x1410a2ae0  game/ai/combat/CombatTargetSelector.cpp:124
namespace ns_CombatTargetSelector_dtor {
extern unsigned char CombatTargetSelector_vftable[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

class CombatController;
struct CombatTargetSelector
{
    void* unknown000;
    uint8_t unknown008[0x8];
    CombatController* pCombatController;
};

void CombatTargetSelector_dtor(CombatTargetSelector* object)
{
    object->unknown000 = CombatTargetSelector_vftable;
    void* source = object->pCombatController;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetSelector_dtor

// @f4 0x1410a2b20  game/ai/combat/CombatTargetSelector.cpp:105
// Does nothing (an empty override or callback).
void CombatTargetSelector_Update()
{
}

// @f4 0x1410a2b30  game/ai/combat/CombatTargetSelector.cpp:133
namespace ns_CombatTargetSelector_IsValidTarget {
// Stand-in types for the objects this check walks.  Field offsets mirror their use in the game.

struct Actor {
    char pad00[0x2d0];
    uint32_t m_uFlags;
    char pad_d4[0x328 - 0x2d4];
    CombatController* pCombatController;
};

struct TargetVTable {
    char pad00[0x3f0];
    bool (*canMatch)(struct Target*);
};

struct Target {
    TargetVTable* vtable;
};

extern bool bEncounterZoneTargetRestrict_uValue_str;

bool CombatGroup_CheckTargetValid(void* p);
void* TESObjectREFR_GetSpace(void* p);
void* TESObjectREFR_GetLocationEncounterZone(Target* p);
bool CombatUtilities_CheckEncounterZoneBoundary(Actor* s, void* p);

bool CombatTargetSelector_IsValidTarget(Actor* apAttacker, Target* apTarget)
{
    if (apTarget) {
        CombatController* inner = apAttacker->pCombatController;
        void* arg = inner->pCombatGroup;
        if (CombatGroup_CheckTargetValid(arg)) {
            if (bEncounterZoneTargetRestrict_uValue_str) {
                void* left = TESObjectREFR_GetSpace(apAttacker);
                void* right = TESObjectREFR_GetSpace(apTarget);
                if (left != right && !CombatUtilities_CheckEncounterZoneBoundary(apAttacker, TESObjectREFR_GetLocationEncounterZone(apTarget)))
                    return false;
            }
            unsigned char bit = (unsigned char)(apAttacker->m_uFlags >> 26);
            if ((bit & 1) && apTarget->vtable->canMatch(apTarget))
                return false;
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatTargetSelector_IsValidTarget

// @f4 0x1410a2be0  game/ai/combat/CombatTargetSelector.cpp:148
namespace ns_CombatTargetSelector_SaveGame {
// src: PC_PDB_2019 0x1410a2be0

class CombatObject;
class BGSSaveGameBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;


template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiUnk) throw();
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiFlags) throw();
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatTargetSelector : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    char m_pad00[8];
    CombatController* pCombatController;
    ActorPtrHandle hTarget;
    enum PRIORITY { PRIORITY_None = 0 } ePriority;
    CombatFlagsT<int> Flags;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1410a2be0
void CombatTargetSelector::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);

    {
        ActorPtrHandle hc = hTarget;
        NiPointer<Actor> sp;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, sp);
        struct ActorRef { Actor* p; };
        ActorRef ar = { sp };
        apSaveGameBuffer->SaveFormID(ar.p, 0);
        if (ar.p)
            releaseRefr(ar.p);
    }

    apSaveGameBuffer->SaveDataEndian(&ePriority, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatTargetSelector_SaveGame

// @f4 0x1410a2c90  game/ai/combat/CombatTargetSelector.cpp:159
namespace ns_CombatTargetSelector_LoadGame {
class BGSLoadFormBuffer;

class CombatController;
struct CombatTargetSelector {
    uint8_t unknown00[0x10];
    CombatController* pCombatController;
    uint32_t hTarget;
    uint32_t ePriority;
    uint8_t value20[8];
};

void CombatObjectT_LoadGame_CombatObject(CombatTargetSelector* data, BGSLoadFormBuffer* buffer);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadFormBuffer* buffer, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void CombatFlagsT_int_LoadGame(void* field, BGSLoadFormBuffer* buffer);

// src: reasoned name (loads the saved fields after the base data: clears the cached target, reads its form id, a
// 32-bit value and the trailing member)
void CombatTargetSelector_LoadGame(CombatTargetSelector* data, BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(data, apLoadGameBuffer);
    data->pCombatController = nullptr;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &data->hTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->ePriority, 4, 4);
    CombatFlagsT_int_LoadGame(data->value20, apLoadGameBuffer);
}
}   // namespace ns_CombatTargetSelector_LoadGame

// @f4 0x1410a2cf0  game/ai/combat/CombatTargetSelector.cpp:172
// Does nothing (an empty override or callback).
void CombatTargetSelector_FinishLoadGame()
{
}

// @f4 0x1410a2d00  game/ai/combat/CombatTargetSelector.cpp:106
namespace ns_CombatTargetSelector_GetObjectType {
extern uint32_t CombatTargetSelector_GetClassType_local_static_guard, CombatTargetSelector_GetClassType_uiclassType;
extern const char str_CombatTargetSelector[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t CombatTargetSelector_GetObjectType() {
    if (!(CombatTargetSelector_GetClassType_local_static_guard & 1)) {
        CombatTargetSelector_GetClassType_local_static_guard |= 1;
        return CombatTargetSelector_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelector);
    }
    return CombatTargetSelector_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelector_GetObjectType

// @f4 0x1410a2d40  game/ai/combat/CombatTargetSelector.cpp:234
namespace ns_CombatTargetSelectorStandard_ctor {
struct CombatTargetSelectorStandard;

class CombatController;
struct CombatTargetSelectorStandard
{
    void* m0; // +0x0
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    void* pCombatController; // +0x10
    int hTarget; // +0x18
    int ePriority; // +0x1c
    int Flags; // +0x20
    uint8_t pad24[0x4];
    unsigned int UpdateTimer_fStartTime; // +0x28
    unsigned int UpdateTimer_fTargetTime; // +0x2c
};

struct StackObj20
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


extern int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatTargetSelector_vftable[];
extern unsigned char CombatTargetSelectorStandard_vftable[];
void CombatEventSource_Register(void*, int, void*);
void CombatController_AddTargetSelector(void*, void*, int);
void CombatPtr_ctor(void*, void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard();

void* CombatTargetSelectorStandard_ctor(CombatTargetSelectorStandard* apArg1, CombatController* apCombatController, int aePriority)
{
    StackObj20 tmp;
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m_uiRefCount = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->pCombatController = apCombatController;
    (&apArg1->m0)[0] = CombatTargetSelector_vftable;
    apArg1->hTarget = 0;
    apArg1->ePriority = aePriority;
    apArg1->Flags = 1;
    CombatController_AddTargetSelector((&apArg1->pCombatController)[0], apArg1, aePriority);
    (&apArg1->m0)[0] = CombatTargetSelectorStandard_vftable;
    apArg1->UpdateTimer_fStartTime = 0xff7fffff;
    apArg1->UpdateTimer_fTargetTime = 0xff7fffff;
    CombatPtr_ctor(&tmp, apArg1);
    void* value = apArg1->pCombatController;
    tmp.m10 = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard;
    CombatEventSource_Register(value, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, &tmp);
    return apArg1;
}
}   // namespace ns_CombatTargetSelectorStandard_ctor

// @f4 0x1410a2de0  game/ai/combat/CombatTargetSelector.cpp:242
namespace ns_CombatTargetSelectorStandard_dtor {
extern "C" void* CombatTargetSelectorStandard_vftable;
extern "C" void* CombatTargetSelector_vftable;
extern "C" int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern "C" void CombatPtr_ctor(void* self, void* obj);
extern "C" void CombatEventSource_Unregister(void* self, int a, void* b);
extern "C" void CombatController_RemoveTargetSelector(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);

class CombatController;
struct CombatTargetSelectorStandard {
    void* vtable;
    uint64_t unk08;
    CombatController* pCombatController;
};

extern "C" void CombatTargetSelectorStandard_dtor(CombatTargetSelectorStandard* self)
{
    self->vtable = &CombatTargetSelectorStandard_vftable;
    if (self->pCombatController != nullptr) {
        uint8_t local[16];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->pCombatController, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, local);
    }
    void* p = self->pCombatController;
    self->vtable = &CombatTargetSelector_vftable;
    if (p != nullptr) {
        CombatController_RemoveTargetSelector(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatTargetSelectorStandard_dtor

// @f4 0x1410a2fc0  game/ai/combat/CombatTargetSelector.cpp:271
namespace ns_CombatTargetSelectorStandard_ClearCombatController {
struct CombatTargetSelectorStandard;
struct Localm18;

struct CombatTargetSelectorStandard
{
	char pad00[0x10];
	unsigned __int64 pCombatController;
};

struct Localm18
{
	char pad00[0x10];
};

extern unsigned int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
void CombatPtr_ctor(void*, CombatTargetSelectorStandard*);
void CombatEventSource_Unregister(unsigned __int64, unsigned int, void*);

void CombatTargetSelectorStandard_ClearCombatController(CombatTargetSelectorStandard* apThis)
{
	Localm18 kLocalm18;
	if (apThis->pCombatController)
	{
	CombatPtr_ctor(&kLocalm18, apThis);
	CombatEventSource_Unregister(apThis->pCombatController, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, &kLocalm18);
	apThis->pCombatController = 0;
	return;
	}
	apThis->pCombatController = 0;
}
}   // namespace ns_CombatTargetSelectorStandard_ClearCombatController

// @f4 0x1410a3020  game/ai/combat/CombatTargetSelector.cpp:501
namespace ns_CombatTargetSelectorStandard_SaveGame {
struct Arg;


// An object with a member at +0x28.  src: reasoned name
struct CombatTargetSelectorStandard {
    char unknown000[0x28];
    AITimer UpdateTimer;

    void CombatTargetSelectorStandard_SaveGame(Arg* arg);
};

void CombatTargetSelector_SaveGame(CombatTargetSelectorStandard* owner, Arg* arg);
void AITimer_SaveGame(AITimer* member, Arg* arg);

// Lets the object and then its member handle the argument.
void CombatTargetSelectorStandard::CombatTargetSelectorStandard_SaveGame(Arg* apSaveGameBuffer)
{
    CombatTargetSelector_SaveGame(this, apSaveGameBuffer);
    AITimer_SaveGame(&UpdateTimer, apSaveGameBuffer);
}
}   // namespace ns_CombatTargetSelectorStandard_SaveGame

// @f4 0x1410a3060  game/ai/combat/CombatTargetSelector.cpp:510
namespace ns_CombatTargetSelectorStandard_LoadGame {
struct CombatTargetSelectorStandard;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x4];
};

struct CombatTargetSelectorStandard
{
	char pad00[0x10];
	unsigned __int64 pCombatController;
	Member18_Object hTarget;
	Member1c_Object k1c;
	Member20_Object k20;
	Member28_Object k28;
};

void CombatObjectT_LoadGame_CombatObject();
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(unsigned __int64, void*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatFlagsT_int_LoadGame(void*, unsigned __int64);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatTargetSelectorStandard_LoadGame(CombatTargetSelectorStandard* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatObjectT_LoadGame_CombatObject();
	apThis->pCombatController = 0;
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &apThis->hTarget);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k1c, 4, 4);
	CombatFlagsT_int_LoadGame(&apThis->k20, apLoadGameBuffer);
	AITimer_LoadGame(&apThis->k28, apLoadGameBuffer);
}
}   // namespace ns_CombatTargetSelectorStandard_LoadGame

// @f4 0x1410a30d0  game/ai/combat/CombatTargetSelector.cpp:519
namespace ns_CombatTargetSelectorStandard_FinishLoadGame {
struct CombatTargetSelectorStandard;
struct Localm28;

struct CombatTargetSelectorStandard
{
	char pad00[0x10];
	unsigned __int64 pCombatController;
};

struct Localm28
{
	char pad00[0x10];
	void (*pfn10)();
	char pad18[0x8];
};

extern unsigned int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard();
void CombatPtr_ctor(void*, CombatTargetSelectorStandard*);
void CombatEventSource_Register(unsigned __int64, unsigned int, void*);

void CombatTargetSelectorStandard_FinishLoadGame(CombatTargetSelectorStandard* apThis)
{
	Localm28 kLocalm28;
	if (apThis->pCombatController)
	{
	CombatPtr_ctor(&kLocalm28, apThis);
	unsigned int v0 = CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
	unsigned __int64 u102 = apThis->pCombatController;
	kLocalm28.pfn10 = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard;
	CombatEventSource_Register(u102, v0, &kLocalm28);
	}
}
}   // namespace ns_CombatTargetSelectorStandard_FinishLoadGame

// @f4 0x1410a3120  game/ai/combat/CombatTargetSelector.cpp:107
namespace ns_CombatTargetSelectorStandard_GetObjectType {
extern uint32_t CombatTargetSelectorStandard_GetClassType_local_static_guard, CombatTargetSelectorStandard_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t CombatTargetSelectorStandard_GetObjectType() {
    if (!(CombatTargetSelectorStandard_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorStandard_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorStandard);
    }
    return CombatTargetSelectorStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorStandard_GetObjectType

// @f4 0x1410a3c20  game/ai/combat/CombatTargetSelector.cpp:464
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatTargetSelectorStandard_CheckAcquiringTargetDetection {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS



// src: PC_PDB_2019 0x14089c630
class CombatController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pCombatGroup;

public:
    CombatState* state;
    CombatInventory* detectionData;
};

// src: PC_PDB_2019 0x1408c0660
class CombatPositionMap {
public:
    enum POSITION {
        kDestination // src: Reasoned name for the reserved movement destination.
    };

    bool GetReservedPosition(Actor* actor, NiPoint3& position, POSITION type) const;
};

// src: PC_PDB_2019 0x1410b6b10
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* reference, const NiPoint3& point);
};

extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;

// src: PC_PDB_2019 0x1410a2a80
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector();

private:
    uint64_t unk08;

protected:
    CombatController* controller;

private:
    uint64_t unk18;
    uint64_t unk20;
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
protected:
    bool CheckAcquiringTargetDetection(Actor& arAttacker) const;

private:
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x1410a3c20
bool CombatTargetSelectorStandard::CheckAcquiringTargetDetection(Actor& arAttacker) const
{
    bool detected = false;
    NiPoint3 targetLocation = NiPoint3::ZERO;
    const CombatState& state = *controller->state;
    if (state.GetTargetLastSuspectedLocation(targetLocation)) {
        const float radius = controller->detectionData->fDetectionRange;
        struct DetectionDistances {
            float attackerSquared;
            float radiusSquared;
        };
        const DetectionDistances distances = {
            CombatUtilities::CalculateDistanceSquared(&arAttacker, targetLocation),
            radius * radius
        };
        if (distances.attackerSquared > distances.radiusSquared) {
            NiPoint3 destination = NiPoint3::ZERO;
            if (BSTSingletonSDMBase_pinstanceS_CombatPositionMap->GetReservedPosition(&arAttacker, destination, CombatPositionMap::kDestination)) {
                const NiPoint3 offset = destination - targetLocation;
                if (offset.Dot(offset) < distances.radiusSquared) {
                    detected = true;
                }
            }
        }
    }
    return detected;
}
}   // namespace ns_CombatTargetSelectorStandard_CheckAcquiringTargetDetection
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1410a3d70  game/ai/combat/CombatTargetSelector.cpp:492
namespace ns_CombatTargetSelectorStandard_ProcessEvent {
struct Local8;
struct CombatUnreachableTargetAddedEvent;
struct CombatTargetSelectorStandard;
struct Result0;

struct Local8
{
	char pad00[0x8];
};

struct CombatUnreachableTargetAddedEvent
{
	char pad00[0x8];
	unsigned __int64 pUnreachableTarget;
};

struct CombatTargetSelectorStandard
{
	char pad00[0x18];
	unsigned int hTarget;
	char pad1c[0x10];
	unsigned int UpdateTimer_fTargetTime;
    Result0* ProcessEvent(const CombatUnreachableTargetAddedEvent& apArg1);
};

struct Result0
{
	unsigned int u0;
};

Result0* Actor_GetActorHandle(unsigned __int64, void*);

Result0* CombatTargetSelectorStandard::ProcessEvent(const CombatUnreachableTargetAddedEvent& arEvent)
{
	Local8 kLocal8;
	Result0* actorHandle = Actor_GetActorHandle(arEvent.pUnreachableTarget, &kLocal8);
	if (actorHandle->u0 == hTarget)
	{
	UpdateTimer_fTargetTime = 0xbf800000;
	}
	return actorHandle;
}
}   // namespace ns_CombatTargetSelectorStandard_ProcessEvent

// @f4 0x1410a3db0  game/ai/combat/CombatTargetSelector.cpp:572
namespace ns_CombatTargetSelectorPreferred_ctor {
struct TargetHandle
{
    TargetHandle() : handle(0) {}
    TargetHandle(const TargetHandle& other) : handle(other.handle) {}
    TargetHandle& operator=(const TargetHandle& other) { handle = other.handle; return *this; }

    uint32_t handle;
};

class TargetSource
{
public:
    TargetHandle Actor_GetActorHandle() throw();
};

class CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor
{
public:
    CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor(void* owner, uint32_t flags) throw();
    virtual ~CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor() throw();

    char pad08[0x30 - 0x8];
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor
{
public:
    CombatTargetSelectorPreferred(void* owner, TargetSource* source, uint32_t flags);
    virtual ~CombatTargetSelectorPreferred() throw();

    TargetHandle target;    // 0x30
};

CombatTargetSelectorPreferred::CombatTargetSelectorPreferred(void* apCombatController, TargetSource* apPreferredTarget, uint32_t aePriority)
    : CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor(apCombatController, aePriority)
{
    target = apPreferredTarget->Actor_GetActorHandle();
}
}   // namespace ns_CombatTargetSelectorPreferred_ctor

// @f4 0x1410a3e00  game/ai/combat/CombatTargetSelector.cpp:593
namespace ns_CombatTargetSelectorPreferred_SaveGame {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PreferrededReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct PreferrededReferencePointer {
    PreferrededReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct PreferredRefHandle {
    uint32_t value;

    PreferredRefHandle(const PreferredRefHandle& other) : value(other.value) {}
};

class PreferredSaveBuffer;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const PreferredRefHandle& handle, PreferrededReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID_TESForm(PreferredSaveBuffer* buffer, PreferrededReference* reference, int unk) throw();      // writes a reference
void AITimer_SaveGame(void* value, PreferredSaveBuffer* buffer);  // saves the member at +0x28
// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
struct CombatTargetSelectorPreferred {
    uint8_t unk00[0x28];
    uint8_t unk28[8];             // 28
    PreferredRefHandle hPreferredTarget; // 30
};

void CombatTargetSelector_SaveGame(CombatTargetSelectorPreferred* selector, PreferredSaveBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Saves the base
// selector, the member at +0x28, then the preferred target (looked up from its handle).
void CombatTargetSelectorPreferred_SaveGame(CombatTargetSelectorPreferred* object, PreferredSaveBuffer* apSaveGameBuffer)
{
    CombatTargetSelector_SaveGame(object, apSaveGameBuffer);
    AITimer_SaveGame(object->unk28, apSaveGameBuffer);
    PreferrededReferencePointer target;
    target.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(PreferredRefHandle(object->hPreferredTarget), target);
    PreferrededReference* reference = target.object;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        NiRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace ns_CombatTargetSelectorPreferred_SaveGame

// @f4 0x1410a3e90  game/ai/combat/CombatTargetSelector.cpp:602
namespace ns_CombatTargetSelectorPreferred_LoadGame {
class SelectorLoadBuffer;
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void CombatFlagsT_int_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20
void AITimer_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x28

// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
class CombatController;
struct CombatTargetSelectorPreferred {
    void* vtable;
    void* unk08;
    CombatController* pCombatController;          // 10 (cleared before loading)
    uint32_t hTarget;       // 18 (a form ID)
    uint32_t ePriority;       // 1C
    uint8_t unk20[8];     // 20
    uint8_t unk28[8];     // 28
    uint32_t hPreferredTarget;       // 30 (a form ID)
};

void CombatObjectT_LoadGame_CombatObject(CombatTargetSelectorPreferred* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the members at +0x20 and +0x28 and the form ID
// at +0x30.
void CombatTargetSelectorPreferred_LoadGame(CombatTargetSelectorPreferred* selector, SelectorLoadBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(selector, apLoadGameBuffer);
    selector->pCombatController = 0;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &selector->hTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &selector->ePriority, 4, 4);
    CombatFlagsT_int_LoadGame(selector->unk20, apLoadGameBuffer);
    AITimer_LoadGame(selector->unk28, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &selector->hPreferredTarget);
}
}   // namespace ns_CombatTargetSelectorPreferred_LoadGame

// @f4 0x1410a3f10  game/ai/combat/CombatTargetSelector.cpp:108
namespace ns_CombatTargetSelectorPreferred_GetObjectType {
extern uint32_t CombatTargetSelectorPreferred_GetClassType_local_static_guard, CombatTargetSelectorPreferred_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorPreferred[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t CombatTargetSelectorPreferred_GetObjectType() {
    if (!(CombatTargetSelectorPreferred_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorPreferred_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorPreferred_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorPreferred);
    }
    return CombatTargetSelectorPreferred_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorPreferred_GetObjectType

// @f4 0x1410a3f50  game/ai/combat/CombatTargetSelector.cpp:581
namespace ns_CombatTargetSelectorPreferred_CalculateTargetScore {
extern const float real_ff7fffff;
extern const float fCombatTargetSelectorScorePreferredTarget_uValue_str;

struct CombatTargetSelectorPreferred;
float CombatTargetSelectorStandard_CalculateTargetScore(CombatTargetSelectorPreferred* object, void* a, const uint32_t* id);

struct CombatTargetSelectorPreferred
{
    float CombatTargetSelectorPreferred_CalculateTargetScore(void* a, const uint32_t* id);

    uint8_t  unk00[0x30];
    uint32_t hPreferredTarget; // 0x30
};

// The base value, with a bonus when it is positive enough and the id is this object's.
float CombatTargetSelectorPreferred::CombatTargetSelectorPreferred_CalculateTargetScore(void* apAttacker, const uint32_t* apCombatTarget)
{
    float value = CombatTargetSelectorStandard_CalculateTargetScore(this, apAttacker, apCombatTarget);
    if (value > real_ff7fffff && *apCombatTarget == hPreferredTarget)
    {
        value += fCombatTargetSelectorScorePreferredTarget_uValue_str;
    }
    return value;
}
}   // namespace ns_CombatTargetSelectorPreferred_CalculateTargetScore

// @f4 0x1410a3f90  game/ai/combat/CombatTargetSelector.cpp:626
namespace ns_CombatTargetSelectorFixed_ctor {
// src: RTTI (global reference-count tally and class vtables in the executable)
extern volatile long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable[];   // NiRefObject
extern char CombatTargetSelector_vftable[];   // CombatTargetSelector
extern char CombatTargetSelectorFixed_vftable[];   // CombatTargetSelectorFixed

void CombatController_AddTargetSelector(void* container, void* item);
int* Actor_GetActorHandle(void* arg, int* out);

// CombatTargetSelectorFixed: only the fields touched by construction are modelled.  src: RTTI
struct CombatTargetSelectorFixed {
    void* vftable;             // 0x00
    volatile long refCount;    // 0x08
    void* volatile owner;      // 0x10
    volatile int value;        // 0x18
    volatile int fixedIndex;   // 0x1c
    volatile int field20;      // 0x20

    CombatTargetSelectorFixed(void* o, void* arg3, int idx);
};

CombatTargetSelectorFixed::CombatTargetSelectorFixed(void* apCombatController, void* apTarget, int idx)
{
    int zero = 0;
    void** vt = &this->vftable;
    *vt = NiRefObject_vftable;
    this->refCount = zero;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    this->owner = apCombatController;
    vt = &this->vftable;
    *vt = CombatTargetSelector_vftable;
    this->value = zero;
    this->fixedIndex = idx;
    this->field20 = 1;
    CombatController_AddTargetSelector(this->owner, this);
    int initialValue;
    this->vftable = CombatTargetSelectorFixed_vftable;
    int* result = Actor_GetActorHandle(apTarget, &initialValue);
    this->value = *result;
}
}   // namespace ns_CombatTargetSelectorFixed_ctor

// @f4 0x1410a4010  game/ai/combat/CombatTargetSelector.cpp:632
namespace ns_CombatTargetSelectorFixed_Update {
class CombatTargetSelectorFixed;
class CombatTargetSelectorFixed {
public:
    virtual void Update();
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint8_t * acc_0x40_0(uint8_t *r) { return *(uint8_t * *)(r + 0x40); }

// src: PC_PDB_2019 0x1410a4010
void CombatTargetSelectorFixed::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    bool v4;
    uint32_t home_8;
    uint8_t *sptarget [2];

    home_8 = *(uint32_t *)(self + 0x18);
    sptarget[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint8_t *)&home_8, (uint8_t *)sptarget);
    v3 = sptarget[0];
    v4 = ((CombatGroup *)(acc_0x40_0((uint8_t *)(*(int64_t *)(self + 0x10)))))->CheckTargetValid((Actor *)(sptarget[0]));
    if (!v4) {
        *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) | 2;
    }
    if (v3 != (uint8_t *)0x0) {
        DecRefCount(v3 + 0x20);
    }
    return;
}
}   // namespace ns_CombatTargetSelectorFixed_Update

// @f4 0x1410a4090  game/ai/combat/CombatTargetSelector.cpp:109
struct Out { int value; };

Out* CombatTargetSelectorFixed_SelectTarget(void* self, Out* out)
{
    out->value = *(int*)((char*)self + 0x18);
    return out;
}

// @f4 0x1410a40a0  game/ai/combat/CombatTargetSelector.cpp:110
extern uint32_t CombatTargetSelectorFixed_GetClassType_local_static_guard, CombatTargetSelectorFixed_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorFixed[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t CombatTargetSelectorFixed_GetObjectType() {
    if (!(CombatTargetSelectorFixed_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorFixed_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorFixed_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorFixed);
    }
    return CombatTargetSelectorFixed_GetClassType_uiclassType;
}

// @f4 0x1410a4330  game/ai/combat/CombatTargetSelector.cpp:715
namespace ns_CombatTargetSelectorRandom_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct BGSSaveGameBuffer {
    void* vtable;
    char* Buffer;         // 08
    uint32_t iBufferSize;  // 10
    uint32_t iBufferPosition;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void TargetSelectorWrite(BGSSaveGameBuffer* buffer, T value)
{
    uint32_t size = buffer->iBufferPosition + sizeof(T);
    if (size > buffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->Buffer + buffer->iBufferPosition) = value;
    buffer->iBufferPosition = size;
}

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
struct CombatTargetSelectorRandom {
    uint8_t unk00[0x30];
    float Chance;  // 30
    float Interval;  // 34
};

void CombatTargetSelector_SaveGame(CombatTargetSelectorRandom* selector, BGSSaveGameBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorRandom's vtable); the function's name is not known. Saves the base
// selector, then its two floats at +0x30 and +0x34.
void CombatTargetSelectorRandom_SaveGame(CombatTargetSelectorRandom* selector, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatTargetSelector_SaveGame(selector, apSaveGameBuffer);
    TargetSelectorWrite(apSaveGameBuffer, selector->Chance);
    TargetSelectorWrite(apSaveGameBuffer, selector->Interval);
}
}   // namespace ns_CombatTargetSelectorRandom_SaveGame

// @f4 0x1410a43c0  game/ai/combat/CombatTargetSelector.cpp:724
namespace ns_CombatTargetSelectorRandom_LoadGame {
class SelectorLoadBuffer;
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void CombatFlagsT_int_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
class CombatController;
struct CombatTargetSelectorRandom {
    void* vtable;
    void* unk08;
    CombatController* pCombatController;          // 10 (cleared before loading)
    uint32_t hTarget;       // 18 (a form ID)
    uint32_t ePriority;       // 1C
    uint8_t unk20[0x10];  // 20
    float Chance;          // 30
    float Interval;          // 34
};

void CombatObjectT_LoadGame_CombatObject(CombatTargetSelectorRandom* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorRandom's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the member at +0x20 and the floats at +0x30/+0x34.
void CombatTargetSelectorRandom_LoadGame(CombatTargetSelectorRandom* selector, SelectorLoadBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(selector, apLoadGameBuffer);
    selector->pCombatController = 0;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &selector->hTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &selector->ePriority, 4, 4);
    CombatFlagsT_int_LoadGame(selector->unk20, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &selector->Chance, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &selector->Interval, 4, 4);
}
}   // namespace ns_CombatTargetSelectorRandom_LoadGame

// @f4 0x1410a4450  game/ai/combat/CombatTargetSelector.cpp:111
namespace ns_CombatTargetSelectorRandom_GetObjectType {
extern uint32_t CombatTargetSelectorRandom_GetClassType_local_static_guard, CombatTargetSelectorRandom_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorRandom[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t CombatTargetSelectorRandom_GetObjectType() {
    if (!(CombatTargetSelectorRandom_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorRandom_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorRandom_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorRandom);
    }
    return CombatTargetSelectorRandom_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorRandom_GetObjectType

// @f4 0x1410a4680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetSelector_lambda_58af1f00_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetSelector_lambda_58af1f00_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatTargetSelector_lambda_58af1f00_operator_call

// @f4 0x1410a4700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetSelector_lambda_27d590f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetSelector_lambda_27d590f8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatTargetSelector_lambda_27d590f8_operator_call

// @f4 0x1410a4790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetSelector_lambda_92b5e963_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatTargetSelector_lambda_92b5e963_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTargetSelector_lambda_92b5e963_operator_call

// @f4 0x1410a47b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetSelector_lambda_92b5e963_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatTargetSelector_lambda_92b5e963_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTargetSelector_lambda_92b5e963_helper_func_cdecl

// @f4 0x1410a4800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetSelector_lambda_7c97d870_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetSelector_lambda_7c97d870_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTargetSelector_lambda_7c97d870_operator_call

// @f4 0x1410a4850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetSelector_lambda_7c97d870_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetSelector_lambda_7c97d870_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTargetSelector_lambda_7c97d870_helper_func_cdecl

// @f4 0x1410a48c0  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTargetSelectorStandard {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTargetSelectorStandard(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTargetSelectorStandard

// @f4 0x1410a48f0  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard {
struct Target {
    char pad0[0x18];
    uint32_t id;
    char pad1[0x2c - 0x1c];
    float value;
};


Target* CombatPtr_GetObjectA(void* self);
uint32_t* Actor_GetActorHandle(void* key, uint32_t* out);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard(void* arObjectPtr, CombatUnreachableTargetAddedEvent* arg)
{
    Target* t = CombatPtr_GetObjectA(arObjectPtr);
    uint32_t tmp;
    if (*Actor_GetActorHandle(arg->pUnreachableTarget, &tmp) == t->id)
        t->value = -1.0f;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard

// @f4 0x1410a4960  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorFixed;
extern char AutoRegisterCombatObject_CombatTargetSelectorFixed_vftable;
extern unsigned int CombatTargetSelectorFixed_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorFixed_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor(Registrant* object)
{
    if ((CombatTargetSelectorFixed_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorFixed_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorFixed_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorFixed");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorFixed_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorFixed;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorFixed_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor

// @f4 0x1410a4a50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
extern char AutoRegisterCombatObject_CombatTargetSelectorPreferred_vftable;
extern unsigned int CombatTargetSelectorPreferred_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorPreferred_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor(Registrant* object)
{
    if ((CombatTargetSelectorPreferred_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorPreferred_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorPreferred_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorPreferred");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorPreferred_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorPreferred_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor

// @f4 0x1410a4b40  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorRandom;
extern char AutoRegisterCombatObject_CombatTargetSelectorRandom_vftable;
extern unsigned int CombatTargetSelectorRandom_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorRandom_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor(Registrant* object)
{
    if ((CombatTargetSelectorRandom_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorRandom_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorRandom_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorRandom");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorRandom_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorRandom;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorRandom_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor

// @f4 0x1410a4c30  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorStandard;
extern char AutoRegisterCombatObject_CombatTargetSelectorStandard_vftable;
extern unsigned int CombatTargetSelectorStandard_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorStandard_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor(Registrant* object)
{
    if ((CombatTargetSelectorStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorStandard_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorStandard");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorStandard_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorStandard;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorStandard_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor

// @f4 0x1410a4d20  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorFixed {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorFixed

// @f4 0x1410a4d70  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorPreferred {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorPreferred[];
extern const void* const AutoRegisterCreator_vftable_CombatTargetSelectorPreferred[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatTargetSelectorPreferred(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatTargetSelectorPreferred(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatTargetSelectorPreferred;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorPreferred

// @f4 0x1410a4dc0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorRandom {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorRandom;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorRandom

// @f4 0x1410a4e10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorStandard {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorStandard[];
extern const void* const AutoRegisterCreator_vftable_CombatTargetSelectorStandard[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatTargetSelectorStandard(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatTargetSelectorStandard(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatTargetSelectorStandard;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatTargetSelectorStandard;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorStandard

// @f4 0x1410a4e60  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorFixed {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorFixed

// @f4 0x1410a4eb0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorPreferred {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, ...>
// (constructor): registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatTargetSelectorPreferred(const void** factory, const unsigned int& aIdentifier)
{
    *factory = &AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
    const void* self = factory;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8, aIdentifier, &self);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorPreferred

// @f4 0x1410a4f00  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorRandom {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorRandom[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatTargetSelectorRandom(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatTargetSelectorRandom(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatTargetSelectorRandom;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorRandom

// @f4 0x1410a4f50  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorStandard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorStandard

// @f4 0x1410a4fe0  game/ai/combat/combatdelegate.h:87
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_void_cdecl_CombatUnreachableTargetAddedEvent_ctor_CombatTargetSelector(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    (self)->unk_field_2 = unk_arg2;
    return self;
}

// @f4 0x1410a5480
namespace ns_CombatTargetSelectorFixed_dtor {
extern unsigned char CombatTargetSelector_vftable[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

class CombatController;
struct CombatTargetSelectorFixed
{
    void* unknown000;
    uint8_t unknown008[0x8];
    CombatController* pCombatController;
};

void CombatTargetSelectorFixed_dtor(CombatTargetSelectorFixed* object)
{
    object->unknown000 = CombatTargetSelector_vftable;
    void* source = object->pCombatController;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetSelectorFixed_dtor

// @f4 0x1410a54c0
namespace ns_CombatTargetSelectorPreferred_dtor {
extern "C" void* CombatTargetSelectorStandard_vftable;
extern "C" void* CombatTargetSelector_vftable;
extern "C" int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern "C" void CombatPtr_ctor(void* self, void* obj);
extern "C" void CombatEventSource_Unregister(void* self, int a, void* b);
extern "C" void CombatController_RemoveTargetSelector(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);

class CombatController;
struct CombatTargetSelectorStandard {
    void* vtable;
    uint64_t unk08;
    CombatController* pCombatController;
};

extern "C" void CombatTargetSelectorPreferred_dtor(CombatTargetSelectorStandard* self)
{
    self->vtable = &CombatTargetSelectorStandard_vftable;
    if (self->pCombatController != nullptr) {
        uint8_t local[16];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->pCombatController, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, local);
    }
    void* p = self->pCombatController;
    self->vtable = &CombatTargetSelector_vftable;
    if (p != nullptr) {
        CombatController_RemoveTargetSelector(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatTargetSelectorPreferred_dtor

// @f4 0x1410a5530
namespace ns_CombatTargetSelectorRandom_dtor {
extern unsigned char CombatTargetSelector_vftable[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

class CombatController;
struct CombatTargetSelectorRandom
{
    void* unknown000;
    uint8_t unknown008[0x8];
    CombatController* pCombatController;
};

void CombatTargetSelectorRandom_dtor(CombatTargetSelectorRandom* object)
{
    object->unknown000 = CombatTargetSelector_vftable;
    void* source = object->pCombatController;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetSelectorRandom_dtor

// @f4 0x1410a5570
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorFixed@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorFixed@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorFixed> : public AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorFixed>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorFixed>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorFixed>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_scalar_deleting_dtor

// @f4 0x1410a55c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorPreferred@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorPreferred@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorPreferred> : public AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorPreferred>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorPreferred>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorPreferred>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a5610
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorRandom@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorRandom@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorRandom> : public AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorRandom>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorRandom>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorRandom>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_scalar_deleting_dtor

// @f4 0x1410a5660
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorStandard@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorStandard> : public AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorStandard>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorStandard>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorStandard>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a56b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorFixed@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorFixed

// @f4 0x1410a5700
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorPreferred@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a5750
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorRandom {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for CombatObjectBase factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorRandom(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorRandom

// @f4 0x1410a57a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a57f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorFixed

// @f4 0x1410a5840
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a5890
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorRandom {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorRandom

// @f4 0x1410a58e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a5930
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorFixed

// @f4 0x1410a5980
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a59d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorRandom {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorRandom

// @f4 0x1410a5a20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a5a70
namespace ns_CombatTargetSelector_scalar_deleting_dtor {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelector_scalar_deleting_dtor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, selector, 0);
    }
    return selector;
}
}   // namespace ns_CombatTargetSelector_scalar_deleting_dtor

// @f4 0x1410a5af0
namespace ns_CombatTargetSelectorFixed_scalar_deleting_dtor {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelectorFixed_scalar_deleting_dtor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, selector, 0);
    }
    return selector;
}
}   // namespace ns_CombatTargetSelectorFixed_scalar_deleting_dtor

// @f4 0x1410a5b70
namespace ns_CombatTargetSelectorPreferred_scalar_deleting_dtor {
struct CombatTargetSelectorPreferred;

class CombatController;
struct CombatTargetSelectorPreferred
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    CombatController* pCombatController; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern unsigned char CombatTargetSelector_vftable[];
extern unsigned char CombatTargetSelectorStandard_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatEventSource_Unregister(void*, int, void*);
void* CombatController_RemoveTargetSelector(void*, CombatTargetSelectorPreferred*);
void* CombatPtr_ctor(void*, CombatTargetSelectorPreferred*);
void* CombatObjectBase_dtor(CombatTargetSelectorPreferred*);
void* MemoryManager_Deallocate(void*, CombatTargetSelectorPreferred*, int);
void* MemoryManager_UpdateInitState(void*, void*);

CombatTargetSelectorPreferred* CombatTargetSelectorPreferred_scalar_deleting_dtor(CombatTargetSelectorPreferred* apArg1, int apArg2)
{
    unsigned char tmp[16];
    apArg1->m0 = CombatTargetSelectorStandard_vftable;
    if (apArg1->pCombatController != 0)
    {
        CombatPtr_ctor(tmp, apArg1);
        CombatEventSource_Unregister(apArg1->pCombatController, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, tmp);
    }
    void* value3 = apArg1->pCombatController;
    apArg1->m0 = CombatTargetSelector_vftable;
    if (value3 != 0)
    {
        CombatController_RemoveTargetSelector(value3, apArg1);
    }
    CombatObjectBase_dtor(apArg1);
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
}   // namespace ns_CombatTargetSelectorPreferred_scalar_deleting_dtor

// @f4 0x1410a5c20
namespace ns_CombatTargetSelectorRandom_scalar_deleting_dtor {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelectorRandom_scalar_deleting_dtor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, selector, 0);
    }
    return selector;
}
}   // namespace ns_CombatTargetSelectorRandom_scalar_deleting_dtor

// @f4 0x1410a5ca0
namespace ns_CombatTargetSelectorStandard_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Handle
{
    void* data[2];
};

void CombatPtr_ctor(Handle* out, void* owner) throw();
void CombatEventSource_Unregister(void* target, uint32_t id, Handle* handle) throw();
void CombatController_RemoveTargetSelector(void* target, void* owner) throw();

class CombatTargetSelectorBase_CombatObjectBase_dtor
{
public:
    virtual ~CombatTargetSelectorBase_CombatObjectBase_dtor() throw();
};

class CombatController;
class CombatTargetSelector : public CombatTargetSelectorBase_CombatObjectBase_dtor
{
public:
    virtual ~CombatTargetSelector() throw()
    {
        if (target)
            CombatController_RemoveTargetSelector(target, this);
    }

    char pad08[8];
    CombatController* target;       // 0x10
};

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    virtual ~CombatTargetSelectorStandard() throw()
    {
        if (target)
        {
            Handle handle;
            CombatPtr_ctor(&handle, this);
            CombatEventSource_Unregister(target, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, &handle);
        }
    }

    void* CombatTargetSelectorStandard_scalar_deleting_dtor(uint32_t flags);
};

void* CombatTargetSelectorStandard::CombatTargetSelectorStandard_scalar_deleting_dtor(uint32_t flags)
{
    this->CombatTargetSelectorStandard::~CombatTargetSelectorStandard();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_CombatTargetSelectorStandard_scalar_deleting_dtor

// @f4 0x1410a5d50  game/ai/combat/CombatTargetSelector.h:65
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void CombatTargetSelector_ClearCombatController(Self* self)
{
    self->value = nullptr;
}

// @f4 0x1410a5d60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Create {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t NiRefObject_vftable[];
extern "C" uint8_t CombatTargetSelectorFixed_vftable[];
extern "C" long NiRefObject_ms_uiObjects;

// src: reasoned name — a reference-counted combat object.
struct Obj
{
    void* m_pVtable;       // 0x00
    uint32_t m_uRefCount;  // 0x08
    uint8_t m_auGap0c[0xc];
    uint32_t m_uField18;   // 0x18
    uint8_t m_auGap1c[4];
    uint32_t m_uField20;   // 0x20
};

// src: reasoned name — creates a combat target selector.
Obj* BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Obj* object = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
    if (object)
    {
        object->m_pVtable = NiRefObject_vftable;
        object->m_uRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->m_uField18 = 0;
        object->m_uField20 = 0;
        object->m_pVtable = CombatTargetSelectorFixed_vftable;
    }
    else
    {
        object = NULL;
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Create

// @f4 0x1410a5dd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

class AITimer {
    float startTime, targetTime;
public:
    AITimer() : startTime(-FLT_MAX), targetTime(-FLT_MAX) {}
};

class CombatController;
class ActorHandle {
    unsigned handle;
public:
    ActorHandle() : handle(0) {}
};

class CombatTargetSelector : public CombatObject {
    CombatController* controller;
    ActorHandle targetHandle;
    float targetScore;
    unsigned flags;
public:
    CombatTargetSelector() : flags(0) {}
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
    AITimer timer;
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorStandard {
    ActorHandle preferredTargetHandle;
public:
    virtual ~CombatTargetSelectorPreferred();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1410a5dd0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Create

// @f4 0x1410a5e50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    volatile long refCount;
};

class __declspec(novtable) CombatTargetSelector : public NiRefObject {
public:
    CombatTargetSelector() : hTarget_iBits(0), Flags_Flags(0) {}

    uint64_t pCombatController;
    uint32_t hTarget_iBits;
    uint32_t ePriority;
    uint32_t Flags_Flags;
    uint32_t unk24;
};

struct AITimer {
    AITimer() : lastTime(-FLT_MAX), nextTime(-FLT_MAX) {}

    float lastTime;
    float nextTime;
};

// src: RTTI
class CombatTargetSelectorRandom : public CombatTargetSelector {
public:
    CombatTargetSelectorRandom() : minInterval(0.1f), chance(0.5f) {}
    virtual ~CombatTargetSelectorRandom();

    AITimer times;
    float minInterval;
    float chance;
};

// Creates a random target selector.
CombatTargetSelector* BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Create() {
    return new CombatTargetSelectorRandom();
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Create

// @f4 0x1410a5ee0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    __forceinline NiRefObject() : refCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t refCount;
};

struct AITimer {
    __forceinline AITimer() : minimum(-3.402823466e+38f), maximum(-3.402823466e+38f) {}

    float minimum;
    float maximum;
};

class __declspec(novtable) CombatTargetSelector : public NiRefObject {
public:
    __forceinline CombatTargetSelector() : hTarget_iBits(0), Flags_Flags(0) {}

    uint64_t pCombatController;
    uint32_t hTarget_iBits;
    uint32_t ePriority;
    uint32_t Flags_Flags;
    uint32_t unk24;
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
public:
    __forceinline CombatTargetSelectorStandard() {}
    virtual ~CombatTargetSelectorStandard();

    AITimer range;
};

// Allocates a new CombatTargetSelectorStandard.
CombatTargetSelectorStandard* BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Create() {
    return new CombatTargetSelectorStandard();
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Create

// @f4 0x1410a5f60  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5f80  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fa0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fc0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fe0  game/ai/combat/CombatTargetSelector.h:61
// Object whose flag word lives at offset 0x20; earlier fields are not known yet.
struct Unk {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t flags;  // 20
};

// Sets bit 1 of the object's flag word.
void CombatTargetSelector_Disable(Unk* obj) {
    obj->flags |= 2;
}

// @f4 0x1410a5ff0  game/ai/combat/CombatTargetSelector.h:79
namespace ns_CombatTargetSelector_GetClassType {
extern uint32_t CombatTargetSelector_GetClassType_local_static_guard, CombatTargetSelector_GetClassType_uiclassType;
extern const char str_CombatTargetSelector[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t CombatTargetSelector_GetClassType() {
    if (!(CombatTargetSelector_GetClassType_local_static_guard & 1)) {
        CombatTargetSelector_GetClassType_local_static_guard |= 1;
        return CombatTargetSelector_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelector);
    }
    return CombatTargetSelector_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelector_GetClassType

// @f4 0x1410a6030  game/ai/combat/CombatTargetSelector.h:159
namespace ns_CombatTargetSelectorFixed_GetClassType {
extern uint32_t CombatTargetSelectorFixed_GetClassType_local_static_guard, CombatTargetSelectorFixed_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorFixed[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t CombatTargetSelectorFixed_GetClassType() {
    if (!(CombatTargetSelectorFixed_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorFixed_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorFixed_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorFixed);
    }
    return CombatTargetSelectorFixed_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorFixed_GetClassType

// @f4 0x1410a6070  game/ai/combat/CombatTargetSelector.h:137
namespace ns_CombatTargetSelectorPreferred_GetClassType {
extern uint32_t CombatTargetSelectorPreferred_GetClassType_local_static_guard, CombatTargetSelectorPreferred_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorPreferred[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t CombatTargetSelectorPreferred_GetClassType() {
    if (!(CombatTargetSelectorPreferred_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorPreferred_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorPreferred_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorPreferred);
    }
    return CombatTargetSelectorPreferred_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorPreferred_GetClassType

// @f4 0x1410a60b0  game/ai/combat/CombatTargetSelector.h:181
namespace ns_CombatTargetSelectorRandom_GetClassType {
extern uint32_t CombatTargetSelectorRandom_GetClassType_local_static_guard, CombatTargetSelectorRandom_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorRandom[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t CombatTargetSelectorRandom_GetClassType() {
    if (!(CombatTargetSelectorRandom_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorRandom_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorRandom_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorRandom);
    }
    return CombatTargetSelectorRandom_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorRandom_GetClassType

// @f4 0x1410a60f0  game/ai/combat/CombatTargetSelector.h:111
namespace ns_CombatTargetSelectorStandard_GetClassType {
extern uint32_t CombatTargetSelectorStandard_GetClassType_local_static_guard, CombatTargetSelectorStandard_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t CombatTargetSelectorStandard_GetClassType() {
    if (!(CombatTargetSelectorStandard_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorStandard_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorStandard);
    }
    return CombatTargetSelectorStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorStandard_GetClassType

// @f4 0x1410a6130  game/ai/combat/CombatGroup.h:466


void CombatGroup_UpdateCombatStrength();

float CombatGroup::GetMemberTotalHealth()
{
	CombatGroup_UpdateCombatStrength();
	return fMemberTotalHealth;
}

// @f4 0x1410a6150  game/ai/combat/CombatGroup.h:470


void CombatGroup_UpdateCombatStrength();

float CombatGroup::GetTargetWeightedDPS()
{
	CombatGroup_UpdateCombatStrength();
	return fTargetWeightedDPS;
}

// @f4 0x142abad20  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector);
}

// @f4 0x142abad50  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatTargetSelector()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abad60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector

// @f4 0x142abad70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector

// @f4 0x142abad80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector

// @f4 0x142abad90  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatTargetSelector {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatTargetSelector()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatTargetSelector

// @f4 0x142abadb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float DEG_15_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_DEG_15_CombatTargetSelector()
{
    DEG_15_CombatTargetSelector = DEG_1_CombatTargetSelector * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatTargetSelector

// @f4 0x142abadd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatTargetSelector {
extern float DEG_TO_RAD_CombatTargetSelector;
extern float DEG_1_CombatTargetSelector;

void init_DEG_1_CombatTargetSelector()
{
    DEG_1_CombatTargetSelector = DEG_TO_RAD_CombatTargetSelector;
}
}   // namespace ns_init_DEG_1_CombatTargetSelector

// @f4 0x142abadf0  bscore/bscoremath.h:49
extern float DEG_1_CombatTargetSelector;
extern float DEG_45_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_DEG_45_CombatTargetSelector()
{
    DEG_45_CombatTargetSelector = DEG_1_CombatTargetSelector * 45.0f;
}

// @f4 0x142abae10  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float DEG_90_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_DEG_90_CombatTargetSelector()
{
    DEG_90_CombatTargetSelector = DEG_1_CombatTargetSelector * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatTargetSelector

// @f4 0x142abae30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatTargetSelector[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatTargetSelector()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatTargetSelector, 0);
}

// @f4 0x142abaea0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTargetSelector {
extern float fHk2BSScaleSC_CombatTargetSelector;
extern float fBS2HkScaleSC_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatTargetSelector()
{
    fBS2HkScaleSC_CombatTargetSelector = 1.0f / fHk2BSScaleSC_CombatTargetSelector;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTargetSelector

// @f4 0x142abaec0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetSelector {
extern float DEG_15_CombatTargetSelector;
extern float fMaxAngleToConsiderForwardC_CombatTargetSelector;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetSelector()
{
    fMaxAngleToConsiderForwardC_CombatTargetSelector = DEG_15_CombatTargetSelector;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetSelector

// @f4 0x142abaee0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float fSmallAngleS_CombatTargetSelector;

void init_Movement_Constants_fSmallAngleS_CombatTargetSelector()
{
    fSmallAngleS_CombatTargetSelector = DEG_1_CombatTargetSelector;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatTargetSelector

// @f4 0x142abaf00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float fSmallAngleSpeedS_CombatTargetSelector;

void init_Movement_Constants_fSmallAngleSpeedS_CombatTargetSelector()
{
    fSmallAngleSpeedS_CombatTargetSelector = DEG_1_CombatTargetSelector;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTargetSelector

// @f4 0x142abaf20  game/ai/combat/CombatTargetSelector.cpp:95
namespace ns_init_registerCombatTargetSelectorFixed {
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorFixed;
void AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorFixed();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorFixed()
{
    AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor(&registerCombatTargetSelectorFixed);
    return atexit_atonexit(atexit_registerCombatTargetSelectorFixed);
}
}   // namespace ns_init_registerCombatTargetSelectorFixed

// @f4 0x142abaf40  game/ai/combat/CombatTargetSelector.cpp:94
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorPreferred;
void AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorPreferred();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorPreferred()
{
    AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor(&registerCombatTargetSelectorPreferred);
    return atexit_atonexit(atexit_registerCombatTargetSelectorPreferred);
}

// @f4 0x142abaf60  game/ai/combat/CombatTargetSelector.cpp:96
namespace ns_init_registerCombatTargetSelectorRandom {
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorRandom;
void AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorRandom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorRandom()
{
    AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor(&registerCombatTargetSelectorRandom);
    return atexit_atonexit(atexit_registerCombatTargetSelectorRandom);
}
}   // namespace ns_init_registerCombatTargetSelectorRandom

// @f4 0x142abaf80  game/ai/combat/CombatTargetSelector.cpp:93
namespace ns_init_registerCombatTargetSelectorStandard {
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorStandard;
void AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorStandard();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorStandard()
{
    AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor(&registerCombatTargetSelectorStandard);
    return atexit_atonexit(atexit_registerCombatTargetSelectorStandard);
}
}   // namespace ns_init_registerCombatTargetSelectorStandard

// @f4 0x142abafa0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTargetSelector {
extern float fBS2HkScaleSC_CombatTargetSelector;
extern float vBS2HkScaleSC_CombatTargetSelector;
extern float vBS2HkScaleSC_m128_f32_1_CombatTargetSelector;
extern float vBS2HkScaleSC_m128_f32_2_CombatTargetSelector;

void init_bhkConvert_vBS2HkScaleSC_CombatTargetSelector()
{
	vBS2HkScaleSC_CombatTargetSelector = fBS2HkScaleSC_CombatTargetSelector;
	vBS2HkScaleSC_m128_f32_1_CombatTargetSelector = fBS2HkScaleSC_CombatTargetSelector;
	vBS2HkScaleSC_m128_f32_2_CombatTargetSelector = fBS2HkScaleSC_CombatTargetSelector;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTargetSelector

// @f4 0x142abafd0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTargetSelector {
extern float fHk2BSScaleSC_CombatTargetSelector;
extern float vHk2BSScaleSC_CombatTargetSelector;
extern float vHk2BSScaleSC_m128_f32_1_CombatTargetSelector;
extern float vHk2BSScaleSC_m128_f32_2_CombatTargetSelector;

void init_bhkConvert_vHk2BSScaleSC_CombatTargetSelector()
{
	vHk2BSScaleSC_CombatTargetSelector = fHk2BSScaleSC_CombatTargetSelector;
	vHk2BSScaleSC_m128_f32_1_CombatTargetSelector = fHk2BSScaleSC_CombatTargetSelector;
	vHk2BSScaleSC_m128_f32_2_CombatTargetSelector = fHk2BSScaleSC_CombatTargetSelector;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTargetSelector

// @f4 0x142beadf0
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

// @f4 0x142beae50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector

// @f4 0x142beae60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector

// @f4 0x142beae70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector()
{
}

// @f4 0x142beaec0
namespace ns_atexit_registerCombatTargetSelectorFixed {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorFixed;

void atexit_registerCombatTargetSelectorFixed()
{
    registerCombatTargetSelectorFixed = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorFixed

// @f4 0x142beaed0
namespace ns_atexit_registerCombatTargetSelectorPreferred {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorPreferred;

void atexit_registerCombatTargetSelectorPreferred()
{
    registerCombatTargetSelectorPreferred = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorPreferred

// @f4 0x142beaee0
namespace ns_atexit_registerCombatTargetSelectorRandom {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorRandom;

void atexit_registerCombatTargetSelectorRandom()
{
    registerCombatTargetSelectorRandom = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorRandom

// @f4 0x142beaef0
namespace ns_atexit_registerCombatTargetSelectorStandard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorStandard;

void atexit_registerCombatTargetSelectorStandard()
{
    registerCombatTargetSelectorStandard = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorStandard
