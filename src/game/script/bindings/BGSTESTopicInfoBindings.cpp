// Functions of game/script/bindings/BGSTESTopicInfoBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"

// @f4 0x14144ed40  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSTESTopicInfoBindings_lambda_bd2a90c3_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14144ed70  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSTESTopicInfoBindings_lambda_bd2a90c3_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14144eda0  game/script/bindings/BGSTESTopicInfoBindings.cpp:27
namespace ns_GameScript_mem_TopicInfo_GetOwningQuest {
namespace BSScript { class IVirtualMachine; }
class TESQuest;

class TESTopic : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    TESQuest* pOwnerQuest;   // 0x40
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;   // 0x20
};

namespace GameScript {

// src: STRING "GetOwningQuest" (native function of the script class TopicInfo)
TESQuest* mem_TopicInfo_GetOwningQuest(BSScript::IVirtualMachine*, unsigned int, TESTopicInfo* apSelf)
{
    return apSelf->pParentTopic ? apSelf->pParentTopic->pOwnerQuest : nullptr;
}

}
}   // namespace ns_GameScript_mem_TopicInfo_GetOwningQuest

// @f4 0x14144edc0  game/script/bindings/BGSTESTopicInfoBindings.cpp:41
// The "TopicInfo" form type name, kept as a plain data blob in the game.  src: string in the executable
extern "C" char str_TopicInfo[];

// The registry that receives a form type and its name.  src: reasoned name
class FormTypeRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void RegisterType(uint32_t uiType, const char* pcName);  // 0x38
};

// The object whose first member holds the registry.  src: reasoned name
struct FormTypeOwner
{
    FormTypeRegistry* m_pRegistry;  // 0x00
};

// Registers the TopicInfo form type (0x4F) with the registry.  src: reasoned name
void RegisterTopicInfoType(FormTypeOwner* pOwner)
{
    pOwner->m_pRegistry->RegisterType(0x4F, str_TopicInfo);
}

// @f4 0x14144eff0  game/script/bindings/BGSTESTopicInfoBindings.cpp:51
namespace ns_GameScript_BindTESTopicInfoToScript_mem_TopicInfo_HasBeenSaid_TopicInfo_HasBeenSaid {
namespace BSScript { class IVirtualMachine; }
class TESTopicInfo : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    unsigned int unk40;
    unsigned short usInfoFlags;   // 0x44
    bool QSaid() const { return (usInfoFlags & 0x4000) ? true : false; }
};

namespace GameScript {

// src: STRING "HasBeenSaid" (native function of the script class TopicInfo)
bool mem_TopicInfo_HasBeenSaid(BSScript::IVirtualMachine*, unsigned int, TESTopicInfo* apSelf)
{
    return apSelf->QSaid();
}

}
}   // namespace ns_GameScript_BindTESTopicInfoToScript_mem_TopicInfo_HasBeenSaid_TopicInfo_HasBeenSaid

// @f4 0x14144f310  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_ctor {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class TESTopicInfo;
class TESQuest;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<TESTopicInfo, TESQuest*>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0x50, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<TESTopicInfo, TESQuest*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_ctor

// @f4 0x14144f3f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_ctor {
struct TopicInfo;
struct NativeTopicPredicate;

typedef bool (*TopicPredicate)(TopicInfo*);

extern void* BSScript_NativeFunction0_TESTopicInfo_bool_vftable;
extern __declspec(thread) int32_t etMemContextS;

NativeTopicPredicate* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeTopicPredicate* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum PrimitiveKind { kBoolean = 5 };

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

struct NativeTopicPredicate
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
    TopicPredicate predicate;

    NativeTopicPredicate* BSScript_NativeFunction0_TESTopicInfo_bool_ctor(const char* name, const char* scriptClass, TopicPredicate callback);
};

NativeTopicPredicate* NativeTopicPredicate::BSScript_NativeFunction0_TESTopicInfo_bool_ctor(const char* asName, const char* asObjName,
                                                          TopicPredicate apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 0);
    predicate = apStub;
    dispatch = &BSScript_NativeFunction0_TESTopicInfo_bool_vftable;

    AllocationContextScope scope;
    scope.Enter();
    returnType = TypeInfo(TypeInfo::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_ctor

// @f4 0x14144f490
namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESTopicInfo_TESQuest_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_scalar_deleting_dtor

// @f4 0x14144f4f0
namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESTopicInfo_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_scalar_deleting_dtor

// @f4 0x14144f5f0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_bool {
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
Actor* BSScript_TypeTraits_TESTopicInfo_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESTopicInfo_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_bool

// @f4 0x14144f6b0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESTopicInfo_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4f)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x4fu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x4fu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESTopicInfo_ExtractFromVariable

// @f4 0x14144f770  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESTopicInfo_TESQuest_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_HasStub

// @f4 0x14144f780  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESTopicInfo_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_HasStub

// @f4 0x14144f790  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESTopicInfo_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESTopicInfo_IsValid()
{
    return vtable != 0;
}

// @f4 0x14144f7a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_MarshallAndDispatch {
class TESQuest;
class TESTopicInfo;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_TESQuest(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopicInfo, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_TESQuest(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESTopicInfo, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_TESQuest_MarshallAndDispatch

// @f4 0x14144f800  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_MarshallAndDispatch {
class TESTopicInfo;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopicInfo, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESTopicInfo_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESTopicInfo, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESTopicInfo_bool_MarshallAndDispatch

// @f4 0x14144f860  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESTopicInfo_TypeMatches {
// BSScript::TypeTraits<TESTopicInfo *>::TypeMatches  // src: PDB 1.10.155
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
};

bool BSScript_TypeTraits_TESTopicInfo_TypeMatches(Variable* akVar, void* arVM)
{
    bool result = false;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->VarType) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 79, handle))
                return true;
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESTopicInfo_TypeMatches

// @f4 0x142add200  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESTopicInfoBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESTopicInfoBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings

// @f4 0x142add230  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESTopicInfoBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESTopicInfoBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings

// @f4 0x142add260  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESTopicInfoBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESTopicInfoBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings

// @f4 0x142add290  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESTopicInfoBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESTopicInfoBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings

// @f4 0x142add2c0  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings);
}

// @f4 0x142bfb1a0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESTopicInfoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESTopicInfoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicInfoBindings

// @f4 0x142bfb1b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESTopicInfoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESTopicInfoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicInfoBindings

// @f4 0x142bfb1c0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESTopicInfoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESTopicInfoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicInfoBindings

// @f4 0x142bfb1d0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESTopicInfoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESTopicInfoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicInfoBindings

// @f4 0x142bfb1e0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicInfoBindings
