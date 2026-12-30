// Functions of bsanimation/BSStateMachineCallbackSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "types/BSStateMachineCallbackSingleton.h"

// @f4 0x141710380  bsanimation/BSStateMachineCallbackSingleton.cpp:16
namespace ns_BSStateMachineCallbackSingleton_ctor {
extern void* IStateMachineCallbackSingleton_vftable[]; // ??_7IStateMachineCallbackSingleton@@6B@
extern void* BSStateMachineCallbackSingleton_vftable[]; // ??_7BSStateMachineCallbackSingleton@@6B@

struct BSStateMachineCallbackSingleton;
extern BSStateMachineCallbackSingleton* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton; // the singleton

// The interface part (vtable).
struct Interface
{
    void** vtable;
};

// The singleton registration part, at 8.
struct SingletonBase
{
    uint8_t unk00[8];
};

// src: RTTI (BSStateMachineCallbackSingleton : IStateMachineCallbackSingleton, BSTSingletonExplicit)
struct BSStateMachineCallbackSingleton : Interface, SingletonBase
{
    BSStateMachineCallbackSingleton* BSStateMachineCallbackSingleton_ctor(); // constructor
};

BSStateMachineCallbackSingleton* BSStateMachineCallbackSingleton::BSStateMachineCallbackSingleton_ctor()
{
    vtable = IStateMachineCallbackSingleton_vftable;
    SingletonBase* base = this;
    BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = static_cast<BSStateMachineCallbackSingleton*>(base);
    vtable = BSStateMachineCallbackSingleton_vftable;
    return this;
}
}   // namespace ns_BSStateMachineCallbackSingleton_ctor

// @f4 0x1417103d0  bsanimation/BSStateMachineCallbackSingleton.cpp:20
namespace ns_BSStateMachineCallbackSingleton_dtor {
struct BSStateMachineCallbackSingleton;

struct BSStateMachineCallbackSingleton
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
extern void* IStateMachineCallbackSingleton_vftable[];

void BSStateMachineCallbackSingleton_dtor(BSStateMachineCallbackSingleton* apThis)
{
	BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = 0;
	apThis->pVtable = IStateMachineCallbackSingleton_vftable;
}
}   // namespace ns_BSStateMachineCallbackSingleton_dtor

// @f4 0x1417103f0  bsanimation/BSStateMachineCallbackSingleton.cpp:24
namespace ns_BSStateMachineCallbackSingleton_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
extern "C" uint64_t IStateMachineCallbackSingleton_pInstance;

extern "C" void BSStateMachineCallbackSingleton_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
    IStateMachineCallbackSingleton_pInstance = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = nullptr;
    }
}
}   // namespace ns_BSStateMachineCallbackSingleton_KillSDM

// @f4 0x141710430  bsanimation/BSStateMachineCallbackSingleton.cpp:32
namespace ns_BSStateMachineCallbackSingleton_OnActivateImpl {
void* BShkbAnimationGraphHelpers_GetGraphFromContext(void* object);
void BShkbAnimationGraph_PushSpeedContour(void* destination, void* source, void* object);

struct hkbStateMachine
{
    uint8_t unknown000[0x30];
    uint8_t unknown030;
};

void BSStateMachineCallbackSingleton_OnActivateImpl(BSStateMachineCallbackSingleton* destination, void* arContextC, hkbStateMachine* arStateMachineC)
{
    if ((arStateMachineC->unknown030 & 4) > 0)
    {
        void* found = BShkbAnimationGraphHelpers_GetGraphFromContext(arContextC);
        if (found)
            BShkbAnimationGraph_PushSpeedContour(found, arContextC, arStateMachineC);
    }
}
}   // namespace ns_BSStateMachineCallbackSingleton_OnActivateImpl

