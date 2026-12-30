// Functions of game/script/bindings/BGSBGSRefCollectionAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "types/BGSRefCollectionAlias.h"

// @f4 0x1413b2ef0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSBGSRefCollectionAliasBindings_lambda_dd5f5dcd_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1413b2f20  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSBGSRefCollectionAliasBindings_lambda_dd5f5dcd_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1413b2f50  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:29
namespace ns_GameScript_mem_RefCollectionAlias_AddRef {
struct Quest;
// A reference alias: its quest at +0x10.
struct BGSRefCollectionAlias {
    char pad00[0x10];
    Quest* pOwningQuest;  // 10
};

// Add `reference` to the alias in its quest.
void TESQuest_AddRefToCollectionAlias(Quest* quest, BGSRefCollectionAlias* alias, void* reference);
// Report a script error (object, message, VM, stack, severity).
void GameScript_LogAliasError(BGSRefCollectionAlias* alias, const char* message, void* vm, uint32_t stackId, uint32_t severity);

// src: string "Cannot add a None reference to the alias" - Papyrus native: add `reference` to the alias.
void GameScript_mem_RefCollectionAlias_AddRef(void* apVM, uint32_t auiStackID, BGSRefCollectionAlias* apSelf, void* arg1)
{
    if (arg1 != NULL)
    {
        if (apSelf->pOwningQuest != NULL)
        {
            TESQuest_AddRefToCollectionAlias(apSelf->pOwningQuest, apSelf, arg1);
        }
    }
    else
    {
        GameScript_LogAliasError(apSelf, "Cannot add a None reference to the alias", apVM, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_RefCollectionAlias_AddRef

// @f4 0x1413b2fa0  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:47
namespace ns_GameScript_mem_RefCollectionAlias_Find {
class TESQuest;

uint32_t TESQuest_FindRefInCollectionAlias(void* target, BGSRefCollectionAlias* source, void* key);
int GameScript_mem_RefCollectionAlias_Find(void* apVM, void* auiStackID, BGSRefCollectionAlias* apSelf, void* arg1)
{
    int result = -1;
    if (arg1 && apSelf->pOwningQuest) {
        uint32_t index = TESQuest_FindRefInCollectionAlias(apSelf->pOwningQuest, apSelf, arg1);
        result = index == 0xFFFFFFFF ? -1 : index;
    }
    return result;
}
}   // namespace ns_GameScript_mem_RefCollectionAlias_Find

// @f4 0x1413b2fe0  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:72
namespace ns_GameScript_mem_RefCollectionAlias_GetAt {
// Papyrus native: returns the element at the given index of the alias's reference collection, or null when the
// index is outside the collection and reports the error to the script VM.
struct VirtualMachine;

struct NiRefObject {
    virtual void Destroy();
    virtual void Release();
    long m_uiRefCount;
};

struct ObjectRef {
    uint8_t unk_0000[0x20];
    NiRefObject refBase;
};

class TESQuest;

uint32_t TESQuest_GetRefCollectionCount(void* collection, BGSRefCollectionAlias* alias);
void TESQuest_GetAtRefCollection(void* collection, BGSRefCollectionAlias* alias, int32_t index, ObjectRef** result);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void GameScript_LogAliasError(BGSRefCollectionAlias* alias, const char* message, VirtualMachine* vm, uint32_t stackId, int32_t severity);

ObjectRef* GameScript_mem_RefCollectionAlias_GetAt(VirtualMachine* apVM, uint32_t auiStackID, BGSRefCollectionAlias* alias, int32_t arg1)
{
    ObjectRef* result = 0;
    void* collection = alias->pOwningQuest;
    if (collection != 0) {
        uint32_t count = TESQuest_GetRefCollectionCount(collection, alias);
        if ((uint32_t)arg1 < count) {
            ObjectRef* object = 0;
            TESQuest_GetAtRefCollection(collection, alias, arg1, &object);
            ObjectRef* found = object;
            if (found != 0) {
                NiRefObject* base = &found->refBase;
                long remaining = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
                if ((remaining & 0x3ff) == 0) {
                    base->Release();
                }
                result = found;
            }
        }
        else {
            char ptemp[0x104];
            FormatTextBuffer(ptemp, sizeof(ptemp), "Index %u for GetAt is outside max range (%u)", arg1, count);
            GameScript_LogAliasError(alias, ptemp, apVM, auiStackID, 2);
        }
    }
    return result;
}
}   // namespace ns_GameScript_mem_RefCollectionAlias_GetAt

// @f4 0x1413b30d0  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:107
namespace ns_GameScript_mem_RefCollectionAlias_GetCount {
namespace BSScript {
class IVirtualMachine;
}

class BGSRefCollectionAlias;
class TESQuest
{
public:
    unsigned int GetRefCollectionCount(const BGSRefCollectionAlias& arAlias);   // the number of references in the collection
};
class BGSRefCollectionAlias
{
public:
    uint64_t unk00, unk08;
    TESQuest* pOwningQuest;   // 0x10
};

namespace GameScript {

// src: STRING "GetCount" (native function of the script class RefCollectionAlias)
unsigned int GetCount(BSScript::IVirtualMachine*, unsigned int, BGSRefCollectionAlias* apSelf)
{
    return apSelf->pOwningQuest ? apSelf->pOwningQuest->GetRefCollectionCount(*apSelf) : 0;
}

}
}   // namespace ns_GameScript_mem_RefCollectionAlias_GetCount

// @f4 0x1413b30f0  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:125
namespace ns_GameScript_mem_RefCollectionAlias_RemoveAll {
// The alias clear.  src: traced callee
extern "C" void TESQuest_ClearRefCollectionAlias(void* p, void* alias, void* owner);

// The error reporter.  src: traced callee
extern "C" void GameScript_LogAliasError(void* alias, const char* message, void* owner, uint32_t code, int severity);

// The alias object.  src: reasoned name
struct Alias {
    uint8_t m_pad000[0x10];
    void* m_pField10;     // +0x10
    uint8_t m_pad018[4];
    uint32_t m_uField1c;  // +0x1c
};

// The loaded alias target; the struct wrapper pins the register colouring.
// src: reasoned name
struct AliasTarget {
    void* m_pTarget;
};

// Clears the alias, or reports that it is not optional.  src: reasoned name
void GameScript_mem_RefCollectionAlias_RemoveAll(void* apVM, uint32_t auiStackID, Alias* apSelf)
{
    AliasTarget target;
    target.m_pTarget = apSelf->m_pField10;

    if (!target.m_pTarget)
        return;

    bool optional = ((apSelf->m_uField1c >> 1) & 1) != 0;

    if (optional)
    {
        TESQuest_ClearRefCollectionAlias(target.m_pTarget, apSelf, apVM);
        return;
    }

    GameScript_LogAliasError(apSelf, "Cannot clear a non-optional alias", apVM, auiStackID, 2);
}
}   // namespace ns_GameScript_mem_RefCollectionAlias_RemoveAll

// @f4 0x1413b3140  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:142
namespace ns_GameScript_mem_RefCollectionAlias_RemoveRef {
void GameScript_LogAliasError(char*, const char*, char*, uint32_t, uint32_t);
void TESQuest_RemoveRefFromCollectionAlias(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_RefCollectionAlias_RemoveRef(char* apVM, uint32_t auiStackID, char* apSelf, char* arg1)
{
    if (arg1 != 0) {
        char* value2 = *reinterpret_cast<char**>((apSelf + 0x10));
        if (value2 != 0) {
            TESQuest_RemoveRefFromCollectionAlias(value2, apSelf, arg1);
        }
        return;
    }
    GameScript_LogAliasError(apSelf, "Cannot remove a None reference from the alias", apVM, auiStackID, 0x2);
}
}   // namespace ns_GameScript_mem_RefCollectionAlias_RemoveRef

// @f4 0x1413b3190  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:157
// src: STRING "RefCollectionAlias" (the script object type name it passes); reasoned name. It forwards the type id 0xA5 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSRefCollectionAliasTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA5, "RefCollectionAlias");
}

// @f4 0x1413b31b0  game/script/bindings/BGSBGSRefCollectionAliasBindings.cpp:164
namespace ns_GameScript_BindBGSRefCollectionAliasToScript {
class BGSRefCollectionAlias;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_vftable, BSScript_NativeFunction0_BGSRefCollectionAlias_void_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
  void (*nextMethod)();
  void (*setCallableFromTasklets)(PapyrusVM *, const char *, const char *,
                                  bool);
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

class TESObjectREFR;
typedef void (*RefCommand)(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                           TESObjectREFR *);
typedef int (*FindRef)(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                       TESObjectREFR *);
typedef TESObjectREFR *(*GetAt)(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                                unsigned);
extern void GameScript_mem_RefCollectionAlias_AddRef(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                          TESObjectREFR *);
extern int GameScript_mem_RefCollectionAlias_Find(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                         TESObjectREFR *);
extern TESObjectREFR *GameScript_mem_RefCollectionAlias_GetAt(PapyrusVM *, unsigned,
                                    BGSRefCollectionAlias *, unsigned);
extern unsigned GameScript_mem_RefCollectionAlias_GetCount(PapyrusVM *, unsigned, BGSRefCollectionAlias *);
extern void GameScript_mem_RefCollectionAlias_RemoveAll(PapyrusVM *, unsigned, BGSRefCollectionAlias *);
extern void GameScript_mem_RefCollectionAlias_RemoveRef(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                          TESObjectREFR *);
extern NativeFunctionBase *BSScript_NativeFunction1_BGSRefCollectionAlias_void_TESObjectREFR_ctor(void *, const char *, const char *,
                                         RefCommand, PapyrusVM **) throw();
extern NativeFunctionBase *BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_ctor(void *, const char *, const char *,
                                         FindRef, PapyrusVM **) throw();
extern NativeFunctionBase *BSScript_NativeFunction1_ctor_BGSRefCollectionAlias(void *, const char *, const char *,
                                         GetAt, PapyrusVM **) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> {
  enum { id = 0 };
};
template <> struct ScriptType<unsigned> {
  enum { id = 3 };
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
} // namespace BSScript

void GameScript_BindBGSRefCollectionAliasToScript(PapyrusVM **apVM) {
  using namespace BSScript;
  const char *object = "RefCollectionAlias";
  MemoryContext registration(NativeRegistration);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory ? BSScript_NativeFunction1_BGSRefCollectionAlias_void_TESObjectREFR_ctor(memory, "AddRef", object, GameScript_mem_RefCollectionAlias_AddRef, apVM)
               : 0;
    (*apVM)->methods->bindNativeMethod(*apVM, function);
  }
  (*apVM)->methods->setCallableFromTasklets(*apVM, object, "AddRef",
                                               true);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory ? BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_ctor(memory, "Find", object, GameScript_mem_RefCollectionAlias_Find, apVM)
               : 0;
    (*apVM)->methods->bindNativeMethod(*apVM, function);
  }
  (*apVM)->methods->setCallableFromTasklets(*apVM, object, "Find", true);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory ? BSScript_NativeFunction1_ctor_BGSRefCollectionAlias(memory, "GetAt", object, GameScript_mem_RefCollectionAlias_GetAt, apVM)
               : 0;
    (*apVM)->methods->bindNativeMethod(*apVM, function);
  }
  (*apVM)->methods->setCallableFromTasklets(*apVM, object, "GetAt", true);
  (*apVM)->methods->bindNativeMethod(
      *apVM, new NativeFunction0<BGSRefCollectionAlias, unsigned>(
                    "GetCount", object, GameScript_mem_RefCollectionAlias_GetCount, BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_vftable));
  (*apVM)->methods->setCallableFromTasklets(*apVM, object, "GetCount",
                                               true);
  (*apVM)->methods->bindNativeMethod(
      *apVM, new NativeFunction0<BGSRefCollectionAlias, void>(
                    "RemoveAll", object, GameScript_mem_RefCollectionAlias_RemoveAll, BSScript_NativeFunction0_BGSRefCollectionAlias_void_vftable));
  (*apVM)->methods->setCallableFromTasklets(*apVM, object, "RemoveAll",
                                               true);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory
            ? BSScript_NativeFunction1_BGSRefCollectionAlias_void_TESObjectREFR_ctor(memory, "RemoveRef", object, GameScript_mem_RefCollectionAlias_RemoveRef, apVM)
            : 0;
    (*apVM)->methods->bindNativeMethod(*apVM, function);
  }
  (*apVM)->methods->setCallableFromTasklets(*apVM, object, "RemoveRef",
                                               true);
  registration.restore();
}
}   // namespace ns_GameScript_BindBGSRefCollectionAliasToScript

