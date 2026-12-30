// Functions of game/script/bindings/BGSBGSLocAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include "shared/HandlePolicy.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"

// @f4 0x1413a9630  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSBGSLocAliasBindings_lambda_14a2d0ab_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1413a9660  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSBGSLocAliasBindings_lambda_14a2d0ab_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1413a9690  game/script/bindings/BGSBGSLocAliasBindings.cpp:27
namespace ns_GameScript_mem_LocationAlias_Clear {
namespace BSScript {
class IVirtualMachine;
class ErrorLogger
{
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};
}

class BGSBaseAlias
{
public:
    char pad00[0x8];
    char pad08[0x8];
    class TESQuest* pOwningQuest;   // 0x10
    char pad18[4];
    uint32_t uiFlags;               // 0x1c

    bool IsOptional() const { return (uiFlags >> 1) & 1; }
};

class BGSLocAlias : public BGSBaseAlias
{
public:
    char pad20[0x40];
};

class TESQuest
{
public:
    void ClearLocAlias(const BGSLocAlias* apAlias);
};

namespace GameScript {
void LogAliasError(const BGSBaseAlias* apAlias, const char* asText, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {

// src: PC_PDB_2019 0x1413a9690
void mem_LocationAlias_Clear(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocAlias* apSelf)
{
    TESQuest* quest = apSelf->pOwningQuest;
    if (quest)
    {
        if (apSelf->IsOptional())
            quest->ClearLocAlias(apSelf);
        else
            LogAliasError(apSelf, "Cannot clear a non-optional alias", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}

}
}
}   // namespace ns_GameScript_mem_LocationAlias_Clear

// @f4 0x1413a96e0  game/script/bindings/BGSBGSLocAliasBindings.cpp:44
namespace ns_GameScript_mem_LocationAlias_GetLocation {
namespace BSScript {
class IVirtualMachine;
}

class BGSLocation;
class TESQuest
{
public:
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
};
class BGSLocAlias
{
public:
    uint64_t unk00, unk08;
    TESQuest* pOwningQuest;   // 0x10
    unsigned int uiAliasID;   // 0x18
};

namespace GameScript {

// src: STRING "GetLocation" (native function of the script class LocationAlias)
BGSLocation* GetLocation(BSScript::IVirtualMachine*, unsigned int, BGSLocAlias* apSelf)
{
    return apSelf->pOwningQuest ? apSelf->pOwningQuest->GetAliasedLoc(apSelf->uiAliasID) : 0;
}

}
}   // namespace ns_GameScript_mem_LocationAlias_GetLocation

// @f4 0x1413a97a0  game/script/bindings/BGSBGSLocAliasBindings.cpp:75
struct Holder {
    Sink* sink;
};

// Reports entry 162 as "LocationAlias".  src: STRING "LocationAlias"
void GameScript_BindBGSLocAliasTypeToScript(Holder* holder)
{
    holder->sink->Report(162, "LocationAlias");
}

// @f4 0x1413a97c0  game/script/bindings/BGSBGSLocAliasBindings.cpp:82
namespace ns_GameScript_BindBGSLocAliasToScript {
class BGSLocAlias;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction0_BGSLocAlias_void_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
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

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };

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
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
}


class BGSLocation;
extern void GameScript_mem_LocationAlias_Clear(PapyrusVM*, unsigned, BGSLocAlias*);
extern BGSLocation* GameScript_mem_LocationAlias_GetLocation(PapyrusVM*, unsigned, BGSLocAlias*);
extern void GameScript_mem_LocationAlias_ForceLocationTo(PapyrusVM*, unsigned, BGSLocAlias*, BGSLocation*);
extern NativeFunctionBase* BSScript_NativeFunction0_BGSLocAlias_BGSLocation_ctor(void*, const char*, const char*, BGSLocation* (*)(PapyrusVM*, unsigned, BGSLocAlias*), PapyrusVM**) throw();
extern NativeFunctionBase* BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor(void*, const char*, const char*, void (*)(PapyrusVM*, unsigned, BGSLocAlias*, BGSLocation*), PapyrusVM**) throw();

void GameScript_BindBGSLocAliasToScript(PapyrusVM** apVM) {
    typedef BSScript::NativeFunction0<BGSLocAlias, void> Command;
    const char* object = "LocationAlias";
    MemoryContext registration(NativeRegistration);
    (*apVM)->methods->bindNativeMethod(*apVM, new Command("Clear", object, GameScript_mem_LocationAlias_Clear, BSScript_NativeFunction0_BGSLocAlias_void_vftable));
    (*apVM)->methods->setCallableFromTasklets(*apVM, object, "Clear", true);
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction0_BGSLocAlias_BGSLocation_ctor(storage, "GetLocation", object, GameScript_mem_LocationAlias_GetLocation, apVM) : 0;
        (*apVM)->methods->bindNativeMethod(*apVM, method);
        (*apVM)->methods->setCallableFromTasklets(*apVM, object, "GetLocation", true);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor(storage, "ForceLocationTo", object, GameScript_mem_LocationAlias_ForceLocationTo, apVM) : 0;
        (*apVM)->methods->bindNativeMethod(*apVM, method);
        (*apVM)->methods->setCallableFromTasklets(*apVM, object, "ForceLocationTo", true);
    }
    registration.restore();
}
}   // namespace ns_GameScript_BindBGSLocAliasToScript

