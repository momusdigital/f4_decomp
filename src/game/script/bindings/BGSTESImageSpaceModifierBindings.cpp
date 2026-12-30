// Functions of game/script/bindings/BGSTESImageSpaceModifierBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstdint>
#include <intrin.h>
#include "BSFixedString.h"
#include "shared/BSScriptStackFrame.h"
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "types/ImageSpaceModifierInstanceForm.h"

// @f4 0x1413f1320  game/script/bindings/BGSTESImageSpaceModifierBindings.cpp:26
namespace ns_GameScript_mem_ImageSpaceModifier_Apply {
void ImageSpaceModifierInstanceForm_Trigger(void*, float, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ImageSpaceModifier_Apply(void* apVM, void* auiStackID, void* apSelf, float arg1)
{
    ImageSpaceModifierInstanceForm_Trigger(apSelf, arg1, 0);
}
}   // namespace ns_GameScript_mem_ImageSpaceModifier_Apply

// @f4 0x1413f1340  game/script/bindings/BGSTESImageSpaceModifierBindings.cpp:38
namespace ns_GameScript_mem_ImageSpaceModifier_ApplyCrossFade {
void ImageSpaceModifierInstanceForm_TriggerCrossFade(void* a_target, float a_value);

// A callback whose first two arguments are not used: passes the third and the float fourth on to ImageSpaceModifierInstanceForm_TriggerCrossFade.
void GameScript_mem_ImageSpaceModifier_ApplyCrossFade(void* apVM, void* auiStackID, void* apSelf, float arg1)
{
	ImageSpaceModifierInstanceForm_TriggerCrossFade(apSelf, arg1);
}
}   // namespace ns_GameScript_mem_ImageSpaceModifier_ApplyCrossFade

// @f4 0x1413f1360  game/script/bindings/BGSTESImageSpaceModifierBindings.cpp:51
namespace ns_GameScript_mem_ImageSpaceModifier_PopTo {
uint64_t ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(uint64_t);
uint64_t ImageSpaceModifierInstanceForm_Trigger(uint64_t, float, uint32_t);

uint64_t GameScript_mem_ImageSpaceModifier_PopTo(uint64_t apVM, uint64_t auiStackID, uint64_t apSelf, uint64_t arg1, float arg2)
{
    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(apSelf);
    return ImageSpaceModifierInstanceForm_Trigger(arg1, arg2, 0);
}
}   // namespace ns_GameScript_mem_ImageSpaceModifier_PopTo

// @f4 0x1413f1390  game/script/bindings/BGSTESImageSpaceModifierBindings.cpp:63
// Same code as 0x14088d7f0 (matched). Original name unknown.

void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(void*, void*, void*);

void GameScript_mem_ImageSpaceModifier_Remove(void* apArg1, void* apArg2, void* apArg3)
{
    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(apArg3, apArg2, apArg3);
}

// @f4 0x1413f13a0  game/script/bindings/BGSTESImageSpaceModifierBindings.cpp:73
namespace ns_GameScript_BindTESImageSpaceModifierTypeToScript {
struct Holder {
    Sink* sink;
};

// Reports entry 93 as "ImageSpaceModifier".  src: STRING "ImageSpaceModifier"
void GameScript_BindTESImageSpaceModifierTypeToScript(Holder* apVM)
{
    apVM->sink->Report(93, "ImageSpaceModifier");
}
}   // namespace ns_GameScript_BindTESImageSpaceModifierTypeToScript

// @f4 0x1413f13c0  game/script/bindings/BGSTESImageSpaceModifierBindings.cpp:80
namespace ns_GameScript_BindTESImageSpaceModifierToScript {
class TESImageSpaceModifier;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction1_TESImageSpaceModifier_void_float_vftable, BSScript_NativeFunction0_TESImageSpaceModifier_void_vftable, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
};
struct PapyrusVM {
  const VMDispatch *methods;
};

struct ParameterType {
  union TypeData {
    uintptr_t value;
    unsigned rawType;
  } data;

