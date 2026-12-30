// Functions of game/script/bindings/BGSBGSBaseAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <cstdint>
#include "shared/PapyrusVariable.h"
#include "shared/Sink.h"
#include "BSFixedString.h"

// @f4 0x1413a5640  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSBGSBaseAliasBindings_lambda_47a56b7f_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1413a5670  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSBGSBaseAliasBindings_lambda_47a56b7f_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1413a56a0  game/script/bindings/BGSBGSBaseAliasBindings.cpp:26
namespace ns_GameScript_mem_Alias_StartObjectProfiling {
// BSScript::Internal::CachedErrorMessageImpl<const char*> as it lies in memory: its constructor, the base's
// constructor and destructor and the cached string's routines are out of line, so they are called by address.
struct CachedErrorMessage
{
	void* m_vtable;
	const char* m_message;
	void* m_converted;
};

struct IObjectHandlePolicy
{
	virtual void v00(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
	virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
	virtual void* Query(unsigned int a_kind, void* a_name);
};

struct IVirtualMachine
{
	virtual void v00(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
	virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid();
	virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType();
	virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void v16(); virtual void v17();
	virtual void CreateStruct(); virtual void v19(); virtual void v1A(); virtual void BindNativeMethod();
	virtual void v1C(); virtual void v1D(); virtual void ForEachBoundObject(); virtual void FindBoundObject();
	virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
	virtual void GetPropertyValue(); virtual void v25(); virtual void v26(); virtual void HandleImplementsEvent();
	virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
	virtual void DispatchStaticCall(); virtual void v2D(); virtual void v2E(); virtual void DispatchUnboundMethodCall();
	virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
	virtual IObjectHandlePolicy* GetTarget();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void GetSavePatcherInterface();
	virtual void RegisterForLogEvent(); virtual void UnregisterForLogEvent(); virtual void RegisterForStatsEvent(); virtual void UnregisterForStatsEvent();
	virtual void TraceError(const CachedErrorMessage& a_message, unsigned int a_stack, int a_severity);

	void GameScript_mem_Alias_StartObjectProfiling(unsigned int a_stack, void* a_name);
};

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
void* GameVM_GetProfiler(void* a_profiler);
void GameScript_Profiler_RegisterObjectForProfile(void* a_entry, void* a_target);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* a_message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* a_message);
void BSFixedString_ctor(void** a_string);
void BSFixedString_dtor(void** a_string);
extern void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void IVirtualMachine::GameScript_mem_Alias_StartObjectProfiling(unsigned int auiStackID, void* apSelf)
{
	void* entry = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
	if (entry) {
		GameScript_Profiler_RegisterObjectForProfile(entry, GetTarget()->Query(0xA0, apSelf));
	} else {
		CachedErrorMessage message;
		BSScript_ICachedErrorMessage_ctor(&message);
		message.m_vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
		message.m_message = "Script profiling is disabled - profiling request ignored";
		BSFixedString_ctor(&message.m_converted);
		TraceError(message, auiStackID, 1);
		BSFixedString_dtor(&message.m_converted);
		BSScript_ICachedErrorMessage_dtor(&message);
	}
}
}   // namespace ns_GameScript_mem_Alias_StartObjectProfiling

// @f4 0x1413a5770  game/script/bindings/BGSBGSBaseAliasBindings.cpp:44
namespace ns_GameScript_mem_Alias_StopObjectProfiling {
// BSScript::Internal::CachedErrorMessageImpl<const char*> as it lies in memory: its constructor, the base's
// constructor and destructor and the cached string's routines are out of line, so they are called by address.
struct CachedErrorMessage
{
	void* m_vtable;
	const char* m_message;
	void* m_converted;
};

struct IObjectHandlePolicy
{
	virtual void v00(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
	virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
	virtual void* Query(unsigned int a_kind, void* a_name);
};

struct IVirtualMachine
{
	virtual void v00(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
	virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid();
	virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType();
	virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void v16(); virtual void v17();
	virtual void CreateStruct(); virtual void v19(); virtual void v1A(); virtual void BindNativeMethod();
	virtual void v1C(); virtual void v1D(); virtual void ForEachBoundObject(); virtual void FindBoundObject();
	virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
	virtual void GetPropertyValue(); virtual void v25(); virtual void v26(); virtual void HandleImplementsEvent();
	virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
	virtual void DispatchStaticCall(); virtual void v2D(); virtual void v2E(); virtual void DispatchUnboundMethodCall();
	virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
	virtual IObjectHandlePolicy* GetTarget();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void GetSavePatcherInterface();
	virtual void RegisterForLogEvent(); virtual void UnregisterForLogEvent(); virtual void RegisterForStatsEvent(); virtual void UnregisterForStatsEvent();
	virtual void TraceError(const CachedErrorMessage& a_message, unsigned int a_stack, int a_severity);

	void GameScript_mem_Alias_StopObjectProfiling(unsigned int a_stack, void* a_name);
};

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
void* GameVM_GetProfiler(void* a_profiler);
void GameScript_Profiler_UnregisterObjectForProfile(void* a_entry, void* a_target);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* a_message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* a_message);
void BSFixedString_ctor(void** a_string);
void BSFixedString_dtor(void** a_string);
extern void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void IVirtualMachine::GameScript_mem_Alias_StopObjectProfiling(unsigned int auiStackID, void* apSelf)
{
	void* entry = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
	if (entry) {
		GameScript_Profiler_UnregisterObjectForProfile(entry, GetTarget()->Query(0xA0, apSelf));
	} else {
		CachedErrorMessage message;
		BSScript_ICachedErrorMessage_ctor(&message);
		message.m_vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
		message.m_message = "Script profiling is disabled - profiling request ignored";
		BSFixedString_ctor(&message.m_converted);
		TraceError(message, auiStackID, 1);
		BSFixedString_dtor(&message.m_converted);
		BSScript_ICachedErrorMessage_dtor(&message);
	}
}
}   // namespace ns_GameScript_mem_Alias_StopObjectProfiling

// @f4 0x1413a5840  game/script/bindings/BGSBGSBaseAliasBindings.cpp:62
struct Holder {
    Sink* sink;
};

// Reports entry 160 as "Alias".  src: STRING "Alias"
void GameScript_BindBGSBaseAliasTypeToScript(Holder* holder)
{
    holder->sink->Report(160, "Alias");
}

// @f4 0x1413a5860  game/script/bindings/BGSBGSBaseAliasBindings.cpp:69
namespace ns_GameScript_BindBGSBaseAliasToScript {
class BGSBaseAlias;
class TESQuest;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};

struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction0_BGSBaseAlias_void_vftable, BSScript_NativeFunction0_BGSBaseAlias_TESQuest_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[9])();
    bool (*getType)(PapyrusVM*, unsigned, ObjectTypePtr&);
    void (*otherMethods[17])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
    void (*nextMethod)();
    void (*setCallableFromTasklets)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool) throw();

