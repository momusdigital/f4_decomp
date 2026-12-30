// Functions of game/script/bindings/BGSBGSLocationBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include <utility>
#include <new>
#include <cstdint>
#include "shared/BSScriptStackFrame.h"
#include "shared/HashMap.h"
#include "shared/PapyrusVariable.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "MemoryManager.h"
#include "fields/BGSLocation.h"
#include "types/BGSLocation.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"

// @f4 0x1413aa5f0  game/script/bindings/BGSBGSLocationBindings.cpp:28
namespace ns_GameScript_mem_Location_AddLinkedLocation {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};


extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BGSLocation_AddLocationLink(BGSLocation* location, BGSLocation* linkedLocation, BGSKeyword* keyword);
void BSScript_IVirtualMachine_PostErrorToLogger_char_40_uint(ScriptVirtualMachine* machine, const char* message, uint32_t stackId, uint32_t severity);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);

void GameScript_mem_Location_AddLinkedLocation(ScriptVirtualMachine* apVM, uint32_t auiStackID, BGSLocation* apSelf, BGSLocation* arg1, BGSKeyword* arg2)
{
    if (!arg1 || !apSelf) {
    FixedString name;
    ErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = "Cannot link to None Location";
    BSFixedString_ctor(&name);
    void** machineTable = apVM->vtable;
    reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(apVM, &message, auiStackID, 2);
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(&message);    } else if (!arg2) {
        BSScript_IVirtualMachine_PostErrorToLogger_char_40_uint(apVM, "Cannot link locations with None Keyword", auiStackID, 2);
    } else {
        BGSLocation_AddLocationLink(apSelf, arg1, arg2);
    }
}
}   // namespace ns_GameScript_mem_Location_AddLinkedLocation

// @f4 0x1413aa840  game/script/bindings/BGSBGSLocationBindings.cpp:68
namespace ns_GameScript_mem_Location_GetRefTypeAliveCount {

namespace SpecialRefMetaData {
enum FLAG {
    kDead = 0  // src: alive-count binding tests for an unset flag.
};
}


extern const char str_Cannot_get_a_count_from_a_None_location[];

namespace BSScript {
struct ErrorMessageVTable;

// src: RTTI
struct ICachedErrorMessage {
    const ErrorMessageVTable* vtable;
};
}

extern const BSScript::ErrorMessageVTable BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);
void BSFixedString_ctor(const char** cache);
void BSFixedString_dtor(const char** cache);

namespace BSScript {
namespace Internal {
// src: RTTI
template <class T>
struct CachedErrorMessageImpl : ICachedErrorMessage {
    T text;
    const char* cachedMessage;

    void Initialize(const ErrorMessageVTable& dispatch, T message)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = &dispatch;
        text = message;
        BSFixedString_ctor(&cachedMessage);
    }

    void Destroy()
    {
        BSFixedString_dtor(&cachedMessage);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};
}

class ErrorLogger {
public:
    enum Severity {
        kError = 2  // src: severity used for an invalid script argument.
    };
};

// src: PC_PDB_2019 0x1413aa840
class IVirtualMachine {
public:
    // src: PC_PDB_2019 0x14273fc70
    void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                                 ErrorLogger::Severity severity) const
    {
        typedef void (*PostError)(const IVirtualMachine*, const ICachedErrorMessage&, unsigned int,
                                  ErrorLogger::Severity);
        const size_t postErrorForStack = 60;
        reinterpret_cast<PostError>(vtable[postErrorForStack])(this, message, stackID, severity);
    }

private:
    typedef void (*VirtualFunction)();
    const VirtualFunction* vtable;
};

}

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413aa840
unsigned int mem_Location_GetRefTypeAliveCount(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                               BGSLocation* apSelf, BGSLocationRefType* arg1)
{
    unsigned int count = 0;
    if (arg1) {
        count = apSelf->GetRefTypeFlagValueCount(arg1, SpecialRefMetaData::kDead, false, nullptr, true);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message;
        message.Initialize(BSScript_Internal_CachedErrorMessageImpl_char_vftable, str_Cannot_get_a_count_from_a_None_location);
        apVM->PostCachedErrorToLogger(message, auiStackID, BSScript::ErrorLogger::kError);
        message.Destroy();
    }
    return count;
}
}
}
}   // namespace ns_GameScript_mem_Location_GetRefTypeAliveCount

// @f4 0x1413aacc0  game/script/bindings/BGSBGSLocationBindings.cpp:172
namespace ns_GameScript_mem_Location_IsLinkedLocation {
// GameScript::`anonymous namespace'::mem_Location_IsLinkedLocation  // src: PC_PDB_2019 0x1413aacc0
// Reports whether two locations are linked for a Papyrus script call.

// CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

struct BGSLocation;
struct BGSKeyword;

extern "C" {
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_evaluate_links_for_None_Location[];  // "Cannot evaluate links for None Location"
extern const char str_Cannot_evaluate_links_for_None_Keyword[];  // "Cannot evaluate links for None Keyword"
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* self);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* self);       // BSFixedString dtor  // src: PDB 1.10.155
void BSScript_IVirtualMachine_PostErrorToLogger_char_39_uint(IVirtualMachine* self, const char* text, unsigned int stackId, int severity);
bool BGSLocation_AreLocationsLinked(BGSLocation* self, BGSLocation* other, BGSKeyword* keyword);
}

namespace {

bool mem_Location_IsLinkedLocation(IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf,
                                   BGSLocation* arg1, BGSKeyword* arg2)  // src: PC_PDB_2019 0x1413aacc0
{
    bool result = false;
    if (arg1 == nullptr || apSelf == nullptr)
    {
        CachedErrorMessage msg;
        BSScript_ICachedErrorMessage_ctor(&msg);
        msg.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        msg.Message = str_Cannot_evaluate_links_for_None_Location;
        BSFixedString_ctor(&msg.sCachedValue);

        // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
        ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
            apVM, &msg, auiStackID, 2);

        BSFixedString_dtor(&msg.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    else if (arg2 == nullptr)
    {
        BSScript_IVirtualMachine_PostErrorToLogger_char_39_uint(apVM, str_Cannot_evaluate_links_for_None_Keyword, auiStackID, 2);
    }
    else
    {
        result = BGSLocation_AreLocationsLinked(apSelf, arg1, arg2);
    }
    return result;
}

}  // namespace
}   // namespace ns_GameScript_mem_Location_IsLinkedLocation

// @f4 0x1413aae60  game/script/bindings/BGSBGSLocationBindings.cpp:208
namespace ns_GameScript_mem_Location_SetKeywordData {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};


