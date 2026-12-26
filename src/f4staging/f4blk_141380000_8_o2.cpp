// src/f4staging/f4blk_141380000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include <new>
#include <intrin.h>
#include "Actor.h"
#include <stdint.h>

// @f4 0x1413885e0
namespace f4m_1413885e0 {
uint8_t FUN_14008a700(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413885e0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    uint8_t result2 = FUN_14008a700(value1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint8_t value4 = *reinterpret_cast<uint8_t*>(value3);
    if (result2 == value4) {
        *reinterpret_cast<uint8_t*>(value3) = 0xFF;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    uint8_t value6 = *reinterpret_cast<uint8_t*>(value5);
    bool value7 = value6 != 0xFF;
    return value7;
}
}   // namespace f4m_1413885e0

// @f4 0x1413886f0
namespace f4m_1413886f0 {
struct CachedErrorMessage
{
    const void* dispatchTable;
    const char* text;
    const char* cachedText;
};

struct ScriptLog;
typedef void (*ReportError)(ScriptLog*, CachedErrorMessage*, uint32_t, uint32_t);

struct ScriptLogDispatch
{
    void* inheritedSlots[60];
    ReportError reportError;
};

struct ScriptLog
{
    const ScriptLogDispatch* dispatchTable;
};

extern const void* const DAT_142d8dce0[];
CachedErrorMessage* FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b41ca0(const char** text);
void FUN_141b41e60(const char** text);

struct Actor;
struct Spell;
struct SpellManager;
extern SpellManager* DAT_1459d75c8;

void FUN_141394170(ScriptLog* log, const char* text, uint32_t stackId, uint32_t severity);
void FUN_140e1c330(SpellManager* manager, Actor* actor, Spell* spell, uint32_t castingSource);

void FUN_1413886f0(ScriptLog* log, uint32_t stackId, Actor* actor, Spell* spell, uint32_t castingSource)
{
    const uint32_t errorSeverity = 2;
    if (spell)
    {
        if (castingSource >= 3)
            return FUN_141394170(log, "Casting source is invalid", stackId, errorSeverity);
        return FUN_140e1c330(DAT_1459d75c8, actor, spell, castingSource);
    }
    else
    {
        CachedErrorMessage message;
        FUN_14270a120(&message);
        message.dispatchTable = DAT_142d8dce0;
        message.text = "Cannot unequip a None spell";
        FUN_141b41ca0(&message.cachedText);
        log->dispatchTable->reportError(log, &message, stackId, errorSeverity);
        FUN_141b41e60(&message.cachedText);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413886f0

// @f4 0x1413887c0
namespace f4m_1413887c0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor : public TESObjectREFR
{
public:
    bool IsDisabled() const { return (iFormFlags & 0x800) != 0; }
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    void EvaluatePackage(bool abImmediate, bool abResetAI);
};

namespace GameScript {

// src: STRING "EvaluatePackage" (native function of the script class Actor)
void EvaluatePackage(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abResetAI)
{
    if (!apActor->IsDisabled() && !apActor->IsDeleted())
        apActor->EvaluatePackage(false, abResetAI);
}

}
}   // namespace f4m_1413887c0

// @f4 0x141388920
namespace f4m_141388920 {
struct ScriptValue;

struct ScrapValueArray
{
    void* heap;
    ScriptValue** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const void* const DAT_142c49db8[];

struct ScrapArrayAllocatorFunctor
{
    const void* const* dispatch;
    ScrapValueArray* array;

    ScrapArrayAllocatorFunctor(ScrapValueArray& owner)
        : dispatch(DAT_142c49db8), array(&owner) {}
};

uint32_t FUN_141b10d80(uint32_t* count, ScrapArrayAllocatorFunctor* allocator,
    uint32_t capacity, uint32_t elementSize);

struct ScriptValueCollector
{
    ScrapValueArray* array;

    uint32_t FUN_141388920(ScriptValue* value);
};

uint32_t ScriptValueCollector::FUN_141388920(ScriptValue* value)
{
    ScrapValueArray* values = array;
    const uint32_t capacity = values->capacity;
    ScrapArrayAllocatorFunctor allocator(*values);
    const uint32_t index = FUN_141b10d80(&values->count, &allocator, capacity, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (&values->entries[index]) ScriptValue*(value);
    }
    return 1;
}
}   // namespace f4m_141388920

// @f4 0x1413889a0
namespace f4m_1413889a0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140dfe4e0(void*, void*, void*);

void FUN_1413889a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140dfe4e0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413889a0

// @f4 0x1413889b0
namespace f4m_1413889b0 {
struct VirtualMachine;

struct RefCountedBase {
    virtual void Destroy();
    virtual void Release();
    long refCount;
};

struct ObjectRef {
    uint8_t unk_0000[0x20];
    RefCountedBase refBase;
};

struct Actor {
    uint8_t unk_0000[0x380];
    uint32_t combatTargetHandle;
};

void FUN_140023870(uint32_t* handle, ObjectRef** result);

// Papyrus native: returns the object held by the actor's stored handle, or null when the handle is empty.
ObjectRef* FUN_1413889b0(VirtualMachine* virtualMachine, uint32_t stackId, Actor* self)
{
    uint32_t handle = self->combatTargetHandle;
    ObjectRef* object = 0;
    FUN_140023870(&handle, &object);
    if (object != 0) {
        RefCountedBase* base = &object->refBase;
        if ((_InterlockedExchangeAdd(&base->refCount, -1) - 1 & 0x3ff) == 0) {
            base->Release();
        }
    }
    return object;
}
}   // namespace f4m_1413889b0

// @f4 0x141388a10
namespace f4m_141388a10 {
extern uint64_t FUN_14008b6a0(uint64_t);
extern uint64_t FUN_140717cf0(uint64_t);
extern uint64_t FUN_140d7f840(uint64_t);

int64_t FUN_141388a10(uint64_t argument1,uint64_t argument2,int64_t argument3)
{
  char value1;
  int64_t value2;
  int64_t value3;

  value2 = FUN_140d7f840((uint64_t)(argument3));
  int64_t result = value2;
  if (!(((value2 == 0) || (value1 = (char)FUN_140717cf0((uint64_t)(value2)), value1 == '\0')) ||
      (value3 = FUN_14008b6a0((uint64_t)(*(uint64_t *)(argument3 + 0x100))), value3 == 0))) {
    value2 = FUN_14008b6a0((uint64_t)(*(uint64_t *)(argument3 + 0x100)));
    result = value2;
  }
  return result;
}
}   // namespace f4m_141388a10

// @f4 0x141388a80
namespace f4m_141388a80 {
// The reference header every resolved form carries at +0x20; the low ten bits of
// the count decide when the object is released.  src: reasoned name
struct FormHandleHeader
{
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;   // +0x08

    void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A resolved form: its type byte at +0x1A and the reference header at +0x20.
// src: reasoned name
typedef struct
{
    char pad00[0x1a];
    unsigned char formType;   // 0x1A
    char pad1b[5];
    FormHandleHeader header;  // 0x20
} FormRef;

// The object that carries the form handle.
// src: reasoned name
typedef struct
{
    char pad00[0x37c];
    uint32_t formID;   // 0x37C
} FormHolder;

extern "C" void FUN_14000ac90(uint32_t* handle, FormRef** out);

// Resolves the holder's form handle and returns the form while it is of type
// 0x41, dropping the resolver's reference on the way out.
// src: reasoned name
FormRef* GetForm41(void* context, void* argument, FormHolder* holder)
{
    uint32_t handle = holder->formID;
    FormRef* ref = 0;
    FUN_14000ac90(&handle, &ref);

    FormRef* result = 0;
    if (ref)
    {
        if (ref->formType == 0x41)
            result = ref;
        ref->header.Release();
    }
    return result;
}
}   // namespace f4m_141388a80

// @f4 0x141388bc0
namespace f4m_141388bc0 {
// The refcounted object's virtual table.  src: reasoned name
struct RefVtbl
{
    void (*m_pfn0)(void* aSelf, int aFlags);  // 0x00
};

// The refcounted object.  src: reasoned name
struct Ref
{
    RefVtbl* m_pVtbl;          // 0x00
    volatile long m_refCount;  // 0x08
};

// The 16-byte scratch record.  src: reasoned name
struct Local
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// Looks up the record.  src: reasoned name
extern "C" void** FUN_140dffd00(void* a1, Local* aLocal, unsigned int a3);

// Looks up the value and releases the temporary reference.
// src: reasoned name
void* FUN_141388bc0(void* a1, void* a2, void* a3, unsigned int a4)
{
    Local local;
    void** result = FUN_140dffd00(a3, &local, a4);
    void* value = *result;

    Ref* r = (Ref*)local.m_p8;
    if (r != NULL && _InterlockedDecrement(&r->m_refCount) == 0)
        r->m_pVtbl->m_pfn0(r, 1);

    return value;
}
}   // namespace f4m_141388bc0

// @f4 0x141388c10
namespace f4m_141388c10 {
// Papyrus native: returns the type code of the item in an equipment slot, or 0 when the slot is empty.
struct VirtualMachine;
struct Item;

struct RefCountBlock {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct ItemHandle {
    Item* object;
    RefCountBlock* block;
};

extern char DAT_142d94248;

void* FUN_1403fe4f0(Actor* self, int32_t index);
ItemHandle* FUN_140e2bf70(void* container, ItemHandle* result, void* item);
int16_t FUN_14013f770(Item* object);
void FUN_141359110(Actor* self, const char* message, VirtualMachine* vm, uint32_t stackId, int32_t severity);
void FUN_141394320(VirtualMachine* vm, const char* message, uint32_t stackId, int32_t severity);

int32_t FUN_141388c10(VirtualMachine* vm, uint32_t stackId, Actor* self, int32_t equipIndex)
{
    if (self->pCurrentProcess != 0) {
        void* item = FUN_1403fe4f0(self, equipIndex);
        if (item != 0) {
            ItemHandle handle;
            Item* object = FUN_140e2bf70(self->pCurrentProcess, &handle, item)->object;
            RefCountBlock* block = handle.block;
            if (block != 0 && _InterlockedDecrement(&block->refCount) == 0) {
                block->DeleteThis(1);
            }
            if (object != 0) {
                return FUN_14013f770(object);
            }
            return 0;
        }
        FUN_141394320(vm, "Invalid slot index specified", stackId, 2);
        return 0;
    }
    FUN_141359110(self, &DAT_142d94248, vm, stackId, 2);
    return 0;
}
}   // namespace f4m_141388c10

// @f4 0x141388db0
namespace f4m_141388db0 {
struct ICachedErrorMessage
{
    void* vftable;
    const char* message;
    BSFixedString cached;
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

extern "C" unsigned int FUN_140da2fb0(void*, void*);
extern "C" void FUN_14270a120(void*) throw();
extern "C" void FUN_141b41ca0(void*);
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_14270a140(void*);
extern char DAT_142d942b8[];
extern unsigned char DAT_142d8dce0[];

unsigned int FUN_141388db0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, void* arg1)
{
    unsigned int reaction = 0;
    if (arg1)
        reaction = FUN_140da2fb0(apSelf, arg1);
    else
    {
        ICachedErrorMessage error;
        FUN_14270a120(&error);
        error.vftable = DAT_142d8dce0;
        error.message = DAT_142d942b8;
        FUN_141b41ca0(&error.cached);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
        FUN_141b41e60(&error.cached);
        FUN_14270a140(&error);
    }
    return reaction;
}
}   // namespace f4m_141388db0

// @f4 0x141388e50
namespace f4m_141388e50 {
extern const int32_t DAT_143714428[]; // a value per type

void* FUN_140d702a0(void* object);
void* FUN_1405b3b80(void* object);
int32_t FUN_1405887b0(void* object); // the type index

// Reasoned: looks up the value for the type of the object found from the third argument.
struct FUN_141388e50_Handler
{
    int32_t FUN_141388e50(void* a, void* object);
};

int32_t FUN_141388e50_Handler::FUN_141388e50(void* a, void* object)
{
    void* found = FUN_1405b3b80(FUN_140d702a0(object));
    if (found)
        return DAT_143714428[FUN_1405887b0(found)];
    return 0;
}
}   // namespace f4m_141388e50

// @f4 0x141388e90
namespace f4m_141388e90 {
extern "C" bool FUN_140023870(unsigned *handle, void **outPtr);

typedef char (*VFn0)(void *, int);
typedef void (*VFn1)(void *);

struct RefObj {
    void **vt;
    long refs;
};

__forceinline void dec_ref(RefObj *q) {
    long r = _InterlockedExchangeAdd(&q->refs, -1) - 1;
    if ((r & 0x3ff) == 0)
        ((VFn1 *)q->vt)[1](q);
}

void *FUN_141388e90(void *a1, void *a2, void *obj) {
    void *p = obj;
    if (((VFn0 *)*(void ***)p)[0x600 / 8](p, 0)) {
        unsigned handle = *(unsigned *)((char *)p + 0x384);
        void *found = 0;
        FUN_140023870(&handle, &found);
        p = found;
        if (p)
            dec_ref((RefObj *)((char *)p + 0x20));
        return p;
    }
    return 0;
}
}   // namespace f4m_141388e90

// @f4 0x141388f10
namespace f4m_141388f10 {
// The header at +0x20 of a form reference: its second virtual slot deletes
// the object.  src: reasoned name
struct FormHandleHeader {
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A resolved form reference.  src: reasoned name
struct FormRef {
    char pad00[0x20];         // +0x00
    FormHandleHeader header;  // +0x20
};

// An object that owns a form handle.  src: reasoned name
struct HandleOwner {
    char pad00[0x100];  // +0x00
    void* handle;       // +0x100
};

// Reads the form id stored in a handle.  src: reasoned name
extern "C" uint32_t* FUN_140097fc0(void* handle, uint32_t* formId);

// Resolves a form id to a reference in the caller's slot.  src: reasoned name
extern "C" void FUN_14000ac90(uint32_t* formId, FormRef** out);

// Resolves the owner's handle to a form reference and drops the temporary.
// src: reasoned name
FormRef* GetFormRef(void* unused1, void* unused2, HandleOwner* owner)
{
    uint32_t formId;
    uint32_t* id = FUN_140097fc0(owner->handle, &formId);

    FormRef* result = NULL;
    FUN_14000ac90(id, &result);

    if (result != NULL)
        result->header.Release();

    return result;
}
}   // namespace f4m_141388f10

// @f4 0x141388f90
namespace f4m_141388f90 {
uint64_t FUN_140d702a0(uint64_t);
uint64_t FUN_1405b3c40(uint64_t);
uint64_t FUN_1405887b0(uint64_t);

extern unsigned char DAT_143714428[];

uint64_t FUN_141388f90(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_140d702a0(arg3);
    const uint64_t callResult2 = FUN_1405b3c40(callResult1);
    if (!(callResult2 == 0)) {
        const uint64_t callResult3 = FUN_1405887b0(callResult2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(DAT_143714428) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult3)))) * 4));
        return static_cast<uint64_t>(value4);
    }
    return callResult2;
}
}   // namespace f4m_141388f90

// @f4 0x141388fd0
namespace f4m_141388fd0 {
char* FUN_140dadbf0(char*);
bool FUN_140f28da0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_141388fd0(char* arg0, char* arg1, char* arg2)
{
    char* result1 = FUN_140dadbf0(arg2);
    char* value2 = *reinterpret_cast<char**>(result1);
    if (value2 != 0) {
        char* result3 = FUN_140dadbf0(arg2);
        char* value4 = *reinterpret_cast<char**>(result3);
        return FUN_140f28da0(value4);
    }
    return false;
}
}   // namespace f4m_141388fd0
