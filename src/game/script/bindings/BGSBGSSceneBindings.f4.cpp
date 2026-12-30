// Functions of game/script/bindings/BGSBGSSceneBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>

// @f4 0x1413b6270  bsscript/bsscripttypetraitsobject.inl:44
struct _1413b6270_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413b6270_TypePtr {
    _1413b6270_TypeInfo* ptr;
    _1413b6270_TypePtr() : ptr(0) {}
    ~_1413b6270_TypePtr() {
        _1413b6270_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413b6270_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413b6270_Variable {
    _1413b6270_VarType type;
    uint64_t value;
};

struct _1413b6270_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413b6270_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413b6270_TypeInfo** out);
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
    virtual _1413b6270_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_1413b6270_VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(_1413b6270_VarType* out, _1413b6270_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1413b6270_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESQuest_BGSBGSSceneBindings(void** objPtr, void* obj, _1413b6270_Policy* pol, _1413b6270_VM* vm);
_1413b6270_VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(_1413b6270_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1413b6270_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_1413b6270_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1413b6270() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1413b6270_ObjPtr {
    void* ptr;
    _1413b6270_ObjPtr() : ptr(0) {}
    ~_1413b6270_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1413b6270(), p, false);
        }
    }
};

static inline void InitType_1413b6270(_1413b6270_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1413b6270(_1413b6270_Variable* v, const _1413b6270_VarType& t) {
    _1413b6270_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x50 and stores it in the output variable.
// src: reasoned name
_1413b6270_Variable* BindScriptObject_1413b6270(_1413b6270_Variable* out, void* obj, _1413b6270_VM* vm) {
    InitType_1413b6270(&out->type);
    out->value = 0;
    if (obj) {
        _1413b6270_VarType vt;
        {
            _1413b6270_TypePtr tp;
            _1413b6270_VarType tmp;
            _1413b6270_VarType def;
            _1413b6270_VarType* p;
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
        _1413b6270_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x50, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESQuest_BGSBGSSceneBindings(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413b6270_VarType tmp2;
            ResetVar_1413b6270(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}

// @f4 0x1413b6ac0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_TESQuest {
// The object the native function is bound to.
struct Self_1413b6ac0;
// The object the native function returns.
struct Return_1413b6ac0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413b6ac0;
struct VirtualMachine_1413b6ac0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413b6ac0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413b6ac0
{
	~Variable_1413b6ac0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413b6ac0& operator=(Variable_1413b6ac0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413b6ac0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSScene_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSSceneBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_TESQuest(Variable_1413b6ac0& arSelf,
	Return_1413b6ac0* (*apStub)(IVirtualMachine_1413b6ac0*, unsigned int, Self_1413b6ac0*), VirtualMachine_1413b6ac0* apVM,
	unsigned int auiStackID, Variable_1413b6ac0& arRetValue)
{
	Self_1413b6ac0* pSelf = reinterpret_cast<Self_1413b6ac0*>(BSScript_TypeTraits_BGSScene_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413b6ac0 kResult;
		BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSSceneBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413b6ac0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_TESQuest

// @f4 0x1413b6de0  bsscript/bsscriptnativefunctionimpl.inl:83
class BGSScene;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSScene*> {
    static BGSScene* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, R (*apStub)(IVirtualMachine*, unsigned int, BaseT*, A1), A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            BaseT* self = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, *apVM);
            if (self) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, self, p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

// src: PC_PDB_2019 0x1413b6de0
template bool NativeFunction1<BGSScene, bool, unsigned int>::StubHandler<bool, unsigned int, false, NativeFunction1<BGSScene, bool, unsigned int>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BGSScene*, unsigned int), unsigned int, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
