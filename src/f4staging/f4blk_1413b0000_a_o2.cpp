// src/f4staging/f4blk_1413b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x1413ba040
namespace f4m_1413ba040 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual Object2* vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
};

struct StackObj20
{
    void* m0; // +0x0
    const char* m8; // +0x8
};

extern unsigned char DAT_142d8dce0[];
extern void* DAT_1458d3308;
void* FUN_141342e30(void*, void*, void*);
void* FUN_141374820(void*, int, void*);
void* FUN_141b41ca0(void*);
void* FUN_141b41e60(void*);
void* FUN_1426ec110(void*);
void* FUN_14270a120(void*);
void* FUN_14270a140(void*);

void FUN_1413ba040(Object* apArg1, int apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    void* result = FUN_141374820(DAT_1458d3308, apArg2, apArg3);
    if (result != 0)
    {
        if (apArg5 != 0)
        {
            void* result2 = FUN_1426ec110(apArg5);
            FUN_141342e30(result, apArg4, result2);
            return;
        }
        Object2* result4 = (Object2*)apArg1->vf51();
        void* result5 = result4->vf6();
        FUN_141342e30(result, apArg4, result5);
    }
    else
    {
        FUN_14270a120(&tmp);
        tmp.m0 = DAT_142d8dce0;
        tmp.m8 = "Script profiling is disabled - profiling request ignored";
        FUN_141b41ca0(tmp2);
        apArg1->vf60(&tmp, apArg2, 1);
        FUN_141b41e60(tmp2);
        FUN_14270a140(&tmp);
    }
}
}   // namespace f4m_1413ba040

// @f4 0x1413ba130
namespace f4m_1413ba130 {
// Papyrus Debug.Trace native (name is context only). Severity 0 to 2 goes to the VM trace log;
// anything higher reports an out-of-range error through the VM first.

extern char DAT_143818dc0;        // trace enable flag
extern void *DAT_1458d3308;       // VM singleton pointer
extern char DAT_142d8dfc8;        // error message vtable

struct CachedErrorMessage {
    void *vtable;                 // +0x00
    char *message;                // +0x08
};

struct StringTemporary {
    void *field_00;
};

typedef void (*LogErrorFunction)(void *virtualMachine, CachedErrorMessage *message, uint32_t stackId, uint32_t category);

int FUN_1400431d0(char *buffer, size_t size, const char *format, ...);
void FUN_14270a120(CachedErrorMessage *object);
void FUN_14270a140(CachedErrorMessage *object);
void FUN_141b41ca0(StringTemporary *string);
void FUN_141b41e60(StringTemporary *string);
const char *FUN_141b41fe0(const void *text);
void FUN_1413bdec0(void *virtualMachine, const char *message, uint32_t severity);

void FUN_1413ba130(void *virtualMachine, uint32_t stackId, void *unused, const void *text, uint32_t severity)
{
    if (DAT_143818dc0 != 0) {
        if (severity >= 3) {
            char buffer[0x80];
            FUN_1400431d0(buffer, 0x80, "Trace error severity is out of range: %u", severity);
            CachedErrorMessage errorMessage;
            FUN_14270a120(&errorMessage);
            errorMessage.vtable = &DAT_142d8dfc8;
            errorMessage.message = buffer;
            StringTemporary messageName;
            FUN_141b41ca0(&messageName);
            void **vtable = *reinterpret_cast<void ***>(virtualMachine);
            reinterpret_cast<LogErrorFunction>(vtable[60])(virtualMachine, &errorMessage, stackId, 2);
            FUN_141b41e60(&messageName);
            FUN_14270a140(&errorMessage);
        } else {
            const char *message = FUN_141b41fe0(text);
            FUN_1413bdec0(DAT_1458d3308, message, severity);
        }
    }
}
}   // namespace f4m_1413ba130

// @f4 0x1413ba220
namespace f4m_1413ba220 {
extern char DAT_143818dc0;
extern char DAT_142d8dfc8;
extern void* DAT_1458d3308;

struct CachedErrorMessage {
    void* vtable;
    char* text;
};

struct StaticFunctionTag;

struct VirtualMachine {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void TraceStack(const CachedErrorMessage& message, unsigned int stackId, int severity);
};

int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b41ca0(BSFixedString* temp);
void FUN_141b41e60(BSFixedString* temp);
const char* FUN_141b41fe0(const BSFixedString* text);
void FUN_1413bdec0(void* gameVM, const char* text, unsigned int severity);
void FUN_141374150(void* gameVM, unsigned int stackId, int flag);

// Papyrus native body: traces a message through the game VM, or traces a range error when the severity is 3 or more.
void FUN_1413ba220(VirtualMachine* virtualMachine, unsigned int stackId, StaticFunctionTag* tag, const BSFixedString* text, unsigned int severity)
{
    if (DAT_143818dc0 != 0) {
        if (severity >= 3) {
            char buffer[0x80];
            FUN_1400431d0(buffer, 0x80, "Trace error severity is out of range: %u", severity);
            CachedErrorMessage message;
            FUN_14270a120(&message);
            message.vtable = &DAT_142d8dfc8;
            message.text = buffer;
            BSFixedString temp;
            FUN_141b41ca0(&temp);
            virtualMachine->TraceStack(message, stackId, 2);
            FUN_141b41e60(&temp);
            FUN_14270a140(&message);
        } else {
            const char* plainText = FUN_141b41fe0(text);
            FUN_1413bdec0(DAT_1458d3308, plainText, severity);
            FUN_141374150(DAT_1458d3308, stackId, 1);
        }
    }
}
}   // namespace f4m_1413ba220

