// src/f4staging/f4blk_141440000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>

// @f4 0x14144f010
namespace f4m_14144f010 {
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
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_14144f010_VarType* FUN_1426fcb40(_14144f010_VarType* out, _14144f010_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_14144f010_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_14144f240(void** objPtr, void* obj, _14144f010_Policy* pol, _14144f010_VM* vm);
_14144f010_VarType* FUN_1426fcb80(_14144f010_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_14144f010_Variable* v);
void FUN_1426ef120(_14144f010_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_14144f010() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _14144f010_ObjPtr {
    void* ptr;
    _14144f010_ObjPtr() : ptr(0) {}
    ~_14144f010_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_14144f010(), p, false);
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
    FUN_1426f0960(&old);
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
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _14144f010_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x50, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_14144f240(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _14144f010_VarType tmp2;
            ResetVar_14144f010(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_14144f010

// @f4 0x14144f240
namespace f4m_14144f240 {
// FUN_14144f240: binds a script object to the game object it stands for: looks up the type id of the object's script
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
    void FUN_1426e3bc0(const BSTSmartPointer<Object>& object, size_t handle);   // BindObject (src: CommonLibF4 id 709728)
};
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, uint32_t& typeID) const;
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual ObjectBindPolicy& GetObjectBindPolicy();
};

void FUN_14144f240(const BSTSmartPointer<Object>& object, const void* source, IObjectHandlePolicy& policy,
                   IVirtualMachine& vm)
{
    uint32_t typeID = 0;
    BSTSmartPointer<ObjectTypeInfo> typeInfo(object->type);
    if (vm.GetTypeIDForScriptObject(typeInfo->name, typeID))
    {
        size_t handle = policy.GetHandleForObject(0x50, source);   // kQUST (CommonLibF4 TESForms.h)
        if (policy.HandleIsType(typeID, handle) || handle == policy.EmptyHandle())
            vm.GetObjectBindPolicy().FUN_1426e3bc0(object, handle);
    }
}
}   // namespace f4m_14144f240

// @f4 0x14144f550
namespace f4m_14144f550 {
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
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_14144f550
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144f550
{
	~Variable_14144f550() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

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
Actor* FUN_14144f6b0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_14144f010(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_14144f550(Variable_14144f550& arSelf,
	Return_14144f550* (*apStub)(IVirtualMachine_14144f550*, unsigned int, Self_14144f550*), VirtualMachine_14144f550* apVM,
	unsigned int auiStackID, Variable_14144f550& arRetValue)
{
	Self_14144f550* pSelf = reinterpret_cast<Self_14144f550*>(FUN_14144f6b0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144f550 kResult;
		FUN_14144f010(&kResult, apStub(reinterpret_cast<IVirtualMachine_14144f550*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14144f550
