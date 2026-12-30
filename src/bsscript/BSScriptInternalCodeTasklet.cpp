// Functions of bsscript/BSScriptInternalCodeTasklet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include <utility>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include "shared/Caller.h"
#include "shared/FixedString.h"
#include "shared/InternedString.h"
#include "shared/Machine.h"
#include "shared/MessageObject.h"
#include "shared/RefStub.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/StringHandle.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "shared/StreamBuffer.h"
#include "shared/BSBitReader.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"

// @f4 0x14276e230  bsscript/BSScriptInternalCodeTasklet.cpp:76
namespace ns_BSScript_Internal_CodeTasklet_ctor {
namespace BSScript
{
    class ErrorLogger;
    class IVirtualMachine;

    namespace Internal
    {
        class CodeTasklet;
    }

    // src: modding community (BSIntrusiveRefCounted)
    class BSIntrusiveRefCounted
    {
    public:
        BSIntrusiveRefCounted() : refCount(0) {}

        long refCount;  // 00
    };

    // src: RTTI (BSScript::Stack); only the field this function needs
    class Stack
    {
    public:
        char pad0[0x88];
        Internal::CodeTasklet* owningTasklet;  // 88
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CodeTasklet)
        class CodeTasklet : public BSIntrusiveRefCounted
        {
        public:
            enum ResumeReason
            {
                kNotResuming = 0,
                kNotResumingNoIncrement = 1,
                kInitialStart = 2
            };

            CodeTasklet(Stack* a_stack, ErrorLogger* a_errorLogger, IVirtualMachine* a_vm);
            virtual ~CodeTasklet();

            Stack* stack;                  // 10
            ErrorLogger* errorLogger;      // 18
            IVirtualMachine* vm;           // 20
            ResumeReason resumeReason;     // 28
        };

        // src: RTTI (vtable ??_7CodeTasklet@Internal@BSScript@@6B@); ctor stores itself as the stack's owning tasklet
        CodeTasklet::CodeTasklet(Stack* apStack, ErrorLogger* arVM, IVirtualMachine* arkErrorLogger) :
            stack(apStack),
            errorLogger(arVM),
            vm(arkErrorLogger),
            resumeReason(kInitialStart)
        {
            CodeTasklet* old = apStack->owningTasklet;
            if (this != old) {
                _InterlockedIncrement(&refCount);
                apStack->owningTasklet = this;
                if (old && _InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_ctor

// @f4 0x14276e2a0  bsscript/BSScriptInternalCodeTasklet.cpp:376
// Writes the object's byte field (+0x28) to a stream: straight into the stream's buffer when it is buffered,
// otherwise through the stream's virtual write. Returns true on success. Real name unknown.


class Stream;
int BSStorage_PrepareStreamBuffer(Stream* stream, size_t size);   // makes room for size bytes; 0 on success

class Stream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int WriteRaw(size_t size, const void* data);

    template <class T> int Write(const T& value)
    {
        int error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (error == 0) {
                StreamBuffer* b = buffer;
                *b->cursor = value;
                b->cursor += sizeof(T);
            }
        } else {
            error = WriteRaw(sizeof(T), &value);
        }
        return error;
    }

    char unk08[0x10 - 0x08];
    StreamBuffer* buffer;   // 10
    bool buffered;          // 18
};

struct ByteFieldOwner
{
    bool BSScript_Internal_CodeTasklet_SaveTasklet(Stream& stream);

    char unk00[0x28];
    uint8_t value;   // 28
};

bool ByteFieldOwner::BSScript_Internal_CodeTasklet_SaveTasklet(Stream& stream)
{
    uint8_t v = value;
    return stream.Write(v) == 0;
}

// @f4 0x14276e320  bsscript/BSScriptInternalCodeTasklet.cpp:386
namespace ns_BSScript_Internal_CodeTasklet_LoadTasklet {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kBegin, kCurrent, kEnd };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& value) const
    {
        T buffer;
        BSStorageDefs::ErrorCode result = Read(sizeof(T), &buffer);
        if (result == BSStorageDefs::kSuccess)
            value = buffer;
        return result;
    }
};

namespace BSScript
{
    class Stack;
    class ErrorLogger;
    class IVirtualMachine;
    namespace Internal
    {
        class VirtualMachine;
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
        };

        class CodeTasklet : public IFuncCallQuery
        {
        public:
            bool LoadTasklet(const BSStorage& storage, IVirtualMachine& vm);
        private:
            enum State : unsigned int { kStateCount = 6 };
            Stack* stack;
            VirtualMachine& vm;
            ErrorLogger& errorLogger;
            State state;
        };

        // src: PC_PDB_2019 0x14276e320
        bool CodeTasklet::LoadTasklet(const BSStorage& akStorage, IVirtualMachine&)
        {
            unsigned char savedState = 0;
            bool valid = akStorage.Read(savedState) == BSStorageDefs::kSuccess && savedState < kStateCount;
            state = static_cast<State>(savedState);
            return valid;
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_LoadTasklet

// @f4 0x14276e9e0  bsscript/BSScriptInternalCodeTasklet.cpp:85
namespace ns_BSScript_Internal_CodeTasklet_Process {
struct VirtualMachine;
struct ErrorLogger;
struct CodeTasklet;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};


// A script value: a type word and one payload word.
struct ScriptVariable
{
    union
    {
        uint64_t typeBits;
        uint32_t basicType;
    };
    uint64_t payload;

    void SetNone()
    {
        typeBits = 0;
        basicType = 0;
        payload = 0;
    }
};

// The shared "no value" variable, built on first use and released at exit.
extern ScriptVariable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*cleanup)());

inline ScriptVariable* GetNoneVariable()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.SetNone();
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return &BSScript_Variable_QNoneValue_noneVar;
}

void BSScript_Variable_Assign(ScriptVariable* destination, const ScriptVariable* source);

struct StackFrame
{
    StackFrame* previous;
    void* owningStack;
    void* owningFunction;
    void* owningType;
    uint32_t instructionPointer;
};

struct StackPage
{
    void* memory;
    uint64_t size;
};

struct Stack
{
    uint64_t referenceCount;
    void* rkPolicy;
    void* pProfilePolicy;
    uint64_t pageCapacity;
    StackPage pages[3];
    uint64_t pageCount;
    uint32_t uiFrames;
    StackFrame* pTop;
    uint32_t eState;
    uint32_t eFreezeState;
    ScriptVariable kReturnValue;
};

// Position in the packed instruction stream: a 64-bit word and a bit offset inside it.
struct BSBitReader
{
    const uint64_t* pPtr;
    uint64_t uiBitOffset;

    int32_t ReadOpcode()
    {
        uint64_t bits = *pPtr >> uiBitOffset;
        const uint64_t endOffset = uiBitOffset + 6;
        if (endOffset > 64)
        {
            bits += pPtr[1] << static_cast<uint8_t>(64 - uiBitOffset);
        }
        const int32_t opcode = static_cast<int32_t>(bits) & 0x3f;
        uiBitOffset = endOffset & 0x3f;
        pPtr += endOffset >> 6;
        return opcode;
    }
};

struct CodeTasklet
{
    const void* dispatch;
    uint64_t referenceCount;
    Stack* stack;
    VirtualMachine* machine;
    ErrorLogger* errorLogger;
    int32_t resumeReason;
    StackFrame* topFrame;
    void* frameVariables;
    uint32_t codeBitCount;
    uintptr_t codeStart;

    uint32_t GetBitPosition(const BSBitReader& reader) const
    {
        return static_cast<uint32_t>(reader.uiBitOffset) +
               (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(reader.pPtr)) - static_cast<uint32_t>(codeStart)) * 8;
    }
};

// The unknown-opcode message is built lazily from the opcode and the tasklet.
struct OpcodeErrorSource
{
    int32_t* opcode;
    CodeTasklet* tasklet;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const OpcodeErrorSource* source;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger* logger, CachedErrorMessage* error, uint32_t severity);