// @f4 0x1413b35b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSRefCollectionAliasBindings_lambda_f6018210_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSRefCollectionAliasBindings_lambda_f6018210_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSRefCollectionAliasBindings_lambda_f6018210_operator_call

// @f4 0x1413b3630  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSRefCollectionAliasBindings_lambda_fafcb5b3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSRefCollectionAliasBindings_lambda_fafcb5b3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSRefCollectionAliasBindings_lambda_fafcb5b3_operator_call

// @f4 0x1413b36c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSRefCollectionAliasBindings_lambda_ea3613e3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSRefCollectionAliasBindings_lambda_ea3613e3_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSRefCollectionAliasBindings_lambda_ea3613e3_operator_call

// @f4 0x1413b3710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSRefCollectionAliasBindings_lambda_ea3613e3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSRefCollectionAliasBindings_lambda_ea3613e3_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSRefCollectionAliasBindings_lambda_ea3613e3_helper_func_cdecl

// @f4 0x1413b3790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSRefCollectionAliasBindings_lambda_9fd3b649_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSRefCollectionAliasBindings_lambda_9fd3b649_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSRefCollectionAliasBindings_lambda_9fd3b649_operator_call

// @f4 0x1413b37b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSRefCollectionAliasBindings_lambda_9fd3b649_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSBGSRefCollectionAliasBindings_lambda_9fd3b649_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSBGSRefCollectionAliasBindings_lambda_9fd3b649_helper_func_cdecl