// @f4 0x1413a99f0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings {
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
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeInfo() {}

    explicit TypeInfo(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        uData = 0;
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
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, Object** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, Object** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, Object** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual IObjectHandlePolicy* slot_33();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* result, Object** object, int flag);
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(TypeInfo* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocAliasBindings(Object** object, void* name, IObjectHandlePolicy* factory, IVirtualMachine* context);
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
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings(void* name, IVirtualMachine* arVM)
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
        if (!arVM->slot_1f(handle, key, 0, &pnewObj, false)) {
            if (arVM->slot_17(&info->field_10, &pnewObj)) {
                if (pnewObj != 0)
                    BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocAliasBindings(&pnewObj, name, arVM->slot_33(), arVM);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings

// @f4 0x1413a9c20  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocAliasBindings {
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
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocAliasBindings

// @f4 0x1413a9dd0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSLocAlias_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSLocAlias_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSLocAlias_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_ctor

// @f4 0x1413a9f80
namespace ns_BSScript_NativeFunction0_BGSLocAlias_BGSLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSLocAlias_BGSLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSLocAlias_BGSLocation_scalar_deleting_dtor

// @f4 0x1413a9fe0
namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSLocAlias_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_scalar_deleting_dtor

// @f4 0x1413aa040
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocAlias {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocAlias(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocAlias

// @f4 0x1413aa140  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_0

// @f4 0x1413aa220  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocAlias {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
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
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocAlias

// @f4 0x1413aa300  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings(void* apThis);

void* BSScript_TypeTraits_BGSLocation_CreateVarFromValue_BGSBGSLocAliasBindings(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings(apThis);
	return apThis;
}

// @f4 0x1413aa320  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xa2)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xa2u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xa2u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable

// @f4 0x1413aa3e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSLocAlias_BGSLocation_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSLocAlias_BGSLocation_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocAlias_BGSLocation_HasStub

// @f4 0x1413aa3f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSLocAlias_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_HasStub

// @f4 0x1413aa400  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_HasStub

// @f4 0x1413aa410  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSLocAlias_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSLocAlias_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413aa420  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSLocAlias_BGSLocation_MarshallAndDispatch {
class BGSLocAlias;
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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_BGSLocation(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocAlias, BGSLocation*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_BGSLocation(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSLocAlias, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSLocAlias_BGSLocation_MarshallAndDispatch

// @f4 0x1413aa480  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_MarshallAndDispatch {
class BGSLocAlias;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocAlias, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSLocAlias, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSLocAlias_void_MarshallAndDispatch

// @f4 0x1413aa4e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocAlias {
class BGSLocAlias;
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
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocAlias(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation*>::Callback callback, BGSLocation* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocAlias(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocAlias, void, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocAlias

// @f4 0x1413aa580  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSLocAlias_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0xa2, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocAlias_TypeMatches

// @f4 0x142ad6e00  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocAliasBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSLocAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocAliasBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSLocAliasBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocAliasBindings

// @f4 0x142ad6e30  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSLocAliasBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSLocAliasBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings

// @f4 0x142ad6e60  bsscript/bsscriptconstants.h:45
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSLocAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSLocAliasBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSLocAliasBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocAliasBindings);
}

// @f4 0x142ad6e90  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSLocAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSLocAliasBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings

// @f4 0x142ad6ec0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings

// @f4 0x142ad6ef0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSBGSLocAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSBGSLocAliasBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings

// @f4 0x142bf89e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSLocAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocAliasBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSLocAliasBindings); }

// @f4 0x142bf89f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSLocAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSLocAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocAliasBindings

// @f4 0x142bf8a00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSLocAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocAliasBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSLocAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocAliasBindings

// @f4 0x142bf8a10
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSLocAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSLocAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocAliasBindings

// @f4 0x142bf8a20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSLocAliasBindings); }

// @f4 0x142bf8a30
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSBGSLocAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSBGSLocAliasBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSLocAliasBindings
