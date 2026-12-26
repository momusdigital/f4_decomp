// src/f4staging/f4blk_1426e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdlib.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <emmintrin.h>
#include <type_traits>

// @f4 0x1426ed160
namespace f4m_1426ed160 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

class Manager_1426ed160
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c();
    virtual void Init(void* arg);   // 0x68
};

extern Manager_1426ed160* DAT_14671e578;

struct Object_1426ed160
{
    char pad00[0x20];
    void* arg;                      // 0x20
    volatile long state;            // 0x28

    void FUN_1426ed160();
};

struct SpinWait_1426ed160
{
    SpinWait_1426ed160() : count(0) {}
    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    uint32_t count;
};

void Object_1426ed160::FUN_1426ed160()
{
    SpinWait_1426ed160 spin;
    _mm_mfence();
    for (;;)
    {
        long s = state;
        if (s < 0)
            spin.Wait();
        else if (s == 1)
        {
            if (_InterlockedCompareExchange(&state, 0x80000001, 1) == 1)
            {
                _mm_mfence();
                DAT_14671e578->Init(arg);
                _mm_mfence();
                state = 2;
                return;
            }
        }
        else if (_InterlockedCompareExchange(&state, s + 1, s) == s)
            return;
    }
}
}   // namespace f4m_1426ed160

// @f4 0x1426ed210
namespace f4m_1426ed210 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual void vf00();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual void vf06();
        virtual void vf07();
        virtual void vf08();
        virtual void vf09();
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void ReleaseHandle(uint64_t auiHandle);
    };

    class Object
    {
    public:
        unsigned int DecRef();

        uint32_t flags;
        void* pType;
        const char* sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        volatile long uiRefCountAndHandleLock;
    };
}

extern BSScript::IObjectHandlePolicy* DAT_14671e578;

struct BSSpinWait
{
    uint32_t uiSpinCount;

    BSSpinWait() : uiSpinCount(0) {}

