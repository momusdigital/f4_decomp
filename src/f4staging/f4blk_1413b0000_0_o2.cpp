// src/f4staging/f4blk_1413b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1413b0050
namespace f4m_1413b0050 {
extern const void* const DAT_142d9a378; // ??_7?$NativeLatentFunction9@VBGSMessage@@HMMMMMMMMM@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction9<BGSMessage, int, ...> (vtable ??_7?$NativeLatentFunction9@VBGSMessage@@HMMMMMMMMM@BSScript@@6B@): a latent native member function of BGSMessage.
class BGSMessageLatentNativeFunction9_1413b0050
{
public:
    typedef void* Callback;

    BGSMessageLatentNativeFunction9_1413b0050(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413afef0(BSScript::BGSMessageLatentNativeFunction9_1413b0050* function, const char* name, const char* className,
                   BSScript::BGSMessageLatentNativeFunction9_1413b0050::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction9<BGSMessage, int, ...> vtable); int is script type 3
BGSMessageLatentNativeFunction9_1413b0050::BGSMessageLatentNativeFunction9_1413b0050(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413afef0(this, name, className, callback, extra);
    vtable = &DAT_142d9a378;
    extra = TypeInfo(3); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413b0050

// @f4 0x1413b0130
namespace f4m_1413b0130 {
extern char DAT_142c632f8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413b0130(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142c632f8;
}
}   // namespace f4m_1413b0130

// @f4 0x1413b0170
namespace f4m_1413b0170 {
extern "C" int FUN_1404de1a0(void* aType);
extern "C" void FUN_1426f0960(void* aVar);

union TypeInfo_1413b0170
{
    unsigned __int64 data;
    unsigned int rawType;
};

struct Variable_1413b0170
{
    TypeInfo_1413b0170 type;
    unsigned __int64 value;
};

struct VmSmartPointer_1413b0170
{
    void* pPtr;
};

class ScriptMessageBoxCallback
{
public:
    virtual void operator()(char acButtonPressed);
    unsigned int refCount;
    unsigned int unk0c;
    unsigned int uiStackID;
    unsigned int unk14;
    VmSmartPointer_1413b0170 pVM;
};

// src: PC_PDB_2019 0x1413b0170
void ScriptMessageBoxCallback::operator()(char acButtonPressed)
{
    void* vm = pVM.pPtr;
    TypeInfo_1413b0170 t;
    t.data = 0;
    Variable_1413b0170 var;
    t.rawType = 3;
    var.type = t;
    var.value = 0;

    if (FUN_1404de1a0(&var.type) == 3)
        var.value = (unsigned int)(int)acButtonPressed;

    void** vtable = *(void***)vm;
    void (__fastcall* callback)(void*, unsigned int, void*) = (void (__fastcall*)(void*, unsigned int, void*))vtable[49];
    callback(vm, uiStackID, &var);
    FUN_1426f0960(&var);
}
}   // namespace f4m_1413b0170

// @f4 0x1413b01f0
namespace f4m_1413b01f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct NativeFunction;
void FUN_14270dc70(NativeFunction* function);

NativeFunction* FUN_1413b01f0(NativeFunction* function, uint32_t flags)
{
    FUN_14270dc70(function);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, function, false);
    }
    return function;
}
}   // namespace f4m_1413b01f0

// @f4 0x1413b0250
namespace f4m_1413b0250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b0250(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b0250

// @f4 0x1413b02b0
namespace f4m_1413b02b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b02b0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b02b0

// @f4 0x1413b0310
namespace f4m_1413b0310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b0310(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b0310

// @f4 0x1413b0370
namespace f4m_1413b0370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b0370(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b0370

// @f4 0x1413b03d0
namespace f4m_1413b03d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b03d0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b03d0

// @f4 0x1413b0430
namespace f4m_1413b0430 {
// GameScript::ScriptMessageBoxCallback::`scalar deleting destructor'  // src: PDB 1.10.155
// Releases the script VM reference, restores the IMessageBoxCallback
// vftable, and frees the object through the memory manager when asked.

// IMessageBoxCallback vftable  // src: RTTI
extern const unsigned char DAT_142c632f8[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Ref-counted base with the intrusive count at offset 8  // src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    virtual ~BSIntrusiveRefCounted() {}
    long uiRefCount;
};

namespace BSScript {
struct IVirtualMachine : BSIntrusiveRefCounted {};  // src: PDB 1.10.155
}

// BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_IVirtualMachine
{
    BSScript::IVirtualMachine* pPtr;
};

// GameScript::ScriptMessageBoxCallback  // src: PDB 1.10.155
struct ScriptMessageBoxCallback
{
    const unsigned char* vftable;                 // 0x00
    long uiRefCount;                              // 0x08
    unsigned int pad0C;                           // 0x0c
    unsigned int uiStackID;                       // 0x10
    BSTSmartPointer_IVirtualMachine pVM;          // 0x18
};

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f450(void* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void* buffer, void* object, bool release);

ScriptMessageBoxCallback* FUN_1413b0430(ScriptMessageBoxCallback* self, int flags)
{
    BSScript::IVirtualMachine* pPtr = self->pVM.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
        delete pPtr;

    self->vftable = DAT_142c632f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1413b0430

// @f4 0x1413b04b0
namespace f4m_1413b04b0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b04b0)(void* vm, uint32_t stackID, void* base);

// src: reasoned name (calls the static native function pointer with no base object and no arguments, then resets the result to none)
bool CallNativeFunction_1413b04b0(void* stack, NativeFunction1413b04b0 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return true;
}
}   // namespace f4m_1413b04b0

// @f4 0x1413b0560
namespace f4m_1413b0560 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void* FUN_1413b0970(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b0560)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413b0560(void* stack, NativeFunction1413b0560 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413b0970(stack, vm);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return succeeded;
}
}   // namespace f4m_1413b0560

// @f4 0x1413b0640
namespace f4m_1413b0640 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413b0640: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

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

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool FUN_1413b0640(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413b0640

// @f4 0x1413b06f0
namespace f4m_1413b06f0 {
struct Variable_1413b06f0 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* FUN_1413b0970(const void* var, void* vm);
    extern Variable_1413b06f0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1413b06f0* dst, const Variable_1413b06f0* src);
    void FUN_1426f0960(Variable_1413b06f0* var);
}

static __forceinline void ResetToEmpty_1413b06f0(Variable_1413b06f0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1413b06f0 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    FUN_1426f0fb0(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    FUN_1426f0960(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1413b06f0
bool CallStub_1413b06f0(
    Variable_1413b06f0& self,
    void (*fn)(void*, uint32_t, void*, const void*, float, float, int32_t, const void*, int32_t),
    const void* a1,
    float a2,
    float a3,
    int32_t a4,
    const void* a5,
    int32_t a6,
    void* vm,
    uint32_t stackId,
    Variable_1413b06f0& outResult)
{
    bool ok = true;
    void* obj = FUN_1413b0970(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6);
    } else {
        ok = false;
    }
    ResetToEmpty_1413b06f0(outResult);
    return ok;
}
}   // namespace f4m_1413b06f0

// @f4 0x1413b0970
namespace f4m_1413b0970 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1412c7e30* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1412c7e30* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* FUN_1413b0970(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x6cu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x6cu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b0970

// @f4 0x1413b0a30
namespace f4m_1413b0a30 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b0a30(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b0a30

// @f4 0x1413b0a40
namespace f4m_1413b0a40 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b0a40(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b0a40

// @f4 0x1413b0a50
namespace f4m_1413b0a50 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b0a50(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b0a50

// @f4 0x1413b0a60
namespace f4m_1413b0a60 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b0a60(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b0a60

// @f4 0x1413b0a70
namespace f4m_1413b0a70 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b0a70(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b0a70

// @f4 0x1413b0a80
namespace f4m_1413b0a80 {
class NiObject {
public:
    bool FUN_1413b0a80();

    void* vtable;
};

bool NiObject::FUN_1413b0a80()
{
    return vtable != 0;
}
}   // namespace f4m_1413b0a80

// @f4 0x1413b0a90
namespace f4m_1413b0a90 {
namespace BSScript {
struct StaticFunctionTag;
}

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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413b04b0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b04b0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b0a90

// @f4 0x1413b0af0
namespace f4m_1413b0af0 {
class BGSMessage;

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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413b0560(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSMessage, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b0560(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSMessage, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b0af0

// @f4 0x1413b0b50
namespace f4m_1413b0b50 {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_142936bcc(void (*function)());
int32_t FUN_142704000(void* object, ArgumentBlock* block);
void* FUN_142704060(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* FUN_1426ef030(void* object);
uint64_t FUN_1413b0640(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_1413b0b50(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = FUN_142704000(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(FUN_1426ef030(FUN_142704060(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(DAT_142b57d10);
        }
        name = &DAT_1458d4170;
    }
    return FUN_1413b0640(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413b0b50

// @f4 0x1413b0e50
namespace f4m_1413b0e50 {
class BGSMessage;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned FUN_142704000(Stack *, const StackFrame *);
extern Variable *FUN_142704060(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned FUN_1404de1a0(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8>
struct NativeFunction9 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
typedef BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float,
                                  float, float, float, float, float>
    DispatchFunction;
extern bool FUN_1413b0820(Variable &, DispatchFunction::Callback, float, float,
                          float, float, float, float, float, float, float,
                          IVirtualMachine &, unsigned, Variable &);

static inline float readFloat(const Variable *argument) {
  float value;
  if (FUN_1404de1a0(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(FUN_142704060(frame.parent, &frame, index, page))
             : 0.0f;
}
// src: RTTI, native dispatch slot 22 of the BGSMessage specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = FUN_142704000(frame.parent, &frame);
  float first = unpack(frame, 0, page);
  float second = unpack(frame, 1, page);
  float third = unpack(frame, 2, page);
  float fourth = unpack(frame, 3, page);
  float fifth = unpack(frame, 4, page);
  float sixth = unpack(frame, 5, page);
  float seventh = unpack(frame, 6, page);
  float eighth = unpack(frame, 7, page);
  float ninth = unpack(frame, 8, page);
  return FUN_1413b0820(base, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, vm, stackID, result);
}
}   // namespace f4m_1413b0e50