extern TESQuest* GameScript_BindBGSBaseAliasToScript_mem_Alias_GetOwningQuest_Alias_GetOwningQuest(PapyrusVM*, unsigned, BGSBaseAlias*);
extern void GameScript_mem_Alias_StartObjectProfiling(PapyrusVM*, unsigned, BGSBaseAlias*);
extern void GameScript_mem_Alias_StopObjectProfiling(PapyrusVM*, unsigned, BGSBaseAlias*);
extern ParameterType BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
template <class T> struct ScriptType;
template <> struct ScriptType<void> { static ParameterType get(PapyrusVM**) { return ParameterType(0); } };

template <> struct ScriptType<TESQuest*> {
    static ParameterType get(PapyrusVM* vm) {
        ParameterType resolved;
        ObjectTypePtr handle;
        resolved.data = (vm->methods->getType(vm, 80, handle) ?
            BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : ParameterType(1)).data;
        handle.release();
        return resolved;
    }
};
enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
private:
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
    }
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table, PapyrusVM** vm) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ScriptType<Result>::get(vm);
        context.restore();
    }
};
}

void GameScript_BindBGSBaseAliasToScript(PapyrusVM** apVM)
{
    typedef BSScript::NativeFunction0<BGSBaseAlias, TESQuest*> QuestGetter;
    typedef BSScript::NativeFunction0<BGSBaseAlias, void> Command;
    const char* object = "Alias";
    MemoryContext registration(NativeRegistration);
    QuestGetter* getter;
    void* storage = NativeFunctionBase::operator new(sizeof(QuestGetter));
    if (storage) {
        getter = ::new (storage) QuestGetter("GetOwningQuest", object, GameScript_BindBGSBaseAliasToScript_mem_Alias_GetOwningQuest_Alias_GetOwningQuest, BSScript_NativeFunction0_BGSBaseAlias_TESQuest_vftable);
        MemoryContext context(ScriptTypes);
        getter->result = ScriptType<TESQuest*>::get(*apVM);
        context.restore();
    } else {
        getter = 0;
    }
    (*apVM)->methods->bindNativeMethod(*apVM, getter);
    (*apVM)->methods->setCallableFromTasklets(*apVM, object, "GetOwningQuest", true);
    (*apVM)->methods->bindNativeMethod(*apVM, new Command("StartObjectProfiling", object, GameScript_mem_Alias_StartObjectProfiling, BSScript_NativeFunction0_BGSBaseAlias_void_vftable, apVM));
    (*apVM)->methods->setCallableFromTasklets(*apVM, object, "StartObjectProfiling", true);
    (*apVM)->methods->bindNativeMethod(*apVM, new Command("StopObjectProfiling", object, GameScript_mem_Alias_StopObjectProfiling, BSScript_NativeFunction0_BGSBaseAlias_void_vftable, apVM));
    (*apVM)->methods->setCallableFromTasklets(*apVM, object, "StopObjectProfiling", true);
    registration.restore();
}
}   // namespace ns_GameScript_BindBGSBaseAliasToScript

