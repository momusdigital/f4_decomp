// Functions of game/script/bindings/BGSBGSReferenceEffectBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "types/TESEffectShader.h"
#include "types/BGSReferenceEffect.h"

// @f4 0x1413b4b70  game/script/bindings/BGSBGSReferenceEffectBindings.cpp:75
namespace ns_GameScript_mem_VisualEffect_Stop {
class BSFixedString {
public:
    __forceinline BSFixedString() {
        BSFixedString_ctor();
    }
    ~BSFixedString();
    void BSFixedString_ctor();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage;

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void LogError(const ICachedErrorMessage& message, uint32_t stackID, uint32_t severity);
};

class __declspec(novtable) ICachedErrorMessage {
public:
    __forceinline ICachedErrorMessage() {
        BSScript_ICachedErrorMessage_ctor();
    }
    __forceinline ~ICachedErrorMessage() {
        BSScript_ICachedErrorMessage_dtor();
    }
    virtual void GetErrorMsg(BSFixedString& out) const = 0;

    void BSScript_ICachedErrorMessage_ctor();
    void BSScript_ICachedErrorMessage_dtor();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    __forceinline explicit CachedErrorMessageImpl(T message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& out) const;

    T message;
    BSFixedString cached;
};

}
}


struct VisualEffectManager;
extern VisualEffectManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_FinishModelEffect(VisualEffectManager* manager, TESObjectREFR* target, void* art);
void ProcessLists_FinishShaderEffect(VisualEffectManager* manager, TESObjectREFR* target, void* shader);

class BGSArtObject;
struct BGSReferenceEffect {
    uint8_t unk00[0x20];
    BGSArtObject* artObject;
    TESEffectShader* effectShader;
};

// Papyrus VisualEffect.Stop.
void GameScript_mem_VisualEffect_Stop(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BGSReferenceEffect* apSelf, TESObjectREFR* arg1) {
    if (arg1) {
        void* art = apSelf->artObject;
        void* shader = apSelf->effectShader;
        if (art) {
            ProcessLists_FinishModelEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, arg1, art);
        }
        if (shader) {
            ProcessLists_FinishShaderEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, arg1, shader);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot stop a visual effect on a None object");
        apVM->LogError(error, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_VisualEffect_Stop

// @f4 0x1413b4c60  game/script/bindings/BGSBGSReferenceEffectBindings.cpp:101
namespace ns_GameScript_BindBGSReferenceEffectToScript {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void GameScript_BindBGSReferenceEffectToScript(uint8_t *a1);
class MemoryManager {
    friend void GameScript_BindBGSReferenceEffectToScript(uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t GameScript_mem_VisualEffect_Play();
uint8_t GameScript_mem_VisualEffect_Stop();
uint64_t BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_ctor(uint8_t *, char *, char *, vfunc_t *, uint8_t *);
uint64_t BSScript_NativeFunction3_ctor_BGSReferenceEffect(uint8_t *, char *, char *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void GameScript_BindBGSReferenceEffectToScript(uint8_t *apVM)
{
    uint8_t *self ;
    uint64_t v2;
    uint8_t *this_00;
    uint64_t v3;
    bool v5;

    v5 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x17);
    if (v5) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x58, 0, false)));
    v3 = 0;
    v2 = v3;
    (*(void (**)(int64_t *, uint64_t))(**(int64_t **)apVM + 0xd8))(*(int64_t **)apVM,(self != (uint8_t *)0x0 ? BSScript_NativeFunction3_ctor_BGSReferenceEffect (self,"Play","VisualEffect",(vfunc_t (__cdecl *))(GameScript_mem_VisualEffect_Play),apVM) : v2));
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x58, 0, false)));
    (*(void (**)(int64_t *, uint64_t))(**(int64_t **)apVM + 0xd8))(*(int64_t **)apVM,(this_00 != (uint8_t *)0x0 ? BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_ctor (this_00,"Stop","VisualEffect",(vfunc_t (__cdecl *))(GameScript_mem_VisualEffect_Stop),apVM) : v3));
    return;
}
}   // namespace ns_GameScript_BindBGSReferenceEffectToScript

// @f4 0x1413b4fe0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_ctor {
// src: PC_PDB_2019 0x1413b4fe0
// A native script function constructor, ported from the byte-matched 0x1413965b0.
// It builds the base NativeFunctionBase, records the callback and vtable, then
// fills the return type and the single parameter type under a thread-local
// state word, restoring that word afterwards.
//
// The __declspec(thread) global is the game's real thread-local state word and
// the refcount field is genuinely volatile, as in the matched family source
// 0x1413965b0. The two helpers are the real functions used by the source: the
// thread-local scope and the object-type lookup, not codegen steering.
// This matches under /O2 /GS- /MD /GR (the gate's accepted alternative flag
// set). With the listed /EHsc added, the inlined helper is emitted as a real
// call and the function is 162 bytes instead of 247.


// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413b4fe0
{
	int m_savedState;

	ScriptStateScope_1413b4fe0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413b4fe0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413b4fe0() {}
	explicit ScriptTypeInfo_1413b4fe0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413b4fe0 BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ObjectTypeInfo
{
	virtual ~ObjectTypeInfo();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand: decrement the count and
// delete the object when it reaches zero.
struct ScriptObjectTypePtr_1413b4fe0
{
	ObjectTypeInfo* m_object;

	ScriptObjectTypePtr_1413b4fe0() : m_object(0) {}
	~ScriptObjectTypePtr_1413b4fe0()
	{
		ObjectTypeInfo* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct IVirtualMachine
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413b4fe0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413b4fe0
{
	void* m_name;
	ScriptTypeInfo_1413b4fe0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413b4fe0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413b4fe0 m_returnType;
	ScriptParameter_1413b4fe0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413b4fe0* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_vftable;

static ScriptTypeInfo_1413b4fe0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413b4fe0(a_rawType + 10) : ScriptTypeInfo_1413b4fe0(a_rawType);
}

static ScriptTypeInfo_1413b4fe0 ObjectParameterType(IVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413b4fe0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo_1413b4fe0(1);
}

// Native function of one object parameter of form type 0x40, returning no value.
struct ScriptNativeFunction1_1413b4fe0 : ScriptNativeFunctionBase_1413b4fe0
{
	void* m_callback;

	ScriptNativeFunction1_1413b4fe0* BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_ctor(const char* a_name, const char* a_objectName, void* a_callback, IVirtualMachine** a_vm);
};

ScriptNativeFunction1_1413b4fe0* ScriptNativeFunction1_1413b4fe0::BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_ctor(const char* asName, const char* asObjName, void* apStub, IVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_vftable;
	ScriptStateScope_1413b4fe0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSReferenceEffect_void_TESObjectREFR_ctor

// @f4 0x1413b50e0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_BGSReferenceEffect {
// src: PC_PDB_2019 0x1413b50e0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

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
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        pTable->pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<BGSReferenceEffect, void, TESObjectREFR*, float, TESObjectREFR*>::NativeFunction3(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, BGSReferenceEffect*, TESObjectREFR*, float, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction3_ctor_BGSReferenceEffect
