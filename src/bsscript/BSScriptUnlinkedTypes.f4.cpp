// Functions of bsscript/BSScriptUnlinkedTypes in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSTArray.h"
#include <memory>
#include <stdint.h>
#include <utility>
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSTArray_inst.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/BSTScatterTableScrapAllocator.h"

// @f4 0x14278abd0  bsscript/BSScriptUnlinkedTypes.cpp:493
namespace ns_BSScript_UnlinkedTypes_InstructionStream_dtor {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

class BSFixedString
{
public:
    ~BSFixedString();
};



namespace BSScript
{
namespace ByteCode
{
class PackedInstructionStream
{
public:
    struct InstructionInfo;
};
}

namespace UnlinkedTypes
{
struct InstructionOperand
{
    uint32_t kind;
    uint32_t payload[2];

    void Destroy()
    {
        if (kind == 1 || kind == 2 || kind == 8)
            reinterpret_cast<BSFixedString*>(payload)->~BSFixedString();
    }
};

struct InstructionBlock
{
    InstructionBlock* previous;
    InstructionBlock* next;
    uint32_t count;
    InstructionOperand* operands;
};

class InstructionStream
{
public:
    ~InstructionStream();

private:
    ScrapHeap* heap;
    uint32_t instructionCount;
    uint32_t argumentCount;
    uint32_t localVariableBitCount;
    uint32_t memberVariableBitCount;
    MemoryManager::AutoScrapBuffer buffer;
    ByteCode::PackedInstructionStream::InstructionInfo* baseInstruction;
    ByteCode::PackedInstructionStream::InstructionInfo* currentInstruction;
    InstructionBlock* firstBlock;
    InstructionBlock* currentBlock;
    InstructionBlock** tail;
};

// src: PC_PDB_2019 0x14278abd0
InstructionStream::~InstructionStream()
{
    AllocationContextScope scope;
    scope.Enter(21);

    InstructionBlock* block = firstBlock;
    if (block)
    {
        do
        {
            InstructionBlock* next = block->next;
            for (uint32_t index = 0; index < block->count; ++index)
                block->operands[index].Destroy();
            heap->Deallocate(block);
            block = next;
        } while (block);
    }

    scope.Leave();
}
}
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_dtor

// @f4 0x14278b4e0  bsscript/BSScriptUnlinkedTypes.cpp:742
namespace ns_BSScript_UnlinkedTypes_InstructionStream_BuildLinkedStreamAndClearSelf {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum MEM_CONTEXT
{
    MC_VM_TYPES = 0x15
};

// Thread-local memory context has no shared-map name (etMemContextS, src: PDB 1.10.155).
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class AutoMemContext: member, constructor, destructor, Enter and Leave)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }

    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString and its members)
class BSFixedString
{
public:
    ~BSFixedString();   // src: PC_PDB_2019 0x141b41e60

    BSStringPool::Entry* pData;   // 00
};

// src: PDB 1.10.155 (namespace BSContainer, enumeration ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


// src: PDB 1.10.155 (class BSBitReader and its members, the constructor and Peek)
class BSBitReader
{
public:
    BSBitReader(const void* apStreamStart, unsigned __int64 aiStartBitOffset)
        : pPtr(const_cast<unsigned __int64*>(static_cast<const unsigned __int64*>(apStreamStart))),
          uiBitOffset(aiStartBitOffset)
    {
    }

    unsigned __int64 Peek(unsigned __int64 auiBitCount) const
    {
        unsigned __int64 uiValue = *pPtr >> uiBitOffset;
        if (uiBitOffset + auiBitCount > 64)
            uiValue += *(pPtr + 1) << (64 - uiBitOffset);
        return uiValue & ((1ui64 << auiBitCount) - 1);
    }

    static const unsigned __int64 uiWordBitSizeC;

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

// src: PC_PDB_2019 0x1426f9d30 (the constructor); src: PDB 1.10.155 (base, members Write, Poke and ZeroToAlignment)
class BSBitWriter : public BSBitReader
{
public:
    BSBitWriter(void* apStream, unsigned __int64 aiStartBitOffset)
        : BSBitReader(static_cast<unsigned __int64*>(apStream) + (aiStartBitOffset >> 6), aiStartBitOffset & 63)
    {
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return static_cast<unsigned int>(uiBitOffset + (reinterpret_cast<const char*>(pPtr) - static_cast<const char*>(apStart)) * 8);
    }

    void Write(unsigned __int64 auiValue, unsigned __int64 auiBitCount)
    {
        unsigned __int64 uiMask = (1ui64 << auiBitCount) - 1;
        auiValue &= uiMask;
        unsigned __int64 uiTotalBitCount = uiBitOffset + auiBitCount;
        *pPtr = (*pPtr & ~(uiMask << uiBitOffset)) | (auiValue << uiBitOffset);
        if (uiTotalBitCount > 64)
        {
            unsigned __int64 uiShift = 64 - uiBitOffset;
            *(pPtr + 1) = (*(pPtr + 1) & ~(uiMask >> uiShift)) | (auiValue >> uiShift);
        }
        uiBitOffset = uiTotalBitCount & 63;
        pPtr += uiTotalBitCount >> 6;
    }

    void Poke(unsigned __int64 auiValue, unsigned __int64 auiBitCount)
    {
        unsigned __int64 uiMask = (1ui64 << auiBitCount) - 1;
        auiValue &= uiMask;
        *pPtr = (*pPtr & ~(uiMask << uiBitOffset)) | (auiValue << uiBitOffset);
        if (uiBitOffset + auiBitCount > 64)
        {
            unsigned __int64 uiShift = 64 - uiBitOffset;
            *(pPtr + 1) = (*(pPtr + 1) & ~(uiMask >> uiShift)) | (auiValue >> uiShift);
        }
    }

    void ZeroToAlignment(unsigned __int64 auiBitAlign)
    {
        unsigned __int64 uiRemainder = uiBitOffset & (auiBitAlign - 1);
        if (uiRemainder)
            Write(0, auiBitAlign - uiRemainder);
    }
};



// src: PDB 1.10.155 (class template BSTObjectArena: Page and Iterator with their members, the constructor, the
// destructor, Reserve, Add, begin and End, PageEnd and the arena members)
template <class T, class TAllocator, int iCount>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * iCount];   // 00
        Page* pNext;                        // 80
    };

    struct Iterator
    {
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        bool operator==(const Iterator& arOther) const { return pCurrPos == arOther.pCurrPos; }
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        T& operator*() { return *pCurrPos; }
        const T& operator*() const { return *pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage);
            }
            return *this;
        }

        T* pCurrPos;        // 00
        Page* pCurrPage;    // 08
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }

    ~BSTObjectArena();   // src: PC_PDB_2019 0x1416f8520

    static const char* PageEnd(const Page* apPage)
    {
        return reinterpret_cast<const char*>(apPage) + BufferSizeC;
    }

    static const T* PageEndT(const Page* apPage)
    {
        return reinterpret_cast<const T*>(apPage) + iCount;
    }

    T* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pPage->pNext;
            }
            else
            {
                pPage = static_cast<Page*>(this->TAllocator::Allocate(sizeof(Page)));
            }
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
                pCurr = 0;
            pCurrAddPos = reinterpret_cast<char*>(pCurr);
            pCurrHeadPos = pCurrHeadPos ? pCurrHeadPos : pCurrAddPos;
        }
        T* pResult = reinterpret_cast<T*>(pCurrAddPos);
        ++Size;
        pCurrAddPos += sizeof(T);
        return pResult;
    }

    unsigned int Add(const T& arElem)
    {
        T* pElem = Reserve();
        if (pElem)
            *pElem = arElem;
        return Size - 1;
    }

    Iterator End() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pCurrAddPos >= PageEnd(pCurr))
        {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = reinterpret_cast<T*>(pNext);
        }
        return Iterator(pPos, 0);
    }

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? End()
                                             : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const { return End(); }

    static const unsigned __int64 BufferSizeC;

    Page* pHead;          // 08
    Page** ppTail;        // 10
    Page* pCurr;          // 18
    Page* pAvail;         // 20
    char* pCurrAddPos;    // 28
    char* pCurrHeadPos;   // 30
    unsigned int Size;    // 38
};

template <class T, class TAllocator, int iCount>
const unsigned __int64 BSTObjectArena<T, TAllocator, iCount>::BufferSizeC = sizeof(T) * iCount;

namespace BSScript
{
    namespace UnlinkedTypes
    {
        class InstructionStream;
    }