// @f4 0x1413ba320
namespace f4m_1413ba320 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, uint32_t);
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142d8dce0[];
extern unsigned char DAT_142d8dfc8[];
extern unsigned char DAT_143818dc0;
void* FUN_1400431d0(void*, int, const char*, uint32_t);
void* FUN_141b41ca0(void*);
void* FUN_141b41e60(void*);
void* FUN_141b41fe0(void*, int, void*, void*);
void* FUN_14270a120(void*);
void* FUN_14270a140(void*);

void FUN_1413ba320(Object* apArg1, int apArg2, void* apArg3, void* apArg4, uint32_t apArg5)
{
    unsigned char tmp[128];
    StackObj20 tmp2;
    unsigned char tmp3[16];
    if (DAT_143818dc0 != 0)
    {
        if (apArg5 >= 3)
        {
            FUN_1400431d0(tmp, 0x80, "Trace error severity is out of range: %u", apArg5);
            FUN_14270a120(&tmp2);
            tmp2.m0 = DAT_142d8dfc8;
            tmp2.m8 = tmp;
            FUN_141b41ca0(tmp3);
            apArg1->vf60(&tmp2, apArg2, 2);
            FUN_141b41e60(tmp3);
            FUN_14270a140(&tmp2);
            return;
        }
        void* result7 = FUN_141b41fe0(apArg4, apArg2, apArg3, apArg4);
        FUN_14270a120(&tmp2);
        tmp2.m8 = result7;
        tmp2.m0 = DAT_142d8dce0;
        FUN_141b41ca0(tmp3);
        apArg1->vf60(&tmp2, apArg2, apArg5);
        FUN_141b41e60(tmp3);
        FUN_14270a140(&tmp2);
    }
}
}   // namespace f4m_1413ba320

// @f4 0x1413ba570
namespace f4m_1413ba570 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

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

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

// Dispatch tables of the BSScript native function classes used by the Debug script.
extern const void* const DAT_142d9a5f8[]; // NativeFunction0<StaticFunctionTag, void>
extern const void* const DAT_142d9a6d8[]; // NativeFunction1<StaticFunctionTag, void, const BSFixedString&>
extern const void* const DAT_142d9c0d8[]; // NativeFunction1<StaticFunctionTag, bool, const BSFixedString&>
extern const void* const DAT_142d9c198[]; // NativeLatentFunction1<StaticFunctionTag, float, const BSFixedString&>
extern const void* const DAT_142d9c448[]; // NativeFunction1<StaticFunctionTag, void, bool>
extern const void* const DAT_142d9c548[]; // NativeFunction0<StaticFunctionTag, BSFixedString>
extern const void* const DAT_142d9c8a8[]; // NativeFunction2<StaticFunctionTag, void, const BSFixedString&, unsigned int>
extern const void* const DAT_142d9c998[]; // NativeFunction3<StaticFunctionTag, bool, const BSFixedString&, const BSFixedString&, unsigned int>

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

