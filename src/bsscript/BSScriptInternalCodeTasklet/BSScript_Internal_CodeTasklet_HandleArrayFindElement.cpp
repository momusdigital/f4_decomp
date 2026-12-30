#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "shared/BSBitReader.h"
#include "BSTArray_inst.h"

// src: PC_PDB_2019 0x142774cb0 (function name, parameter and local names)

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_vftable[];   // CachedErrorMessageImpl<start index type lambda> table
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_vftable[];   // CachedErrorMessageImpl<not an array lambda> table
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_vftable[];   // CachedErrorMessageImpl<element type lambda> table


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPtr) { T* p = arPtr.pPtr; if (arPtr.pPtr) arPtr.pPtr->IncRef(); pPtr = p; }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRef() == 0)
            delete p;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class F>
class BSTThreadScrapFunction;

template <class R, class A>
class BSTThreadScrapFunction<R(A)>
{
public:
    class Impl
    {
    public:
        virtual Impl* Copy(void* apWhere) const;
        virtual Impl* Move(void* apWhere);
        virtual R Call(A aArg);
        virtual const void* TargetType() const;
        virtual void DeleteThis(bool abFree);
    };

    BSTThreadScrapFunction() : pImpl(0) {}
    BSTThreadScrapFunction(const BSTThreadScrapFunction& arOther);
    template <class F>
    BSTThreadScrapFunction(const F& arFunc);
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<Impl*>(cStorage));
    }

    char cStorage[24];
    Impl* pImpl;
};


namespace BSScript
{
    namespace Internal { class CodeTasklet; }
    class Stack;
    class StackFrame;
    class IComplexType;

    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            ARRAY_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_END = 17,
            COMPLEX_START = 18
        };

        TypeInfo(RawType aeType)
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = aeType;
        }

        RawType GetRawType() const;

        bool IsArray() const
        {
            unsigned int uiType = (unsigned int)uData.uiRawType;
            return (uiType - ARRAY_OBJECT <= (unsigned int)(ARRAY_END - ARRAY_OBJECT)) || (uiType >= COMPLEX_START && (uData.uiRawType & 1) != 0);
        }

        bool operator!=(const TypeInfo& arOther) const { return uData.uiRawType != arOther.uData.uiRawType; }
        bool operator==(const TypeInfo& arOther) const { return uData.uiRawType == arOther.uData.uiRawType; }

        void ClearArray()
        {
            if (IsArray())
            {
                unsigned int uiType = (unsigned int)uData.uiRawType;
                if (uiType >= COMPLEX_START)
                    uData.uiRawType &= ~1ULL;
                else
                {
                    if (uiType - ARRAY_OBJECT <= (unsigned int)(ARRAY_END - ARRAY_OBJECT))
                        uiType -= ARRAY_START;
                    uData.eRawType = (RawType)uiType;
                }
            }
        }

        union
        {
            RawType eRawType;
            unsigned __int64 uiRawType;
            IComplexType* pComplexTypeInfo;
        } uData;   // +0x00
    };

    class Array;

    class Variable
    {
    public:
        Variable() : VarType(TypeInfo::NONE) { Value.ui64 = 0; }
        Variable(const TypeInfo& arType, int aiValue) : VarType(arType)
        {
            Value.ui64 = 0;
            if (VarType.GetRawType() == TypeInfo::INT)
                Value.ui64 = (unsigned int)aiValue;
        }
        ~Variable() { Cleanup(); }

        const TypeInfo& GetType() const { return VarType; }
        int GetInt() const { return VarType.GetRawType() == TypeInfo::INT ? Value.i : 0; }

        const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

    private:
        void Cleanup();

    public:
        TypeInfo VarType;   // +0x00
        union
        {
            int i;
            unsigned __int64 ui64;
        } Value;            // +0x08
    };

    class Array
    {
    public:
        ~Array();
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        unsigned int uiRefCount;                              // +0x00
        TypeInfo ElementType;                                 // +0x08
        BSSpinLock kElementsLock;                             // +0x10
        BSTArray<Variable, BSTArrayHeapAllocator> Elements;   // +0x18
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };

    private:
        friend class Internal::CodeTasklet;
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };

    void FormatError(Stack* apStack, const char* apMessage, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kIdentifier = 1,
                kString = 2,
                kInt = 3,
                kFloat = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kStackSelf = 8
            };

            Argument()
            {
                *reinterpret_cast<unsigned __int64*>(this) = 0;
                memset(cValBuffer, 0, sizeof(cValBuffer));
            }
            ~Argument()
            {
                if (eType == kIdentifier || eType == kString || eType == kStackSelf)
                    reinterpret_cast<BSFixedString*>(cValBuffer)->~BSFixedString();
            }

            static bool ReadBitStream(Argument& arArgument, BSBitReader& arReader, unsigned int auiLocalBits, unsigned int auiMemberBits);

            Type eType;            // +0x00
            char cValBuffer[8];    // +0x04
        };
    }

    namespace Internal
    {
        class VirtualMachine;

        template <class TLambda>
        class __declspec(novtable) LambdaErrorHead : public ICachedErrorMessage
        {
        public:
            __forceinline LambdaErrorHead(const void* const* apVtable, const TLambda& arLambda)
            {
                *reinterpret_cast<const void* const**>(this) = apVtable;
                pLambda = &arLambda;
            }

            const TLambda* pLambda;
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorMessage : public LambdaErrorHead<TLambda>
        {
        public:
            __forceinline LambdaErrorMessage(const void* const* apVtable, const TLambda& arLambda)
                : LambdaErrorHead<TLambda>(apVtable, arLambda)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            BSFixedString sCachedValue;
        };

        template <>
        class __declspec(novtable) LambdaErrorMessage<char*> : public LambdaErrorHead<char>
        {
        public:
            __forceinline LambdaErrorMessage(const void* const* apVtable, char* apMessage)
                : LambdaErrorHead<char>(apVtable, *apMessage)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            BSFixedString sCachedValue;
        };

        class IFuncCallQuery
        {
        public:
            void* pVtable;            // +0x00
            unsigned int uiRefCount;  // +0x08
        };

        class CodeTasklet : public IFuncCallQuery
        {
        public:
            enum ResumeReason
            {
                RR_NONE = 0
            };

            struct ThisLambda
            {
                CodeTasklet* pThis;
            };


            static __forceinline void PostTextError(ErrorLogger& arLogger, const void* const* apVtable, char* apText)
            {
                LambdaErrorMessage<char*> kMsg(apVtable, apText);
                arLogger.PostCachedError(kMsg, ErrorLogger::ERR_ERROR);
            }

            template <class TLambda>
            static __forceinline void PostLambdaError(ErrorLogger& arLogger, const void* const* apVtable, const TLambda& arLambda)
            {
                LambdaErrorMessage<TLambda> kMsg(apVtable, arLambda);
                arLogger.PostCachedError(kMsg, ErrorLogger::ERR_ERROR);
            }

        private:
            bool ConvertArgument(const ByteCode::Argument& arArg, Variable& arVar) const;
            __declspec(noalias) bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arbState, bool& arbSelf, Variable*& arpVar) const;
            int FindArrayElementImpl(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arspArray, int aiStartIndex, bool abReverse, BSTThreadScrapFunction<bool(const Variable&)> afnMatch);
            bool SetVariable(const ByteCode::Argument& arArg, const Variable& arVar, bool abX = false,
                const BSTThreadScrapFunction<Variable*(Variable&)>& afnA = BSTThreadScrapFunction<Variable*(Variable&)>(),
                const BSTThreadScrapFunction<void(Variable&)>& afnB = BSTThreadScrapFunction<void(Variable&)>(),
                const BSTThreadScrapFunction<void(Variable&)>& afnC = BSTThreadScrapFunction<void(Variable&)>());
            void HandleArrayFindElement(BSBitReader& arArgStream, bool abReverseFind);

        public:
            Stack* pStack;                      // +0x10
            VirtualMachine& rkVM;               // +0x18
            ErrorLogger& rkErrorLogger;         // +0x20
            ResumeReason eResumeReason;         // +0x28
            StackFrame* pTopFrame;              // +0x30
            unsigned int uiFrameMemoryPage;     // +0x38
            unsigned char ubJumpBitCount;       // +0x3c
            unsigned char ubLocalVarBitCount;   // +0x3d
            unsigned char ubMemberVarBitCount;  // +0x3e
            unsigned int uiInstructionDataBitCount;   // +0x40
            const void* pInstructionDataStart;  // +0x48
        };
    }
}