// @f4 0x1413a5b60  game/script/bindings/BGSBGSBaseAliasBindings.cpp:71
namespace ns_GameScript_BindBGSBaseAliasToScript_mem_Alias_GetOwningQuest_Alias_GetOwningQuest {
namespace BSScript {
class IVirtualMachine;
}

class TESQuest;
class BGSBaseAlias
{
public:
    uint64_t unk00, unk08;
    TESQuest* pOwningQuest;   // 0x10
};

namespace GameScript {

// src: STRING "GetOwningQuest" (native function of the script class Alias)
TESQuest* GetOwningQuest(BSScript::IVirtualMachine*, unsigned int, BGSBaseAlias* apSelf)
{
    return apSelf->pOwningQuest;
}

}
}   // namespace ns_GameScript_BindBGSBaseAliasToScript_mem_Alias_GetOwningQuest_Alias_GetOwningQuest

// @f4 0x1413a5b70  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSBaseAliasBindings {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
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
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESQuest_BGSBGSBaseAliasBindings(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x50: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSBaseAliasBindings(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x50, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x50, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESQuest_BGSBGSBaseAliasBindings(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSBaseAliasBindings

// @f4 0x1413a5f50  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_ctor {
struct BGSBaseAlias;
struct NativeAliasFunction;

typedef void (*AliasCallback)(BGSBaseAlias*);

extern void* BSScript_NativeFunction0_BGSBaseAlias_void_vftable;
extern __declspec(thread) int32_t etMemContextS;

NativeAliasFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeAliasFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum PrimitiveKind { kNone = 0 };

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

    explicit TypeInfo(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeAliasFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    AliasCallback callback;

    NativeAliasFunction* BSScript_NativeFunction0_BGSBaseAlias_void_ctor(const char* name, const char* scriptClass, AliasCallback callback);
};

NativeAliasFunction* NativeAliasFunction::BSScript_NativeFunction0_BGSBaseAlias_void_ctor(const char* asName, const char* asObjName,
                                                          AliasCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 0);
    this->callback = apStub;
    dispatch = &BSScript_NativeFunction0_BGSBaseAlias_void_vftable;

    AllocationContextScope scope;
    scope.Enter();
    returnType = TypeInfo(TypeInfo::kNone);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_ctor

// @f4 0x1413a5ff0
namespace ns_BSScript_NativeFunction0_BGSBaseAlias_TESQuest_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_NF_util_NativeFunctionBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

void* BSScript_NativeFunction0_BGSBaseAlias_TESQuest_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_BGSBaseAlias_TESQuest_scalar_deleting_dtor

// @f4 0x1413a6050
namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSBaseAlias_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_scalar_deleting_dtor

// @f4 0x1413a6150  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSBaseAlias_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSBaseAlias_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_0

// @f4 0x1413a6230  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_TESQuest_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSBaseAliasBindings(void* apThis);

void* BSScript_TypeTraits_TESQuest_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSBaseAliasBindings(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_CreateVarFromValue

// @f4 0x1413a6250  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSBaseAlias_ExtractFromVariable {
// BSScript::TypeTraits<BGSBaseAlias *>::ExtractFromVariable  // src: PDB 1.10.155
struct Variable
{
    unsigned __int64 VarType;
};

struct BSScriptObject
{
};

struct ObjectReference
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 BSScript_Object_pHandlePolicy;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int BSScript_TypeInfo_GetRawType(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* BSScript_Variable_AsObjectReference(Variable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 BSScript_Object_GetHandle(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

const void* BSScript_TypeTraits_BGSBaseAlias_ExtractFromVariable(Variable* akVar, void* arVM)
{
    const void* result = nullptr;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->VarType) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 0xa0, handle))
            {
                object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = BSScript_Object_GetHandle(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                            ->IsHandleLoaded((void*)BSScript_Object_pHandlePolicy, handle))
                    {
                        result = ((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                                     ->GetObjectForHandle((void*)BSScript_Object_pHandlePolicy, 0xa0, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSBaseAlias_ExtractFromVariable

// @f4 0x1413a6310  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSBaseAlias_TESQuest_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSBaseAlias_TESQuest_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSBaseAlias_TESQuest_HasStub

// @f4 0x1413a6320  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSBaseAlias_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_HasStub

// @f4 0x1413a6330  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSBaseAlias_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSBaseAlias_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413a6340  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSBaseAlias_TESQuest_MarshallAndDispatch {
class BGSBaseAlias;
class TESQuest;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_TESQuest(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSBaseAlias, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_TESQuest(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSBaseAlias, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSBaseAlias_TESQuest_MarshallAndDispatch

// @f4 0x1413a63a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_MarshallAndDispatch {
class BGSBaseAlias;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSBaseAlias, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSBaseAlias, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSBaseAlias_void_MarshallAndDispatch

// @f4 0x1413a6400  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESQuest_QTypeInfo_BGSBGSBaseAliasBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESQuest_QTypeInfo_BGSBGSBaseAliasBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 80, &p)) {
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
}   // namespace ns_BSScript_TypeTraits_TESQuest_QTypeInfo_BGSBGSBaseAliasBindings

// @f4 0x1413a6480  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESQuest_QTypeInfo_BGSBGSBaseAliasBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESQuest_QTypeInfo_BGSBGSBaseAliasBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 80, &p)) {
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
}   // namespace ns_BSScript_TypeTraits_TESQuest_QTypeInfo_BGSBGSBaseAliasBindings_2

// @f4 0x1413a6500  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSBaseAlias_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0xa0, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSBaseAlias_TypeMatches

// @f4 0x142ad65a0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSBaseAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSBaseAliasBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings

// @f4 0x142ad65d0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSBaseAliasBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSBaseAliasBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings

// @f4 0x142ad6600  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSBaseAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSBaseAliasBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings

// @f4 0x142ad6630  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSBaseAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSBaseAliasBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings

// @f4 0x142ad6660  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings);
}

// @f4 0x142bf8700
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSBaseAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSBaseAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSBaseAliasBindings

// @f4 0x142bf8710
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSBaseAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSBaseAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSBaseAliasBindings

// @f4 0x142bf8720
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSBaseAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSBaseAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSBaseAliasBindings

// @f4 0x142bf8730
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSBaseAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSBaseAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSBaseAliasBindings

// @f4 0x142bf8740
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSBaseAliasBindings
