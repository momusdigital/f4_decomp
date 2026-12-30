// Functions of game/script/bindings/BGSScrollItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "shared/HandleOwner.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefObject.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "MemoryManager.h"

// @f4 0x1413e58b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScrollItemBindings_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSScrollItemBindings_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSScrollItemBindings_lambda_3917b636_operator_call

// @f4 0x1413e5900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScrollItemBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScrollItemBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSScrollItemBindings_lambda_4b841932_operator_call

// @f4 0x1413e5c10  game/script/bindings/BGSScrollItemBindings.cpp:116
struct Object;
struct Type1_10;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Member18_Object k18;
	Member1c_Object k1c;
};

struct Type1_10
{
	char pad00[0x14];
	unsigned int u14;
};

unsigned char GameScript_WriteFormIDToSave(unsigned __int64, unsigned int);
unsigned char GameScript_SaveObjectReferenceHandle(unsigned __int64, void*);

unsigned char GameScript_ScrollCastFunctor_SaveImpl(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_10* p102 = apThis->p10;
	unsigned int u142;
	u142 = 0;
	if (p102)
	{
	u142 = p102->u14;
	}
	unsigned char writeFormIDToSave = GameScript_WriteFormIDToSave(auiArg1, u142);
	unsigned __int64 v3;
	v3 = writeFormIDToSave;
	if ((unsigned char)writeFormIDToSave)
	{
	unsigned char k182 = GameScript_SaveObjectReferenceHandle(auiArg1, &apThis->k18);
	unsigned __int64 v2;
	v2 = k182;
	if ((unsigned char)k182)
	{
	unsigned char k1c2 = GameScript_SaveObjectReferenceHandle(auiArg1, &apThis->k1c);
	if ((unsigned char)k1c2)
	{
	return 1;
	}
	v2 = k1c2;
	}
	v3 = v2;
	}
	return 0;
}

// @f4 0x1413e5c80  game/script/bindings/BGSScrollItemBindings.cpp:136
namespace ns_GameScript_ScrollCastFunctor_LoadImpl {
struct SaveReader;
struct LoadContext;

class TESFileArray;
struct TESForm
{
    void* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t changeFlags;
    uint8_t formType;
};

struct IVirtualMachine
{
    virtual ~IVirtualMachine();

    long referenceCount;
};

struct ScriptSystem
{
    IVirtualMachine* State()
    {
        const size_t stateOffset = 0xb0;
        return *reinterpret_cast<IVirtualMachine**>(reinterpret_cast<char*>(this) + stateOffset);
    }
};

extern ScriptSystem* BSTSingletonSDMBase_pinstanceS_GameVM;
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool GameScript_ReadFormIDFromSave(SaveReader* reader, uint32_t* formId);
bool GameScript_LoadObjectReferenceHandle(SaveReader* reader, uint32_t* reference, bool* resolved);

struct ScrollCastFunctor
{
    void* vtable;
    uint64_t stackId;
    TESForm* scroll;
    uint32_t caster;
    uint32_t target;
    IVirtualMachine* state;

    bool ReadPayload(SaveReader* reader, bool* resolved);
    bool LoadImpl(SaveReader* reader, LoadContext* context, bool& resolved);
};

__forceinline bool ScrollCastFunctor::ReadPayload(SaveReader* reader, bool* resolved)
{
    uint32_t formId = 0;
    if (!GameScript_ReadFormIDFromSave(reader, &formId))
        return false;
    if (formId)
    {
        TESForm* form = TESForm_GetFormByNumericID(formId);
        bool isScroll;
        if (form && form->formType == 0x1a)
        {
            isScroll = true;
            scroll = form;
        }
        else
        {
            isScroll = false;
        }
        *resolved = *resolved && isScroll;
    }
    return GameScript_LoadObjectReferenceHandle(reader, &caster, resolved)
        && GameScript_LoadObjectReferenceHandle(reader, &target, resolved);
}

bool ScrollCastFunctor::LoadImpl(SaveReader* aStorage, LoadContext*, bool& arDataValid)
{
    const bool loaded = ReadPayload(aStorage, &arDataValid);
    IVirtualMachine* replacement = BSTSingletonSDMBase_pinstanceS_GameVM->State();
    IVirtualMachine* previous = state;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        state = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            delete previous;
    }
    return loaded;
}
}   // namespace ns_GameScript_ScrollCastFunctor_LoadImpl