// Out-of-line constructors of the functions whose parameter is a script object type.
NativeFunction* FUN_1413bc750(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* FUN_1413bc550(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* FUN_1413bc650(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* FUN_1413bca40(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);

// Native implementations of the Debug script functions.
void FUN_1413b9130();
void FUN_1413b91f0();
void FUN_1413b92a0();
void DAT_1413b9350();
void FUN_1413b9370();
void FUN_1413b9570();
void DAT_1413b9650();
void DAT_1413b9670();
void FUN_1413b9690();
void DAT_1413b9830();
void FUN_1413b9850();
void FUN_1413b9880();
void FUN_1413b98b0();
void FUN_1413b98e0();
void FUN_1413b9920();
void DAT_1413b9960();
void DAT_1413b9980();
void DAT_1413b99a0();
void DAT_1413bbae0();
void FUN_1413b99b0();
void FUN_1413b9b80();
void FUN_1413b9c20();
void FUN_1413b9ee0();
void FUN_1413b9fa0();
void FUN_1413ba040();
void FUN_1413ba130();
void FUN_1413ba220();
void FUN_1413ba320();
void FUN_1413ba460();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, true, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction3(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second, ScriptType::Kind third)
{
    FUN_14270da50(function, name, scriptClass, true, 3);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    function->parameters[2].type = ScriptType(third);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* NewFunction3(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second, ScriptType::Kind third)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructFunction3(function, name, scriptClass, callback, dispatch, result, first, second, third)
        : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

// Registers the native functions of the Debug script with the virtual machine.
void FUN_1413ba570(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction1("CenterOnCell", "Debug", FUN_1413b9130, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("CenterOnCellAndWait", "Debug", FUN_1413b91f0, DAT_142d9c0d8,
                                                 DAT_142d9c198, ScriptType::kFloat, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("PlayerMoveToAndWait", "Debug", FUN_1413b92a0, DAT_142d9c0d8,
                                                 DAT_142d9c198, ScriptType::kFloat, ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("CloseUserLog", "Debug", DAT_1413b9350, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "CloseUserLog", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413bc750, "DumpAliasData", "Debug", FUN_1413b9370, machine));
    machine->SetCallableFromTasklets("Debug", "DumpAliasData", true);
    machine->BindNativeMethod(
        NewObjectFunction(FUN_1413bc550, "DumpEventRegistrations", "Debug", FUN_1413b9570, machine));
    machine->SetCallableFromTasklets("Debug", "DumpEventRegistrations", true);
    machine->BindNativeMethod(NewFunction1("EnableAI", "Debug", DAT_1413b9650, DAT_142d9c448, ScriptType::kNone,
                                           ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableCollisions", "Debug", DAT_1413b9670, DAT_142d9c448,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableDetection", "Debug", FUN_1413b9690, DAT_142d9c448,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableMenus", "Debug", DAT_1413b9830, DAT_142d9c448,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(
        NewFunction0("GetConfigName", "Debug", FUN_1413b9850, DAT_142d9c548, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetConfigName", true);
    machine->BindNativeMethod(
        NewFunction0("GetPlatformName", "Debug", FUN_1413b9880, DAT_142d9c548, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetPlatformName", true);
    machine->BindNativeMethod(
        NewFunction0("GetVersionNumber", "Debug", FUN_1413b98b0, DAT_142d9c548, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetVersionNumber", true);
    machine->BindNativeMethod(NewFunction1("MessageBox", "Debug", FUN_1413b98e0, DAT_142d9a6d8, ScriptType::kNone,
                                           ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("Notification", "Debug", FUN_1413b9920, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("OpenUserLog", "Debug", DAT_1413b9960, DAT_142d9c0d8,
                                           ScriptType::kBoolean, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "OpenUserLog", true);
    machine->BindNativeMethod(NewFunction0("QuitGame", "Debug", DAT_1413b9980, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction1("SetGodMode", "Debug", DAT_1413b99a0, DAT_142d9c448, ScriptType::kNone,
                                           ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413bc650, "ShowRefPosition", "Debug", DAT_1413bbae0, machine));
    machine->BindNativeMethod(NewFunction1("StartScriptProfiling", "Debug", FUN_1413b99b0, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "StartScriptProfiling", true);
    machine->BindNativeMethod(
        NewFunction0("StartStackProfiling", "Debug", FUN_1413b9b80, DAT_142d9a5f8, ScriptType::kNone));
    machine->SetCallableFromTasklets("Debug", "StartStackProfiling", true);
    machine->BindNativeMethod(
        NewObjectFunction(FUN_1413bca40, "StartStackRootProfiling", "Debug", FUN_1413b9c20, machine));
    machine->SetCallableFromTasklets("Debug", "StartStackRootProfiling", true);
    machine->BindNativeMethod(NewFunction1("StopScriptProfiling", "Debug", FUN_1413b9ee0, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "StopScriptProfiling", true);
    machine->BindNativeMethod(
        NewFunction0("StopStackProfiling", "Debug", FUN_1413b9fa0, DAT_142d9a5f8, ScriptType::kNone));
    machine->SetCallableFromTasklets("Debug", "StopStackProfiling", true);
    machine->BindNativeMethod(
        NewObjectFunction(FUN_1413bca40, "StopStackRootProfiling", "Debug", FUN_1413ba040, machine));
    machine->SetCallableFromTasklets("Debug", "StopStackRootProfiling", true);
    machine->BindNativeMethod(NewFunction2("Trace", "Debug", FUN_1413ba130, DAT_142d9c8a8, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "Trace", true);
    machine->BindNativeMethod(NewFunction2("TraceFunction", "Debug", FUN_1413ba220, DAT_142d9c8a8,
                                           ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceFunction", true);
    machine->BindNativeMethod(NewFunction2("TraceStack", "Debug", FUN_1413ba320, DAT_142d9c8a8, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceStack", true);
    machine->BindNativeMethod(NewFunction3("TraceUser", "Debug", FUN_1413ba460, DAT_142d9c998,
                                           ScriptType::kBoolean, ScriptType::kString, ScriptType::kString,
                                           ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceUser", true);

    context.Leave();
}
}   // namespace f4m_1413ba570
