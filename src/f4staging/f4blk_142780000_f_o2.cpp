// src/f4staging/f4blk_142780000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14278f290
namespace f4m_14278f290 {
uint32_t FUN_14278f290(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 6);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0;
    if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) < static_cast<int32_t>(0x14))) {
        if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) <= static_cast<int32_t>(0x16))) {
            if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) > static_cast<int32_t>(0x19))) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 9);
                return 1;
            }
            return 1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (*reinterpret_cast<const uint32_t*>(arg1 + 0xc) + 1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg3 - 0x1);
        return 1;
    }
    return 1;
}
}   // namespace f4m_14278f290

// @f4 0x14278f2d0
namespace f4m_14278f2d0 {
namespace BSScript {
namespace ByteCode {

class Argument {
public:
    unsigned int GetBitStreamSize(unsigned int aFirst, unsigned int aSecond) const;
};

}  // namespace ByteCode

namespace BSContainer {

enum class ForEachResult : unsigned int {
    kContinue = 1,
};

}  // namespace BSContainer

namespace UnlinkedTypes {

// Accumulates bit-stream sizes while the unlinked-type walker visits bytecode.
class CountInstructionInfo {
public:
    unsigned int vptrLow;         // +0x0
    unsigned int vptrHigh;        // +0x4
    unsigned int totalSize;       // +0x8
    unsigned int reservedC;       // +0xc
    unsigned int instructionLimit;// +0x10
    unsigned int instructionIndex;// +0x14
    unsigned int firstArg;        // +0x18
    unsigned int secondArg;       // +0x1c

    BSContainer::ForEachResult operator()(ByteCode::Argument const& aArgument);
};

}  // namespace UnlinkedTypes
}  // namespace BSScript

namespace BSScript {

// src: PC_PDB_2019 0x14278f2d0
BSContainer::ForEachResult UnlinkedTypes::CountInstructionInfo::operator()(ByteCode::Argument const& aArgument)
{
    if (instructionIndex < instructionLimit) {
        totalSize += aArgument.GetBitStreamSize(firstArg, secondArg);
    }
    ++instructionIndex;
    return BSContainer::ForEachResult::kContinue;
}

}  // namespace BSScript
}   // namespace f4m_14278f2d0

// @f4 0x14278f3c0
namespace f4m_14278f3c0 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

    // Writes one value; true when it was written.
    template <class T>
    bool Write(const T& arValue)
    {
        bool bWritten = true;
        if (UseStreamBuffer && upStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                bWritten = false;
            else
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else if (WriteBytes(sizeof(T), &arValue) != BSStorageDefs::kSuccess)
            bWritten = false;
        return bWritten;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BSScript
{
    namespace ByteCode
    {
        enum Opcode
        {
        };
    }

    namespace UnlinkedTypes
    {
        namespace
        {
            // Writes each instruction's opcode to the storage (the storage at 0x10, the current opcode and its argument
            // counters at 0x18-0x20, the success flag at 0x24).
            class WriteInstructionsFunctor
            {
            public:
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiNumArguments);

                char cFunctorData[0x10 - 0x08];
                BSStorage* pStorage;               // 0x10
                ByteCode::Opcode eOpcode;          // 0x18
                unsigned int uiArgIndex;           // 0x1c
                unsigned int uiArgCount;           // 0x20
                bool bSuccess;                     // 0x24
            };

            // src: PC_PDB_2019 0x14278f3c0
            BSContainer::ForEachResult WriteInstructionsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int auiNumArguments)
            {
                eOpcode = aeOpcode;
                uiArgIndex = 0;
                uiArgCount = auiNumArguments;
                bSuccess = bSuccess && pStorage->Write(static_cast<unsigned char>(aeOpcode));
                return bSuccess ? BSContainer::Continue : BSContainer::Stop;
            }
        }
    }
}
}   // namespace f4m_14278f3c0

// @f4 0x14278f470
namespace f4m_14278f470 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

namespace BSScript {
namespace ByteCode {
enum Opcode : int32_t {
    CallMethod = 0x17,
    CallParent = 0x18,
    CallStatic = 0x19,
};

struct Argument {
    enum Type : int32_t {
        Var = 0x1,
        StringLit = 0x2,
        IntLit = 0x3,
        FloatLit = 0x4,
        BoolLit = 0x5,
        LocalVar = 0x6,
        MemberVar = 0x7,
        TypeName = 0x8,
    };

    Type kType;
    char cValBuffer[8];
};
}  // namespace ByteCode

namespace Internal {
struct WritableStringTable;
}  // namespace Internal
}  // namespace BSScript