// @f4 0x141710480  bsanimation/BSStateMachineCallbackSingleton.cpp:42
namespace ns_BSStateMachineCallbackSingleton_OnDeactivateImpl {
struct StateMachine;
struct StateHandler;

// State-machine event; the flags byte sits at 0x30.
struct hkbStateMachine
{
    uint8_t headerData[0x30];
    uint8_t flags;  // 0x30
};

// Singleton forwarding state-machine callbacks.
struct BSStateMachineCallbackSingleton
{
    void* vtable;

    void BSStateMachineCallbackSingleton_OnDeactivateImpl(StateMachine* machine, hkbStateMachine* event);
};

StateHandler* BShkbAnimationGraphHelpers_GetGraphFromContext(StateMachine* machine);
void BShkbAnimationGraph_PopSpeedContour(StateHandler* handler, StateMachine* machine, hkbStateMachine* event);

// Forwards events flagged with bit 2 to the machine's handler, if it has one.
void BSStateMachineCallbackSingleton::BSStateMachineCallbackSingleton_OnDeactivateImpl(StateMachine* arContextC, hkbStateMachine* arStateMachineC)
{
    if ((arStateMachineC->flags & 4) > 0)
    {
        StateHandler* handler = BShkbAnimationGraphHelpers_GetGraphFromContext(arContextC);
        if (handler)
            BShkbAnimationGraph_PopSpeedContour(handler, arContextC, arStateMachineC);
    }
}
}   // namespace ns_BSStateMachineCallbackSingleton_OnDeactivateImpl

// @f4 0x1417104e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSStateMachineCallbackSingleton_lambda_872be271_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSStateMachineCallbackSingleton_lambda_872be271_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSStateMachineCallbackSingleton_lambda_872be271_operator_call

// @f4 0x141710570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSStateMachineCallbackSingleton_lambda_13ef19dc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSStateMachineCallbackSingleton_lambda_13ef19dc_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSStateMachineCallbackSingleton_lambda_13ef19dc_operator_call

// @f4 0x1417105c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSStateMachineCallbackSingleton_lambda_13ef19dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSStateMachineCallbackSingleton_lambda_13ef19dc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSStateMachineCallbackSingleton_lambda_13ef19dc_helper_func_cdecl

// @f4 0x1417106e0
namespace ns_BSStateMachineCallbackSingleton_scalar_deleting_dtor {
struct BSStateMachineCallbackSingleton;

struct BSStateMachineCallbackSingleton
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IStateMachineCallbackSingleton_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSStateMachineCallbackSingleton_scalar_deleting_dtor(BSStateMachineCallbackSingleton* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = 0;
    apArg1->m0 = IStateMachineCallbackSingleton_vftable;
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
}   // namespace ns_BSStateMachineCallbackSingleton_scalar_deleting_dtor

// @f4 0x141710740
namespace ns_IStateMachineCallbackSingleton_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIStateMachineCallbackSingleton@@)
class IStateMachineCallbackSingleton {
public:
    virtual ~IStateMachineCallbackSingleton() {}
};

// src: RTTI (slot 0 of IStateMachineCallbackSingleton's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IStateMachineCallbackSingleton* object, unsigned int flags)
{
    object->IStateMachineCallbackSingleton::~IStateMachineCallbackSingleton();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IStateMachineCallbackSingleton_scalar_deleting_dtor

// @f4 0x1417107a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSStateMachineCallbackSingleton {

extern BSStateMachineCallbackSingleton* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSStateMachineCallbackSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSStateMachineCallbackSingletonSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global->~BSStateMachineCallbackSingleton();
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSStateMachineCallbackSingleton

// @f4 0x1417107d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSStateMachineCallbackSingleton {

extern BSStateMachineCallbackSingleton* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>
struct BSStateMachineCallbackSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSStateMachineCallbackSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global->~BSStateMachineCallbackSingleton();
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSStateMachineCallbackSingleton

// @f4 0x142ae11e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSStateMachineCallbackSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSStateMachineCallbackSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSStateMachineCallbackSingleton, 0);
}