  ParameterType &operator=(const ParameterType &other) {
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
  const char *name;
  ParameterType type;
};

struct ParameterList {
  NativeParameter *entries;
  unsigned short parameterCount;
  unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

namespace BSScript {
struct StaticFunctionTag;
}
extern void GameScript_mem_ImageSpaceModifier_Apply(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                          float);
extern void GameScript_mem_ImageSpaceModifier_ApplyCrossFade(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                          float);
extern void GameScript_mem_ImageSpaceModifier_PopTo(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                          TESImageSpaceModifier *, float);
extern void GameScript_mem_ImageSpaceModifier_Remove(PapyrusVM *, unsigned, TESImageSpaceModifier *);
extern void GameScript_BindTESImageSpaceModifierToScript_st_ImageSpaceModifier_RemoveCrossFade_ImageSpaceModifie(PapyrusVM *, unsigned, BSScript::StaticFunctionTag *,
                          float);
typedef void (*PopCallback)(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                            TESImageSpaceModifier *, float);
extern NativeFunctionBase *BSScript_NativeFunction2_ctor_TESImageSpaceModifier(void *, const char *, const char *,
                                         PopCallback, PapyrusVM **) throw();
template <class T> struct ScriptType;
template <> struct ScriptType<void> {
  enum { id = 0 };
};
template <> struct ScriptType<float> {
  enum { id = 4 };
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
  const NativeDispatch *dispatch;
  unsigned references;
  const char *functionName;
  const char *objectName;
  const char *stateName;
  ParameterType result;
  ParameterList parameters;
  bool isStatic;
  unsigned char executionFlags[2];
  unsigned userFlags;
  const char *documentation;
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  static void operator delete(void *);
  NativeFunctionBase(const char *name, const char *object, bool isStatic,
                     unsigned arity) throw() {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, object, isStatic, arity);
  }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
  typedef Result (*Callback)(PapyrusVM *, unsigned, Base *);
  Callback callback;

public:
  NativeFunction0(const char *name, const char *object, Callback cb,
                  const NativeDispatch &table) throw()
      : NativeFunctionBase(name, object, false, 0) {
    dispatch = &table;
    callback = cb;
    MemoryContext context(ScriptTypes);
    result = ParameterType(ScriptType<Result>::id);
    context.restore();
  }
};
template <class Base, class Result, class Arg>
class NativeFunction1 : public NativeFunctionBase {
  typedef Result (*Callback)(PapyrusVM *, unsigned, Base *, Arg);
  Callback callback;

public:
  NativeFunction1(const char *name, const char *object, Callback cb,
                  const NativeDispatch &table, bool isStatic = false) throw()
      : NativeFunctionBase(name, object, isStatic, 1) {
    dispatch = &table;
    callback = cb;
    MemoryContext context(ScriptTypes);
    result = ParameterType(ScriptType<Result>::id);
    parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
    context.restore();
  }
};
} // namespace BSScript

struct PopToNative : NativeFunctionBase {
  PopCallback callback;
};

void GameScript_BindTESImageSpaceModifierToScript(PapyrusVM **apVM) {
  using namespace BSScript;
  const char *object = "ImageSpaceModifier";
  typedef NativeFunction1<TESImageSpaceModifier, void, float> Apply;
  typedef NativeFunction0<TESImageSpaceModifier, void> Remove;
  typedef NativeFunction1<StaticFunctionTag, void, float> StaticFade;
  MemoryContext registration(NativeRegistration);
  (*apVM)->methods->bindNativeMethod(
      *apVM, new Apply("Apply", object, GameScript_mem_ImageSpaceModifier_Apply, BSScript_NativeFunction1_TESImageSpaceModifier_void_float_vftable));
  (*apVM)->methods->bindNativeMethod(
      *apVM,
      new Apply("ApplyCrossFade", object, GameScript_mem_ImageSpaceModifier_ApplyCrossFade, BSScript_NativeFunction1_TESImageSpaceModifier_void_float_vftable));
  void *memory = NativeFunctionBase::operator new(sizeof(PopToNative));
  NativeFunctionBase *pop =
      memory ? BSScript_NativeFunction2_ctor_TESImageSpaceModifier(memory, "PopTo", object, GameScript_mem_ImageSpaceModifier_PopTo, apVM)
             : 0;
  (*apVM)->methods->bindNativeMethod(*apVM, pop);
  (*apVM)->methods->bindNativeMethod(
      *apVM, new Remove("Remove", object, GameScript_mem_ImageSpaceModifier_Remove, BSScript_NativeFunction0_TESImageSpaceModifier_void_vftable));
  (*apVM)->methods->bindNativeMethod(
      *apVM, new StaticFade("RemoveCrossFade", object, GameScript_BindTESImageSpaceModifierToScript_st_ImageSpaceModifier_RemoveCrossFade_ImageSpaceModifie,
                               BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_vftable, true));
  registration.restore();
}
}   // namespace ns_GameScript_BindTESImageSpaceModifierToScript

// @f4 0x1413f1760  game/script/bindings/BGSTESImageSpaceModifierBindings.cpp:86

void GameScript_BindTESImageSpaceModifierToScript_st_ImageSpaceModifier_RemoveCrossFade_ImageSpaceModifie(void*, void*, void*, float duration)
{
    ImageSpaceModifierInstanceForm::StopCrossFade(duration);
}

// @f4 0x1413f1770  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESImageSpaceModifier_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_TESImageSpaceModifier_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESImageSpaceModifier_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_ctor

// @f4 0x1413f17f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESImageSpaceModifier_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESImageSpaceModifier_void_float_vftable[];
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

NativeFunction* BSScript_NativeFunction1_TESImageSpaceModifier_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESImageSpaceModifier_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESImageSpaceModifier_void_float_ctor

// @f4 0x1413f19e0
namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESImageSpaceModifier_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_scalar_deleting_dtor