    namespace ByteCode
    {
        // src: PDB 1.10.155 (enumeration Opcode and its enumerators)
        enum Opcode
        {
            Noop = 0,
            IAdd = 1,
            FAdd = 2,
            ISubtract = 3,
            FSubtract = 4,
            IMultiply = 5,
            FMultiply = 6,
            IDivide = 7,
            FDivide = 8,
            IMod = 9,
            Not = 10,
            INegate = 11,
            FNegate = 12,
            Assign = 13,
            Cast = 14,
            CompareEQ = 15,
            CompareLT = 0x10,
            CompareLTE = 0x11,
            CompareGT = 0x12,
            CompareGTE = 0x13,
            Jump = 0x14,
            JumpT = 0x15,
            JumpF = 0x16,
            CallMethod = 0x17,
            CallParent = 0x18,
            CallStatic = 0x19,
            Return = 0x1a,
            StrCat = 0x1b,
            PropGet = 0x1c,
            PropSet = 0x1d,
            ArrayCreate = 0x1e,
            ArrayLength = 0x1f,
            ArrayGetElement = 0x20,
            ArraySetElement = 0x21,
            ArrayFindElement = 0x22,
            ArrayRFindElement = 0x23,
            Is = 0x24,
            StructCreate = 0x25,
            StructGet = 0x26,
            StructSet = 0x27,
            ArrayFindStruct = 0x28,
            ArrayRFindStruct = 0x29,
            ArrayAddElements = 0x2a,
            ArrayInsertElement = 0x2b,
            ArrayRemoveLastElement = 0x2c,
            ArrayRemoveElements = 0x2d,
            ArrayClearElements = 0x2e,
            OPCODE_MAX = 0x2f,
            OPCODE_BITS = 6
        };

        class Argument
        {
        public:
            // src: PDB 1.10.155 (enumeration Type and its enumerators)
            enum Type
            {
                None = 0,
                Var = 1,
                StringLit = 2,
                IntLit = 3,
                FloatLit = 4,
                BoolLit = 5,
                LocalVar = 6,
                MemberVar = 7,
                TypeName = 8,
                TYPE_MAX = 9,
                TYPE_BITS = 4
            };

            BSFixedString& QStr() { return *reinterpret_cast<BSFixedString*>(cValBuffer); }

            void DestructSVal()
            {
                if (kType == Var || kType == StringLit || kType == TypeName)
                    QStr().~BSFixedString();
            }

            // GetIntLiteral has no shared-map name (BSScript::ByteCode::Argument::GetIntLiteral, src: PDB 1.10.155).
            void GetIntLiteral(int& aiVal) const;

            static void WriteBitStream(BSBitWriter& arWriter, const Argument& arArgument, unsigned int auiLocalVarBitCount,
                                       unsigned int auiMemberVarBitCount);   // src: PC_PDB_2019 0x142789360

            Type kType;              // 00
            char cValBuffer[8];      // 04
        };

        // src: PDB 1.10.155 (class PackedInstructionStream, its nested struct InstructionInfo and its members)
        class PackedInstructionStream
        {
        public:
            struct InstructionInfo
            {
                Opcode eOpcode;              // 00
                unsigned short uiNumArguments;   // 04
                unsigned int uiBitStart;     // 08
            };

            ~PackedInstructionStream();   // src: PC_PDB_2019 0x14278a060

        private:
            friend class BSScript::UnlinkedTypes::InstructionStream;

            PackedInstructionStream(void* apInstructionData, unsigned int auiNumInstructionBits,
                                    unsigned int auiJumpTargetBitCount, unsigned int auiLocalVariableBitCount,
                                    unsigned int auiMemberVariableBitCount);   // src: PC_PDB_2019 0x14278a640

        public:

            void Adopt(PackedInstructionStream& arSource);   // src: PC_PDB_2019 0x14278a070

            unsigned int uiNumInstructionBits;      // 00
            unsigned short usJumpTargetBitCount;    // 04
            unsigned char ubLocalVariableBitCount;  // 06
            unsigned char ubMemberVariableBitCount; // 07
            void* pkInstructions;                   // 08
        };
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream, its nested class InstructionFunctor with virtual slots 0 to 2,
        // its nested struct ArgumentSeqElem, its members and the members ForEachInstruction, Clear and
        // BuildLinkedStreamAndClearSelf)
        class InstructionStream
        {
        public:
            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor() {}
                virtual BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument) = 0;
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument) = 0;
            };

            struct ArgumentSeqElem
            {
                ArgumentSeqElem* pPrev;          // 00
                ArgumentSeqElem* pNext;          // 08
                unsigned int uiNumUsed;          // 10
                uint8_t unknown014[0x4];
                ByteCode::Argument* pArgumentsA; // 18
            };

            void Clear();   // src: PC_PDB_2019 0x14278ad40
            void ForEachInstruction(InstructionFunctor& arFunctor) const;   // src: PC_PDB_2019 0x14278bed0
            void BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream& arDestStream);

            ScrapHeap* pScrapHeap;                                                   // 00
            unsigned int uiNumInstructions;                                          // 08
            unsigned int uiNumArguments;                                             // 0c
            unsigned int uiLocalVarBitCount;                                         // 10
            unsigned int uiMemberVarBitCount;                                        // 14
            MemoryManager::AutoScrapBuffer ScrapBuffer;                              // 18
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;     // 20
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction; // 28
            ArgumentSeqElem* pHead;                                                  // 30
            ArgumentSeqElem* pCurrent;                                               // 38
            ArgumentSeqElem** ppTail;                                                // 40
        };

        // src: PDB 1.10.155 (class CountInstructionInfo, its base, members, constructor, GetNumJumpBits and
        // GetNumInstructionBits; its call operators and destructor are declared only)
        namespace
        {
            class CountInstructionInfo : public InstructionStream::InstructionFunctor
            {
            public:
                CountInstructionInfo(unsigned int auiLocalVarBitCount, unsigned int auiMemberVarBitCount)
                    : uiNumInstructionBits(0),
                      uiNumJumps(0),
                      uiNumOutputArgs(0),
                      uiLocalVarBitCount(auiLocalVarBitCount),
                      uiMemberVarBitCount(auiMemberVarBitCount)
                {
                }

                unsigned int GetNumJumpBits() const
                {
                    unsigned int uiBits = 1;
                    while ((1u << uiBits) <= uiNumInstructionBits + uiNumJumps * uiBits)
                        ++uiBits;
                    return uiBits;
                }

                unsigned int GetNumInstructionBits() const
                {
                    return uiNumInstructionBits + GetNumJumpBits() * uiNumJumps;
                }

                ~CountInstructionInfo() {}

                BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument);
                BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument);

                unsigned int uiNumInstructionBits;              // 08
                unsigned int uiNumJumps;                        // 0c
                unsigned int uiNumOutputArgs;                   // 10
                unsigned int uiCurArg;                          // 14
                const unsigned int uiLocalVarBitCount;          // 18
                const unsigned int uiMemberVarBitCount;         // 1c
            };
        }

        // src: PC_PDB_2019 0x14278b4e0
        void InstructionStream::BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream& arDestStream)
        {
            AutoMemContext memContext(MC_VM_TYPES, false, __FILE__, __LINE__);
            CountInstructionInfo functor(uiLocalVarBitCount, uiMemberVarBitCount);
            ForEachInstruction(functor);

            unsigned int uiJumpTargetBitCount = functor.GetNumJumpBits();
            unsigned int uiNumInstructionBits = functor.GetNumInstructionBits();
            unsigned int uiBufferSize = ((uiNumInstructionBits + 31) >> 5) << 2;
            void* pkBuffer = MemoryManager::Instance().Allocate(uiBufferSize, 0, false);
            memset(pkBuffer, 0, uiBufferSize);

            BSBitWriter writer(pkBuffer, 0);
            BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> jumpOffsetsA;

            ByteCode::PackedInstructionStream::InstructionInfo* pInstruction = pBaseIntruction;
            ByteCode::Argument* pArgumentsA = 0;
            unsigned int uiNumUsed = 0;
            InstructionStream::ArgumentSeqElem* pCurrentElem = 0;

            for (unsigned int uiInst = 0; uiInst < uiNumInstructions; ++pInstruction, ++uiInst)
            {
                pInstruction->uiBitStart = writer.GetBitOffset(pkBuffer);
                unsigned int uiNumArgs = pInstruction->uiNumArguments;
                writer.Write(pInstruction->eOpcode, ByteCode::OPCODE_BITS);
                if (pInstruction->eOpcode == ByteCode::CallMethod || pInstruction->eOpcode == ByteCode::CallStatic)
                {
                    writer.Write(uiNumArgs - 3, 9);
                }
                else if (pInstruction->eOpcode == ByteCode::CallParent)
                {
                    writer.Write(uiNumArgs - 2, 9);
                }

                while (uiNumArgs > 0)
                {
                    if (uiNumUsed == 0)
                    {
                        if (pCurrentElem)
                            pScrapHeap->Deallocate(pCurrentElem);
                        pCurrentElem = pHead;
                        pHead = pCurrentElem->pNext;
                        pArgumentsA = pCurrentElem->pArgumentsA;
                        uiNumUsed = pCurrentElem->uiNumUsed;
                    }

                    unsigned int uiChunk = uiNumArgs < uiNumUsed ? uiNumArgs : uiNumUsed;
                    for (unsigned int uiArg = 0; uiArg < uiChunk; ++uiArg)
                    {
                        ByteCode::Argument& rArg = pArgumentsA[uiArg];
                        if (uiArg == uiNumArgs - 1 &&
                            (pInstruction->eOpcode == ByteCode::Jump || pInstruction->eOpcode == ByteCode::JumpT ||
                             pInstruction->eOpcode == ByteCode::JumpF))
                        {
                            int ijumpTargetOffset = 0;
                            rArg.GetIntLiteral(ijumpTargetOffset);
                            unsigned int uiTarget = ijumpTargetOffset + uiInst;
                            jumpOffsetsA.Add(writer.GetBitOffset(pkBuffer));
                            writer.Write(uiTarget, uiJumpTargetBitCount);
                        }
                        else
                        {
                            ByteCode::Argument::WriteBitStream(writer, rArg, uiLocalVarBitCount, uiMemberVarBitCount);
                        }
                        rArg.DestructSVal();
                    }

                    uiNumArgs -= uiChunk;
                    uiNumUsed -= uiChunk;
                    pArgumentsA += uiChunk;
                }
            }

            writer.ZeroToAlignment(32);
            if (pCurrentElem)
                pScrapHeap->Deallocate(pCurrentElem);

            for (unsigned int& uiJumpOffset : jumpOffsetsA)
            {
                BSBitWriter jumpWriter(pkBuffer, uiJumpOffset);
                unsigned __int64 uiTargetInstruction = jumpWriter.Peek(uiJumpTargetBitCount);
                jumpWriter.Poke(uiTargetInstruction < uiNumInstructions ? pBaseIntruction[uiTargetInstruction].uiBitStart
                                                                        : uiNumInstructionBits,
                                uiJumpTargetBitCount);
            }

            ByteCode::PackedInstructionStream newStream(pkBuffer, uiNumInstructionBits, uiJumpTargetBitCount,
                                                        uiLocalVarBitCount, uiMemberVarBitCount);
            arDestStream.Adopt(newStream);
            Clear();
        }
    }
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_BuildLinkedStreamAndClearSelf