struct BSStorage;

// src: PDB 1.10.155
void FUN_141b41e60(void* string);

// src: PDB 1.10.155
BSScript::ByteCode::Argument* FUN_142789080(BSScript::ByteCode::Argument* aArg, int aVal);

// src: PDB 1.10.155
bool FUN_1427898e0(const BSScript::ByteCode::Argument* aArgument,
                   const BSScript::Internal::WritableStringTable* aStringTable,
                   BSStorage* aOutput);

namespace BSScript {
namespace UnlinkedTypes {

struct InstructionFunctor {  // src: PDB 1.10.155
    virtual ~InstructionFunctor();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument* aArgument);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aOpcode, unsigned int aNumArgs);
};

struct WriteInstructionsFunctor : InstructionFunctor {  // src: PDB 1.10.155
    const Internal::WritableStringTable* StringTable;
    BSStorage* rOutput;
    ByteCode::Opcode eOpcode;
    uint32_t uiCurArgument;
    uint32_t uiNumArguments;
    bool bValid;

    BSContainer::ForEachResult FUN_14278f470(const ByteCode::Argument* aArgument);
};

}  // namespace UnlinkedTypes
}  // namespace BSScript

// BSScript::UnlinkedTypes::WriteInstructionsFunctor::operator()  // src: PDB 1.10.155
BSContainer::ForEachResult BSScript::UnlinkedTypes::WriteInstructionsFunctor::FUN_14278f470(
    const ByteCode::Argument* aArgument)
{
    BSContainer::ForEachResult result = BSContainer::kStop;

    this->bValid = this->bValid && FUN_1427898e0(aArgument, this->StringTable, this->rOutput);

    if (this->bValid) {
        int count;
        if (this->eOpcode == ByteCode::CallParent) {
            if (this->uiCurArgument != 1) {
                goto done;
            }
            count = this->uiNumArguments - 2;
        } else {
            if ((this->eOpcode != ByteCode::CallMethod && this->eOpcode != ByteCode::CallStatic) || this->uiCurArgument != 2) {
                goto done;
            }
            count = this->uiNumArguments - 3;
        }

        ByteCode::Argument arg;
        ByteCode::Argument* literal = FUN_142789080(&arg, count);
        this->bValid = FUN_1427898e0(literal, this->StringTable, this->rOutput);

        if ((unsigned int)(arg.kType - 1) <= 1 || arg.kType == ByteCode::Argument::TypeName) {
            FUN_141b41e60(arg.cValBuffer);
        }
    }

done:
    ++this->uiCurArgument;
    result = this->bValid ? BSContainer::kContinue : BSContainer::kStop;
    return result;
}
}   // namespace f4m_14278f470

// @f4 0x14278f530
namespace f4m_14278f530 {
struct Object2 {
    uint8_t pad0[0x20];
    void* m20;
};

struct Object {
    uint8_t pad0[8];
    uint32_t m8;
    uint8_t padC[0xC];
    Object2 m18;
};

void FUN_141b107a0(void*, int, int);
unsigned char FUN_142790ec0(void*, void*, int, void*, void*, void*);
void FUN_142793810(void*);

int FUN_14278f530(Object* apArg1, int aeOpCode, int auiArg1, int auiArg2)
{
    int crc;
    uint8_t functor;
    Object2* table = &apArg1->m18;
    FUN_141b107a0(&crc, auiArg1, 0);
    int value = crc;
    if (!FUN_142790ec0(table, table->m20, crc, &auiArg1, &apArg1->m8, &functor))
    {
        do
        {
            FUN_142793810(table);
        } while (!FUN_142790ec0(table, table->m20, value, &auiArg1, &apArg1->m8, &functor));
    }
    (&apArg1->m8)[0] += 1;
    return 1;
}
}   // namespace f4m_14278f530

// @f4 0x14278f5e0
namespace f4m_14278f5e0 {
// Returns zero.
int FUN_14278f5e0() { return 0; }
}   // namespace f4m_14278f5e0

// @f4 0x14278f5f0
namespace f4m_14278f5f0 {
// The inner helper that is reset and freed.
struct Inner
{
    unsigned char pad08[8];
    uint32_t field08;         // 0x08
    uint16_t field0c;         // 0x0c
    unsigned char pad0e[2];
    void* field10;            // 0x10
    uint8_t field18;          // 0x18
    unsigned char pad19[7];
    void* field20;            // 0x20
};

// The functor being destroyed.
struct Self
{
    void* vtable;             // 0x00
    unsigned char pad08[0x18];
    void* field20;            // 0x20
    void* field28;            // 0x28
};

extern "C" void* DAT_143082168[];
extern "C" void FUN_14278c9c0(void* inner);
extern "C" void FUN_142791980(void* field);
extern "C" void FUN_141b14580(void* heap, void* block);
extern "C" void FUN_14278a250(void* self);

// Releases the inner helper and then the base object.
extern "C" void FUN_14278f5f0(Self* self)
{
    self->vtable = DAT_143082168;
    if (self->field20 != 0)
    {
        Inner* inner = (Inner*)self->field28;
        if (inner != 0)
        {
            if (inner->field18 == 0)
            {
                inner->field08 = 0;
                FUN_14278c9c0(inner);
            }

            *(uint32_t*)inner->field10 = inner->field08;
            *(uint16_t*)((char*)inner->field10 + 4) = inner->field0c;
            FUN_142791980(&inner->field20);

            FUN_141b14580(self->field20, self->field28);
            self->field28 = 0;
        }
    }

    FUN_14278a250(self);
}
}   // namespace f4m_14278f5f0

// @f4 0x14278f680
namespace f4m_14278f680 {
namespace BSContainer
{
    enum ForEachResult { kContinue = 1 }; // src: reasoned from the iteration callback
}

class ScrapHeap // src: PC_PDB_2019 0x141b13f70
{
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* block);
};

namespace BSScript
{
namespace ByteCode
{
    enum Opcode { kNop = 0 }; // src: reasoned from the reverted instruction
    class Argument; // src: PC_PDB_2019 0x142791980
}
}

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray // src: RTTI
{
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase array;
};

namespace BSScript
{
namespace UnlinkedTypes
{
    // src: reasoned from the instruction stream's record layout
    struct Instruction
    {
        ByteCode::Opcode opcode;
        uint16_t argumentCount;
        uint32_t firstArgument;
    };

    // src: PC_PDB_2019 0x14278c8f0
    class InstructionStream
    {
    public:
        BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> arguments;
        Instruction* instructionStorage;
        Instruction* instructionBegin;
        Instruction* instructionEnd;
    };

    // src: PC_PDB_2019 0x14278c8f0
    class InstructionBuilder
    {
    public:
        void Finish()
        {
            if (!committed)
            {
                opcode = ByteCode::kNop;
                RevertAllArguments();
            }
            instruction->opcode = opcode;
            instruction->argumentCount = static_cast<uint16_t>(argumentCount);
            savedArguments.~BSTArray();
        }

        InstructionStream* stream;
        ByteCode::Opcode opcode;
        uint32_t argumentCount;
        Instruction* instruction;
        bool committed;
        BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> savedArguments;

    private:
        void RevertAllArguments();
    };

    // src: PC_PDB_2019 0x14278f680
    class UnpackInstructionsFunctor
    {
    public:
        virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int,
                                                      unsigned int auiNumArguments);

    private:
        InstructionStream* stream;
        const void* argumentSource; // src: reasoned from the unpacking context
        void* argumentDestination; // src: reasoned from the unpacking context
        ScrapHeap* scrapHeap;
        InstructionBuilder* builder;
        unsigned int instructionCount;
        ByteCode::Opcode opcode;
        unsigned int argumentIndex;
        unsigned int argumentCount;
    };

    // src: PC_PDB_2019 0x14278f680
    BSContainer::ForEachResult UnpackInstructionsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int,
                                                                    unsigned int auiNumArguments)
    {
        if (scrapHeap != nullptr)
        {
            if (builder != nullptr)
            {
                builder->Finish();
                scrapHeap->Deallocate(builder);
            }

            InstructionBuilder* next = static_cast<InstructionBuilder*>(
                scrapHeap->Allocate(sizeof(InstructionBuilder), __alignof(InstructionBuilder)));
            builder = next;
            if (next != nullptr)
            {
                InstructionStream* output = stream;
                next->opcode = aeOpcode;
                next->argumentCount = 0;
                next->stream = output;
                next->instruction = nullptr;
                next->committed = true;
                BSTArray<ByteCode::Argument, BSTArrayHeapAllocator>& savedArguments = next->savedArguments;
                FUN_141b10fd0(&savedArguments.allocator);
                FUN_141b10d00(&savedArguments.array);
                output = next->stream;
                next->instruction = output->instructionEnd;
                ++output->instructionEnd;
            }
        }

        ++instructionCount;
        opcode = aeOpcode;
        argumentIndex = 0;
        argumentCount = auiNumArguments;
        return BSContainer::kContinue;
    }
}
}
}   // namespace f4m_14278f680

