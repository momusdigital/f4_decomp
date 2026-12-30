// Functions of game/script/bindings/BGSTESTopicInfoBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include "BSFixedString.h"

// @f4 0x14144f010  bsscript/bsscripttypetraitsobject.inl:44
struct _14144f010_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14144f010_TypePtr {
    _14144f010_TypeInfo* ptr;
    _14144f010_TypePtr() : ptr(0) {}
    ~_14144f010_TypePtr() {
        _14144f010_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _14144f010_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _14144f010_Variable {
    _14144f010_VarType type;
    uint64_t value;
};

struct _14144f010_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _14144f010_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _14144f010_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _14144f010_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_14144f010_VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(_14144f010_VarType* out, _14144f010_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_14144f010_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESQuest_BGSTESTopicInfoBindings(void** objPtr, void* obj, _14144f010_Policy* pol, _14144f010_VM* vm);
_14144f010_VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(_14144f010_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_14144f010_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_14144f010_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_14144f010() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _14144f010_ObjPtr {
    void* ptr;
    _14144f010_ObjPtr() : ptr(0) {}
    ~_14144f010_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_14144f010(), p, false);
        }
    }
};

static inline void InitType_14144f010(_14144f010_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_14144f010(_14144f010_Variable* v, const _14144f010_VarType& t) {
    _14144f010_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x50 and stores it in the output variable.
// src: reasoned name
_14144f010_Variable* BindScriptObject_14144f010(_14144f010_Variable* out, void* obj, _14144f010_VM* vm) {
    InitType_14144f010(&out->type);
    out->value = 0;
    if (obj) {
        _14144f010_VarType vt;
        {
            _14144f010_TypePtr tp;
            _14144f010_VarType tmp;
            _14144f010_VarType def;
            _14144f010_VarType* p;
            if (vm->ResolveType(0x50, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _14144f010_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x50, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESQuest_BGSTESTopicInfoBindings(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _14144f010_VarType tmp2;
            ResetVar_14144f010(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}

// @f4 0x14144f240  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESQuest_BGSTESTopicInfoBindings {
// BSScript_Internal_BindCObject_TESQuest_BGSTESTopicInfoBindings: binds a script object to the game object it stands for: looks up the type id of the object's script
// type, takes the object's handle from the handle policy, and binds when the handle is of that type or is the empty
// handle. Names after CommonLibF4 (BSScript.h: Object, ObjectTypeInfo, IObjectHandlePolicy, IVirtualMachine,
// ObjectBindPolicy; BSTSmartPointer.h); private stand-ins until include/ has them, unnamed slots by offset.

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;
    uint8_t unknown00c[0x4];
    BSFixedString name;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : _ptr(0)
    {
        if (other._ptr)
        {
            _ptr = other._ptr;
            _InterlockedIncrement(&_ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (_ptr && _InterlockedDecrement(&_ptr->refCount) == 0)
            delete _ptr;
    }

    T* operator->() const { return _ptr; }

    T* _ptr;
};

class Object
{
public:
    uint8_t unknown000[0x8];
    BSTSmartPointer<ObjectTypeInfo> type;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, size_t handle) const;
    virtual bool GetHandleType(size_t handle, uint32_t& type) const;
    virtual bool IsHandleLoaded(size_t handle) const;
    virtual bool IsHandleObjectAvailable(size_t handle) const;
    virtual bool ShouldAttemptToCleanHandle(size_t handle) const;
    virtual size_t EmptyHandle() const;
    virtual size_t GetHandleForObject(uint32_t type, const void* object) const;
};

class ObjectBindPolicy
{
public:
    void BSScript_ObjectBindPolicy_BindObject(const BSTSmartPointer<Object>& object, size_t handle);   // BindObject (src: CommonLibF4 id 709728)
};
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, uint32_t& typeID) const;
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void CreateStruct();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void BindNativeMethod();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void unknown128();
    virtual void unknown130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void unknown168();
    virtual void unknown170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual ObjectBindPolicy& GetObjectBindPolicy();
};

void BSScript_Internal_BindCObject_TESQuest_BGSTESTopicInfoBindings(const BSTSmartPointer<Object>& object, const void* akCObj, IObjectHandlePolicy& akHandlePolicy,
                   IVirtualMachine& arVM)
{
    uint32_t typeID = 0;
    BSTSmartPointer<ObjectTypeInfo> typeInfo(object->type);
    if (arVM.GetTypeIDForScriptObject(typeInfo->name, typeID))
    {
        size_t handle = akHandlePolicy.GetHandleForObject(0x50, akCObj);   // kQUST (CommonLibF4 TESForms.h)
        if (akHandlePolicy.HandleIsType(typeID, handle) || handle == akHandlePolicy.EmptyHandle())
            arVM.GetObjectBindPolicy().BSScript_ObjectBindPolicy_BindObject(object, handle);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESQuest_BGSTESTopicInfoBindings

// @f4 0x14144f550  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_TESQuest {
// The object the native function is bound to.
struct Self_14144f550;
// The object the native function returns.
struct Return_14144f550;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14144f550;
struct VirtualMachine_14144f550;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14144f550
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144f550
{
	~Variable_14144f550() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144f550& operator=(Variable_14144f550&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14144f550 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESTopicInfo_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_TESQuest_BGSTESTopicInfoBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_TESQuest(Variable_14144f550& arSelf,
	Return_14144f550* (*apStub)(IVirtualMachine_14144f550*, unsigned int, Self_14144f550*), VirtualMachine_14144f550* apVM,
	unsigned int auiStackID, Variable_14144f550& arRetValue)
{
	Self_14144f550* pSelf = reinterpret_cast<Self_14144f550*>(BSScript_TypeTraits_TESTopicInfo_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144f550 kResult;
		BSScript_Internal_CreateVarFromValue_TESQuest_BGSTESTopicInfoBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine_14144f550*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_TESQuest