// @f4 0x1413b3a10  bsscript/bsscripttypetraitsobject.inl:21
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSBGSRefCollectionAliasBindings(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}

// @f4 0x1413b3ae0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_ctor

// @f4 0x1413b3b60  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSRefCollectionAlias_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSRefCollectionAlias_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSRefCollectionAlias_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_ctor

// @f4 0x1413b3f40
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSRefCollectionAlias {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_BGSRefCollectionAlias(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSRefCollectionAlias

// @f4 0x1413b3fa0
namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSRefCollectionAlias_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_scalar_deleting_dtor

// @f4 0x1413b4000
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefCollectionAlias_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefCollectionAlias_int(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefCollectionAlias_int

// @f4 0x1413b4060
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBind {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBind(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBind

// @f4 0x1413b40c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBind_2(void* apArg1, int apArg2)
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

// @f4 0x1413b4340  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSRefCollectionAlias_0_BGSBGSRefCollectionAliasBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSRefCollectionAlias_0_BGSBGSRefCollectionAliasBindings_2

// @f4 0x1413b4420  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_TESObjectREFR_0_BGSBGSRefCollectionAliasBi_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_TESObjectREFR_0_BGSBGSRefCollectionAliasBi_2

// @f4 0x1413b4500  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xa5u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xa5u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSRefCollectionAlias_ExtractFromVariable

// @f4 0x1413b45c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_unsigned_int_HasStub

// @f4 0x1413b45d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSRefCollectionAlias_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_HasStub

// @f4 0x1413b45e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSRefCollectionAlias_int_TESObjectREFR_HasStub

// @f4 0x1413b45f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSRefCollectionAlias_TESObjectREFR_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSRefCollectionAlias_TESObjectREFR_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSRefCollectionAlias_TESObjectREFR_uint

// @f4 0x1413b4600  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSRefCollectionAlias {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSRefCollectionAlias(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSRefCollectionAlias

// @f4 0x1413b4610  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSRefCollectionAlias_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSRefCollectionAlias_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413b4620  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSRefCollectionAlias {
class BGSRefCollectionAlias;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSRefCollectionAlias_0_BGSBGSRefCollectionAliasBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSRefCollectionAlias, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSRefCollectionAlias_0_BGSBGSRefCollectionAliasBindings(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSRefCollectionAlias, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSRefCollectionAlias

// @f4 0x1413b4680  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_MarshallAndDispatch {
class BGSRefCollectionAlias;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSRefCollectionAlias_0_BGSBGSRefCollectionAliasBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSRefCollectionAlias, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSRefCollectionAlias_0_BGSBGSRefCollectionAliasBindings_2(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSRefCollectionAlias, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSRefCollectionAlias_void_MarshallAndDispatch

// @f4 0x1413b46e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefCollectionAlias_int {
class BGSRefCollectionAlias;
class TESObjectREFR;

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
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_int(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_int(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefCollectionAlias_int

// @f4 0x1413b4780  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBindi {
// BSScript::Variable: the raw type word comes first, the integer payload at 0x8.
struct Variable
{
    uint32_t VarType;  // 0x00
    uint32_t uiFlags;  // 0x04
    int uiValue;       // 0x08
};

// BSScript::StackFrame: the owning stack comes first, the argument count at 0x38.
struct StackFrame
{
    __int64 rkParent;       // 0x00
    uint8_t ucUnk08[0x30];  // 0x08
    uint32_t uiSize;        // 0x38
};

// BSScript::NativeFunction1<...>: the stub callable sits at offset 0x50.
struct NativeFunction
{
    uint8_t ucUnk00[0x50];  // 0x00
    const void* pStub;      // 0x50
};

int BSScript_TypeInfo_GetRawType(const void* apVarType);                              // BSScript::TypeInfo::GetRawType
unsigned int BSScript_Stack_GetPageForFrame(__int64 aParent, const void* arStackFrame);  // BSScript::Stack::GetPageForFrame
Variable* BSScript_Stack_GetStackFrameVariable(__int64 aParent, const void* arStackFrame, unsigned int auiIndex, unsigned int auiPageHint);  // BSScript::Stack::GetStackFrameVariable
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_TESObjectREFR_0_BGSBGSRefCollectionAliasBi(Variable* arSelf, const void* apStub, int aiValue, __int64 arVM, unsigned int auiStackID, Variable* arRetVal);  // StubHandler::CallStub

// BSScript::NativeFunction1<BGSRefCollectionAlias,TESObjectREFR *,unsigned int>::MarshallAndDispatch  // src: PDB 1.10.155
bool BSScript_NativeFunction1_MarshallAndDispatch_BGSRefCollectionAlias(NativeFunction* pThis, Variable* arSelf, __int64 arVM, unsigned int auiStackID, Variable* arRetVal, const StackFrame* arStackFrame)
{
    unsigned int uiPage = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    Variable* pArg;
    int uiValue;
    if (arStackFrame->uiSize > 0
        && (pArg = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, uiPage),
            BSScript_TypeInfo_GetRawType(&pArg->VarType) == 3))
    {
        uiValue = pArg->uiValue;
        uiValue = uiValue < 0 ? 0 : uiValue;
    }
    else
        uiValue = 0;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_TESObjectREFR_0_BGSBGSRefCollectionAliasBi(arSelf, pThis->pStub, uiValue, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBindi

// @f4 0x1413b4830  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBindi_2 {
class BGSRefCollectionAlias;
class TESObjectREFR;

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
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_TESObjectREFR_0_BGSBGSRefCollectionAliasBi_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSRefCollectionAlias_TESObjectREFR_0_BGSBGSRefCollectionAliasBi_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSRefCollectionAlias_TESObjectREFR_BGSBGSRefCollectionAliasBindi_2

// @f4 0x1413b48d0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSRefCollectionAlias_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0xa5, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSRefCollectionAlias_TypeMatches

// @f4 0x142ad7b60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBGSRefCollectionAliasBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSRefCollectionAliasBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSRefCollectionAliasBindings, 0);
}

// @f4 0x142ad7b70  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSRefCollectionAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSRefCollectionAliasBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142ad7ba0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSRefCollectionAliasBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSRefCollectionAliasBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142ad7bd0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSRefCollectionAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSRefCollectionAliasBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142ad7c00  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSRefCollectionAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSRefCollectionAliasBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142ad7c30  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142ad7c60  game/script/BGSGameScriptUtils.h:49
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSBGSRefCollectionAliasBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSBGSRefCollectionAliasBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSBGSRefCollectionAliasBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSBGSRefCollectionAliasBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSBGSRefCollectionAliasBindings);
}

// @f4 0x142bf8ec0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSRefCollectionAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSRefCollectionAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142bf8ed0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSRefCollectionAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSRefCollectionAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142bf8ee0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSRefCollectionAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSRefCollectionAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142bf8ef0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSRefCollectionAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSRefCollectionAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142bf8f00
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSRefCollectionAliasBindings

// @f4 0x142bf8f10
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSRefCollectionAliasBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSBGSRefCollectionAliasBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSBGSRefCollectionAliasBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSBGSRefCollectionAliasBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSRefCollectionAliasBindings
