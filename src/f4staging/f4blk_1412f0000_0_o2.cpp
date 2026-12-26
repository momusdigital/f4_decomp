// src/f4staging/f4blk_1412f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"

// @f4 0x1412f0010
namespace f4m_1412f0010 {
// Applies the arguments.  src: reasoned name
extern "C" void FUN_1412f8070(void* a1, void* a2);

// The argument block.  src: reasoned name
struct Args
{
    void* m_p0;
    void* m_p1;
    void* m_p2;
    void* m_p3;
    void* m_p4;
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x10];
};

// Applies the six arguments.
// src: reasoned name
void FUN_1412f0010(Self* self, void* a2, void* a3, void* a4, void* a5, void* a6)
{
    Args args;
    args.m_p0 = a2;
    args.m_p1 = a3;
    args.m_p2 = a4;
    args.m_p3 = a5;
    args.m_p4 = a6;

    Args* p = &args;
    FUN_1412f8070((char*)self + 0x10, &p);
}
}   // namespace f4m_1412f0010

// @f4 0x1412f01c0
namespace f4m_1412f01c0 {
// src: PC_PDB_2019 0x1412f01c0
// <lambda_39ffcfa6da85b565c1035d777af94bf4>::operator()
// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp

class TESObjectREFR;
class BSScrapArrayAllocator;

namespace BSScript {
class Variable;
class TypeInfo;
}

struct LambdaContext {
    TESObjectREFR* ref;
    void* type;
    bool* flag;
};

template <class T, class A>
struct BSTArray {
    uint64_t reserved;
    T* data;
    bool SetSize(unsigned int count);
    T& operator[](unsigned int i) { return data[i]; }
};

bool FUN_1412f01c0(LambdaContext* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs);

extern "C" void FUN_1412f1100(BSScript::Variable* result, TESObjectREFR* ref, void* type);
extern "C" __declspec(thread) int DAT_146a8c9c0;

namespace BSScript {

class TypeInfo {
public:
    enum RawType { Bool = 5 };
    RawType GetRawType() const;
    union {
        uint64_t bits;
        struct { uint32_t rawType; uint32_t padding; };
    };
};

class Variable {
public:
    void Swap(Variable& other) {
        TypeInfo t = type;
        type = other.type;
        other.type = t;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
private:
    void Cleanup();
    friend bool f4m_1412f01c0::FUN_1412f01c0(LambdaContext*, BSTArray<Variable, BSScrapArrayAllocator>*);
    TypeInfo type;
    uint64_t value;
};

} // namespace BSScript

// src: PC_PDB_2019 0x1412f01c0
bool FUN_1412f01c0(LambdaContext* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs)
{
    struct SavedValue { int value; };
    SavedValue saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 18;
    struct ArgsHolder { BSTArray<BSScript::Variable, BSScrapArrayAllocator>* ptr; };
    ArgsHolder args = { arArgs };
    args.ptr->SetSize(2);

    BSScript::Variable v;
    FUN_1412f1100(&v, self->ref, self->type);
    v.Swap((*args.ptr)[0]);
    v.Cleanup();
    const bool flag = *self->flag;

    const uint64_t zero = 0;
    BSScript::TypeInfo boolType;
    boolType.bits = zero;
    boolType.rawType = BSScript::TypeInfo::Bool;
    v.value = zero;
    v.type = boolType;
    if (v.type.GetRawType() == BSScript::TypeInfo::Bool)
        v.value = flag ? 1 : 0;
    v.Swap((*args.ptr)[1]);
    v.Cleanup();

    DAT_146a8c9c0 = saved.value;
    return true;
}
}   // namespace f4m_1412f01c0

// @f4 0x1412f0300
namespace f4m_1412f0300 {
struct StreamBuffer_1412f0300
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint64_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual int Write(uint64_t size, const void* data);     // slot 5
    uint32_t FUN_140466520(uint64_t size);

    bool Put(uint64_t& value)
    {
        int error;
        if (buffered && buffer)
        {
            error = FUN_140466520(8);
            if (!error)
            {
                StreamBuffer_1412f0300* b = buffer;
                *b->cursor = value;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(8, &value);
        }
        return error == 0;
    }

    uint64_t pad08;
    StreamBuffer_1412f0300* buffer;     // 0x10
    bool buffered;                      // 0x18
};

class Source_1412f0300
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual uint64_t Convert(void* object);     // slot 8
};

struct Writer_1412f0300
{
    BSStorage* stream;          // 0x00
    Source_1412f0300* source;   // 0x08

    int FUN_1412f0300(void** object);
};

int Writer_1412f0300::FUN_1412f0300(void** object)
{
    uint64_t value = source->Convert(*object);
    return stream->Put(value);
}
}   // namespace f4m_1412f0300

// @f4 0x1412f03b0
namespace f4m_1412f03b0 {
// src: PC_PDB_2019 0x1412f03b0

struct Provider1412f03b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator1412f03b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context1412f03b0 {
    Provider1412f03b0* provider;
    Validator1412f03b0* validator;
};

struct ErrorCapture1412f03b0 {
    void* vtable;
    void** capturedPtr;
};

struct Message1412f03b0 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString1412f03b0 {
    void* data;
};

struct ErrorHandler1412f03b0 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture1412f03b0* capture, uint32_t flags);
    long refCount;
};

struct Global1412f03b0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler1412f03b0* handler;
};

extern Global1412f03b0* DAT_1458d3308;
extern "C" char DAT_142d8ebc0[];

void FUN_14270a120(ErrorCapture1412f03b0* capture);
void FUN_141b41ca0(ErrorString1412f03b0* message);
void FUN_141b41e60(ErrorString1412f03b0* message);
void FUN_14270a140(ErrorCapture1412f03b0* capture);

bool FUN_1412f03b0(Context1412f03b0* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler1412f03b0* handler = 0;
        ErrorHandler1412f03b0* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message1412f03b0 msg;
        msg.m_captured = &captured;
        FUN_14270a120((ErrorCapture1412f03b0*)&msg.m_vtable);
        msg.m_vtable = DAT_142d8ebc0;
        msg.m_functor = &msg.m_captured;
        FUN_141b41ca0((ErrorString1412f03b0*)&msg.m_msg);

        handler->report((ErrorCapture1412f03b0*)&msg.m_vtable, 2);

        FUN_141b41e60((ErrorString1412f03b0*)&msg.m_msg);
        FUN_14270a140((ErrorCapture1412f03b0*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_1412f03b0

// @f4 0x1412f04e0
namespace f4m_1412f04e0 {
extern "C" {
    extern const char DAT_142d8e9e0[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_1412f04e0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_1412f04e0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_1412f04e0(void*** a, void* dst) {
    _FmtBuf_1412f04e0 b;
    FUN_140550b00(&b, DAT_142d8e9e0, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_1412f04e0

// @f4 0x1412f0570
namespace f4m_1412f0570 {
uint64_t FUN_1426ec110(uint64_t);
uint64_t FUN_141b42170(uint64_t);
uint64_t FUN_1412ee380(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142710cc0(uint64_t, uint64_t);

extern unsigned char DAT_142d8ea38[];

uint32_t FUN_1412f0570(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t callResult1 = FUN_1426ec110(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (callResult1 != value3) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult2 = FUN_141b42170(value4);
    if (static_cast<uint32_t>(callResult2) == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult3 = FUN_1412ee380(value8, reinterpret_cast<uintptr_t>(DAT_142d8ea38), value7, arg2, value6);
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult3 = FUN_142710cc0(value7, value6);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return 1;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1412ee380(value11, reinterpret_cast<uintptr_t>(DAT_142d8ea38), value10, arg2, value9);
    return 1;
}
}   // namespace f4m_1412f0570

// @f4 0x1412f06f0
namespace f4m_1412f06f0 {
struct Args {
    void* fn;
    uint64_t* a1;
    uint64_t* a2;
    uint64_t* a3;
    uint32_t* a4;
    uint32_t* a5;
    uint32_t* a6;
    uint32_t* a7;
    uint8_t* a8;
};

struct Target {
};

extern "C" void FUN_1412f3800(void* target, void* fn, void** args);

static inline void Dispatch(void* target, void* fn, uint64_t a1, uint64_t a2, uint64_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint8_t a8)
{
    void* ptrs[8];
    ptrs[0] = &a1;
    ptrs[1] = &a2;
    ptrs[2] = &a3;
    ptrs[3] = &a4;
    ptrs[4] = &a5;
    ptrs[5] = &a6;
    ptrs[6] = &a7;
    ptrs[7] = &a8;
    FUN_1412f3800(target, fn, ptrs);
}

void FUN_1412f06f0(Args* args, void** obj)
{
    Dispatch((uint8_t*)(*obj) + 8, args->fn, *args->a1, *args->a2, *args->a3, *args->a4, *args->a5, *args->a6, *args->a7, *args->a8);
}
}   // namespace f4m_1412f06f0

// @f4 0x1412f0810
namespace f4m_1412f0810 {
struct Target_1412f0810 {
    char pad[8];
    void* object;
};

struct Closure_1412f0810 {
    void* target;                     // 0x00
    uint64_t* a0;                   // 0x08
    uint64_t* a1;                   // 0x10
    uint64_t* a2;                   // 0x18
    uint32_t* a3;                   // 0x20
    uint32_t* a4;                   // 0x28
    uint32_t* a5;                   // 0x30
    uint32_t* a6;                   // 0x38
    uint8_t* a7;                    // 0x40
};

void FUN_1412f8680(void* object, void* context, void** args) throw();

void FUN_1412f0810(Closure_1412f0810* closure, Target_1412f0810** self)
{
    uint8_t v7 = *closure->a7;
    uint32_t v6 = *closure->a6;
    uint32_t v5 = *closure->a5;
    uint32_t v4 = *closure->a4;
    uint32_t v3 = *closure->a3;
    uint64_t v2 = *closure->a2;
    uint64_t v1 = *closure->a1;
    uint64_t v0 = *closure->a0;
    void* args[8] = { &v0, &v1, &v2, &v3, &v4, &v5, &v6, &v7 };
    FUN_1412f8680(&(*self)->object, closure->target, args);
}
}   // namespace f4m_1412f0810

// @f4 0x1412f0900
namespace f4m_1412f0900 {
struct Object
{
    void* unknown000;
    void** unknown008;
    void** unknown010;
    uint8_t* unknown018;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void FUN_1412f3a10(uint64_t value, void* objectValue, ArgList* args);

void FUN_1412f0900(Object* object, const uint64_t& context)
{
    uint8_t flag = *object->unknown018;
    void* value8;
    void* value10;
    value10 = *object->unknown010;
    value8 = *object->unknown008;
    uint64_t target = context + 8;
    void* base = object->unknown000;
    ArgList args;
    args.unknown000 = &value8;
    args.unknown008 = &value10;
    args.unknown010 = &flag;
    FUN_1412f3a10(target, base, &args);
}
}   // namespace f4m_1412f0900

// @f4 0x1412f0990
namespace f4m_1412f0990 {
struct Object
{
    void* unknown000;
    void** unknown008;
    void** unknown010;
    uint8_t* unknown018;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void FUN_1412f8790(uint64_t value, void* objectValue, ArgList* args);

void FUN_1412f0990(Object* object, const uint64_t& context)
{
    uint8_t flag = *object->unknown018;
    void* value8;
    void* value10;
    value10 = *object->unknown010;
    value8 = *object->unknown008;
    uint64_t target = context + 8;
    void* base = object->unknown000;
    ArgList args;
    args.unknown000 = &value8;
    args.unknown008 = &value10;
    args.unknown010 = &flag;
    FUN_1412f8790(target, base, &args);
}
}   // namespace f4m_1412f0990

// @f4 0x1412f0a40
namespace f4m_1412f0a40 {
// The hash source referenced by the first argument.  src: reasoned name
struct HashSource {
    void* data;  // +0x00
};

// The object holding the hash table.  src: reasoned name
struct HashTableOwner {
    void* table;  // +0x00
};

// The table object itself.  src: reasoned name
struct HashTable {
    char pad00[0x10];
    char base;        // +0x10
    char pad11[0x1F];
    void* buckets;    // +0x30
};

// Computes the hash of the source value.  src: reasoned name
extern "C" void FUN_141b10830(uint32_t* hash, void* value, uint32_t seed);

// Looks the hash up in the table.  src: reasoned name
extern "C" void FUN_1412f4d80(void* table, void* buckets, uint32_t hash,
                              void* source, bool* result);

// Looks up the first argument's value in the second argument's table.
// src: reasoned name
void FUN_1412f0a40(void** sourceRef, void** tableRef)
{
    HashSource* source = static_cast<HashSource*>(*sourceRef);
    HashTable* table = static_cast<HashTable*>(*tableRef);

    uint32_t hash;
    FUN_141b10830(&hash, source->data, 0);

    bool result;
    FUN_1412f4d80(&table->base, table->buckets, hash, source, &result);
}
}   // namespace f4m_1412f0a40

// @f4 0x1412f0af0
namespace f4m_1412f0af0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Context1412f0af0 {
    uint8_t unk00[0x20];
    void* owner;  // 20
};

void* FUN_1404345b0(void* source) throw();

struct Target1412f0af0 {
    uint8_t unk00[0x10];
    struct Queue {
        void FUN_1412f6150(const void* job) throw();

        // Queues a job given as a callable.
        template <class Fn> void Push(const Fn& job) { FUN_1412f6150(&job); }
    } queue;  // 10
};

// The values this callback was given: the context, a pointer passed on as is, then values by address.
struct Callback1412f0af0 {
    Context1412f0af0* context;   // 00
    void* extra;                 // 08
    uint64_t* first;             // 10
    uint64_t* second;            // 18
    uint64_t* third;             // 20
    uint8_t* flagA;              // 28
    uint8_t* flagB;              // 30
    uint8_t* flagC;              // 38
    uint8_t* flagD;              // 40
    void* source;                // 48

    void FUN_1412f0af0(Target1412f0af0*& target);
};

// Copies the captured values and queues a job holding them (copies by address, the rest by value) on the target,
// with the thread's allocation context set to 0x12 meanwhile.
void Callback1412f0af0::FUN_1412f0af0(Target1412f0af0*& target)
{
    void* owner = context->owner;
    Target1412f0af0* destination = target;
    void* result = FUN_1404345b0(source);
    uint8_t d = *flagD;
    uint8_t c = *flagC;
    uint8_t b = *flagB;
    uint8_t a = *flagA;
    uint64_t t = *third;
    uint64_t s = *second;
    uint64_t f = *first;
    void* forwarded = extra;
    uint32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    destination->queue.Push([&f, &s, &t, &a, &b, &c, &d, owner, forwarded, result]() {
        // The job's work runs in its own function; this body only names the captures.
        (void)f, (void)s, (void)t, (void)a, (void)b, (void)c, (void)d, (void)owner, (void)forwarded, (void)result;
    });
    DAT_146a8c9c0 = previous;
}
}   // namespace f4m_1412f0af0

// @f4 0x1412f0c20
namespace f4m_1412f0c20 {
struct CombatOwner { void* head[4]; void* field20; };
struct EffectList { void* header[2]; char items[1]; };

struct EffectClosure {
    void* first;
    void** third;
    void* ownerField;
    void* second;
    EffectClosure(void* a, void** b, void* c, void* d) : first(a), third(b), ownerField(c), second(d) {}
};

void FUN_1412f5990(void* items, const EffectClosure& fn);

// src: PC_PDB_2019 0x1412f0c20
struct CombatLambda {
    CombatOwner* owner;
    void* second;
    void* first;
    void** third;
    void operator()(EffectList** apEffectList) const;
};

void CombatLambda::operator()(EffectList** apEffectList) const
{
    EffectList* list = *apEffectList;
    void* ownerField = owner->field20;
    void* thirdValue = *third;
    void* secondCopy = second;
    void* firstCopy = first;
    const uint32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    const EffectClosure inner(firstCopy, &thirdValue, ownerField, secondCopy);
    FUN_1412f5990(list->items, inner);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1412f0c20

// @f4 0x1412f0d40
namespace f4m_1412f0d40 {
// A string backed by a fixed 0x400-byte buffer.  src: reasoned name
struct FixedString
{
    char m_buffer[0x400];   // +0x000
    const char* m_pData;    // +0x400
    uint16_t m_uiSize;      // +0x408
    uint16_t m_uiCapacity;  // +0x40a
};

// The object whose name is formatted into the text.  src: reasoned name
struct NamedObject
{
    const char* m_pName;  // +0x00
};

extern "C" void FUN_140550b00(FixedString* apString, const char* apFormat, ...);
extern "C" BSFixedString* FUN_141b41e70(BSFixedString* apDest, const char* apString);
extern "C" char DAT_142c4bb83[];

// Formats "<name>Combat Events:" into the fixed buffer and assigns it to the
// destination string.  src: reasoned name
BSFixedString* GetCombatEvents(NamedObject* self, BSFixedString* apDest)
{
    FixedString text;
    text.m_pData = 0;
    text.m_uiSize = 0;
    text.m_uiCapacity = 0;

    FUN_140550b00(&text, "%sCombat Events:", self->m_pName);

    const char* pText = text.m_pData;
    if (!pText)
        pText = DAT_142c4bb83;

    return FUN_141b41e70(apDest, pText);
}
}   // namespace f4m_1412f0d40

// @f4 0x1412f0dd0
namespace f4m_1412f0dd0 {
void FUN_1412f7e50(char*, void*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412f0dd0(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
        char* f20;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f8 = arg1;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : DAT_142c4bb83;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f10 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f18 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f20 = value7;
        FUN_1412f7e50((value1 + 0x10), &out1, value3, value1);
    }
    return 1;
}
}   // namespace f4m_1412f0dd0

// @f4 0x1412f0e70
namespace f4m_1412f0e70 {
void FUN_1412f7290(char*, void*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412f0e70(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
        char* f20;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f8 = arg1;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : DAT_142c4bb83;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f10 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f18 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f20 = value7;
        FUN_1412f7290((value1 + 0x10), &out1, value3, value1);
    }
    return 1;
}
}   // namespace f4m_1412f0e70

// @f4 0x1412f0f10
namespace f4m_1412f0f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142c4bb83[];
void FUN_1412f8070(void*, void*, void*, void*);

int FUN_1412f0f10(Object2* apArg1, void* apArg2, Object* apArg3)
{
    StackObj20 tmp;
    void* tmp2;
    if (apArg3->m0 != 0)
    {
        Object4* value = apArg3->m0;
        Object3* value2 = apArg1->m0;
        tmp.m8 = apArg2;
        void* value3 = value2->m40;
        tmp.m0 = (value2->m40 != 0 ? (void*)(value2->m40) : (void*)(DAT_142c4bb83));
        tmp.m10 = apArg1->m8;
        tmp.m18 = apArg1->m10;
        tmp.m20 = apArg1->m18;
        tmp2 = &tmp;
        FUN_1412f8070(&value->m10, &tmp2, value3, value);
    }
    return 1;
}
}   // namespace f4m_1412f0f10

// @f4 0x1412f0f90
namespace f4m_1412f0f90 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1412f0f90(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412f0f90