// @f4 0x14278f8e0
namespace f4m_14278f8e0 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_14278f8e0()
{
    return 0x1;
}
}   // namespace f4m_14278f8e0

// @f4 0x14278f8f0
namespace f4m_14278f8f0 {
struct Value_14278f8f0
{
    uint32_t kind;
};

struct Holder_14278f8f0
{
    void* unk00;
    void* target;
};

void FUN_141b41ca0(void* output);
void FUN_142788e00(Value_14278f8f0* value, BSFixedString* name);
void FUN_142788e70(Value_14278f8f0* value, BSFixedString* name);
void FUN_142788ee0(Value_14278f8f0* value, BSFixedString* name);
void FUN_14270e710(void* target, BSFixedString* name);
void FUN_141b41e60(BSFixedString* str);

int FUN_14278f8f0(Holder_14278f8f0* holder, Value_14278f8f0* value)
{
    BSFixedString name;
    uint32_t kind = value->kind;

    if (kind == 1) {
        FUN_141b41ca0(&name);
        FUN_142788e00(value, &name);
    } else if (kind == 2) {
        FUN_141b41ca0(&name);
        FUN_142788e70(value, &name);
    } else if (kind == 8) {
        FUN_141b41ca0(&name);
        FUN_142788ee0(value, &name);
    } else {
        return 1;
    }

    FUN_14270e710(holder->target, &name);
    FUN_141b41e60(&name);
    return 1;
}
}   // namespace f4m_14278f8f0

// @f4 0x14278f9b0
namespace f4m_14278f9b0 {
extern uint8_t DAT_1430821a0[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_14270b250(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_14278f9b0(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  uint8_t value5 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(argument1[2]));
  value2 = FUN_141b41fe0((uint64_t)(argument1[1]));
  value3 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_1430821a0),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_14270b250((uint64_t)(value4),(uint64_t)(2),(uint64_t)(value5),(uint64_t)(0x400));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value5));
  return;
}
}   // namespace f4m_14278f9b0

// @f4 0x14278fa80
namespace f4m_14278fa80 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14270b250(const char* src, int mode, char* dest, uint32_t size);
extern "C" void FUN_141b41e70(void* self, const char* str);
extern "C" char DAT_1430821d0;

struct Cls_14278fa80 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14278fa80(Cls_14278fa80* self, void* out)
{
    char buffer[0x400];
    char dest[0x400];
    void* a = FUN_141b41fe0(self->unk10);
    void* b = FUN_141b41fe0(self->unk08);
    uint32_t id = *static_cast<uint32_t*>(self->unk00);
    FUN_1400431d0(buffer, 0x400, &DAT_1430821d0, id, b, a);
    FUN_14270b250(buffer, 2, dest, 0x400);
    FUN_141b41e70(out, dest);
}
}   // namespace f4m_14278fa80

// @f4 0x14278fb40
namespace f4m_14278fb40 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14270b250(const char* src, int mode, char* dest, uint32_t size);
extern "C" void FUN_141b41e70(void* self, const char* str);
extern "C" char DAT_143082208;

struct Cls_14278fa80 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14278fb40(Cls_14278fa80* self, void* out)
{
    char buffer[0x400];
    char dest[0x400];
    void* a = FUN_141b41fe0(self->unk10);
    void* b = FUN_141b41fe0(self->unk08);
    uint32_t id = *static_cast<uint32_t*>(self->unk00);
    FUN_1400431d0(buffer, 0x400, &DAT_143082208, id, b, a);
    FUN_14270b250(buffer, 2, dest, 0x400);
    FUN_141b41e70(out, dest);
}
}   // namespace f4m_14278fb40

