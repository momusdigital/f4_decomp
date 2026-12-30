// BSScript::UnlinkedTypes::Function::SetFromFunction (0x14278d630): fills an unlinked function from a live IFunction:
// names, flags, argument names and types, and for script functions the locals and the unpacked instruction stream.
// No exception frame in the game: builds without /EHsc.
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>
#include "types/ScrapHeap.h"

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    const char* pData;
};


// The per-thread memory context (TLS 0x9c0), set for the scope.
extern __declspec(thread) unsigned int etMemContextS;
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }
    unsigned int uiSaved;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    unsigned int QSize() const { return size; }
    bool SetSize(unsigned int auiSize);
    void clear()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            unsigned int uiSize = size;
            for (unsigned int i = 0; i < uiSize; ++i)
            {
                pData->~T();
                ++pData;
            }
            size = 0;
        }
        size = 0;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSScript
{
    class ErrorLogger;

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo()
        {
            data.uiRawType = 0;
            data.eType = kNone;
        }

        union
        {
            unsigned __int64 uiRawType;
            RawType eType;
        } data;
    };

    bool TypeAsString(const TypeInfo& aType, BSFixedString& asTypeName);

    class IFunction
    {
    public:
        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual TypeInfo GetReturnType() const = 0;
        virtual unsigned int GetParamCount() const = 0;
        virtual void GetParam(unsigned int auiIndex, BSFixedString& asName, TypeInfo& aType) const = 0;
        virtual unsigned int GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual unsigned int GetFunctionType() const = 0;
        virtual unsigned int GetUserFlags() const = 0;
        virtual const BSFixedString& GetDocString() const = 0;

        volatile unsigned int uiRefCount;
    };

    struct BSTSmartPointerIntrusiveRefCount;
}

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

// The shared empty variable description VDescTable::operator[] returns past its end.
extern BSTTuple<BSFixedString, BSScript::TypeInfo> BSScript_Internal_VDescTable_QEmpty_instance;
extern unsigned int BSScript_Internal_VDescTable_QEmpty_local_static_guard;
void __cdecl atexit_BSScript_Internal_VDescTable_QEmpty_instance();

namespace BSScript
{
    namespace ByteCode
    {
        class PackedInstructionStream
        {
        public:
            unsigned int GetInstructionCount() const;
        };
    }

    namespace Internal
    {
        class VDescTable
        {
        public:
            const BSTTuple<BSFixedString, TypeInfo>& operator[](unsigned int auiIndex) const
            {
                if (auiIndex < usTotalEntries)
                    return pEntries[auiIndex];
                if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1))
                {
                    BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
                    ::new (&BSScript_Internal_VDescTable_QEmpty_instance) BSTTuple<BSFixedString, TypeInfo>();
                    atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
                }
                return BSScript_Internal_VDescTable_QEmpty_instance;
            }

            BSTTuple<BSFixedString, TypeInfo>* pEntries;   // 00
            unsigned short usParamCount;                   // 08
            unsigned short usTotalEntries;                 // 0a
        };

        class ScriptFunction : public IFunction
        {
        public:
            BSFixedString sName;                                     // 10
            BSFixedString sObjectName;                               // 18
            BSFixedString sStateName;                                // 20
            TypeInfo kRetType;                                       // 28
            VDescTable kDescriptionTable;                            // 30
            unsigned int uiFlags;                                    // 40
            unsigned int uiUnk44;                                    // 44
            ByteCode::PackedInstructionStream kInstructions;         // 48
        };
    }

    namespace UnlinkedTypes
    {
        class InstructionStream
        {
        public:
#pragma pack(push, 4)
            struct Argument
            {
                unsigned int eType;
                BSFixedString sValue;
            };
#pragma pack(pop)

            struct Block
            {
                void* pUnk00;
                Block* pNext;
                unsigned int uiCount;
                Argument* pArguments;
            };

            InstructionStream(ScrapHeap* apHeap, unsigned int auiCount)
                : pHeap(apHeap), uiInstructionCount(auiCount), uiUnk0c(0), uiUnk10(0), uiUnk14(0),
                  kBuffer(static_cast<unsigned __int64>(auiCount) * 12, 8)
            {
                pBegin = static_cast<char*>(kBuffer.pPtr);
                pCurrent = static_cast<char*>(kBuffer.pPtr);
                pHead = 0;
                pTail = 0;
                ppTail = &pHead;
            }

            ~InstructionStream()
            {
                MemoryContextScope kScope(0x15);
                Block* pBlock = pHead;
                while (pBlock)
                {
                    Block* pNext = pBlock->pNext;
                    for (unsigned int i = 0; i < pBlock->uiCount; ++i)
                    {
                        Argument& rArg = pBlock->pArguments[i];
                        if (rArg.eType == 1 || rArg.eType == 2 || rArg.eType == 8)
                            rArg.sValue.~BSFixedString();
                    }
                    pHeap->Deallocate(pBlock);
                    pBlock = pNext;
                }
            }

            template <class T>
            static void SwapValue(T& a, T& b)
            {
                T tmp = a;
                a = b;
                b = tmp;
            }

            void Swap(InstructionStream& arOther)
            {
                SwapValue(pHeap, arOther.pHeap);
                SwapValue(uiInstructionCount, arOther.uiInstructionCount);
                SwapValue(uiUnk0c, arOther.uiUnk0c);
                SwapValue(kBuffer.pPtr, arOther.kBuffer.pPtr);
                SwapValue(pBegin, arOther.pBegin);
                SwapValue(pCurrent, arOther.pCurrent);
                SwapValue(pHead, arOther.pHead);
                SwapValue(pTail, arOther.pTail);
                SwapValue(ppTail, arOther.ppTail);
            }

            void UnpackStream(const ByteCode::PackedInstructionStream& arPacked);
            void UnpackVariableIndices(const Internal::VDescTable& arVars, const BSScrapArray<BSFixedString>* apReverseMemberVariableLookupA,
                                       ErrorLogger& aErrorLogger, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

            ScrapHeap* pHeap;                          // 00
            unsigned int uiInstructionCount;           // 08
            unsigned int uiUnk0c;                      // 0c
            unsigned int uiUnk10;                      // 10
            unsigned int uiUnk14;                      // 14
            MemoryManager::AutoScrapBuffer kBuffer;    // 18
            char* pBegin;                              // 20
            char* pCurrent;                            // 28
            Block* pHead;                              // 30
            Block* pTail;                              // 38
            Block** ppTail;                            // 40
        };

        class Function
        {
        public:
            void Clear();
            void SetArgumentCount(unsigned int auiCount);
            void SetFromFunction(const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunction,
                                 const BSScrapArray<BSFixedString>* apReverseMemberVariableLookupA, ErrorLogger& aErrorLogger);

            BSFixedString sReturnType;                     // 00
            BSFixedString sDocString;                      // 08
            bool bIsNative;                                // 10
            bool bIsStatic;                                // 11
            unsigned int eFunctionType;                    // 14
            unsigned int uiUserFlags;                      // 18
            BSScrapArray<BSFixedString> ArgumentNamesA;    // 20
            BSScrapArray<BSFixedString> ArgumentTypesA;    // 40
            BSScrapArray<BSFixedString> LocalNamesA;       // 60
            BSScrapArray<BSFixedString> LocalTypesA;       // 80
            InstructionStream FunctionCode;                // a0
        };
    }
}