// @f4 0x14278cf40  bsscript/BSScriptUnlinkedTypes.cpp:1404
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_UnlinkedTypes_Function_ConvertFunction {
#define BSTARRAY_SPECIAL_MEMBERS

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* asString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }
    void Swap(BSScrapArray& arOther)
    {
        uint32_t uiSize = size;
        size = arOther.size;
        arOther.size = uiSize;
        ScrapHeap* pHeap = heap;
        heap = arOther.heap;
        arOther.heap = pHeap;
        void* pData = data;
        data = arOther.data;
        arOther.data = pData;
        uint32_t uiCapacity = capacity;
        capacity = arOther.capacity;
        arOther.capacity = uiCapacity;
    }
};

template <class Key, class Value>
class BSTScrapHashMap;

template <class F>
class BSTThreadScrapFunction;

template <class R, class A1, class A2>
class BSTThreadScrapFunction<R(A1, A2)> {
public:
    class ICallable {
    public:
        virtual ICallable* Copy(void* apWhere) const = 0;
        virtual ICallable* Move(void* apWhere) = 0;
        virtual R Call(A1 aArg1, A2 aArg2) = 0;
    };

    R operator()(A1 aArg1, A2 aArg2) const
    {
        if (!pCallable)
            std::_Xbad_function_call();
        return pCallable->Call(aArg1, aArg2);
    }

    uint64_t Storage[3];
    ICallable* pCallable;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript {

namespace UnlinkedTypes { class Function; }

class TypeInfo {
public:
    enum RawType { kNone = 0 };
    TypeInfo() { Data.pComplex = 0; Data.eRawType = kNone; }

    union {
        RawType eRawType;
        void* pComplex;
    } Data;
};

class ICachedErrorMessage;
}

// BSScript::ICachedErrorMessage's virtual destructor
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* apMessage);

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
};

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };

private:
    friend class UnlinkedTypes::Function;
    void PostCachedError(const ICachedErrorMessage& arMsg, Severity aeSeverity);
};

class IFunction {
public:
    enum FunctionType { kNormal = 0 };

    virtual ~IFunction() {}

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

namespace ByteCode {
class PackedInstructionStream {
public:
    ~PackedInstructionStream();
    uint64_t Data[2];
};
}

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(const void* apVTable, const T& arFunctor) : pVTable(apVTable), pFunctor(&arFunctor), sMessage() {}

    const void* pVTable;
    const T* pFunctor;
    BSFixedString sMessage;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class VDescTable {
public:
    VDescTable();
    VDescTable(unsigned int auiParams, unsigned int auiLocals);
    ~VDescTable();
    void Adopt(VDescTable& arOther);

    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};

class StackIndexMap {
public:
    StackIndexMap(const VDescTable& arDesc);
    ~StackIndexMap();
    uint64_t Data[2];
};

class NativeFunctionStub : public IFunction {
public:
    struct CreationParameters {
        CreationParameters() : bStatic(false), uiUserFlags(0), sDocString(BSShaderDataEmptyPath()) {}

        BSFixedString sName;
        BSFixedString sObjectName;
        BSFixedString sStateName;
        TypeInfo kReturnType;
        VDescTable kDescTable;
        bool bStatic;
        uint32_t uiUserFlags;
        BSFixedString sDocString;
    };
    NativeFunctionStub(CreationParameters& arParams);

    uint64_t Data[8];
};

class ScriptFunction : public IFunction {
public:
    struct CreationParameters {
        CreationParameters();

        BSFixedString sName;
        BSFixedString sObjectName;
        BSFixedString sStateName;
        TypeInfo kReturnType;
        VDescTable kDescTable;
        bool bStatic;
        IFunction::FunctionType eFunctionType;
        uint32_t uiUserFlags;
        BSFixedString sDocString;
        ByteCode::PackedInstructionStream kCode;
        BSFixedString sSourceFileName;
        BSScrapArray<unsigned int> LineNumbersA;
    };
    ScriptFunction(CreationParameters& arParams);

    uint64_t Data[14];
};

}

namespace UnlinkedTypes {

class InstructionStream {
public:
    void LookupVariables(const Internal::VDescTable& arDesc, const Internal::StackIndexMap& arStackMap, const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);
    void BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream& arStream);
    uint64_t Data[9];
};

// the vtable of CachedErrorMessageImpl over the native-function error lambda in ConvertFunction
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_vftable[];

struct NativeFlagsError {
    const BSFixedString& sObjectName;
    const BSFixedString& sFunctionName;
    const class Function* pFunction;
};

class Function {
public:
    bool ConvertFunction(const BSFixedString& aSourceFilename, const BSFixedString& aObjectName, const BSFixedString& aStateName, const BSFixedString& aFunctionName, const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup, const BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>& aConvertTypeFunctor, BSScrapArray<unsigned int>* apLineNumbers, ErrorLogger& arErrorLogger, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& aspFuncOut);

    BSFixedString sReturnType;
    BSFixedString sDocString;
    bool bNative;
    bool bStatic;
    IFunction::FunctionType eFunctionType;
    unsigned int uiUserFlags;
    BSScrapArray<BSFixedString> ArgumentNamesA;
    BSScrapArray<BSFixedString> ArgumentTypesA;
    BSScrapArray<BSFixedString> LocalNamesA;
    BSScrapArray<BSFixedString> LocalTypesA;
    InstructionStream FunctionCode;
};