// @f4 0x14278fbf0
namespace f4m_14278fbf0 {
struct Reader_14278fbf0 {
    const uint8_t* position;
};
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the "Unknown opcode" message for the byte at the reader's position.
void FUN_14278fbf0(Reader_14278fbf0* reader, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, "Unknown opcode: 0x%Xh", *reader->position);
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14278fbf0

// @f4 0x14278fc50
namespace f4m_14278fc50 {
struct InstructionCursor
{
    const uint8_t* instruction;
};

struct FixedString;

int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
void FUN_141b41e70(FixedString* text, const char* value);

void FUN_14278fc50(const InstructionCursor* cursor, FixedString* error)
{
    char message[1024];
    FUN_1400431d0(message, sizeof(message), "Opcode too new for file version: 0x%Xh",
                  static_cast<unsigned int>(*cursor->instruction));
    FUN_141b41e70(error, message);
}
}   // namespace f4m_14278fc50

// @f4 0x14278fcc0
namespace f4m_14278fcc0 {
// The interned string type assigned from a character buffer.  src: RTTI
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
};

// A record with an id, a label and a nested value pointer.  src: reasoned name
struct LabelSource {
    void* m_field00;   // +0x00 -> int32 id
    void* m_field08;   // +0x08 -> int32 value
    void* m_field10;   // +0x10 -> object with a pointer at +0x08
};

// Formats up to 0x400 characters using the engine's shared formatter.
// src: reasoned name
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The format string used for the label.  src: string in the executable
extern "C" char DAT_1430823e0[];

// Formats the source's label into the destination string.  src: reasoned name
void FormatLabel(LabelSource* self, BSFixedString* out)
{
    char buffer[0x400];

    FormatTextBuffer(buffer, 0x400, DAT_1430823e0,
                     *(int32_t*)self->m_field00,
                     *(int32_t*)self->m_field08,
                     *(void**)((char*)self->m_field10 + 8));

    *out = buffer;
}
}   // namespace f4m_14278fcc0

// @f4 0x14278fd30
namespace f4m_14278fd30 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_143082418[];

extern "C" void* FUN_14278fd30(void** self, void* out)
{
    char buffer[0x400];
    int value = *reinterpret_cast<int*>(*self);
    FUN_1400431d0(buffer, 0x400, DAT_143082418, value, 0x1FF);
    return FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14278fd30

// @f4 0x14278fda0
namespace f4m_14278fda0 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_141b41e70(void* self, const char* text);
extern "C" const char DAT_143082458[];

struct Cls_14278fda0 {
    uint32_t* unk00;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void FUN_14278fda0(Cls_14278fda0* self, void* arg2)
{
    uint32_t* p0 = self->unk00;
    void* p8 = *reinterpret_cast<void**>(self->unk08);
    void* p10 = self->unk10;
    uint32_t val0 = *p0;
    void* p8_8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p8) + 8);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, DAT_143082458, val0, p8_8, p10);
    FUN_141b41e70(arg2, buffer);
}
}   // namespace f4m_14278fda0

// @f4 0x14278fe20
namespace f4m_14278fe20 {
extern uint8_t DAT_143082490[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_14270b250(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_14278fe20(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [1024];
  uint8_t value4 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(argument1[1]));
  value2 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value3),(uint64_t)(0x400),(uint64_t)(DAT_143082490),(uint64_t)(value2),(uint64_t)(value1));
  FUN_14270b250((uint64_t)(value3),(uint64_t)(2),(uint64_t)(value4),(uint64_t)(0x400));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14278fe20

// @f4 0x14278fec0
namespace f4m_14278fec0 {
extern void FUN_141b14580(void* heap, void* block);
extern void FUN_141b41e60(void* fixedString);
extern void FUN_1427089f0(void* func);
extern void FUN_14272a500(void* scatterTableBase);

namespace {

inline void ScrapDeallocateObject(void* obj) {
    void** header = reinterpret_cast<void**>(obj) - 1;
    FUN_141b14580(*header, header);
}

struct FunctionEntry {
    void* key;
    void* value;
    FunctionEntry* next;

    void Clear() {
        void* fn = value;
        if (fn) {
            FUN_1427089f0(fn);
            ScrapDeallocateObject(fn);
        }
        next = nullptr;
        FUN_141b41e60(&key);
    }
};

struct StateFunctionsTable {
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    FunctionEntry* chainEnd;
    void* scrapHeap;
    FunctionEntry* entries;
};

struct UnlinkedState {
    uint64_t pad0;
    StateFunctionsTable functions;
};

} // namespace

// src: PC_PDB_2019 0x14278fec0
uint32_t FUN_14278fec0(void* self, void* key, UnlinkedState* apState) {
    (void)self;
    (void)key;
    if (apState) {
        StateFunctionsTable& table = apState->functions;
        FunctionEntry* entry = table.entries;
        if (entry) {
            uint32_t remaining = table.capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    entry->Clear();
                }
                ++entry;
            }
            FUN_141b14580(table.scrapHeap, table.entries);
            table.capacity = 0;
            table.entries = nullptr;
        } else {
            table.capacity = 0;
        }
        table.freeCount = table.capacity;
        table.freeSearchIndex = table.capacity;
        FUN_14272a500(&table);
        ScrapDeallocateObject(apState);
    }
    return 1;
}
}   // namespace f4m_14278fec0