// src: PC_PDB_2019 0x14278d630
void BSScript::UnlinkedTypes::Function::SetFromFunction(const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunction,
                                                        const BSScrapArray<BSFixedString>* apReverseMemberVariableLookupA,
                                                        ErrorLogger& aErrorLogger)
{
    Clear();
    if (!apFunction)
        return;

    BSFixedString stypeString;
    TypeAsString(apFunction->GetReturnType(), stypeString);
    sReturnType = stypeString;
    sDocString = apFunction->GetDocString();
    bIsNative = apFunction->GetIsNative();
    bIsStatic = apFunction->GetIsStatic();
    eFunctionType = apFunction->GetFunctionType();
    uiUserFlags = apFunction->GetUserFlags();
    SetArgumentCount(apFunction->GetParamCount());

    for (unsigned int i = 0; i < ArgumentNamesA.QSize(); ++i)
    {
        TypeInfo kParamType;
        BSFixedString sParamName;
        apFunction->GetParam(i, sParamName, kParamType);
        BSFixedString sParamTypeName;
        TypeAsString(kParamType, sParamTypeName);
        {
            MemoryContextScope kScope(0x15);
            ArgumentNamesA[i] = sParamName;
            ArgumentTypesA[i] = sParamTypeName;
        }
    }

    if (!bIsNative)
    {
        Internal::ScriptFunction* pScriptFunction = static_cast<Internal::ScriptFunction*>(apFunction.get());
        const Internal::VDescTable& rDescTable = pScriptFunction->kDescriptionTable;
        unsigned int uiLocalCount = rDescTable.usTotalEntries - rDescTable.usParamCount;
        {
            MemoryContextScope kScope(0x15);
            LocalNamesA.SetSize(uiLocalCount);
            LocalTypesA.SetSize(uiLocalCount);
        }

        for (unsigned int i = 0; i < LocalNamesA.QSize(); ++i)
        {
            TypeInfo kLocalType;
            BSFixedString sLocalName;
            const BSTTuple<BSFixedString, TypeInfo>& rEntry = rDescTable[rDescTable.usParamCount + i];
            sLocalName = rEntry.first;
            kLocalType = rEntry.second;
            BSFixedString sLocalTypeName;
            TypeAsString(kLocalType, sLocalTypeName);
            {
                MemoryContextScope kScope(0x15);
                LocalNamesA[i] = sLocalName;
                LocalTypesA[i] = sLocalTypeName;
            }
        }

        unsigned int uiInstructionCount = pScriptFunction->kInstructions.GetInstructionCount();
        InstructionStream newStream(MemoryManager::Instance().GetThreadScrapHeap(), uiInstructionCount);
        newStream.UnpackStream(pScriptFunction->kInstructions);
        newStream.UnpackVariableIndices(rDescTable, apReverseMemberVariableLookupA, aErrorLogger, pScriptFunction->GetObjectTypeName(),
                                      pScriptFunction->GetName());
        newStream.Swap(FunctionCode);
    }
    else
    {
        MemoryContextScope kScope(0x15);
        LocalNamesA.clear();
        LocalTypesA.clear();
    }
}