// src: PC_PDB_2019 0x14278cf40
bool Function::ConvertFunction(const BSFixedString& aSourceFilename, const BSFixedString& aObjectName, const BSFixedString& aStateName, const BSFixedString& aFunctionName, const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup, const BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>& aConvertTypeFunctor, BSScrapArray<unsigned int>* apLineNumbers, ErrorLogger& arErrorLogger, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& aspFuncOut)
{
    TypeInfo retType;
    bool bResult = aConvertTypeFunctor(sReturnType, retType);
    aspFuncOut = 0;
    if (bResult) {
        if (bNative) {
            Internal::VDescTable desc(ArgumentNamesA.size, 0);
            BSFixedString typeName;
            for (unsigned int i = 0; bResult && i < desc.usParamCount; ++i) {
                Internal::BSTTuple<BSFixedString, TypeInfo>& rEntry = desc.pEntries[i];
                rEntry.first = ArgumentNamesA[i];
                typeName = ArgumentTypesA[i];
                bResult = aConvertTypeFunctor(typeName, rEntry.second);
            }
            if (bResult) {
                if (eFunctionType != IFunction::kNormal) {
                    {
                        const NativeFlagsError kError = { aObjectName, aFunctionName, this };
                        Internal::CachedErrorMessageImpl<NativeFlagsError> kMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_vftable, kError);
                        arErrorLogger.PostCachedError(kMessage, ErrorLogger::kError);
                    }
                    bResult = false;
                } else {
                    Internal::NativeFunctionStub::CreationParameters kParams;
                    kParams.sName = aFunctionName;
                    kParams.sObjectName = aObjectName;
                    kParams.sStateName = aStateName;
                    kParams.kReturnType = retType;
                    kParams.kDescTable.Adopt(desc);
                    kParams.bStatic = bStatic;
                    kParams.uiUserFlags = uiUserFlags;
                    kParams.sDocString = sDocString;
                    aspFuncOut = new Internal::NativeFunctionStub(kParams);
                }
            }
        } else {
            Internal::VDescTable desc(ArgumentNamesA.size, LocalNamesA.size);
            BSFixedString typeName;
            for (unsigned int i = 0; bResult && i < desc.usParamCount; ++i) {
                Internal::BSTTuple<BSFixedString, TypeInfo>& rEntry = desc.pEntries[i];
                rEntry.first = ArgumentNamesA[i];
                typeName = ArgumentTypesA[i];
                bResult = aConvertTypeFunctor(typeName, rEntry.second);
            }
            for (unsigned int i = 0; bResult && i < (unsigned int)(desc.usTotalEntries - desc.usParamCount); ++i) {
                Internal::BSTTuple<BSFixedString, TypeInfo>& rEntry = desc.pEntries[desc.usParamCount + i];
                rEntry.first = LocalNamesA[i];
                typeName = LocalTypesA[i];
                bResult = aConvertTypeFunctor(typeName, rEntry.second);
            }
            if (bResult) {
                {
                    Internal::StackIndexMap stackMap(desc);
                    FunctionCode.LookupVariables(desc, stackMap, apMemberVariableLookup, arErrorLogger, aObjectName, aFunctionName);
                }
                Internal::ScriptFunction::CreationParameters funcCreationParams;
                funcCreationParams.sName = aFunctionName;
                funcCreationParams.sObjectName = aObjectName;
                funcCreationParams.sStateName = aStateName;
                funcCreationParams.kReturnType = retType;
                funcCreationParams.kDescTable.Adopt(desc);
                funcCreationParams.sSourceFileName = aSourceFilename;
                funcCreationParams.bStatic = bStatic;
                funcCreationParams.eFunctionType = eFunctionType;
                funcCreationParams.uiUserFlags = uiUserFlags;
                funcCreationParams.sDocString = sDocString;
                FunctionCode.BuildLinkedStreamAndClearSelf(funcCreationParams.kCode);
                if (apLineNumbers)
                    apLineNumbers->Swap(funcCreationParams.LineNumbersA);
                aspFuncOut = new Internal::ScriptFunction(funcCreationParams);
            }
        }
    }
    return bResult;
}

}
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_ConvertFunction
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14278dd80  bsscript/BSScriptUnlinkedTypes.cpp:1609
namespace ns_BSScript_UnlinkedTypes_Function_WriteToStorage {
namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString and its members)
class BSFixedString
{
public:
    BSFixedString();                                                     // src: PC_PDB_2019 0x141b41ca0
    ~BSFixedString();                                                    // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const BSFixedString& arOther);              // src: PC_PDB_2019 0x141b41ed0

    BSStringPool::Entry* pData;                                          // 00
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    unsigned int QSize() const { return size; }
};

// src: PDB 1.10.155 (class template BSScrapArray over the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (namespace BSContainer, enumeration ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (namespace BSStorageDefs, enumerations ErrorCode and SeekMode, class StreamBuffer and its members)
namespace BSStorageDefs
{
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    enum SeekMode
    {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };

    class StreamBuffer
    {
    public:
        unsigned __int64 QAvailableSize() const { return Capacity - (pHead - static_cast<unsigned char*>(Buffer.pPtr)); }
        const unsigned char* QBuffer() const { return static_cast<const unsigned char*>(Buffer.pPtr); }
        unsigned __int64 QPosition() const { return pHead - static_cast<unsigned char*>(Buffer.pPtr); }
        void Reset() { pHead = static_cast<unsigned char*>(Buffer.pPtr); }

        unsigned __int64 Capacity;                                       // 00
        MemoryManager::AutoScrapBuffer Buffer;                           // 08
        unsigned char* pHead;                                            // 10
    };
}


// src: PDB 1.10.155 (class BSStorage, its base, virtual slots 0 to 5, the member template Write and its members upStreamBuffer and UseStreamBuffer)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aeMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apData) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apData) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::NONE)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pHead) = akValue;
                pBuffer->pHead += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&akValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize)   // src: PC_PDB_2019 0x140466520
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::NONE;
        if (upStreamBuffer->QAvailableSize() < auiSize)
        {
            eResult = FlushStreamBuffer();
            if (eResult == BSStorageDefs::NONE && upStreamBuffer->QAvailableSize() < auiSize)
                eResult = BSStorageDefs::FAILED;
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode FlushStreamBuffer()                             // src: PC_PDB_2019 0x140455910
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::NONE;
        if (UseStreamBuffer && upStreamBuffer && upStreamBuffer->QPosition() > 0)
        {
            UseStreamBuffer = false;
            eResult = Write(upStreamBuffer->QPosition(), upStreamBuffer->QBuffer());
            UseStreamBuffer = true;
            upStreamBuffer->Reset();
        }
        return eResult;
    }

public:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;              // 10
    bool UseStreamBuffer;                                                     // 18
};

namespace BSScript
{
    // src: PDB 1.10.155 (class IFunction and its nested enumeration FunctionType)
    class IFunction
    {
    public:
        enum FunctionType
        {
            FT_NORMAL = 0,
            FT_PROPERTY_GETTER = 1,
            FT_PROPERTY_SETTER = 2,
            FT_COUNT = 3
        };
    };

    // src: PDB 1.10.155 (namespace ByteCode, enumeration Opcode, class Argument and class PackedInstructionStream with its nested class InstructionInfo)
    namespace ByteCode
    {
        enum Opcode
        {
            Noop = 0,
            OPCODE_MAX = 0x2f
        };

        class Argument;

        class PackedInstructionStream
        {
        public:
            class InstructionInfo;
        };
    }

    // src: PDB 1.10.155 (namespace Internal, class WritableStringTable and its member WriteString)
    namespace Internal
    {
        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arOutput, const BSFixedString& arString) const;   // src: PC_PDB_2019 0x14270e9e0