void BSScript_Internal_CodeTasklet_SetupFromStack(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_CompleteFunctionCall(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleIAdd(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleFAdd(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleISubtract(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleFSubtract(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleIMultiply(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleFMultiply(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleIDivide(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleFDivide(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleIMod(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleNot(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleINegate(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleFNegate(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleAssign(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleCast(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleIs(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleCompareEQ(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleCompareLT(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleCompareLTE(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleCompareGT(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleCompareGTE(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleJump(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleJumpT(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleJumpF(CodeTasklet* tasklet, BSBitReader* reader);
bool BSScript_Internal_CodeTasklet_HandleCall(CodeTasklet* tasklet, BSBitReader* reader);
bool BSScript_Internal_CodeTasklet_HandleReturn(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleStrCat(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayCreate(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayLength(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayGetElement(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArraySetElement(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayFindElement(CodeTasklet* tasklet, BSBitReader* reader, bool reverse);
void BSScript_Internal_CodeTasklet_HandleArrayFindStruct(CodeTasklet* tasklet, BSBitReader* reader, bool reverse);
void BSScript_Internal_CodeTasklet_HandleArrayAddElements(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayInsertElement(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayRemoveLastElement(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayRemoveElements(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleArrayClearElements(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleStructCreate(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleStructGet(CodeTasklet* tasklet, BSBitReader* reader);
void BSScript_Internal_CodeTasklet_HandleStructSet(CodeTasklet* tasklet, BSBitReader* reader);

void BSScript_Internal_VirtualMachine_QueueReturn(VirtualMachine* machine, Stack* stack);
void BSScript_Internal_VirtualMachine_StackIsFrozen(VirtualMachine* machine, Stack* stack);
bool BSScript_Internal_VirtualMachine_AttemptFunctionReturn(VirtualMachine* machine, Stack* stack, bool keepReturnValue, bool resumeCaller);
void BSScript_Internal_VirtualMachine_PushTask(VirtualMachine* machine, CodeTasklet* tasklet);

// Returns no value from the current function. True when a calling frame was resumed and the tasklet can go on.
inline bool ReturnNone(CodeTasklet* tasklet, BSBitReader* reader)
{
    const ScriptVariable* none = GetNoneVariable();
    bool resumed = false;
    BSScript_Variable_Assign(&tasklet->stack->kReturnValue, none);
    if (tasklet->stack->uiFrames <= 1)
    {
        BSScript_Internal_VirtualMachine_QueueReturn(tasklet->machine, tasklet->stack);
    }
    else if (BSScript_Internal_VirtualMachine_AttemptFunctionReturn(tasklet->machine, tasklet->stack, true, true))
    {
        BSScript_Internal_CodeTasklet_SetupFromStack(tasklet, reader);
        BSScript_Internal_CodeTasklet_CompleteFunctionCall(tasklet, reader);
        resumed = true;
    }
    return resumed;
}

// Runs up to 100 instructions of the tasklet's current function, then hands the tasklet back to the machine.
void BSScript_Internal_CodeTasklet_Process(CodeTasklet* tasklet)
{
    AllocationContextScope scope;
    scope.Enter(0x13);

    BSBitReader instructionStream;
    instructionStream.pPtr = 0;
    instructionStream.uiBitOffset = 0;
    BSScript_Internal_CodeTasklet_SetupFromStack(tasklet, &instructionStream);

    if (tasklet->resumeReason == 3)
    {
        BSScript_Internal_CodeTasklet_CompleteFunctionCall(tasklet, &instructionStream);
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 2)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 5)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 4)
    {
        tasklet->resumeReason = 0;
    }
    else if (tasklet->resumeReason == 1)
    {
        tasklet->resumeReason = 0;
    }

    bool keepRunning = true;
    uint32_t instructionCount = 0;
    do
    {
        const uint32_t position = tasklet->GetBitPosition(instructionStream);
        tasklet->topFrame->instructionPointer = position;
        if (tasklet->stack->eFreezeState == 1)
        {
            BSScript_Internal_VirtualMachine_StackIsFrozen(tasklet->machine, tasklet->stack);
            scope.Leave();
            return;
        }

        if (position < tasklet->codeBitCount)
        {
            int32_t opcode = instructionStream.ReadOpcode();
            switch (opcode)
            {
            case 0:
                continue;
            case 1:
                BSScript_Internal_CodeTasklet_HandleIAdd(tasklet, &instructionStream);
                continue;
            case 2:
                BSScript_Internal_CodeTasklet_HandleFAdd(tasklet, &instructionStream);
                continue;
            case 3:
                BSScript_Internal_CodeTasklet_HandleISubtract(tasklet, &instructionStream);
                continue;
            case 4:
                BSScript_Internal_CodeTasklet_HandleFSubtract(tasklet, &instructionStream);
                continue;
            case 5:
                BSScript_Internal_CodeTasklet_HandleIMultiply(tasklet, &instructionStream);
                continue;
            case 6:
                BSScript_Internal_CodeTasklet_HandleFMultiply(tasklet, &instructionStream);
                continue;
            case 7:
                BSScript_Internal_CodeTasklet_HandleIDivide(tasklet, &instructionStream);
                continue;
            case 8:
                BSScript_Internal_CodeTasklet_HandleFDivide(tasklet, &instructionStream);
                continue;
            case 9:
                BSScript_Internal_CodeTasklet_HandleIMod(tasklet, &instructionStream);
                continue;
            case 10:
                BSScript_Internal_CodeTasklet_HandleNot(tasklet, &instructionStream);
                continue;
            case 11:
                BSScript_Internal_CodeTasklet_HandleINegate(tasklet, &instructionStream);
                continue;
            case 12:
                BSScript_Internal_CodeTasklet_HandleFNegate(tasklet, &instructionStream);
                continue;
            case 13:
                BSScript_Internal_CodeTasklet_HandleAssign(tasklet, &instructionStream);
                continue;
            case 14:
                BSScript_Internal_CodeTasklet_HandleCast(tasklet, &instructionStream);
                continue;
            case 36:
                BSScript_Internal_CodeTasklet_HandleIs(tasklet, &instructionStream);
                continue;
            case 15:
                BSScript_Internal_CodeTasklet_HandleCompareEQ(tasklet, &instructionStream);
                continue;
            case 16:
                BSScript_Internal_CodeTasklet_HandleCompareLT(tasklet, &instructionStream);
                continue;
            case 17:
                BSScript_Internal_CodeTasklet_HandleCompareLTE(tasklet, &instructionStream);
                continue;
            case 18:
                BSScript_Internal_CodeTasklet_HandleCompareGT(tasklet, &instructionStream);
                continue;
            case 19:
                BSScript_Internal_CodeTasklet_HandleCompareGTE(tasklet, &instructionStream);
                continue;
            case 20:
                BSScript_Internal_CodeTasklet_HandleJump(tasklet, &instructionStream);
                continue;
            case 21:
                BSScript_Internal_CodeTasklet_HandleJumpT(tasklet, &instructionStream);
                continue;
            case 22:
                BSScript_Internal_CodeTasklet_HandleJumpF(tasklet, &instructionStream);
                continue;
            case 23:
            case 24:
            case 25:
            case 28:
            case 29:
                keepRunning = BSScript_Internal_CodeTasklet_HandleCall(tasklet, &instructionStream);
                continue;
            case 26:
                keepRunning = BSScript_Internal_CodeTasklet_HandleReturn(tasklet, &instructionStream);
                continue;
            case 27:
                BSScript_Internal_CodeTasklet_HandleStrCat(tasklet, &instructionStream);
                continue;
            case 30:
                BSScript_Internal_CodeTasklet_HandleArrayCreate(tasklet, &instructionStream);
                continue;
            case 31:
                BSScript_Internal_CodeTasklet_HandleArrayLength(tasklet, &instructionStream);
                continue;
            case 32:
                BSScript_Internal_CodeTasklet_HandleArrayGetElement(tasklet, &instructionStream);
                continue;
            case 33:
                BSScript_Internal_CodeTasklet_HandleArraySetElement(tasklet, &instructionStream);
                continue;
            case 34:
                BSScript_Internal_CodeTasklet_HandleArrayFindElement(tasklet, &instructionStream, false);
                continue;
            case 35:
                BSScript_Internal_CodeTasklet_HandleArrayFindElement(tasklet, &instructionStream, true);
                continue;
            case 40:
                BSScript_Internal_CodeTasklet_HandleArrayFindStruct(tasklet, &instructionStream, false);
                continue;
            case 41:
                BSScript_Internal_CodeTasklet_HandleArrayFindStruct(tasklet, &instructionStream, true);
                continue;
            case 42:
                BSScript_Internal_CodeTasklet_HandleArrayAddElements(tasklet, &instructionStream);
                continue;
            case 43:
                BSScript_Internal_CodeTasklet_HandleArrayInsertElement(tasklet, &instructionStream);
                continue;
            case 44:
                BSScript_Internal_CodeTasklet_HandleArrayRemoveLastElement(tasklet, &instructionStream);
                continue;
            case 45:
                BSScript_Internal_CodeTasklet_HandleArrayRemoveElements(tasklet, &instructionStream);
                continue;
            case 46:
                BSScript_Internal_CodeTasklet_HandleArrayClearElements(tasklet, &instructionStream);
                continue;
            case 37:
                BSScript_Internal_CodeTasklet_HandleStructCreate(tasklet, &instructionStream);
                continue;
            case 38:
                BSScript_Internal_CodeTasklet_HandleStructGet(tasklet, &instructionStream);
                continue;
            case 39:
                BSScript_Internal_CodeTasklet_HandleStructSet(tasklet, &instructionStream);
                continue;
            default:
            {
                ErrorLogger* logger = tasklet->errorLogger;
                OpcodeErrorSource source;
                source.opcode = &opcode;
                source.tasklet = tasklet;
                CachedErrorMessage error;
                BSScript_ICachedErrorMessage_ctor(&error);
                error.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_vftable;
                error.source = &source;
                BSFixedString_ctor(&error.cachedText);
                BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &error, 2);
                BSFixedString_dtor(&error.cachedText);
                BSScript_ICachedErrorMessage_dtor(&error);
                break;
            }
            }
        }

        // End of the function body, or an instruction that cannot be run.
        keepRunning = ReturnNone(tasklet, &instructionStream);
    } while (keepRunning && ++instructionCount < 100);

    if (keepRunning)
    {
        tasklet->topFrame->instructionPointer = tasklet->GetBitPosition(instructionStream);
        tasklet->resumeReason = 1;
        BSScript_Internal_VirtualMachine_PushTask(tasklet->machine, tasklet);
    }
    scope.Leave();
}
}   // namespace ns_BSScript_Internal_CodeTasklet_Process

// @f4 0x14276f000  bsscript/BSScriptInternalCodeTasklet.cpp:578
namespace ns_BSScript_Internal_CodeTasklet_ReturnFromFunction {
struct CodeTasklet
{
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    void* object;
    bool ReturnFromFunction(void* unused, void* arg);
};

struct Data
{
    uint8_t unk00[0x58];
    uint32_t state;
};

void BSScript_Variable_Assign(void* target);
void BSScript_Internal_VirtualMachine_QueueReturn(void* object, void* data);
bool BSScript_Internal_VirtualMachine_AttemptFunctionReturn(void* object, void* data, uint8_t flag, uint8_t extra);
void BSScript_Internal_CodeTasklet_SetupFromStack(void* context, void* arg);
void BSScript_Internal_CodeTasklet_CompleteFunctionCall(void* context, void* arg);

bool CodeTasklet::ReturnFromFunction(void* arReturnValue, void* arOutNextInstruction)
{
    BSScript_Variable_Assign((uint8_t*)this->data + 0x70);
    Data* data = (Data*)this->data;
    void* object = this->object;
    if (data->state <= 1)
    {
        BSScript_Internal_VirtualMachine_QueueReturn(object, data);
        return false;
    }
    if (BSScript_Internal_VirtualMachine_AttemptFunctionReturn(object, data, 1, 1))
    {
        BSScript_Internal_CodeTasklet_SetupFromStack(this, arOutNextInstruction);
        BSScript_Internal_CodeTasklet_CompleteFunctionCall(this, arOutNextInstruction);
        return true;
    }
    return false;
}
}   // namespace ns_BSScript_Internal_CodeTasklet_ReturnFromFunction

// @f4 0x142771950  bsscript/BSScriptInternalCodeTasklet.cpp:1105
namespace ns_BSScript_Internal_CodeTasklet_HandleAssign {
struct BSBitReader;

struct Argument
{
    uint32_t kind;
    uint32_t textLow;
    uint32_t textHigh;
};

struct Variable
{
    uint32_t type;
    uint8_t pad4[0x4];
    uint64_t value;
};

struct ZeroWord
{
    uint64_t value;
};

struct ScrapHead
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Destroy(bool external);
};

struct ScrapFunction
{
    uint64_t storageLow;
    uint64_t storageMiddle;
    uint64_t storageHigh;
    ScrapHead* head;
};

struct AssignFrame
{
    Argument destination;
    Argument source;
    Variable value;
    ScrapFunction second;
    ScrapFunction first;
    ScrapFunction third;
};

namespace BSScript
{
    namespace Internal
    {
        class CodeTasklet
        {
        public:
            void HandleAssign(BSBitReader& reader);
        };
    }
}

extern Variable BSScript_Variable_QNoneValue_noneVar;
extern uint64_t noneVar_uiValue;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern uint8_t atexit_BSScript_Variable_QNoneValue_noneVar;

int __cdecl atexit_atonexit(void (__cdecl* callback)());
uint8_t BSScript_ByteCode_Argument_ReadBitStream(Argument& argument, BSBitReader& reader,
                     unsigned int argumentBits, unsigned int indexBits);
bool BSScript_Internal_CodeTasklet_ConvertArgument(const BSScript::Internal::CodeTasklet* task,
                  const Argument& argument, Variable& value);
bool BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(BSScript::Internal::CodeTasklet* __restrict task,
                  const Argument& argument, const Variable& value,
                  bool converted, const ScrapFunction& first,
                  const ScrapFunction& second, const ScrapFunction& third);
void BSScript_Variable_Cleanup(Variable* value);
void BSFixedString_dtor(BSFixedString* text);

static inline void CleanupScrap(ScrapFunction& scrap)
{
    ScrapHead* head = scrap.head;
    if (head != 0)
        head->Destroy(head != reinterpret_cast<ScrapHead*>(&scrap));
}

static inline void DestroyArgument(Argument& argument)
{
    uint32_t kind = argument.kind;
    if (kind - 1u <= 1u || kind == 8u)
        BSFixedString_dtor(reinterpret_cast<BSFixedString*>(&argument.textLow));
}

static inline const Variable& EmptyVariable()
{
    uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if ((flags & 1u) == 0)
    {
        flags |= 1u;
        reinterpret_cast<ZeroWord*>(&BSScript_Variable_QNoneValue_noneVar)->value = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        noneVar_uiValue = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(reinterpret_cast<void (__cdecl*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar));
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

void BSScript::Internal::CodeTasklet::HandleAssign(BSBitReader& akArgStream)
{

    uint8_t* taskBytes = reinterpret_cast<uint8_t*>(this);

    AssignFrame destArg;
    reinterpret_cast<ZeroWord*>(&destArg.destination)->value = 0;
    reinterpret_cast<ZeroWord*>(&destArg.source)->value = 0;
    memset(&destArg.destination.textLow, 0, sizeof(BSFixedString));
    memset(&destArg.source.textLow, 0, sizeof(BSFixedString));

    bool destinationRead = BSScript_ByteCode_Argument_ReadBitStream(
        destArg.destination, akArgStream, taskBytes[0x3d], taskBytes[0x3e]) != 0;
    uint8_t sourceRead = BSScript_ByteCode_Argument_ReadBitStream(
        destArg.source, akArgStream, taskBytes[0x3d], taskBytes[0x3e]);

    if (sourceRead != 0 && destinationRead)
    {
        reinterpret_cast<ZeroWord*>(&destArg.value)->value = 0;
        destArg.value.type = 0;
        destArg.value.value = 0;

        bool converted = BSScript_Internal_CodeTasklet_ConvertArgument(this, destArg.source, destArg.value);
        (&destArg.third.head)[0] = 0;
        destArg.second.head = 0;
        destArg.first.head = 0;

        if (converted)
        {
            BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(this, destArg.destination, destArg.value, true,
                          destArg.first, destArg.second, destArg.third);
            CleanupScrap(destArg.first);
            CleanupScrap(destArg.second);
            CleanupScrap(destArg.third);
        }
        else
        {
            BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(this, destArg.destination, EmptyVariable(), false,
                          destArg.third, destArg.second, destArg.first);
            CleanupScrap(destArg.third);
            CleanupScrap(destArg.second);
            CleanupScrap(destArg.first);
        }

        BSScript_Variable_Cleanup(&destArg.value);
    }

    DestroyArgument(destArg.source);
    DestroyArgument(destArg.destination);
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleAssign

// @f4 0x1427735b0  bsscript/BSScriptInternalCodeTasklet.cpp:1579
namespace ns_BSScript_Internal_CodeTasklet_HandleJump {
struct CodeTasklet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk30;
    uint64_t unk28;
    uint32_t unk38;
    uint8_t bitCount;
    uint8_t unk3d;
    uint16_t unk3e;
    uint64_t unk40;
    uint64_t* table;
};

struct BSBitReader
{
    uint64_t* pPtr;
    uint64_t uiBitOffset;
};

// src: PC_PDB_2019 0x1427735b0
void BSScript_Internal_CodeTasklet_HandleJump(CodeTasklet* descriptor, BSBitReader* akArgStream)
{
    uint64_t bitCount = (&descriptor->bitCount)[0];
    uint64_t bitPos = akArgStream->uiBitOffset;
    uint64_t* words;
    words = (&akArgStream->pPtr)[0];
    uint64_t end = bitPos + bitCount;
    uint64_t value = *(words + 0) >> bitPos;

    if (end > 0x40)
    {
        uint64_t highShift = 0x40 - bitPos;
        value += words[1] << highShift;
    }

    akArgStream->uiBitOffset = end & 0x3f;
    akArgStream->pPtr = words + (end >> 6);

    uint64_t mask = (1ULL << bitCount) - 1;
    uint64_t selected = value & mask;
    uint64_t* __restrict entry = (descriptor->table) + (selected >> 6);
    BSBitReader result;
    result.pPtr = entry;
    result.uiBitOffset = 0x3f & selected;
    *akArgStream = result;
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleJump

// @f4 0x1427742e0  bsscript/BSScriptInternalCodeTasklet.cpp:1833
namespace ns_BSScript_Internal_CodeTasklet_HandleArrayLength {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountType>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{

struct ScrapFrame;
class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    TypeInfo() {}
    TypeInfo(RawType eType) : rawType(0) { rawType32 = static_cast<uint32_t>(eType); }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union
    {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Array;

class Variable
{
    friend struct ScrapFrame;
    friend class Internal::CodeTasklet;

public:
    Variable() {}

    void InitZero()
    {
        VarType.rawType = 0;
        uiValue = 0;
        VarType.rawType32 = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() {}

    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class Array
{
public:
    uint32_t refCount;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSSpinLock lock;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t uiLength;
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

template <class F>
class BSTThreadScrapFunction
{
public:
    struct ImplBase
    {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() {}
    void Init() { pImpl = 0; }
    void Destroy()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }

    char cStorage[0x18];
    ImplBase* pImpl;
};

namespace ByteCode
{

#pragma pack(push, 1)
class Argument
{
public:
    enum Type
    {
        kTypeEmpty = 0,
        kTypeString = 1,
        kTypeInteger = 2,
        kTypeFloat = 3,
        kTypeBool = 4,
        kTypeIdentifier = 5,
        kTypeLocalVar = 6,
        kTypeMemberVar = 7,
        kTypeVar = 8
    };

    union ValUnion
    {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct
        {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    void Destroy()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static bool ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapFuncs
{
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t1;
    BSScript::BSTThreadScrapFunction<void(BSScript::Variable&)> t2;
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t3;
};

struct ScrapArgs
{
    BSScript::ByteCode::Argument a1;
    BSScript::ByteCode::Argument a2;
};

namespace Internal
{

class IFuncCallQuery
{
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery
{
public:
    Stack* pStack;
    unsigned char pad18[8];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleArrayLength(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_vftable;

void BSScript_Array_dtor(BSScript::Array* apArray);
void MemoryManager_UpdateInitState(uint64_t* pkHeap, int* puiState);
void MemoryManager_Deallocate(uint64_t* pkHeap, void* pvMemory, bool bAligned);

struct CachedMessage
{
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

void BSScript_ICachedErrorMessage_ctor(void* apMessage);
void BSScript_ICachedErrorMessage_dtor(void* apMessage);
void BSFixedString_ctor(char* apText);
void BSFixedString_dtor(char* apText);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* apLogger, void* apMessage, unsigned int eSeverity);

// src: PC_PDB_2019 0x1427742e0
void BSScript::Internal::CodeTasklet::HandleArrayLength(BSBitReader& arArgStream)
{
    ScrapArgs args;
    ByteCode::Argument& destArg = args.a1;
    ByteCode::Argument& arrayArg = args.a2;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable arrayVar;
    arrayVar.InitZero();
    if (bRead && ConvertArgument(arrayArg, arrayVar))
    {
        uint32_t uiType = arrayVar.VarType.rawType32;
        if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1)))
        {
            Array* pArray = arrayVar.AsArrayReference().pObject;
            if (pArray)
                _InterlockedIncrement(reinterpret_cast<long*>(&pArray->refCount));

            uint32_t uiLength = 0;
            if (pArray)
            {
                pArray->lock.Lock();
                uiLength = pArray->uiLength;
                pArray->lock.Unlock();
            }

            ScrapFuncs sf;
            sf.t3.Init();
            sf.t2.Init();
            sf.t1.Init();
            Variable kResult((TypeInfo(TypeInfo::kInt)));
            if (kResult.VarType.GetRawType() == TypeInfo::kInt)
                kResult.uiValue = uiLength;
            SetVariable(destArg, kResult, false, sf.t1, sf.t2, sf.t3);
            kResult.Cleanup();
            sf.t1.Destroy();
            sf.t2.Destroy();
            sf.t3.Destroy();

            if (pArray)
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pArray->refCount)) == 0)
                {
                    BSScript_Array_dtor(pArray);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pArray, false);
                }
            }
        }
        else
        {
            ErrorLogger* pLogger = pkErrorLogger;
            void* pCapture = this;
            CachedMessage kMsg;
            BSScript_ICachedErrorMessage_ctor(&kMsg);
            kMsg.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_vftable;
            kMsg.captured = &pCapture;
            BSFixedString_ctor(kMsg.textBuf);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(pLogger, &kMsg, 2);
            BSFixedString_dtor(kMsg.textBuf);
            BSScript_ICachedErrorMessage_dtor(&kMsg);
        }
    }

    arrayVar.Cleanup();
    arrayArg.Destroy();
    destArg.Destroy();
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleArrayLength

// @f4 0x1427762f0  bsscript/BSScriptInternalCodeTasklet.cpp:2409
namespace ns_BSScript_Internal_CodeTasklet_HandleArrayRemoveLastElement {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountType>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{

class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo
{
public:
    union
    {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Array;

class Variable
{
    friend class Internal::CodeTasklet;

public:
    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class Array
{
public:
    volatile long refCount;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSSpinLock lock;
    Variable* pElements;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t uiLength;
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };
};

void FormatError(Stack* apStack, const char* apFormat, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

namespace ByteCode
{

#pragma pack(push, 1)
class Argument
{
public:
    enum Type
    {
        kTypeEmpty = 0,
        kTypeString = 1,
        kTypeInteger = 2,
        kTypeFloat = 3,
        kTypeBool = 4,
        kTypeIdentifier = 5,
        kTypeLocalVar = 6,
        kTypeMemberVar = 7,
        kTypeVar = 8
    };

    union ValUnion
    {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct
        {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    void Destroy()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static bool ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

namespace Internal
{

class IFuncCallQuery
{
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery
{
public:
    Stack* pStack;
    unsigned char pad18[8];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleArrayRemoveLastElement(BSBitReader& akArgStream);

private:
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
};

}  // namespace Internal
}  // namespace BSScript

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void* BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_vftable;

void BSScript_Array_dtor(BSScript::Array* apArray);
void MemoryManager_UpdateInitState(uint64_t* pkHeap, int* puiState);
void MemoryManager_Deallocate(uint64_t* pkHeap, void* pvMemory, bool bAligned);
void BSScript_ICachedErrorMessage_ctor(void* apMessage);
void BSScript_ICachedErrorMessage_dtor(void* apMessage);
void BSFixedString_ctor(char* apText);
void BSFixedString_dtor(char* apText);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* apLogger, void* apMessage, unsigned int eSeverity);

struct CachedMessage
{
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

static inline bool IsArrayType(uint32_t auiType)
{
    return (auiType - 0xb) <= 6 || (auiType >= 0x12 && (auiType & 1) != 0);
}

// src: PC_PDB_2019 0x1427762f0
void BSScript::Internal::CodeTasklet::HandleArrayRemoveLastElement(BSBitReader& arArgStream)
{
    char serrorText[0x400];
    ByteCode::Argument arrayArg;

    if (ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount))
    {
        Variable* parrayVar = 0;
        bool bisSelf;
        bool bisState;
        if (GetVarForArgument(arrayArg, bisSelf, bisState, parrayVar))
        {
            if (parrayVar == 0 || !IsArrayType(parrayVar->VarType.rawType32))
            {
                ErrorLogger* pLogger = pkErrorLogger;
                void* pCapture = this;
                CachedMessage kMsg;
                BSScript_ICachedErrorMessage_ctor(&kMsg);
                kMsg.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_vftable;
                kMsg.captured = &pCapture;
                BSFixedString_ctor(kMsg.textBuf);
                BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(pLogger, &kMsg, 2);
                BSFixedString_dtor(kMsg.textBuf);
                BSScript_ICachedErrorMessage_dtor(&kMsg);
            }
            else
            {
                const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& kRef = parrayVar->AsArrayReference();
                Array* pArray = 0;
                if (kRef.pObject != 0)
                {
                    pArray = kRef.pObject;
                    _InterlockedIncrement(&pArray->refCount);
                }
                if (pArray != 0)
                {
                    pArray->lock.Lock();
                    uint32_t& ruiLength = pArray->uiLength;
                    if (pArray->uiLength > 0)
                    {
                        uint32_t uiLast = ruiLength - 1;
                        pArray->pElements[uiLast].Cleanup();
                        --ruiLength;
                    }
                    pArray->lock.Unlock();

                    if (_InterlockedDecrement(&pArray->refCount) == 0)
                    {
                        BSScript_Array_dtor(pArray);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pArray, false);
                    }
                }
                else
                {
                    FormatError(pStack, "Cannot remove elements from a None array", ErrorLogger::kSeverityError, serrorText, sizeof(serrorText));
                    ErrorLogger* pLogger = pkErrorLogger;
                    CachedMessage kMsg;
                    BSScript_ICachedErrorMessage_ctor(&kMsg);
                    kMsg.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
                    kMsg.captured = serrorText;
                    BSFixedString_ctor(kMsg.textBuf);
                    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(pLogger, &kMsg, 2);
                    BSFixedString_dtor(kMsg.textBuf);
                    BSScript_ICachedErrorMessage_dtor(&kMsg);
                }
            }
        }
    }
    arrayArg.Destroy();
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleArrayRemoveLastElement

// @f4 0x1427772e0  bsscript/BSScriptInternalCodeTasklet.cpp:2727
namespace ns_BSScript_Internal_CodeTasklet_HandleStructSet {
class BSBitReader;
extern void BSFixedString_dtor(BSFixedString __unaligned *) throw();
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);

namespace BSScript {
namespace ByteCode {
class Argument {
public:
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  __declspec(align(4)) unsigned char cValBuffer[8];
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned,
                            unsigned) throw();
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      BSFixedString_dtor(reinterpret_cast<BSFixedString __unaligned *>(cValBuffer));
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  union {
    size_t bits;
    unsigned raw;
  } uData;
  TypeInfo() {
    uData.bits = 0;
    uData.raw = 0;
  }
};
class Variable {
  TypeInfo varType;
  size_t value;
  void Cleanup() throw();

public:
  Variable() : value(0) {}
  ~Variable() { Cleanup(); }
};

namespace Internal {
class CodeTasklet;
}
} // namespace BSScript
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods std_Func_impl_vftable_lambda_d2f89bfd, std_Func_impl_vftable_lambda_76127435, std_Func_impl_vftable_lambda_b39e6330;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(),
                      n * sizeof(T), __alignof(T)));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

struct MemberLookup {
  BSScript::ByteCode::Argument &member;
  BSScript::Internal::CodeTasklet *tasklet;
};
struct LockMember {};
struct UnlockMember {};
inline FunctionMethods *tableOf(const MemberLookup &) { return &std_Func_impl_vftable_lambda_b39e6330; }
inline FunctionMethods *tableOf(const LockMember &) { return &std_Func_impl_vftable_lambda_76127435; }
inline FunctionMethods *tableOf(const UnlockMember &) { return &std_Func_impl_vftable_lambda_d2f89bfd; }
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> class BSTThreadScrapFunction {
public:
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
namespace Internal {
class CodeTasklet {
  void *queryState[2];
  class Stack *pStack;
  class VirtualMachine &rkVM;
  class ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  class StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const throw();
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar &, const LockFunc &,
                   const LockFunc &) throw();
  void HandleStructSet(BSBitReader &) throw();
};
// src: PC_PDB_2019 0x1427772e0
void CodeTasklet::HandleStructSet(BSBitReader &arArgStream) throw() {
  ByteCode::Argument structVarArg, memberArg, sourceArg;
  bool valid = true;
  valid = ByteCode::Argument::ReadBitStream(structVarArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  valid = ByteCode::Argument::ReadBitStream(memberArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  valid = ByteCode::Argument::ReadBitStream(sourceArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  Variable source;
  if (valid && ConvertArgument(sourceArg, source)) {
    MemberLookup capture = {memberArg, this};
    const LockFunc unlock = LockFunc(UnlockMember());
    const LockFunc lock = LockFunc(LockMember());
    SetVariable(structVarArg, source, false, GetDestVar(capture), lock, unlock);
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleStructSet

// @f4 0x142777a60  bsscript/BSScriptInternalCodeTasklet.cpp:2973
namespace ns_BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet_2 {
struct BSScript_TypeInfo {
    unsigned int eRawType;
};

struct BSScript_VarType {
    union {
        BSScript_TypeInfo* pComplexTypeInfo;
        unsigned int eRawType;
    } uData;
};

struct BSScript_Variable {
    BSScript_VarType VarType;
    unsigned __int64 uiValue;
};

struct BSScript_ByteCode_Argument;
struct BSScript_Internal_CodeTasklet;
struct BSThreadScrapFunction_void_Var;
struct BSThreadScrapFunction_pVar_Var;

bool BSScript_Internal_CodeTasklet_ConvertArgument(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* arg, BSScript_Variable* pVariable);
bool BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* destArg, BSScript_Variable* pVariable, bool bIsLocal, BSThreadScrapFunction_pVar_Var* p_aGetDestVar, BSThreadScrapFunction_void_Var* p_aLockFunc, BSThreadScrapFunction_void_Var* p_aUnlockFunc);
void BSScript_Variable_Cleanup(BSScript_Variable* pVariable);

bool BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet_2(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* aDestArgument, const BSScript_ByteCode_Argument* aNewValue, bool aAssignNoneOnMismatch, BSThreadScrapFunction_pVar_Var* aGetDestVar, BSThreadScrapFunction_void_Var* aLockFunc, BSThreadScrapFunction_void_Var* aUnlockFunc)
{
    BSScript_Variable dummy;
    dummy.VarType.uData.pComplexTypeInfo = 0;
    dummy.VarType.uData.eRawType = 0;
    dummy.uiValue = 0;
    bool ok = BSScript_Internal_CodeTasklet_ConvertArgument(pThis, aNewValue, &dummy);
    if (ok)
    {
        ok = BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(pThis, aDestArgument, &dummy, aAssignNoneOnMismatch, aGetDestVar, aLockFunc, aUnlockFunc);
    }
    BSScript_Variable_Cleanup(&dummy);
    return ok;
}
}   // namespace ns_BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet_2

// @f4 0x142778d10  bsscript/BSScriptInternalCodeTasklet.cpp:3356
namespace ns_BSScript_Internal_CodeTasklet_ConvertArgument {
struct Argument { int kind; unsigned payload; };
struct TypeInfo {
    union { uintptr_t raw; unsigned type; };
    TypeInfo() {}
    explicit TypeInfo(unsigned value) : raw(0) { type=value; }
};
struct Variable {
    TypeInfo type;
    uintptr_t data;
    explicit Variable(const TypeInfo& kind) : data(0) { type=kind; }
    void exchange(Variable& other) {
        std::swap(type.raw,other.type.raw);
        std::swap(other.data,data);
    }
};
struct Instance { void* type; void* owner; FixedString state; char scriptData[0x18]; Variable fields[1]; };
struct Frame { void* stack; char activation[0x20]; Variable self; };
    struct CodeTasklet { char context[0x10]; void* trace; void* owner; void* logger; void* script; Frame* frame; unsigned page;
    bool ConvertArgument(Argument* argument,Variable* result);
};
extern Variable* BSScript_Variable_QNoneValue();
extern void BSFixedString_ctor(FixedString*);
extern void BSFixedString_dtor(FixedString*);
extern const char* BSFixedString_QString(FixedString*);
extern void BSScript_ByteCode_Argument_GetVarName(Argument*,FixedString*);
extern void BSScript_ByteCode_Argument_GetStringLiteral(Argument*,FixedString*);
extern void BSScript_ByteCode_Argument_GetIntLiteral(Argument*,int*);
extern void BSScript_ByteCode_Argument_GetFloatLiteral(Argument*,float*);
extern void BSScript_ByteCode_Argument_GetBoolLiteral(Argument*,bool*);
extern void BSScript_ByteCode_Argument_GetLocalVarIndex(Argument*,unsigned*);
extern void BSScript_ByteCode_Argument_GetMemberVarIndex(Argument*,unsigned*);
extern void BSScript_Variable_FromString(Variable*,FixedString*);
extern Instance** BSScript_Variable_AsObjectReference(Variable*);
extern void BSScript_Variable_Cleanup(Variable*);
extern void BSScript_Variable_Assign(Variable*,Variable*);
extern unsigned BSScript_TypeInfo_GetRawType(Variable*);
extern bool BSScript_TypeTraits_TypeMatches(Variable*,void*);
extern bool BSScript_Variable_IsNone(Variable*);
extern Variable* BSScript_Stack_GetStackFrameVariable(void*,Frame*,unsigned,unsigned);
extern int FormatTextBuffer(char*,size_t,const char*,...);
extern void BSScript_FormatError_Stack(void*,const char*,unsigned,char*,unsigned);
extern void BSScript_ICachedErrorMessage_ctor(void*);
extern void BSScript_ICachedErrorMessage_dtor(void*);
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*,void*,unsigned);
namespace BSScript { namespace Internal {
template<class T> class CachedErrorMessageImpl {
public:
    virtual const char* GetText();
    T text;
    FixedString cache;
};
}}
static inline void report(CodeTasklet* resolver,const char* detail,char* trace) {
    BSScript_FormatError_Stack(resolver->trace,detail,2,trace,1024);
    void* logger=resolver->logger;
    typedef BSScript::Internal::CachedErrorMessageImpl<char*> Error;
    union { void* alignment; char bytes[sizeof(Error)]; } storage;
    BSScript_ICachedErrorMessage_ctor(&storage);
    Error* error=new(storage.bytes) Error;
    error->text=trace;
    BSFixedString_ctor(&error->cache);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger,error,2);
    BSFixedString_dtor(&error->cache);
    BSScript_ICachedErrorMessage_dtor(error);
}
static inline Variable asValue(FixedString* text) {
    TypeInfo kind(2);
    Variable result(kind);
    BSScript_Variable_FromString(&result,text);
    return result;
}
static inline Variable asValue(int number) {
    TypeInfo kind(3);
    Variable result(kind);
    if(BSScript_TypeInfo_GetRawType(&result)==3) result.data=static_cast<unsigned>(number);
    return result;
}
static inline Variable asValue(float number) {
    TypeInfo kind(4);
    Variable result(kind);
    union { unsigned bits; float number; } payload;
    payload.number=number;
    if(BSScript_TypeInfo_GetRawType(&result)==4) result.data=payload.bits;
    return result;
}
static inline Variable asValue(bool flag) {
    TypeInfo kind(5);
    Variable result(kind);
    if(BSScript_TypeInfo_GetRawType(&result)==5) result.data=flag?1:0;
    return result;
}
static inline void assign(Variable* destination,Variable&& source) {
    destination->exchange(source);
    BSScript_Variable_Cleanup(&source);
}
bool CodeTasklet::ConvertArgument(Argument* argument,Variable* akVariable) {
    bool success=true;
    // Resolve literal operands and references in the current script frame.
    switch(argument->kind) {
    case 0: BSScript_Variable_Assign(akVariable,BSScript_Variable_QNoneValue()); break;
    case 1: {
        FixedString name;
        BSFixedString_ctor(&name);
        BSScript_ByteCode_Argument_GetVarName(argument,&name);
        char serror[1024],serrorText[1024];
        FormatTextBuffer(serror,sizeof(serror),"Argument variable \"%s\" was not successfully looked up",BSFixedString_QString(&name));
        report(this,serror,serrorText);
        success=false;
        BSFixedString_dtor(&name);
        break;
    }
    case 2: {
        FixedString name;
        BSFixedString_ctor(&name);
        BSScript_ByteCode_Argument_GetStringLiteral(argument,&name);
        assign(akVariable,asValue(&name));
        BSFixedString_dtor(&name);
        break;
    }
    case 3: {
        int number;
        BSScript_ByteCode_Argument_GetIntLiteral(argument,&number);
        assign(akVariable,asValue(number));
        break;
    }
    case 4: {
        float number;
        BSScript_ByteCode_Argument_GetFloatLiteral(argument,&number);
        assign(akVariable,asValue(number));
        break;
    }
    case 5: {
        bool flag;
        BSScript_ByteCode_Argument_GetBoolLiteral(argument,&flag);
        assign(akVariable,asValue(flag));
        break;
    }
    case 6: {
        unsigned index=0;
        BSScript_ByteCode_Argument_GetLocalVarIndex(argument,&index);
        Frame* frame=this->frame;
        BSScript_Variable_Assign(akVariable,BSScript_Stack_GetStackFrameVariable(frame->stack,frame,index,page));
        break;
    }
    case 7: {
        unsigned index=0;
        BSScript_ByteCode_Argument_GetMemberVarIndex(argument,&index);
        switch(index) {
        case 0: BSScript_Variable_Assign(akVariable,&this->frame->self); break;
        case 1: {
            Instance* object=*BSScript_Variable_AsObjectReference(&this->frame->self);
            if(object) assign(akVariable,asValue(&object->state));
            else {
                char serrorText[1024];
                report(this,"Static functions cannot retrieve object state",serrorText);
                success=false;
            }
            break;
        }
        default: {
            Variable* receiver=&this->frame->self;
            if(BSScript_TypeTraits_TypeMatches(receiver,owner) && !BSScript_Variable_IsNone(receiver)) {
                Instance* instance=*BSScript_Variable_AsObjectReference(receiver);
                BSScript_Variable_Assign(akVariable,&instance->fields[index-2]);
            } else success=false;
            break;
        }
        }
        break;
    }
    }
    return success;
}
}   // namespace ns_BSScript_Internal_CodeTasklet_ConvertArgument

// @f4 0x14277a520  bsscript/BSScriptInternalCodeTasklet.cpp:334
namespace ns_BSScriptInternalCodeTasklet_lambda_1f3d803f_operator_call {
// Real name (symbols of the 2019-10-20 PC development build):
// <lambda_1f3d803f88c5774e6695dfbb76152abf>::operator()
// Source: BSScript/BSScriptInternalCodeTasklet.cpp  // src: PC_PDB_2019 0x14277a520

extern const unsigned char str_empty[];
extern const char str_Unimplemented_opcode_d_aborting_function[];  // "Unimplemented opcode %d - aborting function"  // src: STRING

// Fixed-capacity string: the character buffer is followed by the pointer to
// the text actually in use and its length.  // src: PDB 1.10.155
struct StaticString
{
    char buffer[1024];    // +0x000
    const char* pString;  // +0x400
    uint32_t sLen;        // +0x408
};

// Script run context; only the stack pointer is read.  // src: PDB 1.10.155
struct ScriptRunContext
{
    void* unk00;  // +0x00
    void* unk08;  // +0x08
    void* stack;  // +0x10
};

// State captured by the error-message lambda.  // src: PDB 1.10.155
struct OpcodeError
{
    int* pOpcode;              // +0x00
    ScriptRunContext* context; // +0x08
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(StaticString* out, const char* fmt, int opcode); // BSStringT<char,1024,FixedLengthMemoryManagementPol>::SPrintF
void BSFixedString_operator_shl(void* outString, const char* text);              // BSFixedString::operator<<
void BSScript_FormatError_Stack(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize); // BSScript::FormatError

void BSScriptInternalCodeTasklet_lambda_1f3d803f_operator_call(OpcodeError* a_captures, void* arsError)
{
    StaticString serrorBuffer;
    char serrorWithStack[1024];

    serrorBuffer.pString = nullptr;
    serrorBuffer.sLen = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&serrorBuffer, str_Unimplemented_opcode_d_aborting_function, *a_captures->pOpcode);

    const char* pString = serrorBuffer.pString;
    const char* errorText = (pString != nullptr) ? pString : (const char*)str_empty;
    BSScript_FormatError_Stack(a_captures->context->stack, errorText, 2 /* ERR_ERROR */, serrorWithStack, 0x400);
    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_1f3d803f_operator_call

// @f4 0x14277a5d0  bsscript/BSScriptInternalCodeTasklet.cpp:1254
namespace ns_BSScriptInternalCodeTasklet_lambda_7b19da4d_operator_call {
// A Fallout 4 string reference; only its body pointer is read here.
class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);

    const char* data;
};

// Parent object of a callback context; only its type info is read.
struct VMCallbackContextOwner {
    uint8_t pad0[0x10];
    void* typeInfo;  // +0x10
};

// A callback context whose first member points at its owner.
struct VMCallbackContext {
    VMCallbackContextOwner* owner;  // +0x00
};

// Reports a runtime error and fills the output buffer with its message.
void BSScript_FormatError_Stack(void* context, const char* message, int severity, char* buffer, uint32_t bufferSize);

// Stores the message that two compared values have different types.
void BSScriptInternalCodeTasklet_lambda_7b19da4d_operator_call(VMCallbackContext* callback, BSFixedString* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(callback->owner->typeInfo, "Cannot compare non-identical types", 2, serrorText, sizeof(serrorText));
    *arsError = serrorText;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_7b19da4d_operator_call

// @f4 0x14277a630  bsscript/BSScriptInternalCodeTasklet.cpp:1267
namespace ns_BSScriptInternalCodeTasklet_lambda_0bf7f2a0_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Arrays cannot be less than another".  src: STRING "Arrays cannot be less than another"
void BSScriptInternalCodeTasklet_lambda_0bf7f2a0_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Arrays cannot be less than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_0bf7f2a0_operator_call

// @f4 0x14277a690  bsscript/BSScriptInternalCodeTasklet.cpp:1277
namespace ns_BSScriptInternalCodeTasklet_lambda_732bf4c6_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Boolean values cannot be less than another".  src: STRING "Boolean values cannot be less than another"
void BSScriptInternalCodeTasklet_lambda_732bf4c6_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Boolean values cannot be less than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_732bf4c6_operator_call

// @f4 0x14277a6f0  bsscript/BSScriptInternalCodeTasklet.cpp:1287
namespace ns_BSScriptInternalCodeTasklet_lambda_0036e789_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Object values cannot be less than another".  src: STRING "Object values cannot be less than another"
void BSScriptInternalCodeTasklet_lambda_0036e789_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Object values cannot be less than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_0036e789_operator_call

// @f4 0x14277a750  bsscript/BSScriptInternalCodeTasklet.cpp:1297
namespace ns_BSScriptInternalCodeTasklet_lambda_3d8bdbfe_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Struct values cannot be less than another".  src: STRING "Struct values cannot be less than another"
void BSScriptInternalCodeTasklet_lambda_3d8bdbfe_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Struct values cannot be less than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_3d8bdbfe_operator_call

// @f4 0x14277a7b0  bsscript/BSScriptInternalCodeTasklet.cpp:1341
namespace ns_BSScriptInternalCodeTasklet_lambda_f2db2796_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void BSScriptInternalCodeTasklet_lambda_f2db2796_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot compare non-identical types", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_f2db2796_operator_call

// @f4 0x14277a810  bsscript/BSScriptInternalCodeTasklet.cpp:1354
namespace ns_BSScriptInternalCodeTasklet_lambda_8862c08c_operator_call {
struct ErrorLogger;

// Script object whose error logger is at 0x10.
struct ScriptErrorSource
{
    uint8_t pad00[0x10];
    ErrorLogger* logger;  // 0x10
};

void BSScript_FormatError_Stack(ErrorLogger* logger, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);
void BSFixedString_operator_shl(FixedString* string, const char* text);

// Builds the cached error message for comparing arrays.
struct ArrayCompareErrorMessage
{
    ScriptErrorSource* source;

    void BSScriptInternalCodeTasklet_lambda_8862c08c_operator_call(FixedString* message) const;
};

// Formats the message into a local buffer and stores it in message.
void ArrayCompareErrorMessage::BSScriptInternalCodeTasklet_lambda_8862c08c_operator_call(FixedString* arsError) const
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(source->logger, "Arrays cannot be less than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_8862c08c_operator_call

// @f4 0x14277a870  bsscript/BSScriptInternalCodeTasklet.cpp:1364
namespace ns_BSScriptInternalCodeTasklet_lambda_5752f5e0_operator_call {
class BSFixedString_operator_shl_
{
public:
    BSFixedString_operator_shl_& operator=(const char* str);
    const char* data;
};

struct Inner {
    char pad[0x10];
    void* context;
};

struct Owner {
    Inner* inner;
    void BSScriptInternalCodeTasklet_lambda_5752f5e0_operator_call(BSFixedString_operator_shl_* out);
};

void BSScript_FormatError_Stack(void* context, const char* fmt, int count, char* buffer, uint32_t size);

void Owner::BSScriptInternalCodeTasklet_lambda_5752f5e0_operator_call(BSFixedString_operator_shl_* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(inner->context, "Boolean values cannot be less than another", 2, serrorText, 0x400);
    *arsError = serrorText;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_5752f5e0_operator_call

// @f4 0x14277a8d0  bsscript/BSScriptInternalCodeTasklet.cpp:1374
namespace ns_BSScriptInternalCodeTasklet_lambda_d81cd7ed_operator_call {
struct Localization;
struct FixedString;

struct ScriptEnvironment
{
    void* dispatch;
    void* services;
    Localization* localization;
};

struct ObjectComparison
{
    ScriptEnvironment* environment;

    void BSScriptInternalCodeTasklet_lambda_d81cd7ed_operator_call(FixedString& message) const;
};

void BSScript_FormatError_Stack(Localization* localization, const char* message, uint32_t category,
                  char* buffer, uint32_t capacity);
FixedString* BSFixedString_operator_shl(FixedString* text, const char* value);

void ObjectComparison::BSScriptInternalCodeTasklet_lambda_d81cd7ed_operator_call(FixedString& arsError) const
{
    char serrorText[1024];
    BSScript_FormatError_Stack(environment->localization, "Object values cannot be less than another",
                  2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(&arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_d81cd7ed_operator_call

// @f4 0x14277a930  bsscript/BSScriptInternalCodeTasklet.cpp:1384
namespace ns_BSScriptInternalCodeTasklet_lambda_ea75c84e_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Struct values cannot be less than another".  src: STRING "Struct values cannot be less than another"
void BSScriptInternalCodeTasklet_lambda_ea75c84e_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Struct values cannot be less than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_ea75c84e_operator_call

// @f4 0x14277a990  bsscript/BSScriptInternalCodeTasklet.cpp:1428
namespace ns_BSScriptInternalCodeTasklet_lambda_1f696009_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void BSScriptInternalCodeTasklet_lambda_1f696009_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot compare non-identical types", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_1f696009_operator_call

// @f4 0x14277a9f0  bsscript/BSScriptInternalCodeTasklet.cpp:1441
namespace ns_BSScriptInternalCodeTasklet_lambda_7aeb830e_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Arrays cannot be greater than another".  src: STRING "Arrays cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_7aeb830e_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Arrays cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_7aeb830e_operator_call

// @f4 0x14277aa50  bsscript/BSScriptInternalCodeTasklet.cpp:1451
namespace ns_BSScriptInternalCodeTasklet_lambda_37c06a68_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Boolean values cannot be greater than another".  src: STRING "Boolean values cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_37c06a68_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Boolean values cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_37c06a68_operator_call

// @f4 0x14277aab0  bsscript/BSScriptInternalCodeTasklet.cpp:1461
namespace ns_BSScriptInternalCodeTasklet_lambda_03f40d5b_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Object values cannot be greater than another".  src: STRING "Object values cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_03f40d5b_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Object values cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_03f40d5b_operator_call

// @f4 0x14277ab10  bsscript/BSScriptInternalCodeTasklet.cpp:1471
namespace ns_BSScriptInternalCodeTasklet_lambda_b33dd30f_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Struct values cannot be greater than another".  src: STRING "Struct values cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_b33dd30f_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Struct values cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_b33dd30f_operator_call

// @f4 0x14277ab70  bsscript/BSScriptInternalCodeTasklet.cpp:1515
namespace ns_BSScriptInternalCodeTasklet_lambda_99f4dfdd_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot compare non-identical types".  src: STRING "Cannot compare non-identical types"
void BSScriptInternalCodeTasklet_lambda_99f4dfdd_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot compare non-identical types", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_99f4dfdd_operator_call

// @f4 0x14277abd0  bsscript/BSScriptInternalCodeTasklet.cpp:1528
namespace ns_BSScriptInternalCodeTasklet_lambda_65e3ac93_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Arrays cannot be greater than another".  src: STRING "Arrays cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_65e3ac93_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Arrays cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_65e3ac93_operator_call

// @f4 0x14277ac30  bsscript/BSScriptInternalCodeTasklet.cpp:1538
namespace ns_BSScriptInternalCodeTasklet_lambda_a13136b0_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Boolean values cannot be greater than another".  src: STRING "Boolean values cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_a13136b0_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Boolean values cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_a13136b0_operator_call

// @f4 0x14277ac90  bsscript/BSScriptInternalCodeTasklet.cpp:1548
namespace ns_BSScriptInternalCodeTasklet_lambda_e13128af_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Object values cannot be greater than another".  src: STRING "Object values cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_e13128af_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Object values cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_e13128af_operator_call

// @f4 0x14277acf0  bsscript/BSScriptInternalCodeTasklet.cpp:1558
namespace ns_BSScriptInternalCodeTasklet_lambda_05e45791_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Struct values cannot be greater than another".  src: STRING "Struct values cannot be greater than another"
void BSScriptInternalCodeTasklet_lambda_05e45791_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Struct values cannot be greater than another", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_05e45791_operator_call

// @f4 0x14277ad50  bsscript/BSScriptInternalCodeTasklet.cpp:1751
namespace ns_BSScriptInternalCodeTasklet_lambda_8faa52d4_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Array size must be an integer".  src: STRING "Array size must be an integer"
void BSScriptInternalCodeTasklet_lambda_8faa52d4_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Array size must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_8faa52d4_operator_call

// @f4 0x14277adc0  bsscript/BSScriptInternalCodeTasklet.cpp:1765
namespace ns_BSScriptInternalCodeTasklet_lambda_3b3fc679_operator_call {
// Real name (Bethesda 1.10.155 PDB, ported by identical body): a lambda's
// operator() used by BSScript::Internal::CachedErrorMessageImpl::GetErrorMsg.
// The lambda captures a pointer to the script run context and the offending
// array size; it formats the "array too small" error message and appends it,
// with the current stack trace, to the output string.  // src: PDB 1.10.155

struct ScriptRunContext {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    void* stack;      // +0x10  // BSScript::Stack
};

// State captured by the error-message lambda.
struct ArraySizeError {
    ScriptRunContext* context; // +0x00
    int arraySize;             // +0x08
};

extern const char str_Array_size_of_d_must_be_greater_then_or[]; // "Array size of %d must be greater then or equal to 0"  // src: STRING

void BSsprintf_char_uint64(char* buf, uint32_t bufSize, const char* fmt, ...);   // BSsprintf
void BSFixedString_operator_shl(void* outString, const char* text);                   // BSFixedString::operator<<
void BSScript_FormatError_Stack(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize); // BSScript::FormatError

void BSScriptInternalCodeTasklet_lambda_3b3fc679_operator_call(ArraySizeError* a_args, void* arsError)
{
    char serror[1024];
    char serrorWithStack[1024];

    BSsprintf_char_uint64(serror, 0x400, str_Array_size_of_d_must_be_greater_then_or, a_args->arraySize);
    BSScript_FormatError_Stack(a_args->context->stack, serror, 2 /* ERR_ERROR */, serrorWithStack, 0x400);
    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_3b3fc679_operator_call

// @f4 0x14277ae60  bsscript/BSScriptInternalCodeTasklet.cpp:1776
namespace ns_BSScriptInternalCodeTasklet_lambda_38168a79_operator_call {
extern const char str_Array_size_of_d_is_too_large_must_be_u_o[];  // "Array size of %d is too large, must be %u or smaller"

extern int FormatTextBuffer(char* buf, unsigned __int64 size, const char* fmt, ...);
extern void BSScript_FormatError_Stack(void* stack, const char* msg, int severity, char* outBuf, unsigned int bufSize);

class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);
};

void BSScriptInternalCodeTasklet_lambda_38168a79_operator_call(void* self, BSFixedString* arsError)
{
    char serror[1024];
    char serrorWithStack[1024];

    FormatTextBuffer(serror, 0x400, str_Array_size_of_d_is_too_large_must_be_u_o, *(int*)((char*)self + 8), 128);
    BSScript_FormatError_Stack(*(void**)((char*)*(void**)self + 16), serror, 2, serrorWithStack, 0x400);
    *arsError = serrorWithStack;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_38168a79_operator_call

// @f4 0x14277af00  bsscript/BSScriptInternalCodeTasklet.cpp:1811
namespace ns_BSScriptInternalCodeTasklet_lambda_6cc2429a_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot create an array into a non-array variable".  src: STRING "Cannot create an array into a non-array variable"
void BSScriptInternalCodeTasklet_lambda_6cc2429a_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot create an array into a non-array variable", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_6cc2429a_operator_call

// @f4 0x14277af60  bsscript/BSScriptInternalCodeTasklet.cpp:1848
namespace ns_BSScriptInternalCodeTasklet_lambda_0d75bd85_operator_call {
struct ScriptErrorSource {
    void* header[2];
    void* translator;
};

struct ScriptErrorContext {
    ScriptErrorSource* source;
};

void BSScript_FormatError_Stack(void* translator, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);
void BSFixedString_operator_shl(void* str, const char* text);

// src: STRING "Cannot get the length of of a non-array variable": formats that script error into a string.
void GetNonArrayLengthError(ScriptErrorContext* context, void* arsError)
{
    char serrorText[1024];
    BSScript_FormatError_Stack(context->source->translator, "Cannot get the length of of a non-array variable", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_0d75bd85_operator_call

// @f4 0x14277afc0  bsscript/BSScriptInternalCodeTasklet.cpp:1888
namespace ns_BSScriptInternalCodeTasklet_lambda_e6f311dd_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Array element index must be an integer".  src: STRING "Array element index must be an integer"
void BSScriptInternalCodeTasklet_lambda_e6f311dd_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Array element index must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_e6f311dd_operator_call

// @f4 0x14277b020  bsscript/BSScriptInternalCodeTasklet.cpp:1907
namespace ns_BSScriptInternalCodeTasklet_lambda_f264e7f2_operator_call {
class BSFixedString;

void BSFixedString_operator_shl(BSFixedString* string, const char* text); // assigns

struct Logger;

void BSScript_FormatError_Stack(Logger* logger, const char* format, uint32_t severity, char* buffer, uint32_t bufferSize);

struct State
{
    uint8_t           unk00[0x10];
    Logger* logger; // 0x10
};

struct Context
{
    void BSScriptInternalCodeTasklet_lambda_f264e7f2_operator_call(BSFixedString* message);

    State* state; // 0x00
};

// Reports that a non-array variable was indexed and returns the formatted message.
void Context::BSScriptInternalCodeTasklet_lambda_f264e7f2_operator_call(BSFixedString* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(state->logger, "Variable isn't an array and cannot be indexed", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_f264e7f2_operator_call

// @f4 0x14277b080  bsscript/BSScriptInternalCodeTasklet.cpp:1956
namespace ns_BSScriptInternalCodeTasklet_lambda_e24d17b2_operator_call {
struct ErrorContext {
    uint64_t unk00;
    uint64_t unk08;
    void* messages;
};

struct ErrorReporter {
    ErrorContext* context;
};

void BSScript_FormatError_Stack(void* messages, const char* text, uint32_t severity, char* buffer, uint32_t bufferSize);
void BSFixedString_operator_shl(void* result, const char* text);

// Formats the "index must be an integer" error and hands the text to result.
void BSScriptInternalCodeTasklet_lambda_e24d17b2_operator_call(ErrorReporter* reporter, void* arError) {
    char errorText[1024];
    BSScript_FormatError_Stack(reporter->context->messages, "Array element index must be an integer", 2, errorText, sizeof(errorText));
    BSFixedString_operator_shl(arError, errorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_e24d17b2_operator_call

// @f4 0x14277b0f0  bsscript/BSScriptInternalCodeTasklet.cpp:1966
namespace ns_BSScriptInternalCodeTasklet_lambda_4651b87c_operator_call {
// A script variable: its type, then its value.
struct ScriptVariable {
    uint32_t BSScript_TypeInfo_GetRawType() const;

    // The value as an integer, or 0 when the variable holds another type (3 is the integer type).
    int32_t GetInt() const { return BSScript_TypeInfo_GetRawType() == 3 ? intValue : 0; }

    uint64_t type;
    int32_t intValue;
};

struct ResolvedItem;

struct ItemSource {
    void BSScript_Internal_CodeTasklet_GetArrayElement(void* key, int32_t index, ResolvedItem** result);
};

// Looks an item up by a key and an index taken from a script variable.
struct IndexedLookup {
    ResolvedItem* BSScriptInternalCodeTasklet_lambda_4651b87c_operator_call(void* key);

    ScriptVariable* index;
    ItemSource* source;
};

// Returns the item the source has for the key at the variable's integer index, or null.
ResolvedItem* IndexedLookup::BSScriptInternalCodeTasklet_lambda_4651b87c_operator_call(void* arTarget)
{
    int32_t itemIndex = index->GetInt();
    ResolvedItem* ptargetElement = 0;
    source->BSScript_Internal_CodeTasklet_GetArrayElement(arTarget, itemIndex, &ptargetElement);
    return ptargetElement;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_4651b87c_operator_call

// @f4 0x14277b160  bsscript/BSScriptInternalCodeTasklet.cpp:1976
namespace ns_BSScriptInternalCodeTasklet_lambda_c295031e_operator_call {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSSpinLock_Lock(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object* BSScript_Variable_AsArrayReference(void*);
void* BSScript_Array_dtor(void*);

void BSScriptInternalCodeTasklet_lambda_c295031e_operator_call(void* apArg1, void* arLockVar)
{
    Object* result = BSScript_Variable_AsArrayReference(arLockVar);
    void* value6 = result->m0;
    if (result->m0 != 0)
    {
        Object2* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m0);
        if (value2 != 0)
        {
            BSSpinLock_Lock(&value2->m10, 0);
            if (_InterlockedDecrement((long*)&value2->m0) == 0)
            {
                BSScript_Array_dtor(value2);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
                return;
            }
        }
        value6 = value2;
    }
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_c295031e_operator_call

// @f4 0x14277b1e0  bsscript/BSScriptInternalCodeTasklet.cpp:1982
namespace ns_BSScriptInternalCodeTasklet_lambda_c295031e_helper_func_cdecl {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// An intrusively counted object (count at +0) with a member at +0x10 that is reset below.
struct CountedObject
{
	volatile long m_refCount;  // 00
	uint32_t      m_unk04;     // 04
	void*         m_unk08;     // 08
	void*         m_member10;  // 10
};

// Returns the global smart pointer to the object.
struct CountedPointer;
CountedPointer* BSScript_Variable_AsArrayReference();
// The member's reset, given 0.
void BSSpinLock_Lock(void* a_member, unsigned int a_value);
// The object's destructor (not bound by name in the symbol map).
void BSScript_Array_dtor(CountedObject* a_object);

// A smart pointer to the object: copying it takes a reference (the release is written out below).
struct CountedPointer
{
	CountedObject* m_object;

	CountedPointer(const CountedPointer& a_rhs) : m_object(a_rhs.m_object)
	{
		if (a_rhs.m_object)
			_InterlockedIncrement(&a_rhs.m_object->m_refCount);
	}
};

// Takes a reference to the current object, resets its member at +0x10, and drops the reference again; the last
// reference destroys the object and gives its memory back to the game's memory manager.
void BSScriptInternalCodeTasklet_lambda_c295031e_helper_func_cdecl()
{
	CountedPointer pointer(*BSScript_Variable_AsArrayReference());

	if (pointer.m_object) {
		CountedObject* object = pointer.m_object;
		BSSpinLock_Lock(&object->m_member10, 0);
		if (_InterlockedDecrement(&object->m_refCount) == 0) {
			BSScript_Array_dtor(object);
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.Deallocate(object, false);
		}
	}
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_c295031e_helper_func_cdecl

// @f4 0x14277b270  bsscript/BSScriptInternalCodeTasklet.cpp:1984
namespace ns_BSScriptInternalCodeTasklet_lambda_a448cbea_operator_call {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

struct BSScriptVariable;
struct BSScriptArray;
struct BSScriptArrayPtr;

const BSScriptArrayPtr& BSScript_Variable_AsArrayReference(const BSScriptVariable* apVar);
void BSScript_Array_dtor(BSScriptArray* apArray);
void MemoryManager_UpdateInitState(void* apManager, int32_t* apInitState);
void MemoryManager_Deallocate(void* apManager, void* apMemory, bool abAligned);

struct BSScriptArray {
    volatile long uiRefCount;
    uint32_t uiPad04[3];
    BSSpinLock kLock;
};

struct BSScriptArrayPtr {
    BSScriptArray* pObject;

    BSScriptArrayPtr(const BSScriptArrayPtr& arOther) {
        if (arOther.pObject) {
            pObject = arOther.pObject;
            _InterlockedIncrement(&pObject->uiRefCount);
        } else {
            pObject = 0;
        }
    }

    void Release() {
        if (pObject) {
            if (_InterlockedDecrement(&pObject->uiRefCount) == 0) {
                BSScript_Array_dtor(pObject);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pObject, false);
            }
        }
    }
};

void BSScriptInternalCodeTasklet_lambda_a448cbea_operator_call(void* apSelf, const BSScriptVariable& arLockVar)
{
    (void)apSelf;
    BSScriptArrayPtr spArray(BSScript_Variable_AsArrayReference(&arLockVar));
    if (spArray.pObject) {
        spArray.pObject->kLock.Unlock();
    }
    spArray.Release();
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_a448cbea_operator_call

// @f4 0x14277b330  bsscript/BSScriptInternalCodeTasklet.cpp:2019
namespace ns_BSScriptInternalCodeTasklet_lambda_b32fc1ec_operator_call {
struct ScriptErrorSource
{
    void* unk00;
    void* unk08;
    void* stack;
};

void BSScript_FormatError_Stack(void* stack, const char* text, int severity, char* buffer, uint32_t bufferSize);
void BSFixedString_operator_shl(BSFixedString& message, const char* text);

struct ArrayStartIndexError
{
    const ScriptErrorSource* source;

    void BSScriptInternalCodeTasklet_lambda_b32fc1ec_operator_call(BSFixedString& message) const;
};

// Builds the error text for a non-integer array start index.
void ArrayStartIndexError::BSScriptInternalCodeTasklet_lambda_b32fc1ec_operator_call(BSFixedString& arsError) const
{
    char serrorText[1024];
    BSScript_FormatError_Stack(source->stack, "Array start index must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_b32fc1ec_operator_call

// @f4 0x14277b390  bsscript/BSScriptInternalCodeTasklet.cpp:2035
namespace ns_BSScriptInternalCodeTasklet_lambda_71627b81_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be searched".  src: STRING "Variable isn't an array and cannot be searched"
void BSScriptInternalCodeTasklet_lambda_71627b81_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Variable isn't an array and cannot be searched", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_71627b81_operator_call

// @f4 0x14277b3f0  bsscript/BSScriptInternalCodeTasklet.cpp:2050
namespace ns_BSScriptInternalCodeTasklet_lambda_c27e0645_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Type of element to find doesn't match array element type".  src: STRING "Type of element to find doesn't match array element type"
void BSScriptInternalCodeTasklet_lambda_c27e0645_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Type of element to find doesn't match array element type", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_c27e0645_operator_call

// @f4 0x14277b500  bsscript/BSScriptInternalCodeTasklet.cpp:2096
namespace ns_BSScriptInternalCodeTasklet_lambda_5442fb5b_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Struct variable name must be a string".  src: STRING "Struct variable name must be a string"
void BSScriptInternalCodeTasklet_lambda_5442fb5b_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Struct variable name must be a string", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_5442fb5b_operator_call

// @f4 0x14277b560  bsscript/BSScriptInternalCodeTasklet.cpp:2105
namespace ns_BSScriptInternalCodeTasklet_lambda_ab282576_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Array start index must be an integer".  src: STRING "Array start index must be an integer"
void BSScriptInternalCodeTasklet_lambda_ab282576_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Array start index must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_ab282576_operator_call

// @f4 0x14277b5c0  bsscript/BSScriptInternalCodeTasklet.cpp:2121
namespace ns_BSScriptInternalCodeTasklet_lambda_c940b58b_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Variable isn't an array of structs and cannot be searched".  src: STRING "Variable isn't an array of structs and cannot be searched"
void BSScriptInternalCodeTasklet_lambda_c940b58b_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Variable isn't an array of structs and cannot be searched", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_c940b58b_operator_call

// @f4 0x14277b610  bsscript/BSScriptInternalCodeTasklet.cpp:2142
namespace ns_BSScriptInternalCodeTasklet_lambda_231cc2d7_ctor {
void BSFixedString_ctor_2(void*, void*);

void* BSScriptInternalCodeTasklet_lambda_231cc2d7_ctor(void* apArg1, void* _This, void* _SvarName)
{
    *reinterpret_cast<void**>(apArg1) = _This;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    _This = _SvarName;
    BSFixedString_ctor_2(apArg1, _This);
    return temp;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_231cc2d7_ctor

// @f4 0x14277b640  bsscript/BSScriptInternalCodeTasklet.cpp:2135
namespace ns_BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, const char* text, int mode, void* out, int size);
extern "C" void* BSFixedString_operator_shl(void* self, const char* text);
extern "C" const char str_Struct_does_not_have_a_variable_with_the;

struct BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call(BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call_Struct* self, void* arsError)
{
    char serror[0x400];
    char serrorWithStack[0x400];

    void* text = BSFixedString_QString(reinterpret_cast<uint8_t*>(self) + 8);
    BSsprintf_char_uint64(serror, 0x400, &str_Struct_does_not_have_a_variable_with_the, text);

    void* obj = *reinterpret_cast<void**>(self);
    void* vtableObj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    BSScript_FormatError_Stack(vtableObj, serror, 2, serrorWithStack, 0x400);

    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call

// @f4 0x14277b6e0  bsscript/BSScriptInternalCodeTasklet.cpp:2152
namespace ns_BSScriptInternalCodeTasklet_lambda_135c095b_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Type of variable to find doesn't match struct variable type".  src: STRING "Type of variable to find doesn't match struct variable type"
void BSScriptInternalCodeTasklet_lambda_135c095b_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Type of variable to find doesn't match struct variable type", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_135c095b_operator_call

// @f4 0x14277b750  bsscript/BSScriptInternalCodeTasklet.cpp:2163
namespace ns_BSScriptInternalCodeTasklet_lambda_14bc8f35_operator_call {
// Compares two script variables captured by a BSScriptInternalCodeTasklet lambda.

struct BSScriptStruct;

struct Variable {
    struct ComplexTypeInfo {
        unsigned int variableIndex; // src: reasoned
    };
    union {
        ComplexTypeInfo* pComplexTypeInfo;
        unsigned int eRawType;
    } VarType;
    unsigned __int64 uiValue;
};

struct StructSmartPointer {
    BSScriptStruct* pPtr;
};

struct BSScriptStruct {
    volatile long uiRefCount;
    BSSpinLock StructLock;
    void* pType;
    unsigned char bConstructed;
    unsigned char bValid;
};

extern "C" {
StructSmartPointer* BSScript_Variable_AsStructReference(Variable* var);
int BSScript_TypeInfo_GetRawType(Variable* var);
int BSScript_Internal_CodeTasklet_CompareVariables(void* tasklet, Variable* var, const Variable* other);
void BSScript_Struct_dtor(BSScriptStruct* self);
void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
void MemoryManager_Deallocate(void* manager, void* memory, bool zero);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
}

// src: PC_PDB_2019 0x14277b750 (real symbol <lambda_14bc8f35ebd88d5bb2deba19bd34df54>::operator(), BSScriptInternalCodeTasklet.obj;
// un-nameable static-lambda operator, so a reasoned name is used)
bool CompareBSScriptVariables(const Variable* arVar, Variable* a2)
{
    StructSmartPointer* ref = BSScript_Variable_AsStructReference(a2);
    BSScriptStruct* pPtr = nullptr;
    if (ref->pPtr != nullptr) {
        pPtr = ref->pPtr;
        _InterlockedIncrement(&pPtr->uiRefCount);
    }
    if (pPtr == nullptr)
        return false;

    pPtr->StructLock.Lock();

    Variable* compared = (Variable*)pPtr
        + (unsigned __int64)arVar->VarType.pComplexTypeInfo->variableIndex + 2;

    int rawType = 0;
    bool equal = (*(const unsigned char*)arVar->uiValue != 0
                  && ((rawType = BSScript_TypeInfo_GetRawType(compared)) == 0
                      || (((unsigned int)(compared->VarType.eRawType - 11) <= 6
                            || (compared->VarType.eRawType >= 0x12
                                && (compared->VarType.eRawType & 1) != 0)
                            || rawType == 1
                            || (unsigned int)(rawType - 6) <= 1)
                          && compared->uiValue == 0)))
                 || BSScript_Internal_CodeTasklet_CompareVariables(arVar[1].VarType.pComplexTypeInfo, compared,
                                  (const Variable*)arVar[1].uiValue) == 0;

    pPtr->StructLock.Unlock();

    if (_InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        BSScript_Struct_dtor(pPtr);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pPtr, false);
    }
    return equal;

    return false;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_14bc8f35_operator_call

// @f4 0x14277b8a0  bsscript/BSScriptInternalCodeTasklet.cpp:2203
namespace ns_BSScriptInternalCodeTasklet_lambda_bd382ebe_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Array add count must be an integer".  src: STRING "Array add count must be an integer"
void BSScriptInternalCodeTasklet_lambda_bd382ebe_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Array add count must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_bd382ebe_operator_call

// @f4 0x14277b900  bsscript/BSScriptInternalCodeTasklet.cpp:2220
namespace ns_BSScriptInternalCodeTasklet_lambda_eaaf9a1e_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be added to".  src: STRING "Variable isn't an array and cannot be added to"
void BSScriptInternalCodeTasklet_lambda_eaaf9a1e_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Variable isn't an array and cannot be added to", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_eaaf9a1e_operator_call

// @f4 0x14277b960  bsscript/BSScriptInternalCodeTasklet.cpp:2232
namespace ns_BSScriptInternalCodeTasklet_lambda_2a657124_operator_call {
struct ScriptErrorContext;

struct ScriptRuntime
{
    void* dispatch;
    void* scriptPolicy;
    ScriptErrorContext* errors;
};

struct ScriptInvocation
{
    ScriptRuntime* runtime;
};

void BSScript_FormatError_Stack(ScriptErrorContext* errors, const char* message, uint32_t severity,
                  char* buffer, uint32_t capacity);
InternedString& BSFixedString_operator_shl(InternedString* result, const char* text);

void BSScriptInternalCodeTasklet_lambda_2a657124_operator_call(ScriptInvocation* invocation, InternedString* arsError)
{
    char serrorText[1024];
    BSScript_FormatError_Stack(invocation->runtime->errors,
                  "Cannot add values to an array with a negative or zero count",
                  2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_2a657124_operator_call

// @f4 0x14277b9d0  bsscript/BSScriptInternalCodeTasklet.cpp:2249
namespace ns_BSScriptInternalCodeTasklet_lambda_7ee7fcb4_operator_call {
class BSFixedString;

int  FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(BSFixedString* string, const char* text); // assigns

struct Logger;

void BSScript_FormatError_Stack(Logger* logger, const char* format, uint32_t severity, char* buffer, uint32_t bufferSize);

struct State
{
    uint8_t           unk00[0x10];
    Logger* logger; // 0x10
};

struct LocalArray
{
    uint8_t  unk00[0x28];
    uint32_t size; // 0x28
};

struct Context
{
    void BSScriptInternalCodeTasklet_lambda_7ee7fcb4_operator_call(BSFixedString* message);

    LocalArray** array; // 0x00
    uint32_t*         count; // 0x08
    State*  state; // 0x10
};

// Reports that the array cannot grow by the requested count and returns the formatted message.
void Context::BSScriptInternalCodeTasklet_lambda_7ee7fcb4_operator_call(BSFixedString* arsError)
{
    char serror[0x400];
    FormatTextBuffer(serror, sizeof(serror), "Array has %u elements out of a maximum of %u and cannot be expanded to add %u more items",
                     (*array)->size, 0x80, *count);
    char serrorWithStack[0x400];
    BSScript_FormatError_Stack(state->logger, serror, 2, serrorWithStack, sizeof(serrorWithStack));
    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_7ee7fcb4_operator_call

// @f4 0x14277ba80  bsscript/BSScriptInternalCodeTasklet.cpp:2306
namespace ns_BSScriptInternalCodeTasklet_lambda_b223b0b0_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Array insert position must be an integer".  src: STRING "Array insert position must be an integer"
void BSScriptInternalCodeTasklet_lambda_b223b0b0_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Array insert position must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_b223b0b0_operator_call

// @f4 0x14277bae0  bsscript/BSScriptInternalCodeTasklet.cpp:2323
namespace ns_BSScriptInternalCodeTasklet_lambda_8f75d074_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be inserted into".  src: STRING "Variable isn't an array and cannot be inserted into"
void BSScriptInternalCodeTasklet_lambda_8f75d074_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Variable isn't an array and cannot be inserted into", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_8f75d074_operator_call

// @f4 0x14277bb40  bsscript/BSScriptInternalCodeTasklet.cpp:2336
namespace ns_BSScriptInternalCodeTasklet_lambda_de09c78a_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot insert a value into an array with a negative index".  src: STRING "Cannot insert a value into an array with a negative index"
void BSScriptInternalCodeTasklet_lambda_de09c78a_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot insert a value into an array with a negative index", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_de09c78a_operator_call

// @f4 0x14277bba0  bsscript/BSScriptInternalCodeTasklet.cpp:2354
namespace ns_BSScriptInternalCodeTasklet_lambda_f096702f_operator_call {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct BSFixedString;
struct ScriptStack;

struct ErrorSource
{
    void* unk00;
    void* unk08;
    ScriptStack* stack;
};

void BSScript_FormatError_Stack(ScriptStack* stack, const char* text, uint32_t severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(BSFixedString* string, const char* text);

struct ArrayFullError
{
    const ErrorSource* source;

    void BSScriptInternalCodeTasklet_lambda_f096702f_operator_call(BSFixedString* message) const;
};

// Builds the "array is full" error text (128-element limit), decorates it with the
// script stack, and stores the result in the message string.
void ArrayFullError::BSScriptInternalCodeTasklet_lambda_f096702f_operator_call(BSFixedString* arsError) const
{
    char serror[1024];
    FormatTextBuffer(serror, sizeof(serror), "Array is full with %u elements and cannot be expanded to add more items", 128);
    char serrorWithStack[1024];
    BSScript_FormatError_Stack(source->stack, serror, 2, serrorWithStack, sizeof(serrorWithStack));
    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_f096702f_operator_call

// @f4 0x14277bc40  bsscript/BSScriptInternalCodeTasklet.cpp:2366
namespace ns_BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, const char* src, int mode, char* out, int outSize);
extern "C" void BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Cannot_insert_new_item_into_index_u_as_i[];

struct BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call_Struct {
    uint32_t* unk00;
    uint32_t* unk08;
    uint64_t unk10;
};

extern "C" void BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call(BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call_Struct* self, void* arsError)
{
    uint32_t* p8 = self->unk08;
    uint32_t count = *p8;
    if (count != 0) {
        count = count - 1;
    } else {
        count = 0;
    }

    uint32_t* p0 = self->unk00;
    uint32_t value = *p0;

    char serror[0x400];
    BSsprintf_char_uint64(serror, 0x400, str_Cannot_insert_new_item_into_index_u_as_i, value, count);

    uint64_t* p10 = reinterpret_cast<uint64_t*>(self->unk10);
    void* obj = reinterpret_cast<void*>(p10[2]);

    char serrorWithStack[0x400];
    BSScript_FormatError_Stack(obj, serror, 2, serrorWithStack, 0x400);

    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call

// @f4 0x14277bcf0  bsscript/BSScriptInternalCodeTasklet.cpp:2425
namespace ns_BSScriptInternalCodeTasklet_lambda_fffb0ebd_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be removed from".  src: STRING "Variable isn't an array and cannot be removed from"
void BSScriptInternalCodeTasklet_lambda_fffb0ebd_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Variable isn't an array and cannot be removed from", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_fffb0ebd_operator_call

// @f4 0x14277bd50  bsscript/BSScriptInternalCodeTasklet.cpp:2471
namespace ns_BSScriptInternalCodeTasklet_lambda_713d9943_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Array remove position must be an integer".  src: STRING "Array remove position must be an integer"
void BSScriptInternalCodeTasklet_lambda_713d9943_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Array remove position must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_713d9943_operator_call

// @f4 0x14277bdb0  bsscript/BSScriptInternalCodeTasklet.cpp:2480
namespace ns_BSScriptInternalCodeTasklet_lambda_3961a85e_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Array remove count must be an integer".  src: STRING "Array remove count must be an integer"
void BSScriptInternalCodeTasklet_lambda_3961a85e_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Array remove count must be an integer", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_3961a85e_operator_call

// @f4 0x14277be10  bsscript/BSScriptInternalCodeTasklet.cpp:2497
namespace ns_BSScriptInternalCodeTasklet_lambda_e70861b1_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Variable isn't an array and cannot be removed from".  src: STRING "Variable isn't an array and cannot be removed from"
void BSScriptInternalCodeTasklet_lambda_e70861b1_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Variable isn't an array and cannot be removed from", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_e70861b1_operator_call

// @f4 0x14277be70  bsscript/BSScriptInternalCodeTasklet.cpp:2511
namespace ns_BSScriptInternalCodeTasklet_lambda_2694ca28_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot remove values from an array with a negative index".  src: STRING "Cannot remove values from an array with a negative index"
void BSScriptInternalCodeTasklet_lambda_2694ca28_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot remove values from an array with a negative index", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_2694ca28_operator_call

// @f4 0x14277bed0  bsscript/BSScriptInternalCodeTasklet.cpp:2520
namespace ns_BSScriptInternalCodeTasklet_lambda_20df7b2a_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot remove values from an array with a negative or zero count".  src: STRING "Cannot remove values from an array with a negative or zero count"
void BSScriptInternalCodeTasklet_lambda_20df7b2a_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot remove values from an array with a negative or zero count", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_20df7b2a_operator_call

// @f4 0x14277bf40  bsscript/BSScriptInternalCodeTasklet.cpp:2538
namespace ns_BSScriptInternalCodeTasklet_lambda_aa90b4a2_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, const char* src, int mode, char* out, int outSize);
extern "C" void BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Cannot_remove_item_from_index_u_as_it_is[];

struct BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call_Struct {
    uint32_t* unk00;
    uint32_t* unk08;
    uint64_t unk10;
};

extern "C" void BSScriptInternalCodeTasklet_lambda_aa90b4a2_operator_call(BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call_Struct* self, void* arsError)
{
    uint32_t* p8 = self->unk08;
    uint32_t count = *p8;
    if (count != 0) {
        count = count - 1;
    } else {
        count = 0;
    }

    uint32_t* p0 = self->unk00;
    uint32_t value = *p0;

    char serror[0x400];
    BSsprintf_char_uint64(serror, 0x400, str_Cannot_remove_item_from_index_u_as_it_is, value, count);

    uint64_t* p10 = reinterpret_cast<uint64_t*>(self->unk10);
    void* obj = reinterpret_cast<void*>(p10[2]);

    char serrorWithStack[0x400];
    BSScript_FormatError_Stack(obj, serror, 2, serrorWithStack, 0x400);

    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_aa90b4a2_operator_call

// @f4 0x14277bff0  bsscript/BSScriptInternalCodeTasklet.cpp:2596
namespace ns_BSScriptInternalCodeTasklet_lambda_cb6ba699_operator_call {
struct ScriptStack;
struct BSFixedString;

void BSScript_FormatError_Stack(ScriptStack* stack, const char* text, int severity, char* buffer, uint32_t bufferSize);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);

struct StackHolder
{
    void* unk00;
    void* unk08;
    ScriptStack* stack;
};

struct ClearArrayErrorCapture
{
    const StackHolder* source;

    void BSScriptInternalCodeTasklet_lambda_cb6ba699_operator_call(BSFixedString* message) const;
};

// Formats the "cannot clear a non-array variable" script error for the captured stack into a message string.
void ClearArrayErrorCapture::BSScriptInternalCodeTasklet_lambda_cb6ba699_operator_call(BSFixedString* arsError) const
{
    char serrorText[1024];
    BSScript_FormatError_Stack(source->stack, "Variable isn't an array and cannot cleared", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_cb6ba699_operator_call

// @f4 0x14277c050  bsscript/BSScriptInternalCodeTasklet.cpp:2661
namespace ns_BSScriptInternalCodeTasklet_lambda_31d42345_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot create a struct into a non-struct variable".  src: STRING "Cannot create a struct into a non-struct variable"
void BSScriptInternalCodeTasklet_lambda_31d42345_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot create a struct into a non-struct variable", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_31d42345_operator_call

// @f4 0x14277c0b0  bsscript/BSScriptInternalCodeTasklet.cpp:2699
namespace ns_BSScriptInternalCodeTasklet_lambda_3ec8a23c_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Variable isn't a struct and therefore has no member variables".  src: STRING "Variable isn't a struct and therefore has no member variables"
void BSScriptInternalCodeTasklet_lambda_3ec8a23c_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Variable isn't a struct and therefore has no member variables", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_3ec8a23c_operator_call

// @f4 0x14277c120  bsscript/BSScriptInternalCodeTasklet.cpp:2740
namespace ns_BSScriptInternalCodeTasklet_lambda_b39e6330_operator_call {
struct Context {
    void* names;   // 00
    void* table;   // 08
};
void BSFixedString_ctor(void* name);
void BSScript_ByteCode_Argument_GetStringLiteral(void* names, void* name);
void BSScript_Internal_CodeTasklet_GetStructVariable(void* table, void* key, void* name, void** result);
void BSFixedString_dtor(void* name);

// Looks the key up (BSScript_Internal_CodeTasklet_GetStructVariable) under the context's current name (BSScript_ByteCode_Argument_GetStringLiteral); null when not found.
void* BSScriptInternalCodeTasklet_lambda_b39e6330_operator_call(Context* context, void* arTarget)
{
    char name[8];
    BSFixedString_ctor(name);
    BSScript_ByteCode_Argument_GetStringLiteral(context->names, name);
    void* ptargetVariable = 0;
    BSScript_Internal_CodeTasklet_GetStructVariable(context->table, arTarget, name, &ptargetVariable);
    BSFixedString_dtor(name);
    return ptargetVariable;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_b39e6330_operator_call

// @f4 0x14277c190  bsscript/BSScriptInternalCodeTasklet.cpp:2750
namespace ns_BSScriptInternalCodeTasklet_lambda_76127435_operator_call {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSSpinLock_Lock(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object* BSScript_Variable_AsStructReference(void*);
void* BSScript_Struct_dtor(void*);

void BSScriptInternalCodeTasklet_lambda_76127435_operator_call(void* apArg1, void* arLockVar)
{
    Object* result = BSScript_Variable_AsStructReference(arLockVar);
    void* value6 = result->m0;
    if (result->m0 != 0)
    {
        Object2* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m0);
        if (value2 != 0)
        {
            BSSpinLock_Lock(&value2->m4, 0);
            if (_InterlockedDecrement((long*)&value2->m0) == 0)
            {
                BSScript_Struct_dtor(value2);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
                return;
            }
        }
        value6 = value2;
    }
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_76127435_operator_call

// @f4 0x14277c210  bsscript/BSScriptInternalCodeTasklet.cpp:2756
namespace ns_BSScriptInternalCodeTasklet_lambda_76127435_helper_func_cdecl {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// An intrusively counted object (count at +0) with a member at +4 that is reset below.
struct CountedObject
{
	volatile long m_refCount;  // 00
	uint32_t      m_member04;  // 04
};

// Returns the global smart pointer to the object.
struct CountedPointer;
CountedPointer* BSScript_Variable_AsStructReference();
// The member's reset, given 0.
void BSSpinLock_Lock(void* a_member, unsigned int a_value);
// The object's destructor (not bound by name in the symbol map).
void BSScript_Struct_dtor(CountedObject* a_object);

// A smart pointer to the object: copying it takes a reference (the release is written out below).
struct CountedPointer
{
	CountedObject* m_object;

	CountedPointer(const CountedPointer& a_rhs) : m_object(a_rhs.m_object)
	{
		if (a_rhs.m_object)
			_InterlockedIncrement(&a_rhs.m_object->m_refCount);
	}
};

// Takes a reference to the current object, resets its member at +4, and drops the reference again; the last
// reference destroys the object and gives its memory back to the game's memory manager.
void BSScriptInternalCodeTasklet_lambda_76127435_helper_func_cdecl()
{
	CountedPointer pointer(*BSScript_Variable_AsStructReference());

	if (pointer.m_object) {
		CountedObject* object = pointer.m_object;
		BSSpinLock_Lock(&object->m_member04, 0);
		if (_InterlockedDecrement(&object->m_refCount) == 0) {
			BSScript_Struct_dtor(object);
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.Deallocate(object, false);
		}
	}
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_76127435_helper_func_cdecl

// @f4 0x14277c2a0  bsscript/BSScriptInternalCodeTasklet.cpp:2758
namespace ns_BSScriptInternalCodeTasklet_lambda_d2f89bfd_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSScript_Struct_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct Struct {
    long refCount;
    BSSpinLock lock;
};

struct StructPtr {
    Struct* ptr;
};

StructPtr* BSScript_Variable_AsStructReference(void* var);

void BSScriptInternalCodeTasklet_lambda_d2f89bfd_operator_call(void* closure, void* arLockVar)
{
    StructPtr* result = BSScript_Variable_AsStructReference(arLockVar);
    Struct* value6 = result->ptr;
    if (result->ptr != 0)
    {
        Struct* ptr2 = result->ptr;
        _InterlockedIncrement(&result->ptr->refCount);
        if (ptr2 != 0)
        {
            ptr2->lock.Unlock();
            if (_InterlockedDecrement(&ptr2->refCount) == 0)
            {
                BSScript_Struct_dtor(ptr2);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr2, 0);
            }
        }
        value6 = ptr2;
    }
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_d2f89bfd_operator_call

// @f4 0x14277c350  bsscript/BSScriptInternalCodeTasklet.cpp:2841
namespace ns_BSScriptInternalCodeTasklet_lambda_c78f3e46_ctor {
void BSFixedString_ctor_2(void*, void*);

void* BSScriptInternalCodeTasklet_lambda_c78f3e46_ctor(void* apArg1, void* _This, void* _SvarName)
{
    *reinterpret_cast<void**>(apArg1) = _This;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    _This = _SvarName;
    BSFixedString_ctor_2(apArg1, _This);
    return temp;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_c78f3e46_ctor

// @f4 0x14277c380  bsscript/BSScriptInternalCodeTasklet.cpp:2835
namespace ns_BSScriptInternalCodeTasklet_lambda_c78f3e46_operator_call {
struct LocalizationService;


struct ScriptMessageOwner
{
    void* dispatch;
    void* scriptState;
    LocalizationService* localization;
};

struct AssignmentError
{
    ScriptMessageOwner* owner;
    FixedString variableName;
};

const char* BSFixedString_QString(const FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);
void BSScript_FormatError_Stack(LocalizationService* localization, const char* source,
                   uint32_t options, char* destination, uint32_t capacity);
FixedString* BSFixedString_operator_shl(FixedString* string, const char* text);

void BSScriptInternalCodeTasklet_lambda_c78f3e46_operator_call(const AssignmentError* error, FixedString& arsWarning)
{
    char swarning[1024];
    char swarningWithStack[1024];
    BSsprintf_char_uint64(swarning, sizeof(swarning),
                  "Assigning None to a non-object variable named \"%s\"",
                  BSFixedString_QString(&error->variableName));
    BSScript_FormatError_Stack(error->owner->localization, swarning, 1, swarningWithStack, sizeof(swarningWithStack));
    BSFixedString_operator_shl(&arsWarning, swarningWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_c78f3e46_operator_call

// @f4 0x14277c410  bsscript/BSScriptInternalCodeTasklet.cpp:2856
namespace ns_BSScriptInternalCodeTasklet_lambda_b27aa35e_ctor {
void BSFixedString_ctor_2(void*, void*);

void* BSScriptInternalCodeTasklet_lambda_b27aa35e_ctor(void* apArg1, void* _This, void* _SvarName)
{
    *reinterpret_cast<void**>(apArg1) = _This;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    _This = _SvarName;
    BSFixedString_ctor_2(apArg1, _This);
    return temp;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_b27aa35e_ctor

// @f4 0x14277c440  bsscript/BSScriptInternalCodeTasklet.cpp:2850
namespace ns_BSScriptInternalCodeTasklet_lambda_b27aa35e_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, const char* text, int mode, void* out, int size);
extern "C" void* BSFixedString_operator_shl(void* self, const char* text);
extern "C" const char str_Mismatched_types_assigning_to_variable_n;

struct BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void BSScriptInternalCodeTasklet_lambda_b27aa35e_operator_call(BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call_Struct* self, void* arsError)
{
    char serror[0x400];
    char serrorWithStack[0x400];

    void* text = BSFixedString_QString(reinterpret_cast<uint8_t*>(self) + 8);
    BSsprintf_char_uint64(serror, 0x400, &str_Mismatched_types_assigning_to_variable_n, text);

    void* obj = *reinterpret_cast<void**>(self);
    void* vtableObj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    BSScript_FormatError_Stack(vtableObj, serror, 2, serrorWithStack, 0x400);

    BSFixedString_operator_shl(arsError, serrorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_b27aa35e_operator_call

// @f4 0x14277c4d0  bsscript/BSScriptInternalCodeTasklet.cpp:2870
namespace ns_BSScriptInternalCodeTasklet_lambda_be5583c8_ctor {
void BSFixedString_ctor_2(void*, void*);

void* BSScriptInternalCodeTasklet_lambda_be5583c8_ctor(void* apArg1, void* _This, void* _SvarName)
{
    *reinterpret_cast<void**>(apArg1) = _This;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    _This = _SvarName;
    BSFixedString_ctor_2(apArg1, _This);
    return temp;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_be5583c8_ctor

// @f4 0x14277c500  bsscript/BSScriptInternalCodeTasklet.cpp:2863
namespace ns_BSScriptInternalCodeTasklet_lambda_be5583c8_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, void* a, uint32_t b, void* c, uint32_t d);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" char str_Mismatched_types_assigning_to_variable_n_2;

struct Cls {
    void* vtable;
};

extern "C" void* BSScriptInternalCodeTasklet_lambda_be5583c8_operator_call(Cls* self, void* arsWarning)
{
    void* rax = BSFixedString_QString(reinterpret_cast<uint8_t*>(self) + 8);
    char swarning[0x400];
    BSsprintf_char_uint64(swarning, 0x400, &str_Mismatched_types_assigning_to_variable_n_2, rax);
    void* vtable = self->vtable;
    void* fn = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    char swarningWithStack[0x400];
    BSScript_FormatError_Stack(fn, swarning, 1, swarningWithStack, 0x400);
    return BSFixedString_operator_shl(arsWarning, swarningWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_be5583c8_operator_call

// @f4 0x14277c5a0  bsscript/BSScriptInternalCodeTasklet.cpp:2909
namespace ns_BSScriptInternalCodeTasklet_lambda_87f131a2_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Self variable is read-only, cannot assign a value to it".  src: STRING "Self variable is read-only, cannot assign a value to it"
void BSScriptInternalCodeTasklet_lambda_87f131a2_operator_call(Caller* caller, Output* arError)
{
    char errorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Self variable is read-only, cannot assign a value to it", 2, errorText, sizeof(errorText));
    BSFixedString_operator_shl(arError, errorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_87f131a2_operator_call

// @f4 0x14277c600  bsscript/BSScriptInternalCodeTasklet.cpp:2929
namespace ns_BSScriptInternalCodeTasklet_lambda_82350808_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot set an object to a non-string state".  src: STRING "Cannot set an object to a non-string state"
void BSScriptInternalCodeTasklet_lambda_82350808_operator_call(Caller* caller, Output* arError)
{
    char errorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot set an object to a non-string state", 2, errorText, sizeof(errorText));
    BSFixedString_operator_shl(arError, errorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_82350808_operator_call

// @f4 0x14277c650  bsscript/BSScriptInternalCodeTasklet.cpp:3267
namespace ns_BSScriptInternalCodeTasklet_lambda_dc3cd416_ctor {
// A small list header: cleared as a pointer and as a count.
struct List
{
    void Clear()
    {
        head = NULL;
        count = 0;
        tail = NULL;
    }

    union
    {
        void*    head;  // 0x00
        uint32_t count; // 0x00
    };
    void* tail;         // 0x08
};

void BSScript_Variable_Assign(List* list, void* source);

struct Object
{
    Object* BSScriptInternalCodeTasklet_lambda_dc3cd416_ctor(void* owner, void* source, void* const* extra); // constructor

    void*          owner; // 0x00
    List list;  // 0x08
    void*          extra; // 0x18
};

Object* Object::BSScriptInternalCodeTasklet_lambda_dc3cd416_ctor(void* _This, void* _ASource, void* const* _ATargetType)
{
    owner = _This;
    list.Clear();
    BSScript_Variable_Assign(&list, _ASource);
    extra = *_ATargetType;
    return this;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_dc3cd416_ctor

// @f4 0x14277c6a0  bsscript/BSScriptInternalCodeTasklet.cpp:3256
namespace ns_BSScriptInternalCodeTasklet_lambda_dc3cd416_operator_call {
extern uint8_t str_Cannot_cast_from_s_to_s[];

void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_ctor(uint64_t);
void BSFixedString_dtor(uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSScript_FormatError_Stack(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);
void BSScript_TypeAsString(uint64_t, uint64_t);

void BSScriptInternalCodeTasklet_lambda_dc3cd416_operator_call(int64_t *self, uint64_t arsError)
{
    uint64_t string;
    uint64_t string2;
    uint8_t value3 [8];
    uint8_t ssourceType [8];
    uint8_t serror [1024];
    uint8_t serrorWithStack [1024];

    BSFixedString_ctor((uint64_t)(ssourceType));
    BSFixedString_ctor((uint64_t)(value3));
    BSScript_TypeAsString((uint64_t)(self + 1), (uint64_t)(ssourceType));
    BSScript_TypeAsString((uint64_t)(self + 3), (uint64_t)(value3));
    string = BSFixedString_QString((uint64_t)(value3));
    string2 = BSFixedString_QString((uint64_t)(ssourceType));
    BSsprintf_char_uint64((uint64_t)(serror), (uint64_t)(0x400), (uint64_t)(str_Cannot_cast_from_s_to_s), (uint64_t)(string2), (uint64_t)(string));
    BSScript_FormatError_Stack((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(serror), (uint64_t)(2), (uint64_t)(serrorWithStack), (uint32_t)(0x400));
    BSFixedString_operator_shl((uint64_t)(arsError), (uint64_t)(serrorWithStack));
    BSFixedString_dtor((uint64_t)(value3));
    BSFixedString_dtor((uint64_t)(ssourceType));
    return;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_dc3cd416_operator_call

// @f4 0x14277c7b0  bsscript/BSScriptInternalCodeTasklet.cpp:3633
namespace ns_BSScriptInternalCodeTasklet_lambda_db105bbc_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot access a variable of a None struct".  src: STRING "Cannot access a variable of a None struct"
void BSScriptInternalCodeTasklet_lambda_db105bbc_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot access a variable of a None struct", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_db105bbc_operator_call

// @f4 0x14277c820  bsscript/BSScriptInternalCodeTasklet.cpp:3643
namespace ns_BSScriptInternalCodeTasklet_lambda_df72233b_operator_call {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct BSScriptInternalCodeTasklet_lambda_df72233b_operator_call_Name {
    char unknown0[0x10];
    char text[8];
};

struct BSScriptInternalCodeTasklet_lambda_df72233b_operator_call_Sink {
    char unknown0[0x10];
    void* handler;
};

struct BSScriptInternalCodeTasklet_lambda_df72233b_operator_call_Owner {
    BSScriptInternalCodeTasklet_lambda_df72233b_operator_call_Name** name;
    void* object;
    BSScriptInternalCodeTasklet_lambda_df72233b_operator_call_Sink* sink;

    void BSScriptInternalCodeTasklet_lambda_df72233b_operator_call(BSFixedString* result);
};

const char* BSFixedString_QString(void* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_FormatError_Stack(void* handler, const char* text, int mode, char* output, uint32_t outputSize);

extern const char str_Struct_type_s_does_not_contain_a_variabl[];

// Builds a formatted description from the object and owner names, passes it through the handler and stores the result.
void BSScriptInternalCodeTasklet_lambda_df72233b_operator_call_Owner::BSScriptInternalCodeTasklet_lambda_df72233b_operator_call(BSFixedString* arsError)
{
    char serrorText[0x400];
    char serrorWithStack[0x400];
    const char* objectName = BSFixedString_QString(object);
    const char* ownerName = BSFixedString_QString((char*)*name + 0x10);
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Struct_type_s_does_not_contain_a_variabl, ownerName, objectName);
    BSScript_FormatError_Stack(sink->handler, serrorText, 2, serrorWithStack, sizeof(serrorWithStack));
    *arsError = serrorWithStack;
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_df72233b_operator_call

// @f4 0x14277c8e0  bsscript/BSScriptInternalCodeTasklet.cpp:3656
namespace ns_BSScriptInternalCodeTasklet_lambda_55b0c554_operator_call {
struct Output;

void BSScript_FormatError_Stack(Log* log, const char* text, int severity, char* buffer, uint32_t size);
void BSFixedString_operator_shl(Output* out, const char* text);

// Reports "Cannot access a member variable of a non-struct variable".  src: STRING "Cannot access a member variable of a non-struct variable"
void BSScriptInternalCodeTasklet_lambda_55b0c554_operator_call(Caller* caller, Output* arsError)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(caller->machine->log, "Cannot access a member variable of a non-struct variable", 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_55b0c554_operator_call

// @f4 0x14277c950  bsscript/BSScriptInternalCodeTasklet.cpp:3924
namespace ns_BSScriptInternalCodeTasklet_lambda_59e0bd90_operator_call {
// Real name (Bethesda 1.10.155 PDB, ported by identical body): the error-message
// lambda of BSScript::Internal::CodeTasklet::FindArrayElementImpl. It formats the
// "array start index out of range" error with the current stack trace and appends
// it to the cached message string.  // src: PDB 1.10.155

extern const char str_Array_start_index_d_is_out_of_range_d_u[];  // "Array start index %d is out of range (%d-%u)"  // src: STRING

// The dynamic array of script variables at the tail of BSScript::Array.
// src: PDB 1.10.155
struct ScriptArrayElements
{
    void* data;             // +0x00
    uint32_t capacity;      // +0x08
    uint32_t pad0C;         // +0x0C
    uint32_t size;          // +0x10 element count
    uint32_t pad14;         // +0x14
};

// BSScript::Array, as far as the element count is concerned.  // src: PDB 1.10.155
struct ScriptArray
{
    uint32_t uiRefCount;            // +0x00 BSIntrusiveRefCounted
    uint32_t pad04;                 // +0x04
    uint64_t elementType;           // +0x08 BSScript::TypeInfo
    uint32_t owningThread;          // +0x10 BSSpinLock::owningThread
    uint32_t lockCount;             // +0x14 BSSpinLock::lockCount
    ScriptArrayElements elements;   // +0x18
};

// BSTSmartPointer<BSScript::Array> is just the pointer.  // src: PDB 1.10.155
struct ScriptArrayPtr
{
    ScriptArray* pPtr;  // +0x00
};

// BSScript::Internal::CodeTasklet; only the stack pointer is read.  // src: PDB 1.10.155
struct CodeTasklet
{
    uint32_t uiRefCount;  // +0x00 BSIntrusiveRefCounted
    uint32_t pad04;       // +0x04
    void* vftable;        // +0x08 IFuncCallQuery
    void* pStack;         // +0x10 BSScript::Stack
};

// What the error-message lambda captured.  // src: PDB 1.10.155
struct FindArrayElementError
{
    int* aStartIndex;                    // +0x00
    bool* aReverseFind;                  // +0x08
    const ScriptArrayPtr* aspArray;      // +0x10
    CodeTasklet* __this;                 // +0x18
};

int BSsprintf_char_uint64(char* buf, uint64_t bufSize, const char* fmt, ...);  // BSsprintf
void BSFixedString_operator_shl(void* outString, const char* text);                 // BSFixedString::operator<<
void BSScript_FormatError_Stack(void* stack, const char* error, int severity, char* outBuf, uint32_t outBufSize);  // BSScript::FormatError

void BSScriptInternalCodeTasklet_lambda_59e0bd90_operator_call(FindArrayElementError* a_captures, void* arError)
{
    char error[1024];
    char errorWithStack[1024];

    BSsprintf_char_uint64(error, 0x400, str_Array_start_index_d_is_out_of_range_d_u,
        *a_captures->aStartIndex,
        *a_captures->aReverseFind ? -1 : 0,
        a_captures->aspArray->pPtr->elements.size - 1);
    BSScript_FormatError_Stack(a_captures->__this->pStack, error, 2 /* ERR_ERROR */, errorWithStack, 0x400);
    BSFixedString_operator_shl(arError, errorWithStack);
}
}   // namespace ns_BSScriptInternalCodeTasklet_lambda_59e0bd90_operator_call

// @f4 0x14277d9b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_0036e789 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_0036e789(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_0036e789

// @f4 0x14277da30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_03f40d5b {
struct ScriptLog;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_lambda_03f40d5b(ScriptLog* log, const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_vftable;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(log, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_03f40d5b

// @f4 0x14277dab0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_05e45791 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_05e45791(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_05e45791

// @f4 0x14277db30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_0bf7f2a0 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_0bf7f2a0(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_0bf7f2a0

// @f4 0x14277dbb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_0d75bd85 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_0d75bd85(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_0d75bd85

// @f4 0x14277dc30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_135c095b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_135c095b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_135c095b

// @f4 0x14277dcb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_1f3d803f {
struct ScriptLog;

struct CachedErrorMessage
{
    const void* vtable;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_vftable[];

CachedErrorMessage* BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
FixedString* BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_lambda_1f3d803f(ScriptLog* log, const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_vftable;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(log, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_1f3d803f

// @f4 0x14277dd30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_1f696009 {
// Forward declarations for types not in shared headers

struct BSScript_ICachedErrorMessage_vtbl;  // src: PDB 1.10.155

struct BSScript_ICachedErrorMessage  // src: PDB 1.10.155
{
    BSScript_ICachedErrorMessage_vtbl *__vftable;
};

struct CachedErrorMessageImpl_lambda : BSScript_ICachedErrorMessage  // src: reasoned
{
    const void *m_functor;
};

struct BSScript_ErrorLogger;  // src: PDB 1.10.155

struct PostErrorLocals  // src: reasoned
{
    CachedErrorMessageImpl_lambda cachedMsg;
    BSFixedString fixedStr;
};

// Callee declarations
extern void __fastcall BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage *pThis);
extern void __fastcall BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage *pThis);
extern void __fastcall BSFixedString_ctor(BSFixedString *pThis);
extern void __fastcall BSFixedString_dtor(BSFixedString *pThis);
extern void __fastcall BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript_ErrorLogger *pThis, BSScript_ICachedErrorMessage *pError, unsigned int aSeverity);

// Vtable for CachedErrorMessageImpl lambda
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_vftable;

void __fastcall BSScript_ErrorLogger_PostError_lambda_1f696009(
    BSScript_ErrorLogger *pThis,
    const void *aFunctorOrString,
    unsigned int aSeverity)
{
    PostErrorLocals locals;

    BSScript_ICachedErrorMessage_ctor(&locals.cachedMsg);
    locals.cachedMsg.__vftable = (BSScript_ICachedErrorMessage_vtbl *)&BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_vftable;
    locals.cachedMsg.m_functor = aFunctorOrString;
    BSFixedString_ctor(&locals.fixedStr);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(pThis, &locals.cachedMsg, aSeverity);
    BSFixedString_dtor(&locals.fixedStr);
    BSScript_ICachedErrorMessage_dtor(&locals.cachedMsg);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_1f696009

// @f4 0x14277ddb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_20df7b2a {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_20df7b2a(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_20df7b2a

// @f4 0x14277de30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_231cc2d7 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_231cc2d7(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_231cc2d7

// @f4 0x14277deb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_2694ca28 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_2694ca28(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2694ca28

// @f4 0x14277df30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_2a657124 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_2a657124(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2a657124

// @f4 0x14277dfb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_31d42345 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_31d42345(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_31d42345

// @f4 0x14277e030  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_37c06a68 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_37c06a68(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_37c06a68

// @f4 0x14277e0b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_38168a79 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_38168a79(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_38168a79

// @f4 0x14277e130  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_3961a85e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_3961a85e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3961a85e

// @f4 0x14277e1b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_3b3fc679 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_3b3fc679(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3b3fc679

// @f4 0x14277e230  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_3d8bdbfe {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_3d8bdbfe(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3d8bdbfe

// @f4 0x14277e2b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_3ec8a23c {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_3ec8a23c(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3ec8a23c

// @f4 0x14277e330  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_5442fb5b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_5442fb5b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_5442fb5b

// @f4 0x14277e3b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_55b0c554 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_55b0c554(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_55b0c554

// @f4 0x14277e430  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_5752f5e0 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_5752f5e0(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_5752f5e0

// @f4 0x14277e4b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_59e0bd90 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_59e0bd90(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_59e0bd90

// @f4 0x14277e530  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_65e3ac93 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_65e3ac93(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_65e3ac93

// @f4 0x14277e5b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_6cc2429a {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_6cc2429a(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_6cc2429a

// @f4 0x14277e630  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_713d9943 {
struct ScriptLog;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_lambda_713d9943(ScriptLog* log, const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_vftable;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(log, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_713d9943

// @f4 0x14277e6b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_71627b81 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_71627b81(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_71627b81

// @f4 0x14277e730  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_732bf4c6 {
struct ScriptLog;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_lambda_732bf4c6(ScriptLog* log, const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_vftable;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(log, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_732bf4c6

// @f4 0x14277e7b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_7aeb830e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_7aeb830e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_7aeb830e

// @f4 0x14277e830  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_7b19da4d {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_7b19da4d(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_7b19da4d

// @f4 0x14277e8b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_7ee7fcb4 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_7ee7fcb4(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_7ee7fcb4

// @f4 0x14277e930  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_82350808 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_82350808(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_82350808

// @f4 0x14277e9b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_87f131a2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_87f131a2(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_87f131a2

// @f4 0x14277ea30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_8862c08c {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_8862c08c(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_8862c08c

// @f4 0x14277eab0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_8f75d074 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_8f75d074(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_8f75d074

// @f4 0x14277eb30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_8faa52d4 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_8faa52d4(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_8faa52d4

// @f4 0x14277ebb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_9685fa74 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_9685fa74(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_9685fa74

// @f4 0x14277ec30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_99f4dfdd {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_99f4dfdd(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_99f4dfdd

// @f4 0x14277ecb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_a13136b0 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_a13136b0(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_a13136b0

// @f4 0x14277ed30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_aa90b4a2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_aa90b4a2(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_aa90b4a2

// @f4 0x14277edb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_ab282576 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_ab282576(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_ab282576

// @f4 0x14277ee30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_b223b0b0 {
struct ScriptLog;

struct CachedErrorMessage
{
    const void* vtable;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_vftable[];

CachedErrorMessage* BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
FixedString* BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptLog* log, CachedErrorMessage* error, uint32_t severity);

void BSScript_ErrorLogger_PostError_lambda_b223b0b0(ScriptLog* log, const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_vftable;
    BSFixedString_ctor(&error.cachedText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(log, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_b223b0b0

// @f4 0x14277eeb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_b27aa35e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_b27aa35e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_b27aa35e

// @f4 0x14277ef30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_b32fc1ec {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_b32fc1ec(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_b32fc1ec

// @f4 0x14277efb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_b33dd30f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_b33dd30f(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}


}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_b33dd30f

// @f4 0x14277f030  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_bd382ebe {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_bd382ebe(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_bd382ebe

// @f4 0x14277f0b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_be5583c8 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_be5583c8(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_be5583c8

// @f4 0x14277f130  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_c27e0645 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_c27e0645(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c27e0645

// @f4 0x14277f1b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_c78f3e46 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_c78f3e46(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c78f3e46

// @f4 0x14277f230  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_c940b58b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_c940b58b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c940b58b

// @f4 0x14277f2b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_cb6ba699 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_cb6ba699(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_cb6ba699

// @f4 0x14277f330  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_d81cd7ed {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_d81cd7ed(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_d81cd7ed

// @f4 0x14277f3b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_db105bbc {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_db105bbc(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_db105bbc

// @f4 0x14277f430  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_dc3cd416 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_dc3cd416(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_dc3cd416

// @f4 0x14277f4b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_de09c78a {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_de09c78a(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_de09c78a

// @f4 0x14277f530  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_df72233b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_df72233b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_df72233b

// @f4 0x14277f5b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_e13128af {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_e13128af(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e13128af

// @f4 0x14277f630  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_e24d17b2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_e24d17b2(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e24d17b2

// @f4 0x14277f6b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_e6f311dd {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_e6f311dd(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e6f311dd

// @f4 0x14277f730  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_e70861b1 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_e70861b1(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e70861b1

// @f4 0x14277f7b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_ea75c84e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_ea75c84e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_ea75c84e

// @f4 0x14277f830  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_eaaf9a1e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_eaaf9a1e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_eaaf9a1e

// @f4 0x14277f8b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_f096702f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_f096702f(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f096702f

// @f4 0x14277f930  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_f264e7f2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_f264e7f2(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f264e7f2

// @f4 0x14277f9b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_f2db2796 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_f2db2796(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f2db2796

// @f4 0x14277fa30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_fffb0ebd {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_fffb0ebd(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_fffb0ebd

// @f4 0x14277fab0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_4651b87c {
extern "C" int BSScript_TypeInfo_GetRawType(void* self);
extern "C" void BSScript_Internal_CodeTasklet_GetArrayElement(void* self, void* a, uint32_t b, void* out);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void* std_Callable_obj_ApplyX_lambda_4651b87c(Cls* self, void* _V0)
{
    void* rbx = self->unk00;
    uint32_t r8d;
    if (BSScript_TypeInfo_GetRawType(rbx) == 3) {
        r8d = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rbx) + 8);
    } else {
        r8d = 0;
    }
    void* out = nullptr;
    BSScript_Internal_CodeTasklet_GetArrayElement(self->unk08, _V0, r8d, &out);
    return out;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_4651b87c

// @f4 0x14277fb10  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_b39e6330 {
struct Context {
    void* names;   // 00
    void* table;   // 08
};
void BSFixedString_ctor(void* name);
void BSScript_ByteCode_Argument_GetStringLiteral(void* names, void* name);
void BSScript_Internal_CodeTasklet_GetStructVariable(void* table, void* key, void* name, void** result);
void BSFixedString_dtor(void* name);

// Looks the key up (BSScript_Internal_CodeTasklet_GetStructVariable) under the context's current name (BSScript_ByteCode_Argument_GetStringLiteral); null when not found.
void* std_Callable_obj_ApplyX_lambda_b39e6330(Context* context, void* _V0)
{
    char name[8];
    BSFixedString_ctor(name);
    BSScript_ByteCode_Argument_GetStringLiteral(context->names, name);
    void* result = 0;
    BSScript_Internal_CodeTasklet_GetStructVariable(context->table, _V0, name, &result);
    BSFixedString_dtor(name);
    return result;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_b39e6330

// @f4 0x14277fc80  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_16114c1d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_16114c1d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_16114c1d {
    explicit ScriptArrayCallbackImpl_16114c1d(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_16114c1d), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_16114c1d_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_16114c1d));
    function->impl = new (block) ScriptArrayCallbackImpl_16114c1d(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_16114c1d

// @f4 0x14277ff90  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_16114c1d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_16114c1d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_16114c1d {
    explicit ScriptArrayCallbackImpl_16114c1d(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_16114c1d), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_16114c1d_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_16114c1d));
    function->impl = new (block) ScriptArrayCallbackImpl_16114c1d(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_16114c1d

// @f4 0x142780490  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BSScript_Struct_BSAutoLockDefaultPolicy_ctor {
uint64_t BSSpinLock_Lock(uint64_t, uint32_t);

uint64_t BSAutoLock_BSScript_Struct_BSAutoLockDefaultPolicy_ctor(uint64_t self, uint64_t arLock)
{
    *reinterpret_cast<uint64_t*>(self) = arLock;
    BSSpinLock_Lock(arLock + 0x4, 0);
    return self;
}
}   // namespace ns_BSAutoLock_BSScript_Struct_BSAutoLockDefaultPolicy_ctor

// @f4 0x1427805c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_ctor

// @f4 0x142780600  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_ctor

// @f4 0x142780640  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_ctor

// @f4 0x142780680  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_ctor

// @f4 0x1427806c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_ctor

// @f4 0x142780700  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_ctor

// @f4 0x142780740  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_ctor

// @f4 0x142780780  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_ctor

// @f4 0x1427807c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_ctor

// @f4 0x142780800  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x142780840  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_ctor

// @f4 0x142780880  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_ctor

// @f4 0x1427808c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_ctor

// @f4 0x142780900  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_ctor {

// A cached error message: a vtable, the callable that produces the text, and the text itself.
struct CachedErrorMessageImpl {
    void* vtable;               // 0x00
    void* callable;             // 0x08
    BSFixedString text;     // 0x10
};

// The class's vtable.
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_vftable;

// Initialises the shared error-message base.
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageImpl* self);
// Constructs the message text storage.
void BSFixedString_ctor(BSFixedString* text);

CachedErrorMessageImpl* BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_ctor(CachedErrorMessageImpl* self, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(self);
    self->callable = aFunctor;
    self->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_vftable;
    BSFixedString_ctor(&self->text);
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_ctor

// @f4 0x142780940  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_ctor

// @f4 0x142780980  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_ctor

// @f4 0x1427809c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_ctor

// @f4 0x142780a00  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_ctor

// @f4 0x142780a40  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_ctor

// @f4 0x142780a80  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_ctor

// @f4 0x142780ac0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_ctor

// @f4 0x142780b00  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_ctor

// @f4 0x142780b40  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_ctor

// @f4 0x142780b80  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_ctor

// @f4 0x142780bc0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_ctor

// @f4 0x142780c00  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_ctor

// @f4 0x142780c40  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x142780c80  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_ctor

// @f4 0x142780cc0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_ctor

// @f4 0x142780d00  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_ctor

// @f4 0x142780d40  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_ctor

// @f4 0x142780d80  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_ctor

// @f4 0x142780dc0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_ctor

// @f4 0x142780e00  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_ctor

// @f4 0x142780e40  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_ctor

// @f4 0x142780e80  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_ctor

// @f4 0x142780ec0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_ctor

// @f4 0x142780f00  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_ctor

// @f4 0x142780f40  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_ctor

// @f4 0x142780f80  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_ctor

// @f4 0x142780fc0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_ctor

// @f4 0x142781000  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_ctor

// @f4 0x142781040  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x142781080  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_ctor

// @f4 0x1427810c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_ctor

// @f4 0x142781100  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_ctor

// @f4 0x142781140  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_ctor

// @f4 0x142781180  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_ctor

// @f4 0x1427811c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_ctor

// @f4 0x142781200  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_ctor

// @f4 0x142781240  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_ctor

// @f4 0x142781280  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_ctor

// @f4 0x1427812c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_ctor

// @f4 0x142781300  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_ctor

// @f4 0x142781340  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_ctor

// @f4 0x142781380  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_ctor

// @f4 0x1427813c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_ctor

// @f4 0x142781400  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_ctor

// @f4 0x142781440  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_ctor {
struct ErrorContext;
struct CachedErrorMessage;


extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorContext* context;
    FixedString cachedText;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_ctor(const ErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_ctor(const ErrorContext* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(this);
    context = aFunctor;
    dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_vftable;
    BSFixedString_ctor(&cachedText);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_ctor

// @f4 0x142781480  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x1427814c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_ctor

// @f4 0x142781500  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_ctor

// @f4 0x142781540  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_ctor

// @f4 0x142781580  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_ctor

// @f4 0x1427815c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_ctor {

void BSFixedString_ctor(BSFixedString* string);

// The lambda that builds the error text; it captures one pointer.
struct ErrorMessageBuilder
{
    const void* capture;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_vftable[];

// Stands in for BSScript::Internal::CachedErrorMessageImpl<lambda> (src: RTTI): an ICachedErrorMessage that builds
// its text on first use and keeps it.
struct CachedErrorMessageImpl
{
    const void* const* vtable;
    ErrorMessageBuilder builder;
    BSFixedString message;

    CachedErrorMessageImpl* BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_ctor(const void* capture);
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageImpl* message);

// Constructor: runs the ICachedErrorMessage constructor, keeps the builder's capture and starts with an empty message.
CachedErrorMessageImpl* CachedErrorMessageImpl::BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_ctor(const void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(this);
    vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_vftable;
    builder.capture = aFunctor;
    BSFixedString_ctor(&message);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_ctor

// @f4 0x142781600  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_ctor

// @f4 0x142781810  bsscript/BSScriptInternalCodeTasklet.cpp:45
namespace ns_BSScript_Internal_ScopedVariableLock_ctor {
class Ref {
public:
    virtual void _Copy();
    virtual void _Move();
    virtual void AddRef();  // slot 2
};
struct Owner {
    char pad00[0x18];
    Ref* ref;  // 18
};
struct ScopedVariableLock {
    void* a;               // 00
    Owner* b;    // 08
    void* c;               // 10
};

// Constructs the object from its three parts, adding a use to the owner's +0x18 object when a is set.
ScopedVariableLock* BSScript_Internal_ScopedVariableLock_ctor(ScopedVariableLock* object, void* apVariable, Owner* aLockFunc, void* aUnlockFunc)
{
    object->a = apVariable;
    object->b = aLockFunc;
    object->c = aUnlockFunc;
    if (apVariable && aLockFunc->ref) {
        aLockFunc->ref->AddRef();
    }
    return object;
}
}   // namespace ns_BSScript_Internal_ScopedVariableLock_ctor

// @f4 0x1427818e0  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_BSScript_Variable_cdecl_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_BSScript_Variable_cdecl_BSScript_Variable_dtor();
};

void ObjectStub::BSTThreadScrapFunction_BSScript_Variable_cdecl_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_BSScript_Variable_cdecl_BSScript_Variable_dtor

// @f4 0x142781930  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_void_cdecl_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_void_cdecl_BSScript_Variable_dtor();
};

void ObjectStub::BSTThreadScrapFunction_void_cdecl_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_void_cdecl_BSScript_Variable_dtor

// @f4 0x142781980  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_dtor();
};

void ObjectStub::BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_dtor

// @f4 0x142781a50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_dtor

// @f4 0x142781a70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_dtor

// @f4 0x142781a90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_dtor

// @f4 0x142781ab0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_dtor

// @f4 0x142781ad0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_dtor

// @f4 0x142781af0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_dtor

// @f4 0x142781b10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_dtor

// @f4 0x142781b30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_dtor

// @f4 0x142781b50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_dtor

// @f4 0x142781b70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_dtor

// @f4 0x142781b90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_dtor

// @f4 0x142781bb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_dtor

// @f4 0x142781bd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_dtor

// @f4 0x142781bf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_dtor

// @f4 0x142781c10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_dtor

// @f4 0x142781c30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_dtor

// @f4 0x142781c50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_dtor

// @f4 0x142781c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_dtor

// @f4 0x142781c90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_dtor

// @f4 0x142781cb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_dtor

// @f4 0x142781cd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_dtor

// @f4 0x142781cf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_dtor

// @f4 0x142781d10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_dtor

// @f4 0x142781d30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_dtor

// @f4 0x142781d50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_dtor

// @f4 0x142781d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_dtor

// @f4 0x142781d90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_dtor

// @f4 0x142781db0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_dtor

// @f4 0x142781dd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_dtor {

void BSFixedString_dtor(BSFixedString* string);

// Script error message object that keeps its text in a cached string.
struct CachedErrorMessage {
    const void* const* vtable;
    uint64_t unk08;
    BSFixedString message;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_dtor();
};

void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* object);

// Releases the cached message text, then runs the base destructor.
void CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_dtor()
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_dtor

// @f4 0x142781df0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_dtor

// @f4 0x142781e10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_dtor

// @f4 0x142781e30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_dtor

// @f4 0x142781e50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_dtor

// @f4 0x142781e70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_dtor

// @f4 0x142781e90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_dtor

// @f4 0x142781eb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_dtor

// @f4 0x142781ed0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_dtor

// @f4 0x142781ef0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_dtor

// @f4 0x142781f10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_dtor

// @f4 0x142781f30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_dtor

// @f4 0x142781f50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_dtor

// @f4 0x142781f70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_dtor

// @f4 0x142781f90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_dtor

// @f4 0x142781fb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_dtor

// @f4 0x142781fd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_dtor

// @f4 0x142781ff0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_dtor {
// Destructor of BSScript::Internal::CachedErrorMessageImpl // src: PDB 1.10.155
extern void BSFixedString_dtor(void* aString);
extern void BSScript_ICachedErrorMessage_dtor(void* aMessage);

struct CachedErrorMessage {
    char m_base[0x10];
    char m_cachedValue;  // BSFixedString at offset 0x10
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_dtor(CachedErrorMessage* self) {
    BSFixedString_dtor(&self->m_cachedValue);
    BSScript_ICachedErrorMessage_dtor(self);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_dtor

// @f4 0x142782010
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_dtor

// @f4 0x142782030
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_dtor

// @f4 0x142782050
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_dtor

// @f4 0x142782070
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_dtor

// @f4 0x142782090
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_dtor

// @f4 0x1427820b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_dtor

// @f4 0x1427820d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_dtor

// @f4 0x1427820f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_dtor

// @f4 0x142782110
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_dtor

// @f4 0x142782130
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_dtor

// @f4 0x142782150
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_dtor

// @f4 0x142782170
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_dtor

// @f4 0x142782190
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_dtor

// @f4 0x1427821b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_dtor

// @f4 0x1427821d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_dtor

// @f4 0x1427821f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_dtor

// @f4 0x142782210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_dtor

// @f4 0x142782230
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_dtor

// @f4 0x142782250
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_dtor

// @f4 0x142782270
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_dtor

// @f4 0x1427822c0  VC/functional:515
namespace ns_std_Func_class_dtor_BSScript_Variable_BSScriptInternalCodeTasklet {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSScript_Variable_BSScriptInternalCodeTasklet(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSScript_Variable_BSScriptInternalCodeTasklet

// @f4 0x1427822f0  VC/functional:515
namespace ns_std_Func_class_dtor_BSScript_Variable_BSScriptInternalCodeTasklet_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSScript_Variable_BSScriptInternalCodeTasklet_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSScript_Variable_BSScriptInternalCodeTasklet_2

// @f4 0x142782320  VC/functional:515
namespace ns_std_Func_class_dtor_bool_Variable {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_bool_Variable(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_bool_Variable

// @f4 0x1427823d0  VC/functional:637
namespace ns_std_function_BSScript_Variable_cdecl_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_BSScript_Variable_cdecl_BSScript_Variable_dtor();
};

void ObjectStub::std_function_BSScript_Variable_cdecl_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_BSScript_Variable_cdecl_BSScript_Variable_dtor

// @f4 0x142782420  VC/functional:637
namespace ns_std_function_void_cdecl_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_BSScript_Variable_dtor();
};

void ObjectStub::std_function_void_cdecl_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_BSScript_Variable_dtor

// @f4 0x142782470  VC/functional:637
namespace ns_std_function_bool_cdecl_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_bool_cdecl_BSScript_Variable_dtor();
};

void ObjectStub::std_function_bool_cdecl_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_bool_cdecl_BSScript_Variable_dtor

// @f4 0x1427824d0  bsscript/BSScriptInternalCodeTasklet.cpp:54
namespace ns_BSScript_Internal_ScopedVariableLock_dtor {
// src: PC_PDB_2019 0x1427824d0
namespace BSScript
{
	struct Variable
	{
		void* data[2];
	};

	namespace Internal
	{
		template <class F>
		struct BSTThreadScrapFunction
		{
			std::function<F> Functor;
		};

		namespace
		{
			struct ScopedVariableLock
			{
				Variable* pVariable;                                      // 00
				const BSTThreadScrapFunction<void(Variable&)>* LockFunc;   // 08
				const BSTThreadScrapFunction<void(Variable&)>* UnlockFunc; // 10

				~ScopedVariableLock();
			};

			ScopedVariableLock::~ScopedVariableLock()
			{
				if (pVariable != nullptr && !UnlockFunc->Functor._Empty())
					UnlockFunc->Functor(*pVariable);
			}
		}
	}
}
}   // namespace ns_BSScript_Internal_ScopedVariableLock_dtor

// @f4 0x142782540  VC/functional:515
namespace ns_std_Func_class_operator_call_BSScript_Variable_BSScriptInternalCodeTasklet {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_BSScript_Variable_BSScriptInternalCodeTasklet(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_BSScript_Variable_BSScriptInternalCodeTasklet

// @f4 0x142782560  VC/functional:515
namespace ns_std_Func_class_operator_call_BSScript_Variable_BSScriptInternalCodeTasklet_2 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_BSScript_Variable_BSScriptInternalCodeTasklet_2(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_BSScript_Variable_BSScriptInternalCodeTasklet_2

// @f4 0x142782580  VC/functional:515
namespace ns_std_Func_class_operator_call_bool_Variable {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }

struct FuncImpl {
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
};

struct Holder {
    char pad[0x18];
    FuncImpl* impl;
};

void std_Func_class_operator_call_bool_Variable(Holder* self) {
    if (!self->impl)
        std::_Xbad_function_call();
    self->impl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_bool_Variable

// @f4 0x1427825a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0036e789 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0036e789 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0036e789* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0036e789* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0036e789* CachedErrorMessageImpl_0036e789::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0036e789

// @f4 0x142782610
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_03f40d5b {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_03f40d5b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_03f40d5b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_03f40d5b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_03f40d5b* CachedErrorMessageImpl_03f40d5b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_03f40d5b

// @f4 0x142782680
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_05e45791 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_05e45791 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_05e45791* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_05e45791* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_05e45791* CachedErrorMessageImpl_05e45791::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_05e45791

// @f4 0x1427826f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0bf7f2a0 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0bf7f2a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0bf7f2a0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0bf7f2a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0bf7f2a0* CachedErrorMessageImpl_0bf7f2a0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0bf7f2a0

// @f4 0x142782760
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0d75bd85 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0d75bd85 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0d75bd85* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0d75bd85* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0d75bd85* CachedErrorMessageImpl_0d75bd85::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0d75bd85

// @f4 0x1427827d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_135c095b {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_135c095b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_135c095b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_135c095b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_135c095b* CachedErrorMessageImpl_135c095b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_135c095b

// @f4 0x142782840
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1f3d803f {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1f3d803f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1f3d803f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1f3d803f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1f3d803f* CachedErrorMessageImpl_1f3d803f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1f3d803f

// @f4 0x1427828b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1f696009 {
struct MemoryManager;
struct ScriptStringData;
struct ErrorMessageDispatch;

struct CachedErrorMessage {
    const ErrorMessageDispatch* dispatch;
    uint32_t referenceCount;
    ScriptStringData* message;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1f696009(uint32_t destructionFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(ScriptStringData** string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1f696009(uint32_t destructionFlags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1f696009

// @f4 0x142782920
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_20df7b2a {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_20df7b2a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_20df7b2a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_20df7b2a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_20df7b2a* CachedErrorMessageImpl_20df7b2a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_20df7b2a

// @f4 0x142782990
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_231cc2d7 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_231cc2d7 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_231cc2d7* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_231cc2d7* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_231cc2d7* CachedErrorMessageImpl_231cc2d7::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_231cc2d7

// @f4 0x142782a00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2694ca28 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2694ca28 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2694ca28* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2694ca28* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2694ca28* CachedErrorMessageImpl_2694ca28::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2694ca28

// @f4 0x142782a70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2a657124 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2a657124 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2a657124* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2a657124* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2a657124* CachedErrorMessageImpl_2a657124::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2a657124

// @f4 0x142782ae0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_31d42345 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_31d423451e709a3813235b0bc31fab03>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_31d42345 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_31d42345* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_31d42345...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_31d42345* CachedErrorMessageImpl_31d42345::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_31d42345::~CachedErrorMessageImpl_31d42345();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_31d42345

// @f4 0x142782b50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_37c06a68 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_37c06a682adcf3342fb282ac6afd5db7>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_37c06a68 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_37c06a68* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_37c06a68...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_37c06a68* CachedErrorMessageImpl_37c06a68::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_37c06a68::~CachedErrorMessageImpl_37c06a68();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_37c06a68

// @f4 0x142782bc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_38168a79 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_38168a794b3d0ecc11bad366c78afa17>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_38168a79 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_38168a79* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_38168a79...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_38168a79* CachedErrorMessageImpl_38168a79::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_38168a79::~CachedErrorMessageImpl_38168a79();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_38168a79

// @f4 0x142782c30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3961a85e {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3961a85e44cb6cac9ccd75dcc6db6833>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3961a85e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3961a85e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3961a85e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3961a85e* CachedErrorMessageImpl_3961a85e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3961a85e::~CachedErrorMessageImpl_3961a85e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3961a85e

// @f4 0x142782ca0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3b3fc679 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3b3fc679c4d2a656a7ca5513e3e141a0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3b3fc679 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3b3fc679* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3b3fc679...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3b3fc679* CachedErrorMessageImpl_3b3fc679::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3b3fc679::~CachedErrorMessageImpl_3b3fc679();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3b3fc679

// @f4 0x142782d10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3d8bdbfe {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3d8bdbfe73c95692b6441d9c8a4d2ed1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3d8bdbfe : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3d8bdbfe* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3d8bdbfe...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3d8bdbfe* CachedErrorMessageImpl_3d8bdbfe::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3d8bdbfe::~CachedErrorMessageImpl_3d8bdbfe();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3d8bdbfe

// @f4 0x142782d80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3ec8a23c {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3ec8a23c50d51adfa49836b5c1935944>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3ec8a23c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3ec8a23c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3ec8a23c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3ec8a23c* CachedErrorMessageImpl_3ec8a23c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3ec8a23c::~CachedErrorMessageImpl_3ec8a23c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3ec8a23c

// @f4 0x142782df0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5442fb5b {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_5442fb5b4d9b249244bebb10cb7a4409>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_5442fb5b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_5442fb5b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_5442fb5b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_5442fb5b* CachedErrorMessageImpl_5442fb5b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_5442fb5b::~CachedErrorMessageImpl_5442fb5b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5442fb5b

// @f4 0x142782e60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_55b0c554 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_55b0c554b1350278029c169d86615681>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_55b0c554 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_55b0c554* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_55b0c554...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_55b0c554* CachedErrorMessageImpl_55b0c554::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_55b0c554::~CachedErrorMessageImpl_55b0c554();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_55b0c554

// @f4 0x142782ed0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5752f5e0 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern void BSFixedString_dtor(void* str);
// BSScript::ICachedErrorMessage::~ICachedErrorMessage  // src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_dtor(void* self);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);

// Layout of BSScript::Internal::CachedErrorMessageImpl<...>  // src: PDB 1.10.155
struct CachedErrorMessageImpl
{
    void* vtable;        // 0x00
    __int64 reserved08;  // 0x08
    void* sCachedValue;  // 0x10  BSFixedString
};

// BSScript::Internal::CachedErrorMessageImpl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
CachedErrorMessageImpl* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5752f5e0(CachedErrorMessageImpl* thisPtr, int flags)
{
    BSFixedString_dtor(&thisPtr->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(thisPtr);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5752f5e0

// @f4 0x142782f40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_59e0bd90 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_59e0bd90bb20df61bf2b5b7ab8c0aa26>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_59e0bd90 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_59e0bd90* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_59e0bd90...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_59e0bd90* CachedErrorMessageImpl_59e0bd90::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_59e0bd90::~CachedErrorMessageImpl_59e0bd90();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_59e0bd90

// @f4 0x142782fb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_65e3ac93 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_65e3ac93f1189026038230fd1f852714>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_65e3ac93 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_65e3ac93* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_65e3ac93...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_65e3ac93* CachedErrorMessageImpl_65e3ac93::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_65e3ac93::~CachedErrorMessageImpl_65e3ac93();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_65e3ac93

// @f4 0x142783020
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6cc2429a {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_6cc2429acefb064b213f994ad5fddc0f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_6cc2429a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_6cc2429a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_6cc2429a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_6cc2429a* CachedErrorMessageImpl_6cc2429a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_6cc2429a::~CachedErrorMessageImpl_6cc2429a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6cc2429a

// @f4 0x142783090
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_713d9943 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_713d9943db73cdb801da7341722ad9a2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_713d9943 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_713d9943* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_713d9943...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_713d9943* CachedErrorMessageImpl_713d9943::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_713d9943::~CachedErrorMessageImpl_713d9943();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_713d9943

// @f4 0x142783100
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_71627b81 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_71627b815f4f38b6c6be3e97252d45c2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_71627b81 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_71627b81* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_71627b81...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_71627b81* CachedErrorMessageImpl_71627b81::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_71627b81::~CachedErrorMessageImpl_71627b81();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_71627b81

// @f4 0x142783170
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_732bf4c6 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_732bf4c600b98afda8ae4eec4b5d487b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_732bf4c6 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_732bf4c6* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_732bf4c6...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_732bf4c6* CachedErrorMessageImpl_732bf4c6::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_732bf4c6::~CachedErrorMessageImpl_732bf4c6();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_732bf4c6

// @f4 0x1427831e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7aeb830e {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7aeb830e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7aeb830e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7aeb830e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7aeb830e* CachedErrorMessageImpl_7aeb830e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7aeb830e::~CachedErrorMessageImpl_7aeb830e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7aeb830e

// @f4 0x142783250
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7b19da4d {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7b19da4d437f57776c7d00a2899d07d0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7b19da4d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7b19da4d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7b19da4d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7b19da4d* CachedErrorMessageImpl_7b19da4d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7b19da4d::~CachedErrorMessageImpl_7b19da4d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7b19da4d

// @f4 0x1427832c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7ee7fcb4 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7ee7fcb491e4741902b16b8f32a92ecc>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7ee7fcb4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7ee7fcb4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7ee7fcb4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7ee7fcb4* CachedErrorMessageImpl_7ee7fcb4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7ee7fcb4::~CachedErrorMessageImpl_7ee7fcb4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7ee7fcb4

// @f4 0x142783330
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_82350808 {
// Deleting destructor of a cached script error message: releases the owned
// message storage, restores the base interface vtable and frees the block when
// the caller asks for deletion.

void BSFixedString_dtor(void* storage);
void BSScript_ICachedErrorMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_82350808(void* object, unsigned int flags)
{
    BSFixedString_dtor((char*)object + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_82350808

// @f4 0x1427833a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_87f131a2 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_87f131a239ae71be3ebd263eba470384>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_87f131a2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_87f131a2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_87f131a2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_87f131a2* CachedErrorMessageImpl_87f131a2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_87f131a2::~CachedErrorMessageImpl_87f131a2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_87f131a2

// @f4 0x142783410
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8862c08c {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8862c08c46909a23cce8d7a33c40ca38>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8862c08c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8862c08c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8862c08c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8862c08c* CachedErrorMessageImpl_8862c08c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8862c08c::~CachedErrorMessageImpl_8862c08c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8862c08c

// @f4 0x142783480
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8f75d074 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8f75d0740b5c1921ac319b8ae7fec9d8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8f75d074 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8f75d074* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8f75d074...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8f75d074* CachedErrorMessageImpl_8f75d074::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8f75d074::~CachedErrorMessageImpl_8f75d074();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8f75d074

// @f4 0x1427834f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8faa52d4 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8faa52d4c5f0e81430a0b2e043af530b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8faa52d4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8faa52d4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8faa52d4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8faa52d4* CachedErrorMessageImpl_8faa52d4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8faa52d4::~CachedErrorMessageImpl_8faa52d4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8faa52d4

// @f4 0x142783560
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9685fa74 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9685fa74d0b4cd35e0a012cb13d9f54f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9685fa74 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9685fa74* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9685fa74...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9685fa74* CachedErrorMessageImpl_9685fa74::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9685fa74::~CachedErrorMessageImpl_9685fa74();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9685fa74

// @f4 0x1427835d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_99f4dfdd {
struct StringEntry;


struct CachedErrorMessage
{
    void* vtable;
    uint32_t referenceCount;
    FixedString message;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_99f4dfdd(uint32_t deletionFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_99f4dfdd(uint32_t deletionFlags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_99f4dfdd

// @f4 0x142783640
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a13136b0 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a13136b083e1b826292356e960a4a3b3>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a13136b0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a13136b0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a13136b0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a13136b0* CachedErrorMessageImpl_a13136b0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a13136b0::~CachedErrorMessageImpl_a13136b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a13136b0

// @f4 0x1427836b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_aa90b4a2 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_aa90b4a2ed4bb178d0cb7ef422babf77>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_aa90b4a2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_aa90b4a2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_aa90b4a2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_aa90b4a2* CachedErrorMessageImpl_aa90b4a2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_aa90b4a2::~CachedErrorMessageImpl_aa90b4a2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_aa90b4a2

// @f4 0x142783720
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ab282576 {
struct ManagedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(FixedString* name);
void BSScript_ICachedErrorMessage_dtor(ManagedObject* object);

struct ManagedObject
{
    void* dispatch;
    uint64_t state;
    FixedString name;

    ManagedObject* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ab282576(uint32_t flags);
};

ManagedObject* ManagedObject::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ab282576(uint32_t flags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ab282576

// @f4 0x142783790
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b223b0b0 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b223b0b06990ca72d0f0d072b1d5d19a>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b223b0b0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b223b0b0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b223b0b0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b223b0b0* CachedErrorMessageImpl_b223b0b0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b223b0b0::~CachedErrorMessageImpl_b223b0b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b223b0b0

// @f4 0x142783800
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b27aa35e {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b27aa35e62aed7fdf548ae3121233188>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b27aa35e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b27aa35e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b27aa35e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b27aa35e* CachedErrorMessageImpl_b27aa35e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b27aa35e::~CachedErrorMessageImpl_b27aa35e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b27aa35e

// @f4 0x142783870
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b32fc1ec {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b32fc1eceb5384f98388d8230715e120>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b32fc1ec : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b32fc1ec* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b32fc1ec...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b32fc1ec* CachedErrorMessageImpl_b32fc1ec::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b32fc1ec::~CachedErrorMessageImpl_b32fc1ec();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b32fc1ec

// @f4 0x1427838e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b33dd30f {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b33dd30f

// @f4 0x142783950
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_bd382ebe {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_bd382ebe2d29447078b65b1df3fa26c1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_bd382ebe : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_bd382ebe* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_bd382ebe...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_bd382ebe* CachedErrorMessageImpl_bd382ebe::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_bd382ebe::~CachedErrorMessageImpl_bd382ebe();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_bd382ebe

// @f4 0x1427839c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_be5583c8 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_be5583c8170254d249223e895b42877f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_be5583c8 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_be5583c8* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_be5583c8...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_be5583c8* CachedErrorMessageImpl_be5583c8::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_be5583c8::~CachedErrorMessageImpl_be5583c8();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_be5583c8

// @f4 0x142783a30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c27e0645 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c27e0645b30443d4ea5952b73f0bf516>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c27e0645 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c27e0645* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c27e0645...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c27e0645* CachedErrorMessageImpl_c27e0645::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c27e0645::~CachedErrorMessageImpl_c27e0645();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c27e0645

// @f4 0x142783aa0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c78f3e46 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c78f3e46052c1effbaed723d3a0a4245>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c78f3e46 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c78f3e46* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c78f3e46...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c78f3e46* CachedErrorMessageImpl_c78f3e46::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c78f3e46::~CachedErrorMessageImpl_c78f3e46();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c78f3e46

// @f4 0x142783b10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c940b58b {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c940b58bab0630feeb6feb9d3751fdff>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c940b58b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c940b58b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c940b58b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c940b58b* CachedErrorMessageImpl_c940b58b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c940b58b::~CachedErrorMessageImpl_c940b58b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c940b58b

// @f4 0x142783b80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cb6ba699 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_cb6ba699 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_cb6ba699* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_cb6ba699...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_cb6ba699* CachedErrorMessageImpl_cb6ba699::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_cb6ba699::~CachedErrorMessageImpl_cb6ba699();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cb6ba699

// @f4 0x142783bf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d81cd7ed {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d81cd7ed5ded28e18c4da6f6974c8c46>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d81cd7ed : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d81cd7ed* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d81cd7ed...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d81cd7ed* CachedErrorMessageImpl_d81cd7ed::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d81cd7ed::~CachedErrorMessageImpl_d81cd7ed();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d81cd7ed

// @f4 0x142783c60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_db105bbc {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_db105bbcf6b344a998e2a712c4aaf918>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_db105bbc : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_db105bbc* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_db105bbc...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_db105bbc* CachedErrorMessageImpl_db105bbc::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_db105bbc::~CachedErrorMessageImpl_db105bbc();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_db105bbc

// @f4 0x142783cd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_dc3cd416 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_dc3cd416a2837e453f35a6b8fbc48ea4>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_dc3cd416 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_dc3cd416* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_dc3cd416...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_dc3cd416* CachedErrorMessageImpl_dc3cd416::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_dc3cd416::~CachedErrorMessageImpl_dc3cd416();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_dc3cd416

// @f4 0x142783d40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_de09c78a {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_de09c78a4229023cf45e56cac56fa01c>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_de09c78a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_de09c78a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_de09c78a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_de09c78a* CachedErrorMessageImpl_de09c78a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_de09c78a::~CachedErrorMessageImpl_de09c78a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_de09c78a

// @f4 0x142783db0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_df72233b {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_df72233bb555817fc5d61a5aef375967>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_df72233b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_df72233b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_df72233b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_df72233b* CachedErrorMessageImpl_df72233b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_df72233b::~CachedErrorMessageImpl_df72233b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_df72233b

// @f4 0x142783e20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e13128af {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e13128af6f1cec873d5fc795c32ab6f7>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e13128af : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e13128af* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e13128af...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e13128af* CachedErrorMessageImpl_e13128af::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e13128af::~CachedErrorMessageImpl_e13128af();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e13128af

// @f4 0x142783e90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e24d17b2 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e24d17b2ce5946d6143a7c8179e534a9>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e24d17b2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e24d17b2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e24d17b2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e24d17b2* CachedErrorMessageImpl_e24d17b2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e24d17b2::~CachedErrorMessageImpl_e24d17b2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e24d17b2

// @f4 0x142783f00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e6f311dd {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e6f311dd80387ab27f02d6370d74f0fe>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e6f311dd : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e6f311dd* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e6f311dd...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e6f311dd* CachedErrorMessageImpl_e6f311dd::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e6f311dd::~CachedErrorMessageImpl_e6f311dd();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e6f311dd

// @f4 0x142783f70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e70861b1 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e70861b18baf45189c3e68218d25319f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e70861b1 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e70861b1* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e70861b1...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e70861b1* CachedErrorMessageImpl_e70861b1::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e70861b1::~CachedErrorMessageImpl_e70861b1();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e70861b1

// @f4 0x142783fe0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ea75c84e {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ea75c84e5d2afaa7a431055deccf81d1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ea75c84e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ea75c84e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ea75c84e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ea75c84e* CachedErrorMessageImpl_ea75c84e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ea75c84e::~CachedErrorMessageImpl_ea75c84e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ea75c84e

// @f4 0x142784050
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_eaaf9a1e {
// Deleting destructor: releases the fixed string at +0x10, runs the base destructor and frees the object on the
// engine heap when asked.
// src: reasoned name unknown; kept as the placeholder.

struct Object {
    uint8_t unk00[0x10];
    FixedString name;
};

extern uint8_t MemoryManager_Instance_cbuffer[];   // the engine heap
extern int32_t MemoryManager_Instance_uiinitFence;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
void BSFixedString_dtor(FixedString* string);   // fixed-string release
void BSScript_ICachedErrorMessage_dtor(Object* object);         // base destructor

Object* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_eaaf9a1e(Object* object, uint32_t flags)
{
    BSFixedString_dtor(&object->name);
    BSScript_ICachedErrorMessage_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_eaaf9a1e

// @f4 0x1427840c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f096702f {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f096702f25223fa3b599c8bf13f939fd>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f096702f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f096702f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f096702f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f096702f* CachedErrorMessageImpl_f096702f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f096702f::~CachedErrorMessageImpl_f096702f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f096702f

// @f4 0x142784130
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f264e7f2 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f264e7f2505fd732903c515b362a8149>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f264e7f2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f264e7f2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f264e7f2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f264e7f2* CachedErrorMessageImpl_f264e7f2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f264e7f2::~CachedErrorMessageImpl_f264e7f2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f264e7f2

// @f4 0x1427841a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f2db2796 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f2db2796f70b19f4c30c278bc3281ece>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f2db2796 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f2db2796* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f2db2796...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f2db2796* CachedErrorMessageImpl_f2db2796::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f2db2796::~CachedErrorMessageImpl_f2db2796();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f2db2796

// @f4 0x142784210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_fffb0ebd {
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

void BSFixedString_dtor(BSFixedString* text);

// Script error message holder: vtable, lambda capture, cached message text.
struct CachedErrorMessageImpl {
    const void* const* vtable;
    const void* capture;
    BSFixedString message;

    CachedErrorMessageImpl* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_fffb0ebd(uint32_t flags);
};
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl* message);

CachedErrorMessageImpl* CachedErrorMessageImpl::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_fffb0ebd(uint32_t flags) {
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_fffb0ebd

// @f4 0x142784280
namespace ns_std_Func_base_scalar_deleting_dtor_BSScript_Variable_BSScriptInternalCodeTasklet {
// The event sink's virtual table.
extern const void* const std_Func_base_vftable_BSScript_Variable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* std_Func_base_scalar_deleting_dtor_BSScript_Variable_BSScriptInternalCodeTasklet(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = std_Func_base_vftable_BSScript_Variable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSScript_Variable_BSScriptInternalCodeTasklet

// @f4 0x1427842d0
namespace ns_std_Func_base_scalar_deleting_dtor_BSScript_Variable_BSScriptInternalCodeTasklet_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScript_Variable_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSScript_Variable_BSScriptInternalCodeTasklet_2(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScript_Variable_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSScript_Variable_BSScriptInternalCodeTasklet_2

// @f4 0x142784320
namespace ns_std_Func_base_scalar_deleting_dtor_bool_Variable {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_Variable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_bool_Variable(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_Variable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_bool_Variable

// @f4 0x142784370
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_14bc8f35 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_Variable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_14bc8f35(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_Variable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_14bc8f35

// @f4 0x1427843c0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_16114c1d {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_Variable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_16114c1d(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_Variable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_16114c1d

// @f4 0x142784410
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4651b87c {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScript_Variable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_4651b87c(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScript_Variable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4651b87c

// @f4 0x142784460
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_76127435 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScript_Variable_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_76127435(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScript_Variable_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_76127435

// @f4 0x1427844b0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a448cbea {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScript_Variable_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_a448cbea(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScript_Variable_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a448cbea

// @f4 0x142784500
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b39e6330 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScript_Variable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_b39e6330(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScript_Variable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b39e6330

// @f4 0x142784550
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c295031e {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScript_Variable_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_c295031e(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScript_Variable_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c295031e

// @f4 0x1427845a0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScript_Variable_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_d2f89bfd(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScript_Variable_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1427845f0
namespace ns_BSScript_Internal_CodeTasklet_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_Internal_IFuncCallQuery_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_Internal_CodeTasklet_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_Internal_IFuncCallQuery_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_CodeTasklet_scalar_deleting_dtor

// @f4 0x142784640  bsscript/BSScriptArray.h:75
namespace ns_BSScript_Array_AddElement {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


namespace BSScript {

// The type of a script value.  src: PC_PDB_2019 BSScript::TypeInfo
class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };

    TypeInfo(RawType aType)
    {
        uData.uiRawType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(const TypeInfo& aType) : uData(aType.uData) {}

    union Data {
        RawType eRawType;
        uint64_t uiRawType;
    } uData;
};

// A script value.  src: PC_PDB_2019 BSScript::Variable
class Variable {
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}

    void Swap(Variable& aOther)
    {
        TypeInfo type(VarType);
        VarType = aOther.VarType;
        aOther.VarType = type;
        uint64_t value = uiValue;
        uiValue = aOther.uiValue;
        aOther.uiValue = value;
    }

    TypeInfo VarType;
    uint64_t uiValue;
};

// A BSTArray<Variable> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_Array {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A script array.  src: PC_PDB_2019 BSScript::Array
class Array : public BSIntrusiveRefCounted {
public:
    void AddElement(Variable&& arNewValue);

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    Unknown_Array ElementsA;
};

// Moves arNewValue to the end of the array.
// src: PC_PDB_2019 0x142784640
void Array::AddElement(Variable&& arNewValue)
{
    Unknown_Array& elements = ElementsA;
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &elements.allocator;
    uint32_t index = elements.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), elements.allocator.capacity, sizeof(Variable));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    Variable* slot = static_cast<Variable*>(elements.allocator.data) + index;
    if (slot) {
        Variable* added = new (slot) Variable();
        arNewValue.Swap(*added);
    }
}

}
}   // namespace ns_BSScript_Array_AddElement

// @f4 0x1427846e0  bscore/BSTArray.inl:714
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_AddN {
namespace BSScript
{
    // A value's type: a small type code, or a pointer to a complex type.
    union TypeInfo
    {
        TypeInfo(uint32_t code)
        {
            raw = 0;
            this->code = code;
        }

        uint32_t code;
        uint64_t raw;
    };

    // src: RTTI
    class Variable
    {
    public:
        Variable(const Variable& other) : type(0), value(0) { Assign(other); }
        void Assign(const Variable& other) throw(); // assignment

        TypeInfo type;  // 0x00
        uint64_t           value; // 0x08
    };
}

// Grows the array to hold at least count items.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct VariableArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int32_t BSTArray_BSScript_Variable_BSTArrayHeapAllocator_AddN(const BSScript::Variable& value, uint32_t count);
};

// Appends count copies of the value; returns the index of the first one, or -1 when the array cannot grow.
int32_t VariableArray::BSTArray_BSScript_Variable_BSTArrayHeapAllocator_AddN(const BSScript::Variable& aValue, uint32_t aiHowMany)
{
    uint32_t first = size;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, capacity, first + aiHowMany, sizeof(BSScript::Variable)))
    {
        return -1;
    }
    BSScript::Variable* item = static_cast<BSScript::Variable*>(data) + size;
    if (aiHowMany)
    {
        uint64_t remaining = aiHowMany;
        do
        {
            new (item) BSScript::Variable(aValue);
            ++item;
        } while (--remaining);
    }
    size += aiHowMany;
    return first;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_AddN

// @f4 0x1427847b0  bsscript/BSScriptArray.h:98
namespace ns_BSScript_Array_ClearElements {
// src: PC_PDB_2019 0x1427847b0
// void BSScript::Array::ClearElements() (BSScript/BSScriptInternalCodeTasklet.cpp): releases every element value and
// frees the element list.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    uintptr_t uiRawType;
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    TypeInfo VarType;   // 00
    void* pValue;       // 08

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Array)
class Array : public BSIntrusiveRefCounted
{
public:
    void ClearElements();

    TypeInfo ElementType;                                   // 08
    BSSpinLock ElementsLock;                                // 10
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;    // 18
};

void Array::ClearElements()
{
    ElementsA.Clear(true);
}

}   // namespace BSScript
}   // namespace ns_BSScript_Array_ClearElements

// @f4 0x142784840  bsscript/BSScriptObject.h:409
namespace ns_BSScript_Object_GetBoundToSameCObject {
namespace BSScript {

class Object {
public:
    uint64_t GetHandle() const;                 // 0x1426ec110
    bool GetBoundToSameCObject(const Object& akOther) const;
};

}  // namespace BSScript

// The binding table consulted through its virtual slot 6.  src: reasoned name
struct IObjectHandlePolicy {
    virtual uint64_t slot0() = 0;
    virtual uint64_t HandleIsType() = 0;
    virtual uint64_t GetHandleType() = 0;
    virtual uint64_t IsHandleLoaded() = 0;
    virtual uint64_t IsHandleObjectAvailable() = 0;
    virtual uint64_t ShouldAttemptToCleanHandle() = 0;
    virtual uint64_t EmptyHandle() = 0;
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// src: PC_PDB_2019 0x142784840
bool BSScript::Object::GetBoundToSameCObject(const Object& akOther) const
{
    const uint64_t handle = GetHandle();
    const uint64_t bound = BSScript_Object_pHandlePolicy->EmptyHandle();
    if (handle != bound && handle == akOther.GetHandle())
        return true;
    return false;
}
}   // namespace ns_BSScript_Object_GetBoundToSameCObject

// @f4 0x142784890  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Object values cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Object values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_GetErrorMsg

// @f4 0x142784940  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Object values cannot be greater than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Object values cannot be greater than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_GetErrorMsg

// @f4 0x1427849f0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_GetErrorMsg {

struct DiagnosticContext;
struct CodeTasklet
{
    void* methods;
    void* owner;
    DiagnosticContext* pStack;
};

struct DiagnosticSource
{
    CodeTasklet* owner;
};

struct DiagnosticCache
{
    void* methods;
    DiagnosticSource* source;
    BSFixedString message;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* text, const char* value);
void BSFixedString_operator_shl(BSFixedString* text, const char* value);
BSFixedString* BSFixedString_operator_assign(BSFixedString* target, const BSFixedString* source);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());
void BSScript_FormatError_Stack(DiagnosticContext* context, const char* message, uint32_t severity,
                   char* output, uint32_t capacity);

BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_GetErrorMsg(DiagnosticCache* cache, BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (cache->message.pData == BSFixedString_QEmptyString_empty.pData)
    {
        char diagnostic[1024];
        BSScript_FormatError_Stack(cache->source->owner->pStack,
            "Struct values cannot be greater than another", 2, diagnostic, sizeof(diagnostic));
        BSFixedString_operator_shl(&cache->message, diagnostic);
    }

    return BSFixedString_operator_assign(arMessage, &cache->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_GetErrorMsg

// @f4 0x142784aa0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Arrays cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Arrays cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_GetErrorMsg

// @f4 0x142784b50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_get_the_length_of_of_a_non_array;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Cannot_get_the_length_of_of_a_non_array, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0d75bd85_GetErrorMsg

// @f4 0x142784c00  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Type_of_variable_to_find_doesn_t_match_s;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Type_of_variable_to_find_doesn_t_match_s, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_GetErrorMsg

// @f4 0x142784cb0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_1f3d803f_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_1f3d803f_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f3d803f_GetErrorMsg

// @f4 0x142784d30  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_GetErrorMsg

// @f4 0x142784de0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_remove_values_from_an_array_with_2;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Cannot_remove_values_from_an_array_with_2, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_20df7b2a_GetErrorMsg