struct Location;
struct BGSKeyword;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BGSLocation_SetKeywordData(Location* object, BGSKeyword* keyword, float data);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: sets the data of a keyword on the location, or reports a None keyword to the script VM.
void GameScript_mem_Location_SetKeywordData(IVirtualMachine* apVM, uint32_t auiStackID, Location* apSelf, BGSKeyword* arg1, float arg2)
{
    if (arg1 != 0) {
        BGSLocation_SetKeywordData(apSelf, arg1, arg2);
    }
    else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = "Cannot set keyword data with a None keyword";
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_Location_SetKeywordData

// @f4 0x1413aaf00  game/script/bindings/BGSBGSLocationBindings.cpp:219
namespace ns_GameScript_BindBGSLocationTypeToScript {
// Provider whose eighth virtual method reads a value by index and name.  src: vtable
struct IVirtualMachine {
    virtual void slot0() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual int getValue(int index, const char* name) = 0;   // vtable entry at +0x38
};

struct ValueHolder {
    IVirtualMachine* provider;
};

int GameScript_BindBGSLocationTypeToScript(ValueHolder* apVM)
{
    return apVM->provider->getValue(0x6b, "Location");
}
}   // namespace ns_GameScript_BindBGSLocationTypeToScript

// @f4 0x1413aaf20  game/script/bindings/BGSBGSLocationBindings.cpp:226
namespace ns_GameScript_BindBGSLocationToScript {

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
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Method22();
    virtual void Method23();
    virtual void CreateStruct();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_AddLinkedLocation();
NativeFunction* BSScript_NativeFunction1_ctor_BGSLocation_ArrayWrapper(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_GetAllLinkedLocations();
NativeFunction* BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData();
NativeFunction* BSScript_NativeFunction1_ctor_BGSLocationRefType(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_GetRefTypeAliveCount();
void GameScript_mem_Location_GetRefTypeDeadCount();
NativeFunction* BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_HasCommonParent();
NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const BSScript_NativeFunction0_BGSLocation_bool_vftable[];
void GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared();
NativeFunction* BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType();
NativeFunction* BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_IsChild();
void GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared();
void GameScript_mem_Location_IsLinkedLocation();
void GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded();
void GameScript_mem_Location_RemoveLinkedLocation();
extern const void* const BSScript_NativeFunction0_BGSLocation_void_vftable[];
void GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset();
extern const void* const BSScript_NativeFunction1_BGSLocation_void_bool_vftable[];
void GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared();
NativeFunction* BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_SetKeywordData();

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

void GameScript_BindBGSLocationToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);

    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor, "AddLinkedLocation", "Location", GameScript_mem_Location_AddLinkedLocation, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_BGSLocation_ArrayWrapper, "GetAllLinkedLocations", "Location", GameScript_mem_Location_GetAllLinkedLocations, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor, "GetKeywordData", "Location", GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData, apVM));
    apVM->SetCallableFromTasklets("Location", "GetKeywordData", true);
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_BGSLocationRefType, "GetRefTypeAliveCount", "Location", GameScript_mem_Location_GetRefTypeAliveCount, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_BGSLocationRefType, "GetRefTypeDeadCount", "Location", GameScript_mem_Location_GetRefTypeDeadCount, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor, "HasCommonParent", "Location", GameScript_mem_Location_HasCommonParent, apVM));
    apVM->BindNativeMethod(NewFunction0("HasEverBeenCleared", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared, BSScript_NativeFunction0_BGSLocation_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor, "HasRefType", "Location", GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor, "IsChild", "Location", GameScript_mem_Location_IsChild, apVM));
    apVM->BindNativeMethod(NewFunction0("IsCleared", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared, BSScript_NativeFunction0_BGSLocation_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor, "IsLinkedLocation", "Location", GameScript_mem_Location_IsLinkedLocation, apVM));
    apVM->BindNativeMethod(NewFunction0("IsLoaded", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded, BSScript_NativeFunction0_BGSLocation_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor, "RemoveLinkedLocation", "Location", GameScript_mem_Location_RemoveLinkedLocation, apVM));
    apVM->BindNativeMethod(NewFunction0("Reset", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset, BSScript_NativeFunction0_BGSLocation_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction1("SetCleared", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared, BSScript_NativeFunction1_BGSLocation_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_ctor, "SetKeywordData", "Location", GameScript_mem_Location_SetKeywordData, apVM));
    apVM->SetCallableFromTasklets("Location", "SetKeywordData", true);

    context.Leave();
}
}   // namespace ns_GameScript_BindBGSLocationToScript