using namespace BSScript;
using namespace BSScript::Internal;

struct BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_ctor_lambda_16114c1d_
{
    BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_ctor_lambda_16114c1d_(bool* apb, CodeTasklet* apThis, Variable* apVar) : pbsearchForNone(apb), pThis(apThis), pelementToFindVar(apVar) {}
    bool* pbsearchForNone;
    CodeTasklet* pThis;
    Variable* pelementToFindVar;
};

// src: PC_PDB_2019 0x142774cb0
void BSScript::Internal::CodeTasklet::HandleArrayFindElement(BSBitReader& arArgStream, bool abReverseFind)
{
    __declspec(align(4)) ByteCode::Argument destArg;
    __declspec(align(4)) ByteCode::Argument arrayArg;
    __declspec(align(4)) ByteCode::Argument elementToFindArg;
    __declspec(align(4)) ByteCode::Argument startIndexArg;

    bool bOK;
    if (ByteCode::Argument::ReadBitStream(arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount))
        bOK = true;
    else
        bOK = false;
    bOK = ByteCode::Argument::ReadBitStream(destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bOK;
    bOK = ByteCode::Argument::ReadBitStream(elementToFindArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bOK;
    bOK = ByteCode::Argument::ReadBitStream(startIndexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) && bOK;

    Variable elementToFindVar;
    Variable startIndexVar;
    if (bOK && ConvertArgument(elementToFindArg, elementToFindVar) && ConvertArgument(startIndexArg, startIndexVar))
    {
        if (TypeInfo(TypeInfo::INT) != startIndexVar.GetType())
        {
            ThisLambda klambda = { this };
            PostLambdaError(rkErrorLogger, BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_vftable, klambda);
        }
        else
        {
            bool bisState;
            bool bisSelf;
            Variable* parrayVar = 0;
            if (GetVarForArgument(arrayArg, bisState, bisSelf, parrayVar))
            {
                if (parrayVar && parrayVar->GetType().IsArray())
                {
                    bool bsearchForNone = TypeInfo(TypeInfo::NONE) == elementToFindVar.GetType();
                    TypeInfo desiredElementType = parrayVar->GetType();
                    desiredElementType.ClearArray();
                    if (!bsearchForNone && desiredElementType != elementToFindVar.GetType())
                    {
                        ThisLambda klambda = { this };
                        PostLambdaError(rkErrorLogger, BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_vftable, klambda);
                    }
                    else
                    {
                        int iIndex = FindArrayElementImpl(parrayVar->AsArrayReference(), startIndexVar.GetInt(), abReverseFind, BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_ctor_lambda_16114c1d_(&bsearchForNone, this, &elementToFindVar));
                        SetVariable(destArg, Variable(TypeInfo(TypeInfo::INT), iIndex));
                    }
                }
                else
                {
                    ThisLambda klambda = { this };
                    PostLambdaError(rkErrorLogger, BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_vftable, klambda);
                }
            }
        }
    }
}