            uint8_t unknown000[0x18];
        };
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream, its nested class InstructionFunctor with virtual slots 0 to 2, its nested class ArgumentSeqElem, its members and the members QInstructionCount, ForEachInstruction and WriteToStorage)
        class InstructionStream
        {
        public:
            class ArgumentSeqElem;

            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor() {}
                virtual BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument) = 0;
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument) = 0;
            };

            unsigned int QInstructionCount() const { return uiNumInstructions; }

            bool WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const;
            void ForEachInstruction(InstructionFunctor& arFunctor) const;    // src: PC_PDB_2019 0x14278bed0

            ScrapHeap* pScrapHeap;                                           // 00
            unsigned int uiNumInstructions;                                  // 08
            unsigned int uiNumArguments;                                     // 0c
            unsigned int uiLocalVarBitCount;                                 // 10
            unsigned int uiMemberVarBitCount;                                // 14
            MemoryManager::AutoScrapBuffer ScrapBuffer;                      // 18
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;   // 20
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;   // 28
            ArgumentSeqElem* pHead;                                          // 30
            ArgumentSeqElem* pCurrent;                                       // 38
            ArgumentSeqElem** ppTail;                                        // 40
        };

        // src: PDB 1.10.155 (class WriteInstructionsFunctor, its base, its members, the constructor and QSuccess; its call operators are declared only)
        namespace
        {
            class WriteInstructionsFunctor : public InstructionStream::InstructionFunctor
            {
            public:
                WriteInstructionsFunctor(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput)
                    : StringTable(aStringTable), rOutput(arOutput), eOpcode(ByteCode::Noop), uiCurArgument(0), uiNumArguments(0), bValid(true)
                {
                }

                bool QSuccess() const { return bValid; }

                BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument);
                BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument);

                const Internal::WritableStringTable& StringTable;            // 08
                BSStorage& rOutput;                                          // 10
                ByteCode::Opcode eOpcode;                                    // 18
                unsigned int uiCurArgument;                                  // 1c
                unsigned int uiNumArguments;                                 // 20
                bool bValid;                                                 // 24
            };
        }

        // src: PC_PDB_2019 0x14278c000
        bool InstructionStream::WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const
        {
            WriteInstructionsFunctor functor(aStringTable, arOutput);
            ForEachInstruction(functor);
            return functor.QSuccess();
        }

        // src: PDB 1.10.155 (class Function, its members, the members QArgumentCount, QLocalCount, GetArgument and GetLocal)
        class Function
        {
        public:
            unsigned int QArgumentCount() const { return ArgumentNamesA.QSize(); }
            unsigned int QLocalCount() const { return LocalNamesA.QSize(); }

            void GetArgument(unsigned int auiIndex, BSFixedString& arsName, BSFixedString& arsType) const
            {
                arsName = ArgumentNamesA[auiIndex];
                arsType = ArgumentTypesA[auiIndex];
            }

            void GetLocal(unsigned int auiIndex, BSFixedString& arsName, BSFixedString& arsType) const
            {
                arsName = LocalNamesA[auiIndex];
                arsType = LocalTypesA[auiIndex];
            }

            bool WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const;

            BSFixedString sReturnType;                                       // 00
            BSFixedString sDocString;                                        // 08
            bool bNative;                                                    // 10
            bool bStatic;                                                    // 11
            IFunction::FunctionType eFunctionType;                           // 14
            unsigned int uiUserFlags;                                        // 18
            BSScrapArray<BSFixedString> ArgumentNamesA;                      // 20
            BSScrapArray<BSFixedString> ArgumentTypesA;                      // 40
            BSScrapArray<BSFixedString> LocalNamesA;                         // 60
            BSScrapArray<BSFixedString> LocalTypesA;                         // 80
            InstructionStream FunctionCode;                                  // a0
        };

        // src: PC_PDB_2019 0x14278dd80
        bool Function::WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const
        {
            bool bResult = aStringTable.WriteString(arOutput, sReturnType) && aStringTable.WriteString(arOutput, sDocString);
            bResult = bResult && arOutput.Write(uiUserFlags) == BSStorageDefs::NONE;
            unsigned char ucFlags = 0;
            if (bStatic)
                ucFlags |= 1;
            if (bNative)
                ucFlags |= 2;
            bResult = bResult && arOutput.Write<unsigned char>(ucFlags) == BSStorageDefs::NONE;
            bResult = bResult && arOutput.Write<unsigned short>(static_cast<unsigned short>(QArgumentCount())) == BSStorageDefs::NONE;
            for (unsigned int uiArg = 0; bResult && uiArg < QArgumentCount(); ++uiArg)
            {
                BSFixedString sname;
                BSFixedString stype;
                GetArgument(uiArg, sname, stype);
                bResult = aStringTable.WriteString(arOutput, sname) && aStringTable.WriteString(arOutput, stype);
            }
            if (bNative)
            {
                bResult = bResult && arOutput.Write<unsigned short>(0) == BSStorageDefs::NONE && arOutput.Write<unsigned short>(0) == BSStorageDefs::NONE;
                return bResult;
            }
            bResult = bResult && arOutput.Write<unsigned short>(static_cast<unsigned short>(QLocalCount())) == BSStorageDefs::NONE;
            for (unsigned int uiLocal = 0; bResult && uiLocal < QLocalCount(); ++uiLocal)
            {
                BSFixedString sname;
                BSFixedString stype;
                GetLocal(uiLocal, sname, stype);
                bResult = aStringTable.WriteString(arOutput, sname) && aStringTable.WriteString(arOutput, stype);
            }
            if (bResult && arOutput.Write<unsigned short>(static_cast<unsigned short>(FunctionCode.QInstructionCount())) == BSStorageDefs::NONE && FunctionCode.WriteToStorage(aStringTable, arOutput))
                return true;
            return false;
        }
    }
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_WriteToStorage

// @f4 0x14278e260  bsscript/BSScriptUnlinkedTypes.cpp:1674
namespace ns_BSScript_UnlinkedTypes_Function_ReadFromStorage {
struct BSFixedString;
void BSFixedString_ctor(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);
void BSFixedString_operator_assign(BSFixedString *, const BSFixedString *);

struct BSFixedString
{
    const char *entry;
    BSFixedString()
    {
        BSFixedString_ctor(this);
    }
    ~BSFixedString()
    {
        BSFixedString_dtor(this);
    }
    BSFixedString &operator=(const BSFixedString &other)
    {
        BSFixedString_operator_assign(this, &other);
        return *this;
    }
};

namespace BSScript
{
class ICachedErrorMessage;
class ErrorLogger;
namespace Internal
{
class ReadableStringTable;
}
} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
void BSScript_ErrorLogger_PostCachedError_char(BSScript::ErrorLogger *, const BSScript::ICachedErrorMessage &, const BSFixedString *,
                   unsigned);

namespace BSScript
{
class __declspec(novtable) ICachedErrorMessage
{
  public:
    ICachedErrorMessage()
    {
        BSScript_ICachedErrorMessage_ctor(this);
    }
    virtual ~ICachedErrorMessage()
    {
        BSScript_ICachedErrorMessage_dtor(this);
    }
    virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal
{
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
{
    T message;
    BSFixedString cache;

  public:
    explicit CachedErrorMessageImpl(T text) : message(text)
    {
    }
    virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class IStore
{
  public:
    virtual ~IStore();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
    virtual unsigned Read(size_t size, void *out) const = 0;
    template <class T> bool ReadValue(T &value) const
    {
        T temp;
        if (Read(sizeof(T), &temp))
            return false;
        value = temp;
        return true;
    }
};
} // namespace BSScript
typedef BSScript::Internal::ReadableStringTable StringTable;
typedef BSScript::IStore Store;
typedef BSScript::ErrorLogger Logger;
bool BSScript_Internal_ReadableStringTable_ReadString(StringTable *, Store *, BSFixedString *);
bool BSScript_Internal_ReadableStringTable_SkipString(StringTable *, Store *);

struct ScrapHeap;
struct StringArrayStorage
{
    ScrapHeap *heap;
    BSFixedString *data;
    unsigned capacity;
};
struct StringArray : StringArrayStorage
{
    unsigned size;
};
bool BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(StringArray *, unsigned);
extern __declspec(thread) unsigned etMemContextS;

struct ScriptMemoryScope
{
    enum
    {
        ScriptLoader = 21
    };
    unsigned previous;
    ScriptMemoryScope() : previous(etMemContextS)
    {
        etMemContextS = ScriptLoader;
    }
    ~ScriptMemoryScope()
    {
        etMemContextS = previous;
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *);
void ScrapHeap_Deallocate(ScrapHeap *, void *);

struct ScriptOperand
{
    enum
    {
        Identifier = 1,
        String = 2,
        Struct = 8
    };
    unsigned type;
    uint32_t value[2];
};
struct OperandPage
{
    void *allocation;
    OperandPage *next;
    unsigned count;
    ScriptOperand *data;
};
struct InstructionInfo
{
    uint32_t fields[3];
};
void MemoryManager_AutoScrapBuffer_ctor_uint64(InstructionInfo **, size_t, size_t);
void MemoryManager_AutoScrapBuffer_dtor(InstructionInfo **);

struct InstructionStream
{
    ScrapHeap *heap;
    unsigned count, used;
    uint32_t state[2];
    InstructionInfo *buffer;
    InstructionInfo *first;
    InstructionInfo *current;
    struct PageChain
    {
        OperandPage *first;
        OperandPage *last;
    };
    PageChain chain;
    OperandPage **tail;

    explicit InstructionStream(unsigned n)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        count = n;
        used = 0;
        state[0] = 0;
        state[1] = 0;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, sizeof(InstructionInfo) * n, 8);
        first = buffer;
        current = buffer;
        chain.first = 0;
        chain.last = 0;
        tail = &chain.first;
    }
    void Swap(InstructionStream &other)
    {
        std::swap(heap, other.heap);
        std::swap(count, other.count);
        std::swap(used, other.used);
        std::swap(buffer, other.buffer);
        std::swap(first, other.first);
        std::swap(current, other.current);
        std::swap(chain.first, other.chain.first);
        std::swap(chain.last, other.chain.last);
        std::swap(tail, other.tail);
    }
    ~InstructionStream()
    {
        {
            ScriptMemoryScope scope;
            for (OperandPage *page = chain.first; page;)
            {
                OperandPage *next = page->next;
                for (unsigned i = 0; i < page->count; ++i)
                {
                    ScriptOperand &op = page->data[i];
                    if (op.type == ScriptOperand::Identifier || op.type == ScriptOperand::String ||
                        op.type == ScriptOperand::Struct)
                        BSFixedString_dtor(reinterpret_cast<BSFixedString *>(op.value));
                }
                ScrapHeap_Deallocate(heap, page);
                page = next;
            }
        }
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }
};
bool BSScript_UnlinkedTypes_InstructionStream_ReadFromStorage(InstructionStream *, StringTable *, Store *, unsigned char, unsigned char,
                   const BSFixedString *, Logger *);
struct Function
{
    BSFixedString returnType, docString;
    bool isNative, isGlobal;
    unsigned metadata, userFlags;
    StringArray paramNames, paramTypes, localNames, localTypes;
    InstructionStream code;
    bool ReadFromStorage(StringTable *table, Store *store, unsigned char major, unsigned char minor, bool loadDoc, const BSFixedString *script, Logger *logger);
};

bool Function::ReadFromStorage(StringTable *aStringTable, Store *aInput, unsigned char aucByteCodeMajorVersion,
                   unsigned char aucByteCodeMinorVersion, bool abReadDocString, const BSFixedString *asFilename, Logger *arErrorLogger)
{
    typedef BSScript::Internal::CachedErrorMessageImpl<const char *> ErrorMessage;
    bool ok = true;
    BSFixedString sretType;
    if (!BSScript_Internal_ReadableStringTable_ReadString(aStringTable, aInput, &sretType))
    {
        BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function return type from store."), asFilename, 3);
        ok = false;
    }
    else
    {
        returnType = sretType;
    }
    BSFixedString sdocString;
    if (ok)
    {
        ok = abReadDocString ? BSScript_Internal_ReadableStringTable_ReadString(aStringTable, aInput, &sdocString) : BSScript_Internal_ReadableStringTable_SkipString(aStringTable, aInput);
        if (!ok)
            BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function docstring from store."), asFilename, 3);
        else
            docString = sdocString;
    }

    unsigned userFlags = 0;
    if (!ok || aInput->ReadValue(userFlags))
        this->userFlags = userFlags;
    else
    {
        BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function user-flags from store."), asFilename, 3);
        ok = false;
    }
    unsigned char flags = 0;
    if (ok)
    {
        if (!aInput->ReadValue(flags))
        {
            BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function flags from store."), asFilename, 3);
            ok = false;
        }
    }
    isNative = (flags & 2) != 0;
    isGlobal = (flags & 1) != 0;

    unsigned short numParams = 0;
    if (ok)
    {
        if (!aInput->ReadValue(numParams))
        {
            BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function param count from store."), asFilename, 3);
            ok = false;
        }
    }
    unsigned paramCount = numParams;
    {
        ScriptMemoryScope scope;
        BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(&paramNames, paramCount);
        BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(&paramTypes, paramCount);
    }
    for (unsigned i = 0; ok && i < paramCount; ++i)
    {
        BSFixedString name, type;
        if (!BSScript_Internal_ReadableStringTable_ReadString(aStringTable, aInput, &name))
        {
            BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function parameter name from store."), asFilename,
                          3);
            ok = false;
        }
        if (ok && !BSScript_Internal_ReadableStringTable_ReadString(aStringTable, aInput, &type))
        {
            BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function parameter type from store."), asFilename,
                          3);
            ok = false;
        }
        if (ok)
        {
            ScriptMemoryScope scope;
            paramNames.data[i] = name;
            paramTypes.data[i] = type;
        }
    }

