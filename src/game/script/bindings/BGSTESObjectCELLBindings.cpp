// Functions of game/script/bindings/BGSTESObjectCELLBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>
#include <new>
#include "shared/PapyrusVariable.h"
#include "shared/Form.h"
#include "MemoryManager.h"

// @f4 0x1413f7b70  game/script/bindings/BGSTESObjectCELLBindings.cpp:30
namespace ns_GameScript_mem_Cell_EnableFastTravel {
void TESObjectCELL_SetCantTravelFrom(char*, bool);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Cell_EnableFastTravel(char* apVM, char* auiStackID, char* apSelf, uint8_t arg1)
{
    bool value1 = arg1 == 0;
    TESObjectCELL_SetCantTravelFrom(apSelf, value1);
}
}   // namespace ns_GameScript_mem_Cell_EnableFastTravel

// @f4 0x1413f7b90  game/script/bindings/BGSTESObjectCELLBindings.cpp:43
namespace ns_GameScript_mem_Cell_GetActorOwner {

Form* TESObjectCELL_GetOwner(void* key);

// GameScript_mem_Cell_GetActorOwner: looks up a form by its third argument and returns it only when its type is 0x2d.  src: reasoned name (placeholder kept)
Form* GameScript_mem_Cell_GetActorOwner(void* apVM, void* auiStackID, void* apSelf)
{
    Form* result = 0;
    Form* form = TESObjectCELL_GetOwner(apSelf);
    if (form && form->formType == 0x2d)
        result = form;
    return result;
}
}   // namespace ns_GameScript_mem_Cell_GetActorOwner

// @f4 0x1413f7bc0  game/script/bindings/BGSTESObjectCELLBindings.cpp:60
namespace ns_GameScript_mem_Cell_GetFactionOwner {
struct Form
{
    char pad00[0x1a];
    uint8_t type;
};

Form* TESObjectCELL_GetOwner(void* id);

Form* GameScript_mem_Cell_GetFactionOwner(void* apVM, void* auiStackID, void* apSelf)
{
    Form* result = 0;
    Form* form = TESObjectCELL_GetOwner(apSelf);
    if (form && form->type == 0xe)
        result = form;
    return result;
}
}   // namespace ns_GameScript_mem_Cell_GetFactionOwner

// @f4 0x1413f7bf0  game/script/bindings/BGSTESObjectCELLBindings.cpp:77
namespace ns_GameScript_mem_Cell_IsLoaded {
namespace BSScript { class IVirtualMachine; }
class TESObjectCELL;
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIncludeBuffered);
};
extern TES* tes;

namespace GameScript {

// src: STRING "IsLoaded" (native function of the script class Cell)
bool mem_Cell_IsLoaded(BSScript::IVirtualMachine*, unsigned int, TESObjectCELL* apSelf)
{
    return tes->IsCellLoaded(apSelf, false);
}

}
}   // namespace ns_GameScript_mem_Cell_IsLoaded

// @f4 0x1413f7c10  game/script/bindings/BGSTESObjectCELLBindings.cpp:89
namespace ns_GameScript_mem_Cell_Reset {
uint8_t TES_IsCellLoaded(char*, char*, uint32_t);
void GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);
void TESObjectCELL_SetDetachTime_uint(char*, uint32_t, uint32_t);
extern char* tes_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Cell_Reset(char* apVM, uint32_t auiStackID, char* apSelf)
{
    char* value1 = tes_2;
    uint8_t result2 = TES_IsCellLoaded(value1, apSelf, 0);
    if (result2 != 0) {
        GameScript_LogFormError_TESForm(apSelf, "is loaded or buffered to be loaded - resetting will be postponed and odd things may happen", apVM, auiStackID, 0x1);
    }
    uint32_t value5 = auiStackID | 0xffffffff;
    TESObjectCELL_SetDetachTime_uint(apSelf, value5, 0);
}
}   // namespace ns_GameScript_mem_Cell_Reset

// @f4 0x1413f7c80  game/script/bindings/BGSTESObjectCELLBindings.cpp:111
extern "C" void TESObjectCELL_SetDataFogNear(void* self, uint32_t color);
extern "C" void TESObjectCELL_SetDataFogFar(void* self, uint32_t color);