    void Wait()
    {
        if (uiSpinCount < 10000)
        {
            ++uiSpinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 0x1426ed210
unsigned int BSScript::Object::DecRef()
{
    BSSpinWait spin;
    for (;;)
    {
        long iOld = uiRefCountAndHandleLock;
        if (iOld < 0)
        {
            spin.Wait();
        }
        else if (iOld == 2)
        {
            if (_InterlockedCompareExchange(&uiRefCountAndHandleLock, static_cast<long>(0x80000002), 2) == 2)
            {
                _mm_mfence();
                DAT_14671e578->ReleaseHandle(hHandle);
                _mm_mfence();
                uiRefCountAndHandleLock = 1;
                return 1;
            }
        }
        else
        {
            long iNew = iOld - 1;
            if (_InterlockedCompareExchange(&uiRefCountAndHandleLock, iNew, iOld) == iOld)
            {
                return static_cast<unsigned int>(iNew);
            }
        }
    }
}
}   // namespace f4m_1426ed210

// @f4 0x1426ed2c0
namespace f4m_1426ed2c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSStringPool {
class Entry;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

namespace BSScript {
class ObjectTypeInfo;

class Object {
public:
    bool GetInUse(unsigned refsToIgnore) const;

private:
    uint32_t flagsAndInitializationCount;
    BSTSmartPointer<ObjectTypeInfo> type;
    BSFixedString currentState;
    uintptr_t taggedRunningStack;
    uint64_t handle;
    volatile uint32_t refCountAndHandleLock;
};

// src: PC_PDB_2019 0x1426ed2c0
bool Object::GetInUse(unsigned refsToIgnore) const
{
    unsigned yields = 0;
    bool haveCount = false;
    bool inUse = false;
    while (!haveCount) {
        const unsigned count = refCountAndHandleLock;
        if (count & 0x80000000u) {
            if (yields < 10000) {
                ++yields;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            inUse = count > refsToIgnore + 1;
            haveCount = true;
        }
    }
    return inUse;
}
}
}   // namespace f4m_1426ed2c0

// @f4 0x1426ed320
namespace f4m_1426ed320 {
extern "C" void FUN_141b41ca0(void* self);
extern "C" void* DAT_14671e578;

struct Cls_1426ed320 {
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
    uint32_t unk28;
};

struct RefCounted_1426ed320 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" Cls_1426ed320* FUN_1426ed320(Cls_1426ed320* self, void** src, void* r8, uint32_t r9)
{
    self->flags = (r9 * 8) | 4;
    void* p = *src;
    self->unk08 = p;
    void* q = *src;
    if (q != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_1426ed320*>(q)->refCount);
    }
    FUN_141b41ca0(&self->unk10);
    self->unk18 = nullptr;
    void** vtbl = *reinterpret_cast<void***>(r8);
    void* result = reinterpret_cast<void*(*)(void*)>(vtbl[6])(r8);
    self->unk28 = 0;
    self->unk20 = result;
    DAT_14671e578 = r8;
    return self;
}
}   // namespace f4m_1426ed320

// @f4 0x1426ed390
namespace f4m_1426ed390 {
struct RefCounted {
    long refCount;
};

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* value;
};

// FUN_1426ed390: installs a value in an empty slot (taking a reference), or reports whether the slot already holds it
// (plain or with the low tag bit).  src: reasoned name (placeholder kept)
bool FUN_1426ed390(Slot* slot, RefCounted* value)
{
    RefCounted* previous = (RefCounted*)_InterlockedCompareExchangePointer(&slot->value, value, 0);
    if (previous == 0) {
        if (value)
            _InterlockedIncrement(&value->refCount);
    } else if (previous != value && previous != (RefCounted*)((uintptr_t)value | 1)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1426ed390

// @f4 0x1426ed3c0
namespace f4m_1426ed3c0 {
// src: PC_PDB_2019 0x1426ed3c0 (declaration types; members are read and written at byte offsets)

// Atomically replaces *dest with value when it still holds expected; otherwise loads its current value into expected.
inline bool CompareExchange1426ed3c0(volatile int64_t* dest, int64_t value, int64_t& expected)
{
    int64_t previous = _InterlockedCompareExchange64(dest, value, expected);
    if (previous == expected) {
        return true;
    }
    expected = previous;
    return false;
}

namespace BSScript {

    class Stack {
    public:
        volatile long refCount;  // 00: BSIntrusiveRefCounted

        void DecRef() { _InterlockedDecrement(&refCount); }
    };

    class Object {
    public:
        uint32_t flags;            // 00
        void* type;                // 08: BSTSmartPointer<ObjectTypeInfo>
        void* currentState;        // 10: BSFixedString
        volatile int64_t lockStructure;  // 18: owning stack, low bit kept

    private:
        void UnlockForRunning(Stack* stack);
    };

    void Object::UnlockForRunning(Stack* stack)
    {
        if (stack) {
            int64_t current = lockStructure;
            do {
                if ((Stack*)(current & ~1ll) != stack) {
                    return;
                }
            } while (!CompareExchange1426ed3c0(&lockStructure, current & 1, current));
            stack->DecRef();
        }
    }

}
}   // namespace f4m_1426ed3c0

// @f4 0x1426ed400
namespace f4m_1426ed400 {
struct Object_1426ed400 {
    char pad00[0x18];
    volatile long flags;  // 18
};

// Sets bit 0 of the flags at +0x18 atomically.
void FUN_1426ed400(Object_1426ed400* object)
{
    long old;
    do {
        old = object->flags;
    } while (_InterlockedCompareExchange(&object->flags, old | 1, old) != old);
}
}   // namespace f4m_1426ed400

// @f4 0x1426ed430
namespace f4m_1426ed430 {
struct Object_1426ed430 {
    char pad00[0x18];
    volatile long flags;  // 18
};

// Clears bit 0 of the flags at +0x18 atomically.
void FUN_1426ed430(Object_1426ed430* object)
{
    long old;
    do {
        old = object->flags;
    } while (_InterlockedCompareExchange(&object->flags, old & ~1, old) != old);
}
}   // namespace f4m_1426ed430

// @f4 0x1426ed460
namespace f4m_1426ed460 {
// src: PC_PDB_2019 (fixed string constructor, destructor, and assignment)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other);

    static const BSFixedString& QEmptyString();

    bool operator!=(const BSFixedString& other) const { return entry != other.entry; }

private:
    const void* entry; // src: reasoned name for the interned string entry
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern void FUN_142b57d10();
extern void FUN_141b41d40(BSFixedString* value, const char* text);

inline const BSFixedString& BSFixedString::QEmptyString()
{
    const unsigned int guard = DAT_1458d4178;
    if ((guard & 1u) == 0) {
        DAT_1458d4178 = guard | 1u;
        FUN_141b41d40(&DAT_1458d4170, "");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

// src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted
{
    long refCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 (intrusive smart pointer type in Object)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* const& get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr; // src: reasoned name for the owned pointer
};

namespace BSScript
{
class Variable;

// src: PC_PDB_2019 (ObjectTypeInfo member functions)
class ObjectTypeInfo : public BSIntrusiveRefCounted
{
public:
    virtual ~ObjectTypeInfo();
    const BSFixedString& QInitialState() const;
    void ConstructObjectMemberVars(Variable* variables) const;

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    bool IsLinked() const { return linkState == kLinked; }
    const BSTSmartPointer<ObjectTypeInfo>& GetParent() const { return parentTypeInfo; }

private:
    enum { kLinked = 3 };

    // src: reasoned names for the type metadata and parent link
    struct PropertyGroups : BSTArrayHeapAllocator, BSTArrayBase {};

    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parentTypeInfo;
    BSFixedString docString;
    PropertyGroups propertyGroups;
    unsigned int linkState : 2;
};

// src: PC_PDB_2019 (Object layout)
class Object
{
    void Construct();

    // src: reasoned name for the variables stored after the object header
    Variable* GetVariables() { return reinterpret_cast<Variable*>(this + 1); }

    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    uint64_t hHandle;
    unsigned int uiRefCountAndHandleLock;
};
}

// src: PC_PDB_2019 0x1426ed460
void BSScript::Object::Construct()
{
    const BSTSmartPointer<ObjectTypeInfo>& rootType = pType;
    bValid = true;
    ObjectTypeInfo* type = rootType.get();
    if (type)
        type->IncRef();
    bool foundInitialState = false;
    while (type) {
        bValid = bValid && type->IsLinked();
        if (!foundInitialState) {
            sCurrentState = type->QInitialState();
            foundInitialState = sCurrentState != BSFixedString::QEmptyString();
        }
        ObjectTypeInfo* parent = type->GetParent().get();
        if (parent != type) {
            ObjectTypeInfo* previous = type;
            type = parent;
            if (parent)
                parent->IncRef();
            if (previous)
                previous->DecRef();
        }
    }

    if (bValid) {
        rootType->ConstructObjectMemberVars(GetVariables());
        bConstructed = true;
    }

    if (type)
        type->DecRef();
}
}   // namespace f4m_1426ed460

// @f4 0x1426ed5a0
namespace f4m_1426ed5a0 {
uint64_t FUN_1426f4290(uint64_t);
void FUN_1426f0960(uint64_t);
void FUN_1426ed460(uint64_t);

void FUN_1426ed5a0(uint32_t *argument1,int argument2)

{
  uint32_t value1;
  uint32_t *value2;
  uint64_t value3;
  
  if ((*argument1 & 1) != 0) {
    value1 = (uint32_t)(FUN_1426f4290((uint64_t)(*(uint64_t *)(argument1 + 2))));
    if (value1 != 0) {
      value3 = (uint64_t)value1;
      value2 = argument1 + 0xc;
      do {
        FUN_1426f0960((uint64_t)(value2));
        value2 = value2 + 4;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    *argument1 = *argument1 & 0xfffffffc;
  }
  FUN_1426ed460((uint64_t)(argument1));
  *argument1 = *argument1 & 7 | argument2 * 8;
  return;
}
}   // namespace f4m_1426ed5a0

// @f4 0x1426ed620
namespace f4m_1426ed620 {
// src: modding community (BSScript::Variable, 16 bytes)
struct Variable_1426ed620
{
    uint64_t type;
    uint64_t value;
};

uint32_t FUN_1426f4290(void* info);               // the variable count
void     FUN_1426f0960(Variable_1426ed620* variable); // clears a variable

// src: reasoned (a script object: flags, its type info and its variables)
struct ScriptObject_1426ed620
{
    void FUN_1426ed620();

    uint32_t           flags;   // 0x00, bit 0: variables initialised
    uint32_t           unk04;
    void*              info;    // 0x08
    uint8_t            unk10[0x20];
    Variable_1426ed620 variables[1]; // 0x30
};

// Clears the variables when they were initialised, then clears the two low flags.
void ScriptObject_1426ed620::FUN_1426ed620()
{
    if (flags & 1)
    {
        uint32_t count = FUN_1426f4290(info);
        if (count)
        {
            size_t remaining = count;
            Variable_1426ed620* variable = variables;
            do
            {
                FUN_1426f0960(variable);
                ++variable;
            } while (--remaining);
        }
        flags &= ~3u;
    }
}
}   // namespace f4m_1426ed620

// @f4 0x1426ed680
namespace f4m_1426ed680 {
// One entry of the per-object work list; the loop walks these in place.
struct WorkItem {
    uint64_t key;
    uint64_t value;
};

// The global registry object exposes its version tag through a virtual slot.
struct Registry {
    virtual uint64_t slot0() = 0;
    virtual uint64_t slot1() = 0;
    virtual uint64_t slot2() = 0;
    virtual uint64_t slot3() = 0;
    virtual uint64_t slot4() = 0;
    virtual uint64_t slot5() = 0;
    virtual uint64_t versionTag() = 0;
};

extern "C" {
extern Registry* DAT_14671e578;
int FUN_1426f4290(void* source);
int FUN_1426f0cc0(WorkItem* item, void* arg2, void* arg3, uint32_t count);
}

struct Walker {
    uint8_t enabled;          // 0x00
    void* source;             // 0x08
    uint64_t reserved10;      // 0x10
    uint64_t reserved18;      // 0x18
    uint64_t tag;             // 0x20
    uint64_t reserved28;      // 0x28
    WorkItem items[1];        // 0x30
};

int FUN_1426ed680(Walker* self, void* arg2, void* arg3, uint32_t arg4)
{
    int total = 0;
    if ((self->enabled & 1) && arg4 != 0) {
        if (self == arg2 || self->tag == DAT_14671e578->versionTag()) {
            int n = FUN_1426f4290(self->source);
            if (n != 0) {
                uint64_t remaining = (uint32_t)n;
                WorkItem* item = self->items;
                do {
                    total += FUN_1426f0cc0(item, arg2, arg3, arg4 - 1);
                    ++item;
                } while (--remaining != 0);
            }
        }
    }
    return total;
}
}   // namespace f4m_1426ed680

// @f4 0x1426ed720
namespace f4m_1426ed720 {
uint64_t FUN_1426f4290(uint64_t);
uint64_t FUN_1426f0ad0(uint64_t, uint64_t);

void FUN_1426ed720(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1);
    if ((value61 & 1) == 0) {
        return;
    } else {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult181 = FUN_1426f4290(value141);
        if (static_cast<uint32_t>(callResult181) == 0) {
            return;
        } else {
            uint64_t loopValue1 = arg1 + 0x30;
            uint64_t loopValue2 = static_cast<uint64_t>(static_cast<uint32_t>(callResult181));
            for (;;) {
                FUN_1426f0ad0(loopValue1, arg1);
                loopValue1 = (loopValue1 + 16);
                loopValue2 = (loopValue2 - 1);
                if (loopValue2 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_1426ed720

// @f4 0x1426ed780
namespace f4m_1426ed780 {
namespace BSScript {

// src: RTTI and the raw-type query
class IComplexType {
public:
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const = 0;
};

// src: PC_PDB_2019 0x1404de1a0
class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kVar = 6,
        kStruct = 7,
        kObjectArray = 11,
        kStructArray = 17,
        kComplexType = 18
    };

    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kComplexType && (typeBits & 1) != 0);
    }

    RawType GetRawType() const
    {
        if (rawType < kComplexType)
            return static_cast<RawType>(rawType);

        return static_cast<RawType>(QComplexTypePtr()->GetRawType() +
                                    (static_cast<unsigned int>(IsArray()) ? kObjectArray - kObject : 0));
    }

private:
    // src: reasoned names for the primitive code and tagged pointer
    union {
        unsigned int rawType;
        uintptr_t typeBits;
    };

    // src: PC_PDB_2019 0x1404de800
    const IComplexType* QComplexTypePtr() const
    {
        if (IsArray())
            return reinterpret_cast<const IComplexType*>(typeBits & ~uintptr_t(1));
        return reinterpret_cast<const IComplexType*>(typeBits);
    }
};

// src: PC_PDB_2019 0x1426f08c0
class Variable {
    friend class Object;

    TypeInfo type;  // src: reasoned name for the variable's type descriptor
    void* value;   // src: reasoned name for the variable's reference payload

    void ClearRefVariables();

    // src: PC_PDB_2019 0x1413e3730
    bool IsNone() const
    {
        const TypeInfo::RawType rawType = type.GetRawType();
        return rawType == TypeInfo::kNone ||
               ((type.IsArray() || rawType == TypeInfo::kObject ||
                 rawType == TypeInfo::kVar || rawType == TypeInfo::kStruct) &&
                value == nullptr);
    }
};

// src: PC_PDB_2019 0x1426f4290
class ObjectTypeInfo {
public:
    unsigned int GetVariableCount() const;
};

// src: PC_PDB_2019 0x1426ed780
class Object {
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    ObjectTypeInfo* pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;

    void ClearRefVariables();
};

// src: PC_PDB_2019 0x1426ed780
void Object::ClearRefVariables()
{
    if (!bConstructed)
        return;

    const unsigned int variableCount = pType->GetVariableCount();
    if (variableCount == 0)
        return;

    // The variables are stored immediately after the object.
    Variable* variable = reinterpret_cast<Variable*>(this + 1);
    size_t remaining = variableCount;
    do {
        if (!variable->IsNone())
            variable->ClearRefVariables();
        ++variable;
    } while (--remaining);
}

}
}   // namespace f4m_1426ed780

// @f4 0x1426eda00
namespace f4m_1426eda00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SharedValue;
struct SharedValueManager;

struct SharedValueDispatch
{
    std::aligned_storage<0x68, 8>::type managerMethods;
    void (*retain)(SharedValueManager*, SharedValue*);
    void (*release)(SharedValueManager*, SharedValue*);
};

struct SharedValueManager
{
    SharedValueDispatch* dispatch;
};

extern SharedValueManager* DAT_14671e578;

struct SharedValueSlot
{
    std::aligned_storage<0x20, 8>::type slotState;
    SharedValue* value;
    volatile long referenceState;

    union LockState
    {
        long word;
        struct Bits
        {
            unsigned references : 31;
            unsigned locked : 1;
        } bits;
    };

    long Lock()
    {
        struct WaitState
        {
            uint32_t yields;
            void Pause()
            {
                if (yields < 10000)
                {
                    ++yields;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            }
        } wait = { 0 };
        long previous;
        for (;;)
        {
            previous = referenceState;
            if (previous < 0)
                wait.Pause();
            else
            {
                LockState desired;
                desired.word = previous;
                desired.bits.locked = true;
                if (_InterlockedCompareExchange(&referenceState, desired.word, previous) == previous)
                    break;
            }
        }
        _mm_mfence();
        return previous;
    }

    void Unlock(long previous)
    {
        _mm_mfence();
        referenceState = previous;
    }

    void FUN_1426eda00(SharedValue* replacement);
};

void SharedValueSlot::FUN_1426eda00(SharedValue* replacement)
{
    const long previous = Lock();
    if (static_cast<uint32_t>(previous) > 1)
    {
        DAT_14671e578->dispatch->retain(DAT_14671e578, replacement);
        DAT_14671e578->dispatch->release(DAT_14671e578, value);
    }
    value = replacement;
    Unlock(previous);
}
}   // namespace f4m_1426eda00

// @f4 0x1426edab0
namespace f4m_1426edab0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d8e310[];
}

void FUN_1426edab0(void* self)
{
    *(void**)self = DAT_142d8e310;
}
}   // namespace f4m_1426edab0

// @f4 0x1426edad0
namespace f4m_1426edad0 {
struct Object_1426edad0
{
    Object_1426edad0& FUN_1426edad0(const Object_1426edad0& other);

    void* value; // 0x00
};

// Assignment.
Object_1426edad0& Object_1426edad0::FUN_1426edad0(const Object_1426edad0& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1426edad0

// @f4 0x1426edae0
namespace f4m_1426edae0 {
extern "C" {
    uint64_t FUN_1426ec110(void* param);
}

bool FUN_1426edae0(void* self, void* param) {
    uint64_t result = FUN_1426ec110(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_1426edae0

// @f4 0x1426edb30
namespace f4m_1426edb30 {
struct Arg1 {
    void* p0;
    uint32_t value;
    uint8_t padc[0x4];
    void* p10;
};

struct StackObj30 {
    char m0[0x400];
    void* m400;
    int m408;
};

extern void FUN_141b41ca0(void* str);
extern void FUN_141b41e60(void* str);
extern void FUN_141b41e70(void* str, const char* text);
extern const char* FUN_141b41fe0(void* str);
extern unsigned char DAT_142c4bb83[];
extern void* DAT_14671e578;
extern int FUN_1400431d0(char* buffer, uint64_t size, const char* fmt, ...);
extern int FUN_140550b00(char* out, const char* fmt, ...);
extern uint64_t FUN_1426ec110(void* obj);
extern void FUN_1426f4590(void* obj, void* str, uint32_t value);

void FUN_1426edb30(Arg1* apArg1, BSFixedString* apArg2)
{
    StackObj30 out;
    char sbuffer[0x400];
    BSFixedString name;
    BSFixedString type;
    void* object = *(void**)apArg1;
    FUN_141b41ca0(&name);
    void* vm = DAT_14671e578;
    void* vtbl = *(void**)vm;
    uint64_t handle = FUN_1426ec110(object);
    typedef void(*Fn)(void*, uint64_t, void*);
    ((Fn)((void**)vtbl)[0x78 / 8])(DAT_14671e578, handle, &name);
    const char* result3 = FUN_141b41fe0(&name);
    const char* result4 = FUN_141b41fe0((BSFixedString*)((uint8_t*)*(void**)((uint8_t*)object + 8) + 0x10));
    FUN_1400431d0(sbuffer, 0x400, "[%s <%s>]", result4, result3);
    FUN_141b41e60(&name);
    FUN_141b41ca0(&type);
    FUN_1426f4590((void*)*(void**)((uint8_t*)*(void**)apArg1 + 8), &type, apArg1->value);
    void* zero = 0;
    *(void**)((uint8_t*)&out + 0x400) = zero;
    *(int*)((uint8_t*)&out + 0x408) = 0;
    const char* result6 = FUN_141b41fe0(&type);
    FUN_140550b00(out.m0, "%s%s.%s", apArg1->p10, sbuffer, result6);
    void* selected = out.m400 != 0 ? out.m400 : DAT_142c4bb83;
    FUN_141b41e70(apArg2, (const char*)selected);
    *(void**)((uint8_t*)&out + 0x400) = zero;
    FUN_141b41e60(&type);
}
}   // namespace f4m_1426edb30