// @f4 0x1413e5d70  game/script/bindings/BGSScrollItemBindings.cpp:166
namespace ns_GameScript_latentMem_Scroll_Cast {
// src: PC_PDB_2019 0x1413e5d70
// The vtable of ScrollCastFunctor and the globals used by the latent cast function.
extern "C" {
    extern char GameScript_ScrollCastFunctor_vftable;                 // ScrollCastFunctor vftable
    extern char MemoryManager_Instance_cbuffer;                 // memory manager buffer
    extern unsigned int MemoryManager_Instance_uiinitFence;         // memory manager init fence
    extern void* BSTSingletonSDMBase_pinstanceS_GameVM;                // GameVM singleton
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    void* MemoryManager_Allocate(void*, size_t, unsigned int, bool);
    unsigned int* TESObjectREFR_GetHandle(void*, unsigned int*);
    bool GameVM_QueueRenderSafeCall(void*, void*);
}

namespace BSScript {
struct IVirtualMachine {
    void* vtable;
    long refCount;
};
}

struct ScrollItem;
struct TESObjectREFR;

struct DelayFunctor {
    void* vtable;
    long refCount;
};

struct FunctorPointer {
    DelayFunctor* ptr;
    FunctorPointer(DelayFunctor* p) : ptr(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    ~FunctorPointer() {
        DelayFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            (reinterpret_cast<void (__fastcall *)(DelayFunctor*, int)>(vt[0]))(p, 1);
        }
    }
};

struct ScrollCastFunctor {
    void* vtable;
    long refCount;
    unsigned int stackID;
    void* apSelf;
    unsigned int arg1Handle;
    unsigned int arg2Handle;
    void* apVM;
};

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413e5d70
bool latentMem_Scroll_Cast(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                           ScrollItem* apSelf, TESObjectREFR* arg1, TESObjectREFR* arg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrollCastFunctor* functor = static_cast<ScrollCastFunctor*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false));

    if (functor) {
        unsigned int hArg2, hArg1;
        unsigned int* handle2 = TESObjectREFR_GetHandle(arg2, &hArg2);
        unsigned int* handle1 = TESObjectREFR_GetHandle(arg1, &hArg1);
        functor->refCount = 0;
        functor->stackID = auiStackID;
        functor->apSelf = apSelf;
        void** slot = &functor->vtable;
        slot[0] = &GameScript_ScrollCastFunctor_vftable;
        functor->arg1Handle = *handle1;
        functor->arg2Handle = *handle2;
        void** vmSlot = &functor->apVM;
        *vmSlot = apVM;
        if (apVM) _InterlockedIncrement(&apVM->refCount);
    } else {
        functor = nullptr;
    }

    FunctorPointer smartPtr(reinterpret_cast<DelayFunctor*>(functor));
    return GameVM_QueueRenderSafeCall(BSTSingletonSDMBase_pinstanceS_GameVM, &smartPtr);
}

} // namespace
} // namespace GameScript
}   // namespace ns_GameScript_latentMem_Scroll_Cast

// @f4 0x1413e5e80  game/script/bindings/BGSScrollItemBindings.cpp:175
struct Holder {
    Sink* sink;
};

// Reports entry 26 as "Scroll".  src: STRING "Scroll"
void GameScript_BindScrollItemTypeToScript(Holder* holder)
{
    holder->sink->Report(26, "Scroll");
}

// @f4 0x1413e5fc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScrollItemBindings_lambda_ccca18c6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSScrollItemBindings_lambda_ccca18c6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSScrollItemBindings_lambda_ccca18c6_operator_call

// @f4 0x1413e6040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScrollItemBindings_lambda_e92952df_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSScrollItemBindings_lambda_e92952df_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSScrollItemBindings_lambda_e92952df_operator_call

// @f4 0x1413e60c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScrollItemBindings_lambda_4ed0ab24_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSScrollItemBindings_lambda_4ed0ab24_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSScrollItemBindings_lambda_4ed0ab24_operator_call

// @f4 0x1413e6150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScrollItemBindings_lambda_81fbc47e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSScrollItemBindings_lambda_81fbc47e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSScrollItemBindings_lambda_81fbc47e_operator_call

// @f4 0x1413e6170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScrollItemBindings_lambda_81fbc47e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSScrollItemBindings_lambda_81fbc47e_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSScrollItemBindings_lambda_81fbc47e_helper_func_cdecl

// @f4 0x1413e61a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScrollItemBindings_lambda_5548f41d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScrollItemBindings_lambda_5548f41d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSScrollItemBindings_lambda_5548f41d_operator_call