static inline uint8_t ClampComponent(uint32_t value)
{
    return (uint8_t)(value > 255u ? 255u : value);
}

// src: PC_PDB_2019 0x1413f7c80
void GameScript_mem_Cell_SetFogColor(void* apVM, uint32_t auiStackID, void* apSelf,
                   uint32_t arg1, uint32_t arg2, uint32_t arg3,
                   uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    uint32_t firstColor = (uint32_t)ClampComponent(arg2) * 0x100;
    firstColor |= (uint32_t)ClampComponent(arg3) * 0x10000;
    firstColor |= ClampComponent(arg1);
    TESObjectCELL_SetDataFogNear(apSelf, firstColor);

    uint32_t secondColor = (uint32_t)ClampComponent(arg5) * 0x100;
    secondColor |= (uint32_t)ClampComponent(arg6) * 0x10000;
    secondColor |= ClampComponent(arg4);
    return TESObjectCELL_SetDataFogFar(apSelf, secondColor);
}

// @f4 0x1413f7d70  game/script/bindings/BGSTESObjectCELLBindings.cpp:146
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void GetName(int value, const char *text);
};

void GameScript_BindTESObjectCELLTypeToScript(void *object) {
  VirtualObject *nested = *reinterpret_cast<VirtualObject **>(object);
  nested->GetName(0x3f, "Cell");
}

// @f4 0x1413f7d90  game/script/bindings/BGSTESObjectCELLBindings.cpp:153
namespace ns_GameScript_BindTESObjectCELLToScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable[];
void GameScript_mem_Cell_EnableFastTravel();
NativeFunction* BSScript_NativeFunction0_TESObjectCELL_TESNPC_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Cell_GetActorOwner();
NativeFunction* BSScript_NativeFunction0_TESObjectCELL_TESFaction_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Cell_GetFactionOwner();
extern const void* const BSScript_NativeFunction0_TESObjectCELL_bool_vftable[];
void GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached();
void GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior();
void GameScript_mem_Cell_IsLoaded();
extern const void* const BSScript_NativeFunction0_TESObjectCELL_void_vftable[];
void GameScript_mem_Cell_Reset();
NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner();
NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner();
NativeFunction* BSScript_NativeFunction6_ctor_TESObjectCELL(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Cell_SetFogColor();
extern const void* const BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable[];
void GameScript_mem_Cell_SetFogPlanes();
extern const void* const BSScript_NativeFunction1_TESObjectCELL_void_float_vftable[];
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower();
void GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic();

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, isStatic, callback, dispatch, result, first, second) : 0;
}