// @f4 0x1413ab790  game/script/bindings/BGSBGSLocationBindings.cpp:230
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData {
class BGSKeyword;
class BGSLocation;
void BGSLocation_GetKeywordData(void*, void*);

void GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData(void*, void*, BGSLocation* apSelf, BGSKeyword* arg1)
{
    BGSLocation_GetKeywordData(apSelf, arg1);
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData

// @f4 0x1413ab7b0  game/script/bindings/BGSBGSLocationBindings.cpp:234
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared {
struct Record
{
    unsigned char unknown[0x135];
    unsigned char value;
};

unsigned char GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared

// @f4 0x1413ab7c0  game/script/bindings/BGSBGSLocationBindings.cpp:235
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "HasRefType" (native function of the script class Location)
bool HasRefType(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apSelf, BGSLocationRefType* arg1)
{
    return apSelf->HasRefType(arg1, 0);
}

}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType

// @f4 0x1413ab7e0  game/script/bindings/BGSBGSLocationBindings.cpp:237
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared {
struct Record
{
    unsigned char unknown[0x134];
    unsigned char value;
};

unsigned char GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared

// @f4 0x1413ab7f0  game/script/bindings/BGSBGSLocationBindings.cpp:239
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded {
namespace BSScript {
class IVirtualMachine;
}

class BGSLocation : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8, unkf0, unkf8, unk100;
    volatile int iLoadedCount;   // 0x108, changed by several threads
    unsigned int uiFileOffset;
    uint64_t unk110, unk118, unk120, unk128;
    unsigned int uiLastChecked;
    bool bCleared;   // 0x134
    bool bEverCleared;   // 0x135
};

namespace GameScript {

// src: STRING "IsLoaded" (native function of the script class Location)
bool IsLoaded(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apSelf)
{
    return apSelf->iLoadedCount > 0;
}

}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded

// @f4 0x1413ab810  game/script/bindings/BGSBGSLocationBindings.cpp:241
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset {
class BGSLocation;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSLocation_Reset(void*, void*, void*);

void GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset(void* apArg1, void* apArg2, BGSLocation* apSelf)
{
    BGSLocation_Reset(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset

// @f4 0x1413ab820  game/script/bindings/BGSBGSLocationBindings.cpp:242
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetCleared" (native function of the script class Location)
void SetCleared(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apSelf, bool arg1)
{
    apSelf->SetLocationCleared(arg1);
}

}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared

// @f4 0x1413ab840  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings {
struct Object {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeInfo() {}

    explicit TypeInfo(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeInfo type;
    uint64_t data;
};

struct ObjectTypeInfo {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct IObjectHandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct IVirtualMachine {
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, Object** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_16();
    virtual bool slot_17(void* key, Object** out);
    virtual void CreateStruct();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void BindNativeMethod();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, void* key, void* arg, Object** out, bool flag);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_25();
    virtual void slot_26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* slot_33();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* result, Object** object, int flag);
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(TypeInfo* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings(Object** object, void* name, IObjectHandlePolicy* factory, IVirtualMachine* context);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* result, ObjectTypeInfo* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, Object** object);
int BSScript_Object_DecRef(Object* object);
void BSScript_Object_dtor(Object* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(Object* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings(void* name, IVirtualMachine* arVM)
{
    Variable result;
    if (name != 0) {
        Object* owner = 0;
        TypeInfo buffer;
        TypeInfo one;
        TypeInfo* source;
        if (arVM->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeInfo type = *source;
        if (owner != 0)
            owner->DecRef();
        ObjectTypeInfo* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        Object* pnewObj = 0;
        void* handle = arVM->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!arVM->FindBoundObject(handle, key, 0, &pnewObj, false)) {
            if (arVM->slot_17(&info->field_10, &pnewObj)) {
                if (pnewObj != 0)
                    BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings(&pnewObj, name, arVM->slot_33(), arVM);
            }
        }
        if (pnewObj != 0) {
            TypeInfo other;
            TypeInfo newType = *BSScript_TypeInfo_ctor_ObjectTypeInfo(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        ReleaseObject(pnewObj);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings

// @f4 0x1413aba70  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative(BSScript::Object** object, const void* akCObj, BSScript::IObjectHandlePolicy* akHandlePolicy,
                              BSScript::IVirtualMachine* arVM)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (arVM->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = akHandlePolicy->GetHandleForObject(0x6b, akCObj);
        if (akHandlePolicy->HandleIsType(typeId, handle) || handle == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings

// @f4 0x1413abb40  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.


struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings(ScatterTable* table, ScatterEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey, unsigned char* aValue)
{
    ScatterEntry* entry = table->FindEntry(apTable, auiHashValue, *aKey);
    bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings

// @f4 0x1413abbb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSLocation_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSLocation_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSLocation_BSTScatterTableHeapAllocator

// @f4 0x1413abef0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor

// @f4 0x1413ac060  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BGSLocation_bool(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSLocation_bool(table);
    }
}

// @f4 0x1413ac0f0  bsscript/bsscriptarraywrapper.h:31
namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_IVirtualMachine {
class BGSLocation;

namespace BSScript {

class IVirtualMachine;

// The script type descriptor (8 bytes; non-trivially copyable, so it is
// returned through a hidden pointer).  src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo {
public:
    uint64_t m_uValue;

    TypeInfo(const TypeInfo& aRhs) : m_uValue(aRhs.m_uValue) {}
};

// The script variable: an 8-byte value/type union plus an object pointer.
// src: PC_PDB_2019 (BSScript::Variable)
class Variable {
public:
    Variable() {}

    Variable& operator=(TypeInfo aType);

    union {
        uint64_t m_uValue;   // +0x00
        uint32_t m_eType;    // +0x00 (low dword)
    };
    void* m_pObject;         // +0x08

private:
    void Cleanup();
};

// Installs a new type, releasing whatever value the variable held.  The old
// value is lifted out field by field, interleaved with the new one, so the
// two 8-byte halves are copied in order.
inline Variable& Variable::operator=(TypeInfo aType)
{
    Variable old;
    old.m_uValue = m_uValue;
    m_uValue = aType.m_uValue;
    old.m_pObject = m_pObject;
    m_pObject = 0;
    old.Cleanup();
    return *this;
}

// src: PC_PDB_2019 0x1413ac0f0 (BSScript::ArrayWrapper<BGSLocation*>)
template <class T>
class ArrayWrapper : public Variable {
public:
    ArrayWrapper(IVirtualMachine& arVM);

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

}

// The array type for this element type, and the release of the old value.
// src: PC_PDB_2019 (their decorated names bind to 0x1413ae9a0 / 0x1426f0960)

template <class T>
BSScript::ArrayWrapper<T>::ArrayWrapper(BSScript::IVirtualMachine& arVM)
{
    m_uValue = 0;
    m_eType = 0;
    m_pObject = 0;

    Variable::operator=(QTypeInfo(arVM));
}

template BSScript::ArrayWrapper<BGSLocation*>::ArrayWrapper(BSScript::IVirtualMachine& arVM);
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_IVirtualMachine

// @f4 0x1413ac150  bsscript/bsscriptarraywrapper.h:57
namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_BGSBGSLocationBindings {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_BGSLocation_ctor(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_BGSBGSLocationBindings

// @f4 0x1413ac290  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSLocation_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSLocation_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSLocation_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSLocation_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_ctor

// @f4 0x1413ac310  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_ctor {
extern char BSScript_NativeFunction0_BGSLocation_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { uData = 0; }
    union {
        uint64_t uData;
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
Function* BSScript_NativeFunction0_BGSLocation_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_BGSLocation_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_ctor

// @f4 0x1413ac690  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_ctor {
extern char BSScript_NativeFunction1_BGSLocation_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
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
ScopeObject* BSScript_NativeFunction1_BGSLocation_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_BGSLocation_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_ctor

// @f4 0x1413acdc0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSLocation_bool {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSLocation_bool(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_BGSLocation_bool(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSLocation_bool(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
    }
    table->nextFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSLocation_bool

// @f4 0x1413acf70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_bool {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_bool(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_bool

// @f4 0x1413acfc0
namespace ns_BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class LocationNativeFunction;

void BSScript_NF_util_NativeFunctionBase_dtor(LocationNativeFunction* object);

// Papyrus native function on BGSLocation taking no arguments.
class LocationNativeFunction
{
public:
    LocationNativeFunction* BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
LocationNativeFunction* LocationNativeFunction::BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor

// @f4 0x1413ad020
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSLocation_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_scalar_deleting_dtor

// @f4 0x1413ad080
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation(void* apArg1, int apArg2)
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

// @f4 0x1413ad0e0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_BGSKeyword {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_NF_util_NativeFunctionBase_dtor(void* self);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Destroys the object, then frees its memory when the low flag bit is set.
void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_BGSKeyword(void* self, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_BGSKeyword

// @f4 0x1413ad140
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_ArrayWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_ArrayWrapper(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_ArrayWrapper

// @f4 0x1413ad1a0
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_BGSLocation_void_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_scalar_deleting_dtor

// @f4 0x1413ad200
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool(void* apArg1, int apArg2)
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

// @f4 0x1413ad260
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool_BGSLocationRefType {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool_BGSLocationRefType(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool_BGSLocationRefType

// @f4 0x1413ad2c0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation

// @f4 0x1413ad320
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_BGSKeyword_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_BGSKeyword_float(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_BGSKeyword_float

// @f4 0x1413ad380
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_bool_BGSKeyword(void* apArg1, int apArg2)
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

// @f4 0x1413ad3e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_bool {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSLocation_bool(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_bool

// @f4 0x1413ad6b0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413ad6b0)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413ad6b0(void* arSelf, NativeFunction1413ad6b0 apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0

// @f4 0x1413ad790  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float {
union TypeInfo
{
    uint64_t encoding;
    uint32_t tag;

    TypeInfo() : encoding(0) { tag = 0; }
};

struct Variable
{
    TypeInfo type;
    uint64_t payload;

    Variable() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;
struct ScriptArguments;
typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId, ScriptObject* target,
                               ScriptArguments* arguments, float input);

extern Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

ScriptObject* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable* receiver, ScriptVm* vm);
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*cleanup)());
void BSScript_Variable_Assign(Variable* destination, const Variable* source);
void BSScript_Variable_Cleanup(Variable* value);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float(const Variable* arSelf, NativeCallback apStub, ScriptArguments* p1,
                   float p2, ScriptVm* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool invoked = true;
    ScriptObject* target = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (target)
        apStub(apVM, auiStackID, target, p1, p2);
    else
        invoked = false;

    const uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        BSScript_Variable_QNoneValue_noneVar.type.encoding = 0;
        BSScript_Variable_QNoneValue_noneVar.type.tag = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    Variable temporary;
    BSScript_Variable_Assign(&temporary, &BSScript_Variable_QNoneValue_noneVar);
    std::swap(arRetValue->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, arRetValue->payload);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float

// @f4 0x1413ad890  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0 {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0(ItemSource* arSelf, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0

// @f4 0x1413ad990  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings {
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

Item* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings

// @f4 0x1413ada70  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ada70
{
	TypeInfo_1413ada70() {}
	explicit TypeInfo_1413ada70(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ada70
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ada70(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413ada70(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ada70() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ada70& operator=(Variable_1413ada70&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413ada70 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413ada70& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ada70 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool

// @f4 0x1413adb30  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2 {
// The object the native function is bound to.
struct Self_1413adb30;
// The native function's one argument; only passed on by reference here.
struct Param_1413adb30;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413adb30;
struct VirtualMachine_1413adb30;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413adb30
{
	TypeInfo_1413adb30() {}
	explicit TypeInfo_1413adb30(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413adb30
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413adb30(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413adb30(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413adb30() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413adb30& operator=(Variable_1413adb30&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413adb30 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2(Variable_1413adb30& arSelf,
	bool (*apStub)(IVirtualMachine_1413adb30*, unsigned int, Self_1413adb30*, const Param_1413adb30&), const Param_1413adb30& p1,
	VirtualMachine_1413adb30* apVM, unsigned int auiStackID, Variable_1413adb30& arRetValue)
{
	Self_1413adb30* pSelf = reinterpret_cast<Self_1413adb30*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413adb30 kResult(apStub(reinterpret_cast<IVirtualMachine_1413adb30*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2

// @f4 0x1413adc00  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_1413adc00;

// The native function's two arguments; only passed on here.
struct Param1_1413adc00;
struct Param2_1413adc00;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413adc00
{
	TypeInfo_1413adc00() {}
	explicit TypeInfo_1413adc00(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413adc00
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413adc00(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413adc00(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413adc00() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413adc00& operator=(Variable_1413adc00&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413adc00 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1413adc00*, Param2_1413adc00*),
	Param1_1413adc00* p1, Param2_1413adc00* p2,
	VirtualMachine_1413adc00* apVM, unsigned int auiStackID, Variable_1413adc00& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413adc00 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword

// @f4 0x1413adcd0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType {
// The object the native function is bound to.
struct Self_1413adcd0;
// The native function's one argument; only passed on by reference here.
struct Param_1413adcd0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413adcd0;
struct VirtualMachine_1413adcd0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413adcd0
{
	TypeInfo_1413adcd0() {}
	explicit TypeInfo_1413adcd0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413adcd0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413adcd0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413adcd0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413adcd0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413adcd0& operator=(Variable_1413adcd0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413adcd0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType(Variable_1413adcd0& arSelf,
	bool (*apStub)(IVirtualMachine_1413adcd0*, unsigned int, Self_1413adcd0*, const Param_1413adcd0&), const Param_1413adcd0& p1,
	VirtualMachine_1413adcd0* apVM, unsigned int auiStackID, Variable_1413adcd0& arRetValue)
{
	Self_1413adcd0* pSelf = reinterpret_cast<Self_1413adcd0*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413adcd0 kResult(apStub(reinterpret_cast<IVirtualMachine_1413adcd0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType

// @f4 0x1413addc0  bsscript/bsscripttypetraitsarray.inl:56
namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_CreateVarFromValue {
void BSScript_Variable_Assign(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_CreateVarFromValue(void* apArg1, void* akValue)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    BSScript_Variable_Assign(apArg1);
    BSScript_Variable_Cleanup(akValue);
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_CreateVarFromValue

// @f4 0x1413ade00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLocation_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSLocation_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLocation_bool

// @f4 0x1413ade50  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable {
struct ScriptObjectRef_1413ade50 {
    void* obj;
};

struct IObjectHandlePolicy {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void GetHandleType();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413ade50* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413ade50(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5)
void* UnpackScriptForm_1413ade50(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType_1413ade50(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x5u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x5u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable

// @f4 0x1413adf20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2

// @f4 0x1413adf80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSLocation_bool {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl_BGSLocation_bool(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl_BGSLocation_bool(const uint64_t* aKey, uint8_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSLocation_bool

// @f4 0x1413ae020  bsscript/bsscripttypetraitsobject.inl:340
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}

// @f4 0x1413ae060  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BGSLocation*, bool>: one slot of the hash table.
struct BGSLocationBoolEntry {
    void* key;
    bool value;
    BGSLocationBoolEntry* next;
};

// BSTScatterTableKernel for keys BGSLocation* and values bool: the counts of a hash table.
struct BGSLocationBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSLocationBoolEntry* GetNewEntry(BGSLocationBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSLocationBoolEntry* BGSLocationBoolEntryKernel::GetNewEntry(BGSLocationBoolEntry* entries)
{
    BGSLocationBoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1413ae0c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSLocation_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSLocation_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_HasStub

// @f4 0x1413ae0d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSLocation_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_HasStub

// @f4 0x1413ae0e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSLocationRefType {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSLocationRefType(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSLocationRefType

// @f4 0x1413ae0f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_HasStub

// @f4 0x1413ae100  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSLocation_ArrayWrapper {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSLocation_ArrayWrapper(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSLocation_ArrayWrapper

// @f4 0x1413ae110  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_void_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_HasStub

// @f4 0x1413ae120  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_HasStub

// @f4 0x1413ae130  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_HasStub

// @f4 0x1413ae140  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_HasStub

// @f4 0x1413ae150  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_HasStub

// @f4 0x1413ae160  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_HasStub

// @f4 0x1413ae170  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings

// @f4 0x1413ae190  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1413ae1b0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BGSLocation_bool {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSLocation_bool(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSLocation_bool

// @f4 0x1413ae1c0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSLocation_bool(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x1413ae1e0  bsscript/bsscripttypetraits.h:94
namespace ns_BSScript_SelfTraits_BGSLocation_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_BGSLocation_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSLocation_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_BGSLocation_IsValid

// @f4 0x1413ae1f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSLocation_void_MarshallAndDispatch {
class BGSLocation;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocation, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSLocation, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_MarshallAndDispatch

// @f4 0x1413ae250  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_MarshallAndDispatch {
class BGSLocation;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocation, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSLocation, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_MarshallAndDispatch

// @f4 0x1413ae2b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation {
class BGSLocation;
class BGSLocationRefType;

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
BGSLocationRefType* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSLocationRefType_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, unsigned int, BGSLocationRefType*>::Callback callback, BGSLocationRefType* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSLocationRefType_0(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, unsigned int, BGSLocationRefType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation

// @f4 0x1413ae350  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword {
class BGSKeyword;
struct VMValue;
struct VMStack;
struct VirtualMachine;

// One call frame on a script stack; argCount sits at 0x38.
struct StackFrame
{
    VMStack* stack;
    uint8_t pad08[0x30];
    uint32_t argCount;  // 0x38
};

typedef float (*LocationKeywordCallback)();

uint32_t BSScript_Stack_GetPageForFrame(VMStack* stack, StackFrame* frame);
VMValue* BSScript_Stack_GetStackFrameVariable(VMStack* stack, StackFrame* frame, uint32_t index, uint32_t pageHint);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(VMValue* value, VirtualMachine* vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSKeyword(VMValue* result, LocationKeywordCallback callback, BGSKeyword* keyword, VirtualMachine* vm,
                   uint32_t stackID, void* baseValue);

// Papyrus native function binding taking one BGSKeyword argument on a BGSLocation and returning a float.
struct LocationKeywordNativeFunction
{
    uint8_t pad00[0x50];
    LocationKeywordCallback callback;  // 0x50

    bool BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword(VMValue* result, VirtualMachine* vm, uint32_t stackID, void* baseValue, StackFrame* frame);
};

// Unpacks the keyword argument from the frame and invokes the bound callback.
bool LocationKeywordNativeFunction::BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword(VMValue* arSelf, VirtualMachine* arVM, uint32_t auiStackID,
                                                  void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t pageHint = BSScript_Stack_GetPageForFrame(arStackFrame->stack, arStackFrame);
    BGSKeyword* keyword;
    if (arStackFrame->argCount > 0)
        keyword = BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame->stack, arStackFrame, 0, pageHint), arVM);
    else
        keyword = 0;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSKeyword(arSelf, callback, keyword, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword

// @f4 0x1413ae3f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_ArrayWrapper {
class BGSKeyword;
class BGSLocation;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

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
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_ArrayWrapper(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BGSLocation, BSScript::ArrayWrapper<BGSLocation*>, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_ArrayWrapper(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_ArrayWrapper

// @f4 0x1413ae490  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_MarshallAndDispatch {
class BGSLocation;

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

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_MarshallAndDispatch

// @f4 0x1413ae540  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool {
class BGSLocation;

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
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, bool, BGSLocation*>::Callback callback, BGSLocation* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, bool, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool

// @f4 0x1413ae5e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool_BGSLocationRefType {
class BGSLocation;
class BGSLocationRefType;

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
BGSLocationRefType* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, bool, BGSLocationRefType*>::Callback callback, BGSLocationRefType* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, bool, BGSLocationRefType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool_BGSLocationRefType

// @f4 0x1413ae680  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation {
class BGSKeyword;
class BGSLocation;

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
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0(BSScript::Variable& baseValue, void* callback, BGSLocation* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<BGSLocation, void, BGSLocation*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSLocation* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation

// @f4 0x1413ae760  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_BGSKeyword_float {
class BGSKeyword;
class BGSLocation;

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
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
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
bool BSScript::NativeFunction2<BGSLocation, void, BGSKeyword*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    float arg2 = 1 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_BGSKeyword_float

// @f4 0x1413ae850  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_bool_BGSKeyword {
class BGSKeyword;
class BGSLocation;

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
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword(BSScript::Variable& baseValue, void* callback, BGSLocation* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<BGSLocation, bool, BGSLocation*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSLocation* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_bool_BGSKeyword

// @f4 0x1413ae930  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSLocation_bool()
{
}

// @f4 0x1413ae940  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BGSLocation_bool_QKey {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTScatterTableDefaultKVStorage_BGSLocation_bool_QKey(void* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSLocation_bool_QKey

// @f4 0x1413ae950  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSLocation_bool(void* value)
{
    return value;
}

// @f4 0x1413ae960  shared/tesforms/world/BGSLocation.h:284
// movzx eax, byte ptr [rcx + 0x135]. // src: reasoned name

unsigned char BGSLocation_QLocationEverCleared(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BGSLocation *)self)->bEverCleared;
}

// @f4 0x1413ae970  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_BGSLocation {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSLocation(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSLocation

// @f4 0x1413ae980  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BGSLocation {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSLocation(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSLocation

// @f4 0x1413ae990  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool {
extern char BSTScatterTableKernel_deadbeef_BGSLocation_bool;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool() const
{
    return &BSTScatterTableKernel_deadbeef_BGSLocation_bool;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool

// @f4 0x1413aea60  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSBGSLocationBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSBGSLocationBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 5, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSBGSLocationBindings

// @f4 0x1413aeae0  bsscript/bsscripttypetraitsarray.inl:23
void BSScript_ArrayWrapper_BGSLocation_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_QTypeInfo(void* apThis)
{
	BSScript_ArrayWrapper_BGSLocation_QTypeInfo(apThis);
	return apThis;
}

// @f4 0x1413aeb20  bsscript/bsscriptarraywrapper.h:67
namespace ns_BSScript_ArrayWrapper_BGSLocation_QVariable {
void BSScript_Variable_Assign(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_ArrayWrapper_BGSLocation_QVariable(void* p0, char* p1)
{
    *reinterpret_cast<char**>(p1) = 0;
    *reinterpret_cast<uint32_t*>(p1) = 0;
    *reinterpret_cast<char**>((p1 + 0x8)) = 0;
    BSScript_Variable_Assign(p1, p0);
    return p1;
}
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_QVariable

// @f4 0x1413aeb50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSLocation_bool {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSLocation_bool(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSLocation_bool

// @f4 0x1413aec70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator

// @f4 0x1413aedc0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSLocation_bool(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSLocation_bool(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableHeapAllocator

// @f4 0x1413aee80  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSLocationRefType_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x5, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocationRefType_TypeMatches

// @f4 0x142ad6f20  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSLocationBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSLocationBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings

// @f4 0x142ad6f50  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSLocationBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSLocationBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings);
}

// @f4 0x142ad6f80  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSLocationBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSLocationBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings

// @f4 0x142ad6fb0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSLocationBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSLocationBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings

// @f4 0x142ad6fe0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSLocationBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSLocationBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings

// @f4 0x142bf8a40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSLocationBindings); }

// @f4 0x142bf8a50
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSLocationBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings

// @f4 0x142bf8a60
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSLocationBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings

// @f4 0x142bf8a70
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSLocationBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings

// @f4 0x142bf8a80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSLocationBindings); }