// @f4 0x1413f1a40
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESImageSpaceModifier {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESImageSpaceModifier(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESImageSpaceModifier

// @f4 0x1413f1aa0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESImageSpaceModifier {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESImageSpaceModifier(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESImageSpaceModifier

// @f4 0x1413f1b00  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESImageSpaceModifier {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_TESImageSpaceModifier: looks up the item for a context and hands it to a callback; then the script result is reset to a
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

Item* BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESImageSpaceModifier(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESImageSpaceModifier

// @f4 0x1413f1be0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESImageSpaceModifier {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESImageSpaceModifier: looks up the item for a context and hands it to a callback with one extra float; then the script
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

Item* BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESImageSpaceModifier(ItemSource* arSelf, ItemCallback apStub, float p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESImageSpaceModifier

// @f4 0x1413f1cc0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESImageSpaceModifier {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_TESImageSpaceModifier: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESImageSpaceModifier(ItemSource* arSelf, ItemCallback apStub, void* p1, float p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESImageSpaceModifier

// @f4 0x1413f1dc0  bsscript/bsscripttypetraitsobject.inl:318
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5d)
void* UnpackScriptForm(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x5du, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x5du, handle);
            }
        }
    }
    return result;
}

// @f4 0x1413f1e80  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESImageSpaceModifier_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESImageSpaceModifier_GetFromStackFrame

// @f4 0x1413f1ec0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESImageSpaceModifier_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESImageSpaceModifier_void_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_HasStub

// @f4 0x1413f1ed0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESImageSpaceModifier_void_float_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction1_TESImageSpaceModifier_void_float_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction1_TESImageSpaceModifier_void_float_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESImageSpaceModifier_void_float_HasStub

// @f4 0x1413f1ee0  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESImageSpaceModifier(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413f1ef0  bsscript/bsscripttypetraits.h:94
namespace ns_BSScript_SelfTraits_TESImageSpaceModifier_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_TESImageSpaceModifier_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESImageSpaceModifier_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_TESImageSpaceModifier_IsValid

// @f4 0x1413f1f00  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_MarshallAndDispatch {
class TESImageSpaceModifier;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESImageSpaceModifier(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESImageSpaceModifier, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESImageSpaceModifier(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESImageSpaceModifier, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESImageSpaceModifier_void_MarshallAndDispatch

// @f4 0x1413f1f60  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESImageSpaceModifier {
class TESImageSpaceModifier;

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

bool BSScript_NativeFunction1_StubHandler_CallStub_TESImageSpaceModifier(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESImageSpaceModifier(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESImageSpaceModifier, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESImageSpaceModifier

// @f4 0x1413f2000  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESImageSpaceModifier {
class TESImageSpaceModifier;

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
TESImageSpaceModifier* BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESImageSpaceModifier(BSScript::Variable& baseValue, void* callback, TESImageSpaceModifier* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESImageSpaceModifier, void, TESImageSpaceModifier*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESImageSpaceModifier* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESImageSpaceModifier_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    float arg2 = 1 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESImageSpaceModifier(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESImageSpaceModifier

// @f4 0x1413f20f0  bsscript/bsscripttypetraitsobject.inl:287
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESImageSpaceModifier_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 93, &p)) {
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

// @f4 0x1413f2170  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESImageSpaceModifier_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x5d, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESImageSpaceModifier_TypeMatches

// @f4 0x142adac00  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESImageSpaceModifierBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESImageSpaceModifierBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings

// @f4 0x142adac30  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESImageSpaceModifierBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESImageSpaceModifierBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESImageSpaceModifierBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESImageSpaceModifierBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESImageSpaceModifierBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESImageSpaceModifierBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESImageSpaceModifierBindings

// @f4 0x142adac60  bsscript/bsscriptconstants.h:45
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESImageSpaceModifierBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESImageSpaceModifierBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESImageSpaceModifierBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESImageSpaceModifierBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESImageSpaceModifierBindings);
}

// @f4 0x142adac90  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESImageSpaceModifierBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESImageSpaceModifierBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings

// @f4 0x142adacc0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings

// @f4 0x142bfa180
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESImageSpaceModifierBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESImageSpaceModifierBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESImageSpaceModifierBindings

// @f4 0x142bfa190
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESImageSpaceModifierBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESImageSpaceModifierBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESImageSpaceModifierBindings); }

// @f4 0x142bfa1a0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESImageSpaceModifierBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESImageSpaceModifierBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESImageSpaceModifierBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESImageSpaceModifierBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESImageSpaceModifierBindings

// @f4 0x142bfa1b0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESImageSpaceModifierBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESImageSpaceModifierBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESImageSpaceModifierBindings

// @f4 0x142bfa1c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESImageSpaceModifierBindings
