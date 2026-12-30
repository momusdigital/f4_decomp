#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include <memory>
#include <new>
#include <string.h>

extern void BSScript_ByteCode_Argument_GetIntLiteral(const void* apArg, int* apOut);
extern void BSScript_ErrorLogger_PostError_lambda_f2b91fcc(BSScript::ErrorLogger* apLogger, const void* apLambda, const char* asFilename, BSScript::ErrorLogger::Severity aeSeverity);

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_vftable[];

struct MemoryContextScope
{
    __forceinline MemoryContextScope(unsigned int auiContext)
        : uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    __forceinline ~MemoryContextScope()
    {
        etMemContextS = uiPrevious;
    }

    unsigned int uiPrevious;
};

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

    class StreamBuffer;
}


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
    __forceinline BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        __declspec(align(8)) T kTemp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kTemp);
        if (eResult == BSStorageDefs::NONE)
            arValue = kTemp;
        return eResult;
    }

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript
{
    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            uint8_t unk00[0x18];
        };

        class VirtualMachine
        {
        public:
            static __forceinline void PostCachedError(ErrorLogger& arLogger, const ICachedErrorMessage& arMessage, const char* asFilename, ErrorLogger::Severity aeSeverity)
            {
                arLogger.PostCachedError(arMessage, asFilename, aeSeverity);
            }
        };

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

        template <class TLambda>
        static __forceinline void PostLambdaError(ErrorLogger& arLogger, const void* const* apVtable, const TLambda& arLambda, const char* asFilename, ErrorLogger::Severity aeSeverity)
        {
            LambdaErrorMessage<TLambda> kMsg(apVtable, arLambda);
            VirtualMachine::PostCachedError(arLogger, kMsg, asFilename, aeSeverity);
        }

        static __forceinline void PostStringError(ErrorLogger& arLogger, const char* apMessage, const char* asFilename, ErrorLogger::Severity aeSeverity)
        {
            CachedErrorMessageImpl<const char*> kMsg(apMessage);
            VirtualMachine::PostCachedError(arLogger, kMsg, asFilename, aeSeverity);
        }
    }

    namespace ByteCode
    {
        enum Opcode
        {
            Noop = 0,
            OPCODE_MAX = 0x2f
        };

        struct OpcodeInfo
        {
            uint64_t unk00;
            uint64_t unk08;
            const char* sArgTypes;
            unsigned char ucMajorVersion;
            unsigned char ucMinorVersion;
            uint8_t pad1a[6];
        };

#pragma pack(push, 4)
        class Argument
        {
        public:
            enum Type
            {
                kType_None = 0,
                kType_Identifier = 1,
                kType_String = 2,
                kType_Int = 3,
                kType_Float = 4,
                kType_Bool = 5,
                kType_Unk6 = 6,
                kType_Unk7 = 7,
                kType_TypeName = 8
            };

            __forceinline Argument(const Argument& arOther)
            {
                eType = arOther.eType;
                memset(&uValue, 0, sizeof(uValue));
                switch (eType)
                {
                case kType_Identifier:
                case kType_String:
                case kType_TypeName:
                    ::new (&uValue.pStrData) BSFixedString(*reinterpret_cast<const BSFixedString*>(&arOther.uValue.pStrData));
                    break;
                case kType_None:
                case kType_Int:
                case kType_Bool:
                case kType_Unk6:
                case kType_Unk7:
                    uValue.iValue = arOther.uValue.iValue;
                    break;
                case kType_Float:
                    uValue.fValue = arOther.uValue.fValue;
                    break;
                }
            }

            __forceinline ~Argument()
            {
                if (eType == kType_Identifier || eType == kType_String || eType == kType_TypeName)
                    reinterpret_cast<BSFixedString*>(&uValue.pStrData)->~BSFixedString();
            }

            bool ReadFromStorage(const Internal::ReadableStringTable& aStringTable, const BSStorage& aInput);
            void Swap(Argument& arOther);
            void GetVarName(BSFixedString& arsName) const;
            __forceinline void GetIntLiteral(int& aiValue) const
            {
                BSScript_ByteCode_Argument_GetIntLiteral(this, &aiValue);
            }

            static Argument CreateTypeName(const BSFixedString& arsName);

            int eType;
            union
            {
                unsigned __int64 ui64;
                BSStringPool::Entry* pStrData;
                int iValue;
                float fValue;
            } uValue;
        };
#pragma pack(pop)

        class PackedInstructionStream
        {
        public:
            struct InstructionInfo
            {
                unsigned int uiOpcode;
                unsigned short usNumArgs;
                unsigned short usPad;
                unsigned int uiUnk08;
            };
        };
    }
}

extern BSScript::ByteCode::Argument BSScript_ByteCode_Argument_CreateStringLiteral(const BSFixedString& arsName);
extern BSScript::ByteCode::OpcodeInfo BSScript_ByteCode_kInstructionDefsC[];
extern BSScript::ByteCode::Argument BSScript_ByteCode_Argument_NoneArgument;

template <>
class BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        class InstructionStream
        {
        public:
            class ArgumentSeqElem;

            bool ReadFromStorage(const Internal::ReadableStringTable& aStringTable, const BSStorage& aInput, unsigned char ucByteCodeMajorVersion, unsigned char ucByteCodeMinorVersion, const char* asFilename, ErrorLogger& arErrorLogger);
            void AddArgument(const ByteCode::Argument& arArg);

            ScrapHeap* pScrapHeap;
            unsigned int uiNumInstructions;
            unsigned int uiNumArguments;
            unsigned int uiLocalVarBitCount;
            unsigned int uiMemberVarBitCount;
            MemoryManager::AutoScrapBuffer ScrapBuffer;
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;
            ArgumentSeqElem* pHead;
            ArgumentSeqElem* pCurrent;
            ArgumentSeqElem** ppTail;
        };

        class InstructionBuilder
        {
        public:
            __forceinline InstructionBuilder(InstructionStream* apStream, ByteCode::Opcode aeOpcode)
                : pStream(apStream)
                , eOpcode(aeOpcode)
                , uiNumArgs(0)
                , pInstruction(0)
                , bValid(true)
            {
                pInstruction = pStream->pCurrentInstruction++;
            }

            __forceinline ~InstructionBuilder()
            {
                if (!bValid)
                {
                    eOpcode = ByteCode::Noop;
                    RevertAllArguments();
                }
                ByteCode::PackedInstructionStream::InstructionInfo& rInst = *pInstruction;
                rInst.uiOpcode = eOpcode;
                pInstruction->usNumArgs = static_cast<unsigned short>(uiNumArgs);
            }

            __forceinline void AddArgument(const ByteCode::Argument& arArg)
            {
                pStream->AddArgument(arArg);
                ++uiNumArgs;
            }

            __forceinline void Invalidate()
            {
                bValid = false;
            }

        private:
            void RevertAllArguments();

            InstructionStream* pStream;
            ByteCode::Opcode eOpcode;
            unsigned int uiNumArgs;
            ByteCode::PackedInstructionStream::InstructionInfo* pInstruction;
            bool bValid;
            BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> ArgsA;
        };

        namespace
        {
            struct OpcodeLambda
            {
                __forceinline OpcodeLambda(const unsigned char& arOpcode) : rOpcode(arOpcode) {}
                const unsigned char& rOpcode;
            };

            struct ReadArgErrorLambda
            {
                __forceinline ReadArgErrorLambda(const unsigned int& arCurArg, const unsigned int& arCurInst, const ByteCode::OpcodeInfo& arInfo)
                    : rCurArg(arCurArg), rCurInst(arCurInst), rInfo(arInfo) {}
                const unsigned int& rCurArg;
                const unsigned int& rCurInst;
                const ByteCode::OpcodeInfo& rInfo;
            };

            struct ExpectedTypeLambda
            {
                __forceinline ExpectedTypeLambda(const unsigned int& arCurArg, const ByteCode::OpcodeInfo& arInfo, const char* apExpected)
                    : rCurArg(arCurArg), rInfo(arInfo), pExpected(apExpected) {}
                const unsigned int& rCurArg;
                const ByteCode::OpcodeInfo& rInfo;
                const char* pExpected;
            };

            struct VarArgsErrorLambda
            {
                __forceinline VarArgsErrorLambda(const unsigned int& arVarArgsLeft) : rVarArgsLeft(arVarArgsLeft) {}
                const unsigned int& rVarArgsLeft;
            };
        }

        // src: PC_PDB_2019 0x14278c050
        bool InstructionStream::ReadFromStorage(const Internal::ReadableStringTable& aStringTable, const BSStorage& aInput, unsigned char ucByteCodeMajorVersion, unsigned char ucByteCodeMinorVersion, const char* asFilename, ErrorLogger& arErrorLogger)
        {
            MemoryContextScope kMemContext(0x15);
            bool bSuccess = true;

            for (unsigned int uicurInst = 0; uicurInst < uiNumInstructions && bSuccess; ++uicurInst)
            {
                unsigned char ucopcode = 0;
                if (aInput.Read(ucopcode) != BSStorageDefs::NONE)
                {
                    Internal::PostStringError(arErrorLogger, "Error reading instruction opcode from store.", asFilename, ErrorLogger::ERR_FATAL);
                    bSuccess = false;
                }
                else if (ucopcode >= ByteCode::OPCODE_MAX)
                {
                    Internal::PostLambdaError(arErrorLogger, BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_vftable, OpcodeLambda(ucopcode), asFilename, ErrorLogger::ERR_ERROR);
                    bSuccess = false;
                    continue;
                }

                ByteCode::Opcode eOpcode = static_cast<ByteCode::Opcode>(ucopcode);
                const ByteCode::OpcodeInfo& rInfo = BSScript_ByteCode_kInstructionDefsC[ucopcode];
                if (ucByteCodeMajorVersion < rInfo.ucMajorVersion ||
                    (ucByteCodeMajorVersion == rInfo.ucMajorVersion && ucByteCodeMinorVersion < rInfo.ucMinorVersion))
                {
                    Internal::PostLambdaError(arErrorLogger, BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_vftable, OpcodeLambda(ucopcode), asFilename, ErrorLogger::ERR_ERROR);
                    bSuccess = false;
                }
                else if (bSuccess)
                {
                    unsigned int uicurArg = 0;
                    unsigned int uivarArgsLeft = 0;
                    size_t uiArgLen = strlen(rInfo.sArgTypes);
                    InstructionBuilder instruction(this, eOpcode);

                    while (bSuccess && uicurArg < uiArgLen)
                    {
                        __declspec(align(8)) ByteCode::Argument newArg(BSScript_ByteCode_Argument_NoneArgument);
                        if (!newArg.ReadFromStorage(aStringTable, aInput))
                        {
                            Internal::PostLambdaError(arErrorLogger, BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_vftable, ReadArgErrorLambda(uicurArg, uicurInst, rInfo), asFilename, ErrorLogger::ERR_ERROR);
                            instruction.Invalidate();
                            bSuccess = false;
                        }
                        if (bSuccess)
                        {
                            char stypeStr[1024] = "";
                            bool bTypeError = false;
                            bool bAddArg = true;

                            switch (rInfo.sArgTypes[uicurArg])
                            {
                            case 'S':
                                if (newArg.eType != ByteCode::Argument::kType_Identifier)
                                {
                                    strcpy_s(stypeStr, "an identifier");
                                    bTypeError = true;
                                }
                                break;
                            case 'I':
                                if (newArg.eType != ByteCode::Argument::kType_Identifier && newArg.eType != ByteCode::Argument::kType_Int)
                                {
                                    strcpy_s(stypeStr, "an integer literal or an identifier");
                                    bTypeError = true;
                                }
                                break;
                            case 'u':
                                {
                                    int ivalue = 0;
                                    newArg.GetIntLiteral(ivalue);
                                    if ((newArg.eType != ByteCode::Argument::kType_Identifier && newArg.eType != ByteCode::Argument::kType_Int) || ivalue < 0)
                                    {
                                        strcpy_s(stypeStr, "an unsigned integer literal or an identifier");
                                        bTypeError = true;
                                    }
                                }
                                break;
                            case 'F':
                                if (newArg.eType != ByteCode::Argument::kType_Identifier && newArg.eType != ByteCode::Argument::kType_Float)
                                {
                                    strcpy_s(stypeStr, "a float literal or an identifier");
                                    bTypeError = true;
                                }
                                break;
                            case 'Q':
                                if (newArg.eType != ByteCode::Argument::kType_Identifier && newArg.eType != ByteCode::Argument::kType_String)
                                {
                                    strcpy_s(stypeStr, "a string literal or an identifier");
                                    bTypeError = true;
                                }
                                break;
                            case 'L':
                                if (newArg.eType != ByteCode::Argument::kType_Int)
                                {
                                    strcpy_s(stypeStr, "a label");
                                    bTypeError = true;
                                }
                                break;
                            case 'N':
                                if (newArg.eType != ByteCode::Argument::kType_String)
                                {
                                    if (newArg.eType == ByteCode::Argument::kType_Identifier)
                                    {
                                        BSFixedString svarName;
                                        newArg.GetVarName(svarName);
                                        newArg.Swap(BSScript_ByteCode_Argument_CreateStringLiteral(svarName));
                                    }
                                    else
                                    {
                                        strcpy_s(stypeStr, "a type, property, or function name");
                                        bTypeError = true;
                                    }
                                }
                                break;
                            case 'T':
                                if (newArg.eType != ByteCode::Argument::kType_TypeName)
                                {
                                    if (newArg.eType == ByteCode::Argument::kType_Identifier)
                                    {
                                        BSFixedString svarName;
                                        newArg.GetVarName(svarName);
                                        newArg.Swap(ByteCode::Argument::CreateTypeName(svarName));
                                    }
                                    else
                                    {
                                        strcpy_s(stypeStr, "a type name");
                                        bTypeError = true;
                                    }
                                }
                                break;
                            case '*':
                                if (uivarArgsLeft == 0)
                                {
                                    int ivalue = 0;
                                    newArg.GetIntLiteral(ivalue);
                                    if (newArg.eType == ByteCode::Argument::kType_Int && ivalue >= 0)
                                    {
                                        uivarArgsLeft = static_cast<unsigned int>(ivalue);
                                        if (uivarArgsLeft >= 0x200)
                                        {
                                            BSScript_ErrorLogger_PostError_lambda_f2b91fcc(&arErrorLogger, &VarArgsErrorLambda(uivarArgsLeft), asFilename, ErrorLogger::ERR_ERROR);
                                            instruction.Invalidate();
                                            bSuccess = false;
                                        }
                                        bAddArg = false;
                                    }
                                    else
                                    {
                                        strcpy_s(stypeStr, "an unsigned int count for variable length arguments");
                                        bTypeError = true;
                                    }
                                }
                                else
                                {
                                    --uivarArgsLeft;
                                }
                                break;
                            }

                            if (bTypeError)
                            {
                                Internal::PostLambdaError(arErrorLogger, BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_vftable, ExpectedTypeLambda(uicurArg, rInfo, stypeStr), asFilename, ErrorLogger::ERR_ERROR);
                                instruction.Invalidate();
                                bSuccess = false;
                            }
                            else if (bAddArg)
                            {
                                instruction.AddArgument(newArg);
                            }
                        }

                        if (uivarArgsLeft == 0)
                            ++uicurArg;
                    }
                }
            }

            return bSuccess;
        }
    }
}