void GameScript_BindTESObjectCELLToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);

    apVM->BindNativeMethod(NewFunction1("EnableFastTravel", "Cell", false, GameScript_mem_Cell_EnableFastTravel, BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_TESObjectCELL_TESNPC_ctor, "GetActorOwner", "Cell", GameScript_mem_Cell_GetActorOwner, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_TESObjectCELL_TESFaction_ctor, "GetFactionOwner", "Cell", GameScript_mem_Cell_GetFactionOwner, apVM));
    apVM->BindNativeMethod(NewFunction0("IsAttached", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsInterior", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsLoaded", "Cell", false, GameScript_mem_Cell_IsLoaded, BSScript_NativeFunction0_TESObjectCELL_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("Reset", "Cell", false, GameScript_mem_Cell_Reset, BSScript_NativeFunction0_TESObjectCELL_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_ctor, "SetActorOwner", "Cell", GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_ctor, "SetFactionOwner", "Cell", GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction6_ctor_TESObjectCELL, "SetFogColor", "Cell", GameScript_mem_Cell_SetFogColor, apVM));
    apVM->BindNativeMethod(NewFunction2("SetFogPlanes", "Cell", false, GameScript_mem_Cell_SetFogPlanes, BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable, ScriptType::kNone, ScriptType::kFloat, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction1("SetFogPower", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower, BSScript_NativeFunction1_TESObjectCELL_void_float_vftable, ScriptType::kNone, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction1("SetPublic", "Cell", false, GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic, BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript

// @f4 0x1413f8570  game/script/bindings/BGSTESObjectCELLBindings.cpp:158
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached {
struct Record
{
    unsigned char unknown[0x44];
    unsigned char value;
};

bool GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached(void*, void*, const Record* apSelf)
{
    return apSelf->value == 8;
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsAttached_Cell_IsAttached

// @f4 0x1413f8580  game/script/bindings/BGSTESObjectCELLBindings.cpp:159
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior {
struct Record
{
    unsigned char unknown[0x40];
    unsigned char value;
};

unsigned char GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x1u) != 0;
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_IsInterior_Cell_IsInterior

// @f4 0x1413f8590  game/script/bindings/BGSTESObjectCELLBindings.cpp:162
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner {
class TESNPC;
class TESObjectCELL;
void TESObjectCELL_SetCellOwnership(void*, void*);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner(void*, void*, TESObjectCELL* apSelf, TESNPC* arg1)
{
    TESObjectCELL_SetCellOwnership(apSelf, arg1);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetActorOwner_Cell_SetActorOwner

// @f4 0x1413f85b0  game/script/bindings/BGSTESObjectCELLBindings.cpp:163
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner {
class TESFaction;
class TESObjectCELL;
void TESObjectCELL_SetCellOwnership(void*, void*);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner(void*, void*, TESObjectCELL* apSelf, TESFaction* arg1)
{
    TESObjectCELL_SetCellOwnership(apSelf, arg1);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFactionOwner_Cell_SetFactionOwner

// @f4 0x1413f85d0  game/script/bindings/BGSTESObjectCELLBindings.cpp:166
namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower {
class TESObjectCELL;
// Same code as 0x1413f1340 (matched). Original name unknown.

void TESObjectCELL_SetDataFogPower(void* a_target, float a_value);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower(void* a_context, void* a_source, TESObjectCELL* apSelf, float arg1)
{
	TESObjectCELL_SetDataFogPower(apSelf, arg1);
}
}   // namespace ns_GameScript_BindTESObjectCELLToScript_mem_Cell_SetFogPower_Cell_SetFogPower

// @f4 0x1413f85f0  game/script/bindings/BGSTESObjectCELLBindings.cpp:167
void TESObjectCELL_SetPublic(void*, bool);

void GameScript_BindTESObjectCELLToScript_mem_Cell_SetPublic_Cell_SetPublic(void*, void*, void* object, bool value)
{
    TESObjectCELL_SetPublic(object, value);
}

// @f4 0x1413f8620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESObjectCELLBindings_lambda_0e82ed1b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESObjectCELLBindings_lambda_0e82ed1b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESObjectCELLBindings_lambda_0e82ed1b_operator_call

// @f4 0x1413f86b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESObjectCELLBindings_lambda_c2207de8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_operator_call

// @f4 0x1413f86d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSTESObjectCELLBindings_lambda_c2207de8_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESObjectCELLBindings_lambda_c2207de8_helper_func_cdecl

// @f4 0x1413f8ba0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0x2d, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectCELLBindings

// @f4 0x1413f8c70  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0xe, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectCELLBindings

// @f4 0x1413f8f00  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESObjectCELL_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESObjectCELL_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESObjectCELL_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_ctor

// @f4 0x1413f8f80  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_ctor {
extern char BSScript_NativeFunction0_TESObjectCELL_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESObjectCELL_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_TESObjectCELL_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_ctor

// @f4 0x1413f9000  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectCELL_void_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectCELL_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectCELL_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_ctor

// @f4 0x1413f92a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor {
extern char BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeInfo() { raw = 0; }
    TypeInfo& operator=(const TypeInfo& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeInfo type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_TESObjectCELL_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_ctor

// @f4 0x1413f9340  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_TESObjectCELL_void_float_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_ctor

// @f4 0x1413f93f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction6_ctor_TESObjectCELL {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction6_vftable_TESObjectCELL[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction6_ctor_TESObjectCELL(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 6);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction6_vftable_TESObjectCELL;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(3);
		kArray[2].kType = TypeInfo(3);
		kArray[3].kType = TypeInfo(3);
		kArray[4].kType = TypeInfo(3);
		kArray[5].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction6_ctor_TESObjectCELL

// @f4 0x1413f95b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_TESFaction_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413f9610
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_TESNPC_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_scalar_deleting_dtor

// @f4 0x1413f9670
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_scalar_deleting_dtor

// @f4 0x1413f96d0
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectCELL_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_scalar_deleting_dtor

// @f4 0x1413f9730
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectCELL_void_float_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413f9790
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectCELL {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectCELL(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectCELL

// @f4 0x1413f97f0
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_scalar_deleting_dtor

// @f4 0x1413f9850
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* address, bool aligned);

struct ManagedObject
{
    ManagedObject* BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor(uint32_t deletionFlags);
};

void BSScript_NF_util_NativeFunctionBase_dtor(ManagedObject* object);

ManagedObject* ManagedObject::BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_scalar_deleting_dtor

// @f4 0x1413f98b0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectCELL {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectCELL(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectCELL

// @f4 0x1413f9910
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectCELL(void* apArg1, int apArg2)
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

// @f4 0x1413f9ab0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0

// @f4 0x1413f9b90  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth, uint32_t sixth);

// src: reasoned name (unpacks the object, calls the native function pointer with 6 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4, p5, p6);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL

// @f4 0x1413f9cc0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float(ItemSource* arSelf, ItemCallback apStub, float p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float

// @f4 0x1413f9da0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectCELL {
// A two-word value: a type word whose low half is the kind, and the payload.
struct TypedValue {
    union {
        uint64_t raw;
        uint32_t kind;
    } type;
    void* payload;
};

typedef void (*TypedValueHandler)(void* context, uint32_t arg, void* entry, float x, float y);

extern TypedValue BSScript_Variable_QNoneValue_noneVar;   // the shared empty value
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;     // its initialization guard
void atexit_BSScript_Variable_QNoneValue_noneVar_address();              // destroys the empty value at exit
void* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(void* owner, void* context);
int atexit_atonexit(void (*func)());
void BSScript_Variable_Assign(TypedValue* dest, const TypedValue* source);   // assigns a value
void BSScript_Variable_Cleanup(TypedValue* value);                            // releases a value

// src: reasoned name (looks up the entry for a context, runs the handler on it, then resets the result to the empty value)
bool InvokeEntryHandlerAndResetResult(void* arSelf, TypedValueHandler apStub, float p1, float p2, void* apVM, uint32_t auiStackID, TypedValue* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.kind = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = nullptr;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    TypedValue empty;
    empty.type.raw = 0;
    empty.type.kind = 0;
    empty.payload = nullptr;
    BSScript_Variable_Assign(&empty, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t previousType = arRetValue->type.raw;
    arRetValue->type.raw = empty.type.raw;
    empty.type.raw = previousType;
    void* emptyPayload = empty.payload;
    empty.payload = arRetValue->payload;
    arRetValue->payload = emptyPayload;
    BSScript_Variable_Cleanup(&empty);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectCELL

// @f4 0x1413f9ea0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction

// @f4 0x1413f9f80  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC

// @f4 0x1413fa060  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool

// @f4 0x1413fa140  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool {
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

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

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
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~VariableCopy() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	VariableCopy& operator=(VariableCopy&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool

// @f4 0x1413fa200  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable {
// The component handed between the validation calls.  src: reasoned name
struct ValidationComponent {
    uint64_t unknown;
};

// The object being validated.  src: reasoned name
struct ValidationTarget {
    uint64_t unknown;
};

// The global manager the checks run through.  Its slots are called at +0x08,
// +0x18 and +0x60 of the vtable.  src: reasoned name
struct IObjectHandlePolicy {
    virtual void slot0();
    virtual bool checkCode(int32_t code, uint64_t value);     // 0x08
    virtual void GetHandleType();
    virtual bool checkValue(uint64_t value);                  // 0x18
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void* finish(int32_t code, uint64_t value);     // 0x60
};

extern "C" int32_t BSScript_TypeInfo_GetRawType(ValidationTarget* target);
extern "C" ValidationComponent** BSScript_Variable_AsObjectReference(ValidationTarget* target);
extern "C" uint64_t BSScript_Object_GetHandle(ValidationComponent* component);
extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Runs the target through the manager's validation steps.  src: reasoned name
void* ValidationTarget_Validate(ValidationTarget* akVar)
{
    bool valid = BSScript_TypeInfo_GetRawType(akVar) == 1;
    if (valid)
    {
        ValidationComponent* component = *BSScript_Variable_AsObjectReference(akVar);
        if (component != 0)
        {
            if (!BSScript_Object_pHandlePolicy->checkCode(0x3f, BSScript_Object_GetHandle(component)))
                return 0;
            component = *BSScript_Variable_AsObjectReference(akVar);
            if (component == 0)
                return 0;
            uint64_t value = BSScript_Object_GetHandle(component);
            if (BSScript_Object_pHandlePolicy->checkValue(value))
                return BSScript_Object_pHandlePolicy->finish(0x3f, value);
            else
                return 0;
        }
        return 0;
    }
    return (void*)valid;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_ExtractFromVariable

// @f4 0x1413fa2c0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESNPC_GetFromStackFrame {
struct Entry;

struct StackFrame
{
    void* vm;               // 0x00
    char pad08[0x38 - 0x8];
    uint32_t count;         // 0x38

    void* BSScript_TypeTraits_TESNPC_GetFromStackFrame(uint32_t index, uint32_t a, void* b);
};

Entry* BSScript_Stack_GetStackFrameVariable(void* vm, StackFrame* owner, uint32_t index, uint32_t a);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(Entry* entry, void* b);

void* StackFrame::BSScript_TypeTraits_TESNPC_GetFromStackFrame(uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < count)
        return BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(vm, this, auiIndex, auiPageHint), arVM);
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_TESNPC_GetFromStackFrame

// @f4 0x1413fa300  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_HasStub

// @f4 0x1413fa310  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_HasStub

// @f4 0x1413fa320  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_void_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_HasStub

// @f4 0x1413fa330  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectCELL_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectCELL_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_HasStub

// @f4 0x1413fa340  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_HasStub

// @f4 0x1413fa350  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESFaction_HasStub

// @f4 0x1413fa360  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_HasStub

// @f4 0x1413fa370  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_HasStub

// @f4 0x1413fa380  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectCELL_void_float_float_HasStub

// @f4 0x1413fa390  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction6_HasStub_TESObjectCELL {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction6_HasStub_TESObjectCELL();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction6_HasStub_TESObjectCELL()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction6_HasStub_TESObjectCELL

// @f4 0x1413fa3a0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESObjectCELL_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESObjectCELL_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413fa3b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_MarshallAndDispatch {
class TESFaction;
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESFaction(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, TESFaction*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESFaction(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectCELL, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESFaction_MarshallAndDispatch

// @f4 0x1413fa410  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_MarshallAndDispatch {
class TESNPC;
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESNPC(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, TESNPC*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_TESNPC(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectCELL, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_TESNPC_MarshallAndDispatch

// @f4 0x1413fa470  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_MarshallAndDispatch {
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectCELL, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectCELL, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_void_MarshallAndDispatch

// @f4 0x1413fa4d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch {
struct CallContext;
struct VirtualMachine;
struct ScriptObject;
struct ScriptValue;
struct ScriptStack;

typedef bool (*NativeCallback)(VirtualMachine*, uint32_t, ScriptObject*);

struct NativeTarget {
    unsigned char targetState[0x50];
    NativeCallback callback;
};

struct StackFrame {
    ScriptStack* stack;
};

extern "C" {
    uint32_t BSScript_Stack_GetPageForFrame(ScriptStack*, StackFrame*);
    bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool(CallContext*, NativeCallback, VirtualMachine*, uint32_t, ScriptValue*);
}

bool BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch(const NativeTarget* target, CallContext* arSelf, VirtualMachine* arVM,
                   uint32_t auiStackID, ScriptValue* arRetVal, StackFrame* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->stack, arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectCELL_bool(arSelf, target->callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectCELL_bool_MarshallAndDispatch

// @f4 0x1413fa530  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_MarshallAndDispatch {
class TESObjectCELL;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_float(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectCELL, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_float_MarshallAndDispatch

// @f4 0x1413fa5d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectCELL {
struct VirtualMachine;
struct ScriptValue;
struct ScriptObject;
struct CallContext;
struct CallTarget
{
    virtual ~CallTarget();
    void* scriptClass;
    void* functionName;
    void* stateName;
    void* returnType;
    void* parameters;
    void* owner;
    void* source;
    void* documentation;
    void* dispatchData;
    void* binding;
};

struct StackFrame
{
    void* storage;
    void* owner;
    void* values;
    void* types;
    void* frame;
    void* next;
    void* context;
    uint32_t count;
};

uint32_t BSScript_Stack_GetPageForFrame(void* storage, StackFrame* arguments);
ScriptValue* BSScript_Stack_GetStackFrameVariable(void* storage, StackFrame* arguments, uint32_t index, uint32_t cursor);
ScriptObject* BSScript_TypeTraits_TESFaction_ExtractFromVariable(ScriptValue* value, VirtualMachine* machine);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction(CallContext* context, void* binding, ScriptObject* object,
    VirtualMachine* machine, uint32_t stackId, ScriptValue* result);

bool BSScript_NativeFunction1_MarshallAndDispatch_TESObjectCELL(CallTarget* target, CallContext* arSelf, VirtualMachine* arVM,
    uint32_t auiStackID, ScriptValue* arRetVal, StackFrame* arStackFrame)
{
    const uint32_t cursor = BSScript_Stack_GetPageForFrame(arStackFrame->storage, arStackFrame);
    ScriptObject* object;
    if (arStackFrame->count > 0)
    {
        ScriptValue* value = BSScript_Stack_GetStackFrameVariable(arStackFrame->storage, arStackFrame, 0, cursor);
        object = BSScript_TypeTraits_TESFaction_ExtractFromVariable(value, arVM);
    }
    else
    {
        object = 0;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESFaction(arSelf, target->binding, object, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectCELL

// @f4 0x1413fa670  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_MarshallAndDispatch {
class TESNPC;
class TESObjectCELL;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESNPC* BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, TESNPC*>::Callback callback, TESNPC* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_TESNPC(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectCELL, void, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_TESNPC_MarshallAndDispatch

// @f4 0x1413fa710  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_MarshallAndDispatch {
class TESObjectCELL;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectCELL, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectCELL_bool(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectCELL, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectCELL_void_bool_MarshallAndDispatch

// @f4 0x1413fa7c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectCELL {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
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
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413fa7c0
template <>
bool NativeFunction2<TESObjectCELL, void, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    return StubHandler<void, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectCELL

// @f4 0x1413fa8e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_TESObjectCELL {
class TESObjectCELL;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL(BSScript::Variable& baseValue, void* callback, unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5, class A6>
class NativeFunction6 {
public:
    virtual ~NativeFunction6() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t arg1 = 0 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : 0u;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    uint32_t arg3 = 2 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page)) : 0u;
    uint32_t arg4 = 3 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 3, page)) : 0u;
    uint32_t arg5 = 4 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 4, page)) : 0u;
    uint32_t arg6 = 5 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 5, page)) : 0u;
    return BSScript_NativeFunction6_StubHandler_CallStub_TESObjectCELL(arSelf, callback, arg1, arg2, arg3, arg4, arg5, arg6, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_TESObjectCELL

// @f4 0x1413faae0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESObjectCELL_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x3f, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_TypeMatches

// @f4 0x142adb700  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectCELLBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings

// @f4 0x142adb730  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectCELLBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectCELLBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings

// @f4 0x142adb760  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectCELLBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings

// @f4 0x142adb790  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectCELLBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings);
}

// @f4 0x142adb7c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings

// @f4 0x142adb7f0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESObjectCELLBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESObjectCELLBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings

// @f4 0x142bfa550
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa560
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectCELLBindings); }

// @f4 0x142bfa570
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa580
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa590
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCELLBindings

// @f4 0x142bfa5a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESObjectCELLBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESObjectCELLBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESObjectCELLBindings); }