    unsigned short numLocals = 0;
    if (ok && !aInput->ReadValue(numLocals))
    {
        BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function locals count from store."), asFilename, 3);
        ok = false;
    }
    else
    {
        unsigned localCount = numLocals;
        {
            ScriptMemoryScope scope;
            BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(&localNames, localCount);
            BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(&localTypes, localCount);
        }
        for (unsigned i = 0; ok && i < localCount; ++i)
        {
            BSFixedString name, type;
            if (!BSScript_Internal_ReadableStringTable_ReadString(aStringTable, aInput, &name))
            {
                BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function local name from store."), asFilename,
                              3);
                ok = false;
            }
            if (ok && !BSScript_Internal_ReadableStringTable_ReadString(aStringTable, aInput, &type))
            {
                BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function type name from store."), asFilename,
                              3);
                ok = false;
            }
            if (ok)
            {
                ScriptMemoryScope scope;
                localNames.data[i] = name;
                localTypes.data[i] = type;
            }
        }

        unsigned short instructionCount = 0;
        if (ok && !aInput->ReadValue(instructionCount))
        {
            BSScript_ErrorLogger_PostCachedError_char(arErrorLogger, ErrorMessage("Error reading function code size from store."), asFilename, 3);
            ok = false;
        }
        if (instructionCount)
        {
            InstructionStream builder(instructionCount);
            ok = BSScript_UnlinkedTypes_InstructionStream_ReadFromStorage(&builder, aStringTable, aInput, aucByteCodeMajorVersion, aucByteCodeMinorVersion, asFilename, arErrorLogger);
            if (ok)
                builder.Swap(code);
        }
    }
    return ok;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_ReadFromStorage

// @f4 0x14278ec10  bsscript/BSScriptUnlinkedTypes.cpp:1810
namespace ns_BSScript_UnlinkedTypes_Property_Swap {
// BSFixedString: a pooled engine string, one pointer wide. The members the unit's other functions use, then the
// destructor (bound by name) and the move construction and move assignment, called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString* BSFixedString_operator_assign_2(BSFixedString* a_other);

	const char* m_data;
};

// An entry of three strings, two pointers and two 4-byte values.
struct Property
{
	uint32_t      m_value00;  // 00
	BSFixedString m_name08;   // 08
	void*         m_ptr10;    // 10
	void*         m_ptr18;    // 18
	BSFixedString m_name20;   // 20
	BSFixedString m_name28;   // 28
	uint32_t      m_value30;  // 30

	void BSScript_UnlinkedTypes_Property_Swap(Property* a_other);
};

// Swaps two entries member by member; the strings are swapped by moves through a temporary.
void Property::BSScript_UnlinkedTypes_Property_Swap(Property* arOther)
{
	std::swap(arOther->m_value00, m_value00);
	{
		BSFixedString temp;
		temp.BSFixedString_ctor_3(&arOther->m_name08);
		arOther->m_name08.BSFixedString_operator_assign_2(&m_name08);
		m_name08.BSFixedString_operator_assign_2(&temp);
	}
	std::swap(arOther->m_ptr10, m_ptr10);
	std::swap(arOther->m_ptr18, m_ptr18);
	{
		BSFixedString temp;
		temp.BSFixedString_ctor_3(&arOther->m_name20);
		arOther->m_name20.BSFixedString_operator_assign_2(&m_name20);
		m_name20.BSFixedString_operator_assign_2(&temp);
	}
	{
		BSFixedString temp;
		temp.BSFixedString_ctor_3(&arOther->m_name28);
		arOther->m_name28.BSFixedString_operator_assign_2(&m_name28);
		m_name28.BSFixedString_operator_assign_2(&temp);
	}
	std::swap(arOther->m_value30, m_value30);
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_Swap

// @f4 0x14278edf0  bsscript/BSScriptUnlinkedTypes.cpp:1827
namespace ns_BSScript_UnlinkedTypes_Object_ClearClassInfo {
extern __declspec(thread) int etMemContextS;  // thread-local memory context tag

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* asString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}


class AutoMemContext {
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }
    int uiPrevious;
};

#pragma pack(push, 4)
struct ArgumentValue {
    uint32_t eType;
    BSFixedString sString;
    uint32_t uiExtra;
    void Release()
    {
        if (eType - 1 <= 1 || eType == 8)
            sString.~BSFixedString();
    }
};
#pragma pack(pop)

struct VariableValue {
    BSFixedString sName;
    void* pExtra;
};

namespace BSScript {
namespace UnlinkedTypes {

struct ObjStruct;

class Property {
public:
    ~Property() { Clear(); }
    void Clear();
    static void operator delete(void* apMem)
    {
        void* pBlock = static_cast<char*>(apMem) - 8;
        static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
    }

    char pad0[8];
    BSFixedString m8;
    char pad10[0x10];
    BSFixedString m20;
    BSFixedString m28;
};

class Function {
public:
    ~Function();
    static void operator delete(void* apMem)
    {
        void* pBlock = static_cast<char*>(apMem) - 8;
        static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
    }
};

class Object {
public:
    void ClearClassInfo();
};

}
}

template <class V>
struct ScrapEntry {
    BSFixedString key;
    V value;
    ScrapEntry* pNext;
};

template <class E>
struct ScrapMap {
    char pad0[0xc];
    uint32_t uiCount;
    E* pFree;
    char pad18[8];
    ScrapHeap* pHeap;
    E* pData;
};

void BSTScatterTableKernel_NoOpFunctor_ObjVariable(void* entry, void* value);
void BSTScatterTableKernel_NoOpFunctor_ByteCode(void* entry, void* value);
struct StateDeleter {};
struct StructDeleter {};
void BSTScatterTableBase_KillTable_lambda_aa2e6866(void* map, StateDeleter* deleter, bool abFree);
void BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSContainer(void* map, StructDeleter* deleter, bool abFree);

// src: PC_PDB_2019 0x14278edf0
void BSScript::UnlinkedTypes::Object::ClearClassInfo()
{
    char* pSelf = reinterpret_cast<char*>(this);
    AutoMemContext ctx(0x15);
    *reinterpret_cast<BSFixedString*>(pSelf + 0xc0) = BSShaderDataEmptyPath();
    *reinterpret_cast<BSFixedString*>(pSelf + 0xc8) = BSShaderDataEmptyPath();
    *reinterpret_cast<BSFixedString*>(pSelf + 0xd0) = BSShaderDataEmptyPath();
    *reinterpret_cast<uint32_t*>(pSelf + 0xdc) = 0;

    ScrapMap<ScrapEntry<VariableValue> >& variables = *reinterpret_cast<ScrapMap<ScrapEntry<VariableValue> >*>(pSelf + 0xe0);
    if (variables.pData) {
        uint32_t n = variables.uiCount;
        ScrapEntry<VariableValue>* e = variables.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                BSTScatterTableKernel_NoOpFunctor_ObjVariable(e, &e->value);
                e->pNext = 0;
                e->value.sName.~BSFixedString();
                e->key.~BSFixedString();
            }
            ++e;
        }
        variables.pHeap->Deallocate(variables.pData);
        variables.pData = 0;
    }
    variables.uiCount = 0;
    variables.pFree = 0;

    ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Property*> >& properties = *reinterpret_cast<ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Property*> >*>(pSelf + 0x110);
    if (properties.pData) {
        uint32_t n = properties.uiCount;
        ScrapEntry<BSScript::UnlinkedTypes::Property*>* e = properties.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                delete e->value;
                e->pNext = 0;
                e->key.~BSFixedString();
            }
            ++e;
        }
        properties.pHeap->Deallocate(properties.pData);
        properties.pData = 0;
    }
    properties.uiCount = 0;
    properties.pFree = 0;

    ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >& statics = *reinterpret_cast<ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >*>(pSelf + 0x140);
    if (statics.pData) {
        uint32_t n = statics.uiCount;
        ScrapEntry<BSScript::UnlinkedTypes::Function*>* e = statics.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                delete e->value;
                e->pNext = 0;
                e->key.~BSFixedString();
            }
            ++e;
        }
        statics.pHeap->Deallocate(statics.pData);
        statics.pData = 0;
    }
    statics.uiCount = 0;
    statics.pFree = 0;

    ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >& empty = *reinterpret_cast<ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >*>(pSelf + 0x1a0);
    if (empty.pData) {
        uint32_t n = empty.uiCount;
        ScrapEntry<BSScript::UnlinkedTypes::Function*>* e = empty.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                delete e->value;
                e->pNext = 0;
                e->key.~BSFixedString();
            }
            ++e;
        }
        empty.pHeap->Deallocate(empty.pData);
        empty.pData = 0;
    }

    empty.uiCount = 0;
    empty.pFree = 0;
    {
        StructDeleter structDeleter;
        BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSContainer(pSelf + 0x178, &structDeleter, true);
    }
    {
        StateDeleter stateDeleter;
        BSTScatterTableBase_KillTable_lambda_aa2e6866(pSelf + 0x1d8, &stateDeleter, true);
    }

    ScrapMap<ScrapEntry<ArgumentValue> >& initial = *reinterpret_cast<ScrapMap<ScrapEntry<ArgumentValue> >*>(pSelf + 0x208);
    if (initial.pData) {
        uint32_t n = initial.uiCount;
        ScrapEntry<ArgumentValue>* e = initial.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                BSTScatterTableKernel_NoOpFunctor_ByteCode(e, &e->value);
                e->pNext = 0;
                e->value.Release();
                e->key.~BSFixedString();
            }
            ++e;
        }
        initial.pHeap->Deallocate(initial.pData);
        initial.pData = 0;
    }
    initial.uiCount = 0;
    initial.pFree = 0;

    *reinterpret_cast<BSFixedString*>(pSelf + 0x238) = BSShaderDataEmptyPath();
}
}   // namespace ns_BSScript_UnlinkedTypes_Object_ClearClassInfo

// @f4 0x14278f780  bsscript/BSScriptUnlinkedTypes.cpp:345
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_operator_call_Argument {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14278f780 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41e60; src: PDB 1.10.155 (its member). The kit's BSFixedString.h is flag-only and
// declares no destructor, so this private stand-in carries the PDB's members.
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}


// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 0x140036130
template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(const unsigned int& aKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, aKey, 0);
    return uiCRC;
}

// src: PDB 1.10.155 (struct templates: the entry storage with QKey and QValue, the entry and its pNext and
// destructor, the scrap allocator, the traits; the typedef names are ours)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected storage base, pNext and the destructor)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHashValue)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

private:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
                                       THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScrapScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                      BSTScatterTableScrapAllocator, 8>
{
};

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap over its base)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
};


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult: the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSScript
{
    namespace ByteCode
    {
        // src: PDB 1.10.155 (enumeration Opcode: the enumerators)
        enum Opcode
        {
            Noop = 0,
            IAdd = 1,
            FAdd = 2,
            ISubtract = 3,
            FSubtract = 4,
            IMultiply = 5,
            FMultiply = 6,
            IDivide = 7,
            FDivide = 8,
            IMod = 9,
            Not = 10,
            INegate = 11,
            FNegate = 12,
            Assign = 13,
            Cast = 14,
            CompareEQ = 15,
            CompareLT = 0x10,
            CompareLTE = 0x11,
            CompareGT = 0x12,
            CompareGTE = 0x13,
            Jump = 0x14,
            JumpT = 0x15,
            JumpF = 0x16,
            CallMethod = 0x17,
            CallParent = 0x18,
            CallStatic = 0x19,
            Return = 0x1a,
            StrCat = 0x1b,
            PropGet = 0x1c,
            PropSet = 0x1d,
            ArrayCreate = 0x1e,
            ArrayLength = 0x1f,
            ArrayGetElement = 0x20,
            ArraySetElement = 0x21,
            ArrayFindElement = 0x22,
            ArrayRFindElement = 0x23,
            Is = 0x24,
            StructCreate = 0x25,
            StructGet = 0x26,
            StructSet = 0x27,
            ArrayFindStruct = 0x28,
            ArrayRFindStruct = 0x29,
            ArrayAddElements = 0x2a,
            ArrayInsertElement = 0x2b,
            ArrayRemoveLastElement = 0x2c,
            ArrayRemoveElements = 0x2d,
            ArrayClearElements = 0x2e,
            OPCODE_MAX = 0x2f,
            OPCODE_BITS = 6
        };

        // src: PC_PDB_2019 0x142789080 (CreateIntLiteral); src: PDB 1.10.155 (class Argument: the enumeration
        // and its enumerators, members, QStr, DestructSVal, the destructor and CreateIntLiteral's parameter).
        // GetIntLiteral (src: PDB 1.10.155) has no shared-map name, so it is reached through GetIntLiteral.
        class Argument
        {
        public:
            enum Type
            {
                None = 0,
                Var = 1,
                StringLit = 2,
                IntLit = 3,
                FloatLit = 4,
                BoolLit = 5,
                LocalVar = 6,
                MemberVar = 7,
                TypeName = 8,
                TYPE_MAX = 9,
                TYPE_BITS = 4
            };

            // src: PDB 1.10.155 0x14272aca0
            ~Argument()
            {
                if (kType == Var || kType == StringLit || kType == TypeName)
                    DestructSVal();
            }

            BSFixedString& QStr() { return *reinterpret_cast<BSFixedString*>(cValBuffer); }
            const BSFixedString& QStr() const { return *reinterpret_cast<const BSFixedString*>(cValBuffer); }

            // src: PDB 1.10.155 0x14272c6c0
            void DestructSVal() { QStr().~BSFixedString(); }

            void GetIntLiteral(int& aiVal) const;
            static Argument CreateIntLiteral(int aiValue);

            Type kType;           // 00
            char cValBuffer[8];   // 04
        };

        // src: PDB 1.10.155 (class PackedInstructionStream: the nested types this text names; the nested
        // namespace scope only names them, the decorated names are the same)
        namespace PackedInstructionStream
        {
            struct InstructionInfo;

            // src: PDB 1.10.155 (class InstructionFunctor: the virtuals in descending slot order for the
            // overload group, the size, 0x8)
            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor();
                virtual BSContainer::ForEachResult operator()(Opcode, unsigned int, unsigned int) = 0;
                virtual BSContainer::ForEachResult operator()(const Argument&) = 0;
            };
        }
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream: members and AddArgument with its parameter; the size, 0x48)
        class InstructionStream
        {
        public:
            struct ArgumentSeqElem;

            void AddArgument(const ByteCode::Argument& arArgument);

            ScrapHeap* pScrapHeap;                                                                  // 00
            unsigned int uiNumInstructions;                                                         // 08
            unsigned int uiNumArguments;                                                            // 0c
            unsigned int uiLocalVarBitCount;                                                        // 10
            unsigned int uiMemberVarBitCount;                                                       // 14
            MemoryManager::AutoScrapBuffer ScrapBuffer;                                             // 18
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;                    // 20
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;                // 28
            ArgumentSeqElem* pHead;                                                                 // 30
            ArgumentSeqElem* pCurrent;                                                              // 38
            ArgumentSeqElem** ppTail;                                                               // 40
        };

        // src: PDB 1.10.155 (class InstructionBuilder: members and AddArgument with its parameter; the size, 0x38)
        class InstructionBuilder
        {
        public:
            // src: PDB 1.10.155 0x14278c9a0
            void AddArgument(const ByteCode::Argument& arArgument)
            {
                rBuilder.AddArgument(arArgument);
                ++uiNumArguments;
            }

            InstructionStream& rBuilder;                                          // 00
            ByteCode::Opcode eOpcode;                                             // 08
            unsigned int uiNumArguments;                                          // 0c
            ByteCode::PackedInstructionStream::InstructionInfo* pInstruction;     // 10
            bool bAllArgsValid;                                                   // 18
            uint8_t unknown019[7];
            BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> AllArgumentsA;    // 20
        };

        // src: PDB 1.10.155 (`anonymous namespace'::UnpackInstructionsFunctor: the base, members at their
        // offsets and the virtuals; the size, 0x40)
        namespace
        {
            // src: PDB 1.10.155 (class UnpackInstructionsFunctor in the anonymous namespace)
            class UnpackInstructionsFunctor : public ByteCode::PackedInstructionStream::InstructionFunctor
            {
            public:
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int, unsigned int);
                virtual BSContainer::ForEachResult operator()(const ByteCode::Argument& aArgument);

                InstructionStream& rOutputStream;                                 // 08
                const BSTScrapHashMap<unsigned int, unsigned int>& InstructionOffsetMap;  // 10
                const unsigned int uiNumInstructionsC;                            // 18
                uint8_t unknown01c[4];
                ScrapHeap* pScrapHeap;                                            // 20
                InstructionBuilder* pCurrentBuilder;                              // 28
                unsigned int uiNextInstruction;                                   // 30
                ByteCode::Opcode eCurOpcode;                                      // 34
                unsigned int uiCurArgument;                                     // 38
                unsigned int uiNumArguments;                                      // 3c
            };
        }
    }
}

// src: PC_PDB_2019 0x14278f780
BSContainer::ForEachResult BSScript::UnlinkedTypes::UnpackInstructionsFunctor::operator()(const BSScript::ByteCode::Argument& aArgument)
{
    if (pCurrentBuilder)
    {
        if ((eCurOpcode == BSScript::ByteCode::Jump || eCurOpcode == BSScript::ByteCode::JumpT ||
             eCurOpcode == BSScript::ByteCode::JumpF) &&
            uiCurArgument == uiNumArguments - 1)
        {
            int ibitOffset = 0;
            aArgument.GetIntLiteral(ibitOffset);
            unsigned int uiInstructionOffset;
            if (ibitOffset < 0 || !InstructionOffsetMap.GetAt(static_cast<unsigned int>(ibitOffset), uiInstructionOffset))
                uiInstructionOffset = uiNumInstructionsC;
            pCurrentBuilder->AddArgument(
                BSScript::ByteCode::Argument::CreateIntLiteral(static_cast<int>(uiInstructionOffset - uiNextInstruction + 1)));
        }
        else
        {
            pCurrentBuilder->AddArgument(aArgument);
        }
    }
    ++uiCurArgument;
    return BSContainer::Continue;
}
}   // namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_operator_call_Argument
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142790b80  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_3e02586c {
// Reports a script error through a temporary cached error message built from a lambda capture.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message) throw();
void BSFixedString_ctor(BSFixedString* text) throw();
void BSScript_ErrorLogger_PostCachedError_char(void* owner, CachedErrorMessageBase* message, void* context, unsigned int severity);

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_vftable[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageLambda : CachedErrorMessageBase
{
    CachedErrorMessageLambda(void* source) : capture(source)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_vftable;
        BSFixedString_ctor(&cachedText);
    }

    void* capture;
    BSFixedString cachedText;
};

void BSScript_ErrorLogger_PostError_lambda_3e02586c(void* owner, void* aFunctorOrString, void* apFilename, unsigned int aSeverity)
{
    CachedErrorMessageLambda message(aFunctorOrString);
    BSScript_ErrorLogger_PostCachedError_char(owner, &message, apFilename, aSeverity);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3e02586c

// @f4 0x142791e50  bsscript/BSScriptUnlinkedTypes.h:502
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_UnlinkedTypes_DebugInfo_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult;
template <class T> struct ArrayElementDeleter {};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Visitor> BSContainer::ForEachResult ForEach(Visitor& visitor);

    void Clear(bool release) {
        if (this->QBuffer()) {
            if (release)
                this->Deallocate();
            size = 0;
        }
    }

    ~BSTArray() { Clear(true); }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& array, bool release) {
    BSContainer::ArrayElementDeleter<T> deleter;
    array.ForEach(deleter);
    array.Clear(release);
}

namespace BSScript { namespace UnlinkedTypes {
struct FunctionDebugInfo;
struct PropertyGroupInfo;
struct StructOrderInfo;

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct DebugInfo {
    int64_t SourceModificationTime;
    BSScrapArray<FunctionDebugInfo*> FunctionDebugInfoA;
    BSScrapArray<PropertyGroupInfo*> PropertyGroupInfoA;
    BSScrapArray<StructOrderInfo*> StructOrderInfoA;
    ~DebugInfo();
};

}}
using namespace BSScript::UnlinkedTypes;
template <> void ClearArray(BSTArray<PropertyGroupInfo*, BSScrapArrayAllocator>&, bool);
template <> void ClearArray(BSTArray<StructOrderInfo*, BSScrapArrayAllocator>&, bool);

// src: PC_PDB_2019 0x142791e50
DebugInfo::~DebugInfo() {
    ClearArray(FunctionDebugInfoA, true);
    ClearArray(PropertyGroupInfoA, true);
    ClearArray(StructOrderInfoA, true);
}
}   // namespace ns_BSScript_UnlinkedTypes_DebugInfo_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1427920b0  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_FunctionDebugInfo {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};


struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct ScrapArrayU32
{
    ~ScrapArrayU32()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
    BSScrapArrayAllocator alloc;
    BSTArrayBase_dtor_ base;
};

struct FunctionDebugInfo
{
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    int eFunctionType;
    BSFixedString sObjectName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
    ScrapArrayU32 InstructionLineNumberA;
};

namespace BSContainer
{
    enum ForEachResult { kContinue = 1, kStop = 0 };

    template <class T>
    struct ArrayElementDeleter
    {
        ForEachResult operator()(T* apThing);
    };
}

// src: PC_PDB_2019 0x1427920b0
template <>
BSContainer::ForEachResult BSContainer::ArrayElementDeleter<FunctionDebugInfo>::operator()(FunctionDebugInfo* apThing)
{
    delete apThing;
    return kContinue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_FunctionDebugInfo