// @f4 0x1413e61f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScrollItemBindings_lambda_5548f41d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScrollItemBindings_lambda_5548f41d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSScrollItemBindings_lambda_5548f41d_helper_func_cdecl

// @f4 0x1413e6270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScrollItemBindings_lambda_fd5e0d97_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScrollItemBindings_lambda_fd5e0d97_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSScrollItemBindings_lambda_fd5e0d97_operator_call

// @f4 0x1413e62c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScrollItemBindings_lambda_fd5e0d97_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScrollItemBindings_lambda_fd5e0d97_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSScrollItemBindings_lambda_fd5e0d97_helper_func_cdecl

// @f4 0x1413e6340  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ScrollCastFunctor {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, ScrollCastFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (constructor: vtable store, then registers the factory)
ScrollCastFunctorFactory* ScrollCastFunctorFactory_Construct(ScrollCastFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x16, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ScrollCastFunctor

// @f4 0x1413e6500  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction2_ctor_ScrollItem {
extern const void* const BSScript_NativeLatentFunction2_vftable_ScrollItem; // ??_7?$NativeLatentFunction2@VScrollItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<ScrollItem, void, ...> (vtable ??_7?$NativeLatentFunction2@VScrollItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@): a latent native member function of ScrollItem.
class ScrollItemLatentNativeFunction2
{
public:
    typedef void* Callback;

    ScrollItemLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_ScrollItem(BSScript::ScrollItemLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::ScrollItemLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<ScrollItem, void, ...> vtable); void is script type 0
ScrollItemLatentNativeFunction2::ScrollItemLatentNativeFunction2(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction2_ctor_ScrollItem(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction2_vftable_ScrollItem;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_ctor_ScrollItem

// @f4 0x1413e65b0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ScrollCastFunctor {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (destructor: unregisters the type, then the base destructor)
void ScrollCastFunctorFactory_Destruct(ScrollCastFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x16);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ScrollCastFunctor

// @f4 0x1413e6600
namespace ns_GameScript_ScrollCastFunctor_dtor {
// An object holding a counted pointer at +0x20.  src: reasoned name
struct ScrollCastFunctor {
    char unknown000[0x20];
    RefObject* object;

    void GameScript_ScrollCastFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(ScrollCastFunctor* holder);

// Drops the held reference, then finishes the teardown.
void ScrollCastFunctor::GameScript_ScrollCastFunctor_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_ScrollCastFunctor_dtor

// @f4 0x1413e6630
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ScrollCastFunctor {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22>, virtual slot 0 (scalar deleting destructor)
ScrollCastFunctorFactory* ScrollCastFunctorFactory_ScalarDeletingDestructor(ScrollCastFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x16);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ScrollCastFunctor

// @f4 0x1413e66a0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ScrollItem {
struct ManagedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct ManagedObject
{
    ManagedObject* BSScript_NativeFunction2_scalar_deleting_dtor_ScrollItem(uint32_t flags);
};

ManagedObject* ManagedObject::BSScript_NativeFunction2_scalar_deleting_dtor_ScrollItem(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ScrollItem

// @f4 0x1413e6700
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_ScrollItem {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_dtor_ScrollItem(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_ScrollItem

// @f4 0x1413e6760
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_ScrollCastFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1413e67f0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_ScrollItem {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine;

// The native function's two arguments; only passed on here.
struct Param1;
struct Param2;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct VariableCopy
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit VariableCopy(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~VariableCopy() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	VariableCopy& operator=(VariableCopy&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ScrollItem_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_ScrollItem(LocalVariable& arSelf,
	bool (*apStub)(IVirtualMachine*, unsigned int, Actor*, Param1*, Param2*),
	Param1* p1, Param2* p2,
	VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ScrollItem_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_ScrollItem

// @f4 0x1413e68c0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ScrollCastFunctor {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const void* const GameScript_ScrollCastFunctor_vftable[];

extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void* MemoryManager_Allocate(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;
    uint64_t uiStackID;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
        , uiStackID(0)
    {
        vtable = GameScript_ScrollCastFunctor_vftable;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class ScrollCastFunctor : public DelayFunctor
{
public:
    FunctorMemberPtr pCaster;
    FunctorMemberPtr pTarget;

    ScrollCastFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1413e68c0
template <>
void ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new ScrollCastFunctor();
}

}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ScrollCastFunctor

// @f4 0x1413e6960  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_ScrollItem_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x1a)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x1au, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x1au, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_ScrollItem_ExtractFromVariable

// @f4 0x1413e6a20  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ScrollCastFunctor {
namespace GameScript {
namespace {
class ScrollCastFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kScrollCastFunctorTypeID = 22;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ScrollCastFunctor, kScrollCastFunctorTypeID>*)
{
    return kScrollCastFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ScrollCastFunctor

// @f4 0x1413e6a30  game/script/bindings/BGSScrollItemBindings.cpp:49
namespace ns_GameScript_ScrollCastFunctor_GetType {
namespace GameScript {
namespace {
class ScrollCastFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ScrollCastFunctor*)
{
    return 22;
}
}
}   // namespace ns_GameScript_ScrollCastFunctor_GetType

// @f4 0x1413e6a40  bsscript/bsscriptnativefunctionimpl.inl:160
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_ScrollItem();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_ScrollItem()
{
    return handle != 0;
}

// @f4 0x1413e6a50  game/script/bindings/BGSScrollItemBindings.cpp:42
// Always true (a trivial override).
bool GameScript_ScrollCastFunctor_IsLatent()
{
    return true;
}

// @f4 0x1413e6a60  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_ScrollItem_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_ScrollItem_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413e6a70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ScrollItem {
class ScrollItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_ScrollItem(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESObjectREFR* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    TESObjectREFR* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_ScrollItem(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ScrollItem

// @f4 0x1413e6b50  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_ScrollItem_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x1a, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_ScrollItem_TypeMatches

// @f4 0x142ad98d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScrollItemBindings {
// A slot of the large pointer table cleared at startup.
struct PointerTableSlot {
    void* object;
    uint64_t data;
};

extern PointerTableSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScrollItemBindings();
int atexit_atonexit(void (*function)());

// Dynamic initializer: clears every slot of the table, then registers its exit-time destructor.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScrollItemBindings()
{
    int i = 0x200000 - 1;
    PointerTableSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    for (; i >= 0; --i) {
        slot->object = 0;
        ++slot;
    }
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScrollItemBindings);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScrollItemBindings

// @f4 0x142ad9900  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSScrollItemBindings()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ad9910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings {
// Static initializer: registers the exit-time teardown atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings();
int atexit_atonexit(void (*a_func)());

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings()
{
	atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings

// @f4 0x142ad9920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings

// @f4 0x142ad9930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings

// @f4 0x142ad9940  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSScrollItemBindings {
extern float DEG_1_BGSScrollItemBindings;
extern float DEG_15_BGSScrollItemBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSScrollItemBindings()
{
    DEG_15_BGSScrollItemBindings = DEG_1_BGSScrollItemBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSScrollItemBindings

// @f4 0x142ad9960  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSScrollItemBindings {
extern float DEG_TO_RAD_BGSScrollItemBindings;
extern float DEG_1_BGSScrollItemBindings;

void init_DEG_1_BGSScrollItemBindings()
{
    DEG_1_BGSScrollItemBindings = DEG_TO_RAD_BGSScrollItemBindings;
}
}   // namespace ns_init_DEG_1_BGSScrollItemBindings

// @f4 0x142ad9980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSScrollItemBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSScrollItemBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSScrollItemBindings, 0);
}

// @f4 0x142ad9990  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScrollItemBindings {
extern float fHk2BSScaleSC_BGSScrollItemBindings;
extern float fBS2HkScaleSC_BGSScrollItemBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSScrollItemBindings()
{
    fBS2HkScaleSC_BGSScrollItemBindings = 1.0f / fHk2BSScaleSC_BGSScrollItemBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScrollItemBindings

// @f4 0x142ad99b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScrollItemBindings {
extern float DEG_15_BGSScrollItemBindings;
extern float fMaxAngleToConsiderForwardC_BGSScrollItemBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScrollItemBindings()
{
    fMaxAngleToConsiderForwardC_BGSScrollItemBindings = DEG_15_BGSScrollItemBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScrollItemBindings

// @f4 0x142ad99d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSScrollItemBindings {
extern float DEG_1_BGSScrollItemBindings;
extern float fSmallAngleS_BGSScrollItemBindings;

void init_Movement_Constants_fSmallAngleS_BGSScrollItemBindings()
{
    fSmallAngleS_BGSScrollItemBindings = DEG_1_BGSScrollItemBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSScrollItemBindings

// @f4 0x142ad99f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScrollItemBindings {
extern float DEG_1_BGSScrollItemBindings;
extern float fSmallAngleSpeedS_BGSScrollItemBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSScrollItemBindings()
{
    fSmallAngleSpeedS_BGSScrollItemBindings = DEG_1_BGSScrollItemBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScrollItemBindings

// @f4 0x142ad9a10  bsscript/bsscriptconstants.h:46
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSScrollItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSScrollItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSScrollItemBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSScrollItemBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSScrollItemBindings);
}

// @f4 0x142ad9a40  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSScrollItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSScrollItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings

// @f4 0x142ad9a70  game/script/bindings/BGSScrollItemBindings.cpp:66
namespace ns_init_GameScript_sScrollCastFunctorFactory {
extern unsigned char sScrollCastFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sScrollCastFunctorFactory();

void init_GameScript_sScrollCastFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x16, sScrollCastFunctorFactory);
    atexit_atonexit(atexit_GameScript_sScrollCastFunctorFactory);
}
}   // namespace ns_init_GameScript_sScrollCastFunctorFactory

// @f4 0x142ad9aa0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSScrollItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSScrollItemBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings

// @f4 0x142ad9ad0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSScrollItemBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSScrollItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSScrollItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSScrollItemBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSScrollItemBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSScrollItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSScrollItemBindings

// @f4 0x142ad9b00  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSScrollItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSScrollItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings

// @f4 0x142ad9b30  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSScrollItemBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSScrollItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSScrollItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSScrollItemBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSScrollItemBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSScrollItemBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSScrollItemBindings

// @f4 0x142ad9b60  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSScrollItemBindings {
extern float fBS2HkScaleSC_BGSScrollItemBindings;
extern float vBS2HkScaleSC_BGSScrollItemBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSScrollItemBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSScrollItemBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSScrollItemBindings()
{
	vBS2HkScaleSC_BGSScrollItemBindings = fBS2HkScaleSC_BGSScrollItemBindings;
	vBS2HkScaleSC_m128_f32_1_BGSScrollItemBindings = fBS2HkScaleSC_BGSScrollItemBindings;
	vBS2HkScaleSC_m128_f32_2_BGSScrollItemBindings = fBS2HkScaleSC_BGSScrollItemBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSScrollItemBindings

// @f4 0x142ad9b90  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScrollItemBindings {
extern float fHk2BSScaleSC_BGSScrollItemBindings;
extern float vHk2BSScaleSC_BGSScrollItemBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSScrollItemBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSScrollItemBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSScrollItemBindings()
{
	vHk2BSScaleSC_BGSScrollItemBindings = fHk2BSScaleSC_BGSScrollItemBindings;
	vHk2BSScaleSC_m128_f32_1_BGSScrollItemBindings = fHk2BSScaleSC_BGSScrollItemBindings;
	vHk2BSScaleSC_m128_f32_2_BGSScrollItemBindings = fHk2BSScaleSC_BGSScrollItemBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScrollItemBindings

// @f4 0x142bf9a40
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

// @f4 0x142bf9aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScrollItemBindings

// @f4 0x142bf9ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScrollItemBindings

// @f4 0x142bf9ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScrollItemBindings

// @f4 0x142bf9ad0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSScrollItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSScrollItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSScrollItemBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSScrollItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSScrollItemBindings

// @f4 0x142bf9ae0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSScrollItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSScrollItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSScrollItemBindings

// @f4 0x142bf9af0
namespace ns_atexit_GameScript_sScrollCastFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable
extern ScrollCastFunctorFactory sScrollCastFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (exit-time destructor of the global factory instance)
void ScrollCastFunctorFactory_DestroyGlobal()
{
    sScrollCastFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ScrollCastFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x16);
    GameScript_DelayFunctorFactory_dtor(&sScrollCastFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sScrollCastFunctorFactory

// @f4 0x142bf9b20
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSScrollItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSScrollItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSScrollItemBindings

// @f4 0x142bf9b30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSScrollItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSScrollItemBindings() { BSFixedString_dtor(&sStateVarNameC_BGSScrollItemBindings); }

// @f4 0x142bf9b40
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSScrollItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSScrollItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScrollItemBindings

// @f4 0x142bf9b50
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSScrollItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSScrollItemBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSScrollItemBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSScrollItemBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSScrollItemBindings
