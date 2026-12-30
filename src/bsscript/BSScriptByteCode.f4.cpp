// Functions of bsscript/BSScriptByteCode in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>

// @f4 0x142789120  bsscript/BSScriptByteCode.cpp:314
namespace ns_BSScript_ByteCode_Argument_ReadBitStream {
typedef unsigned __int64 BitWord;
class BSBitReader {
public:
  const BitWord *words;
  size_t bitOffset;
  BitWord Read(unsigned width) {
    const size_t end = bitOffset + width;
    BitWord value = words[0] >> bitOffset;
    if (end > 64)
      value += words[1] << (64 - bitOffset);
    bitOffset = end & 63;
    words += end >> 6;
    return value & ((BitWord(1) << width) - 1);
  }
  BitWord BSBitReader_Read(size_t width);
  unsigned BSBitReader_Read32();
};
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &BSFixedString_operator_assign(const BSFixedString &);
};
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
  char cValBuffer[8];
  static bool IsString(Type type) {
    return type == Identifier || type == String || type == Property;
  }
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
};
} // namespace ByteCode
} // namespace BSScript
// src: PC_PDB_2019 0x142789120
bool BSScript::ByteCode::Argument::ReadBitStream(Argument &arOutArgument,
                                                 BSBitReader &arSource,
                                                 unsigned auiLocalVarBits,
                                                 unsigned auiMemberVarBits) {
  bool success = true;
  Type type = static_cast<Type>(arSource.Read(4));
  Type previous = arOutArgument.kType;
  arOutArgument.kType = type;

  if (IsString(type)) {
    BitWord uitempFixedStringStorage = arSource.Read(62) << 2;
    const BSFixedString &value =
        reinterpret_cast<const BSFixedString &>(uitempFixedStringStorage);
    if (IsString(previous))
      reinterpret_cast<BSFixedString *>(arOutArgument.cValBuffer)
          ->BSFixedString_operator_assign(value);
    else
      ::new (arOutArgument.cValBuffer) BSFixedString(value);
  } else {
    if (IsString(previous))
      reinterpret_cast<BSFixedString *>(arOutArgument.cValBuffer)
          ->~BSFixedString();
    unsigned &value = *reinterpret_cast<unsigned *>(arOutArgument.cValBuffer);
    switch (type) {
    case None:
      break;
    case Integer: {
      unsigned magnitude = static_cast<unsigned>(arSource.BSBitReader_Read(6));
      if (!(magnitude & 32)) {
        magnitude += static_cast<unsigned>(arSource.BSBitReader_Read(9) << 5);
        if (!(magnitude & 8192))
          magnitude += static_cast<unsigned>(arSource.BSBitReader_Read(19) << 13);
        else
          magnitude &= 8191;
      } else
        magnitude &= 31;
      int result;
      if (magnitude & 1)
        result = -1 - ((unsigned)magnitude >> 1);
      else
        result = (unsigned)magnitude >> 1;
      value = result;
      break;
    }
    case Float:
      value = arSource.BSBitReader_Read32();
      break;
    case Boolean:
      value = static_cast<unsigned>(arSource.BSBitReader_Read(1));
      break;
    case Local:
      value = static_cast<unsigned>(arSource.BSBitReader_Read(auiLocalVarBits));
      break;
    case Member:
      value = static_cast<unsigned>(arSource.BSBitReader_Read(auiMemberVarBits));
      break;
    default:
      success = false;
    }
  }
  return success;
}
}   // namespace ns_BSScript_ByteCode_Argument_ReadBitStream

// @f4 0x142789b40  bsscript/BSScriptByteCode.cpp:779
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSScript_ByteCode_Argument_ReadFromStorage {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142789b40

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(unsigned __int64 auiSize, void* apBuffer) const;   // +0x20

    template <class T>
    __forceinline int ReadVal(T& arOut) const
    {
        T tmp;
        int iErr = Read(sizeof(T), &tmp);
        if (iErr == 0)
            arOut = tmp;
        return iErr;
    }
};

namespace BSScript
{
    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& akInput, BSFixedString& arString) const;

            void* spScrapPages;
            void* spEntries;
            int IndexSize;
        };
    }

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
                kStackSelf = 8,
                kTypeCount = 9
            };

            Argument()
            {
                kType = kNone; memset(cValBuffer, 0, sizeof(cValBuffer));
            }
            ~Argument()
            {
                if (kType == kIdentifier || kType == kString || kType == kStackSelf)
                    reinterpret_cast<BSFixedString*>(cValBuffer)->~BSFixedString();
            }

            Argument& operator=(const Argument& arOther);
            __forceinline Argument& operator=(Argument&& arOther)
            {
                Swap(arOther);
                return *this;
            }
            __forceinline void Swap(Argument& arOther)
            {
                if (&arOther != this)
                {
                    Type eTmp = arOther.kType;
                    arOther.kType = kType;
                    kType = eTmp;
                    char cTmp[8];
                    memcpy_s(cTmp, sizeof(cTmp), arOther.cValBuffer, sizeof(cTmp));
                    memcpy_s(arOther.cValBuffer, sizeof(cTmp), cValBuffer, sizeof(cTmp));
                    memcpy_s(cValBuffer, sizeof(cTmp), cTmp, sizeof(cTmp));
                }
            }

            static Argument CreateStr(Type aeType, const BSFixedString& arString)
            {
                Argument kArg;
                *reinterpret_cast<unsigned int*>(kArg.cValBuffer) = 0;
                kArg.kType = aeType;
                *reinterpret_cast<BSFixedString*>(kArg.cValBuffer) = arString;
                return kArg;
            }
            static Argument CreateIntLiteral(int aiVal)
            {
                Argument kArg;
                kArg.kType = kInt;
                *reinterpret_cast<int*>(kArg.cValBuffer) = aiVal;
                return kArg;
            }
            static Argument CreateFloatLiteral(float afVal)
            {
                Argument kArg;
                kArg.kType = kFloat;
                *reinterpret_cast<float*>(kArg.cValBuffer) = afVal;
                return kArg;
            }
            static Argument CreateBoolLiteral(bool abVal)
            {
                Argument kArg;
                kArg.kType = kBool;
                *reinterpret_cast<unsigned int*>(kArg.cValBuffer) = abVal ? 1 : 0;
                return kArg;
            }

            bool ReadFromStorage(const Internal::ReadableStringTable& akStringTable, const BSStorage& akInput);

            Type kType;            // +0x00
            char cValBuffer[8];    // +0x04
        };
    }
}

extern BSScript::ByteCode::Argument BSScript_ByteCode_Argument_NoneArgument;

bool BSScript::ByteCode::Argument::ReadFromStorage(const Internal::ReadableStringTable& akStringTable, const BSStorage& akInput)
{
    *this = BSScript_ByteCode_Argument_NoneArgument;
    bool bResult;
    unsigned char ucType;
    if (akInput.ReadVal(ucType) == 0 && ucType < kTypeCount)
    {
        bResult = true;
        switch (ucType)
        {
        case kNone:
            break;
        case kIdentifier:
            {
                BSFixedString svarName;
                bResult = akStringTable.ReadString(akInput, svarName);
                *this = CreateStr(kIdentifier, svarName);
            }
            break;
        case kString:
            {
                BSFixedString sstringVal;
                bResult = akStringTable.ReadString(akInput, sstringVal);
                *this = CreateStr(kString, sstringVal);
            }
            break;
        case kStackSelf:
            {
                BSFixedString svarName;
                bResult = akStringTable.ReadString(akInput, svarName);
                *this = CreateStr(kStackSelf, svarName);
            }
            break;
        case kInt:
            {
                int iVal = 0;
                bResult = akInput.ReadVal(iVal) == 0;
                *this = CreateIntLiteral(iVal);
            }
            break;
        case kFloat:
            {
                float fVal = 0.0f;
                bResult = akInput.ReadVal(fVal) == 0;
                *this = CreateFloatLiteral(fVal);
            }
            break;
        case kBool:
            {
                bool bVal = false;
                bResult = akInput.ReadVal(bVal) == 0;
                *this = CreateBoolLiteral(bVal);
            }
            break;
        default:
            bResult = false;
            break;
        }
    }
    else
        bResult = false;
    return bResult;
}
}   // namespace ns_BSScript_ByteCode_Argument_ReadFromStorage
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14278a270  bsscript/BSScriptByteCode.cpp:1111
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSScript_ByteCode_PackedInstructionStream_ForEachInstruction {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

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

// src: PDB 1.10.155 (class BSBitReader and its members, the constructor and Read)
class BSBitReader
{
public:
    BSBitReader(const void* apStreamStart, unsigned __int64 aiStartBitOffset)
        : pPtr(const_cast<unsigned __int64*>(static_cast<const unsigned __int64*>(apStreamStart)) + (aiStartBitOffset >> 6)),
          uiBitOffset(aiStartBitOffset & 63)
    {
    }

    unsigned __int64 Read(unsigned __int64 auiBitCount)
    {
        unsigned __int64 uiValue = *pPtr >> uiBitOffset;
        unsigned __int64 uiTotalBitCount = uiBitOffset + auiBitCount;
        if (uiTotalBitCount > 64)
            uiValue += *(pPtr + 1) << (64 - uiBitOffset);
        uiBitOffset = uiTotalBitCount & 63;
        pPtr += uiTotalBitCount >> 6;
        return uiValue & ((1ui64 << auiBitCount) - 1);
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return static_cast<unsigned int>(uiBitOffset + (reinterpret_cast<const char*>(pPtr) - static_cast<const char*>(apStart)) * 8);
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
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

        // src: PDB 1.10.155 (class Argument, its Type enumeration, constructors, destructor, assignment and ReadBitStream)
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

            Argument()
            {
                memset(this, 0, 8);
                memset(cValBuffer, 0, sizeof(cValBuffer));
            }

            explicit Argument(int aiValue) : kType(IntLit)
            {
                memset(cValBuffer, 0, sizeof(cValBuffer));
                *reinterpret_cast<int*>(cValBuffer) = aiValue;
            }

            ~Argument()
            {
                if (kType == Var || kType == StringLit || kType == TypeName)
                    reinterpret_cast<BSFixedString*>(cValBuffer)->~BSFixedString();
            }

            Argument& operator=(Argument&& aOther)
            {
                Type kTemp = aOther.kType;
                aOther.kType = kType;
                kType = kTemp;
                char cTemp[8];
                memcpy_s(cTemp, sizeof(cTemp), aOther.cValBuffer, sizeof(aOther.cValBuffer));
                memcpy_s(aOther.cValBuffer, sizeof(aOther.cValBuffer), cValBuffer, sizeof(cValBuffer));
                memcpy_s(cValBuffer, sizeof(cValBuffer), cTemp, sizeof(cTemp));
                return *this;
            }

            // Q14: noalias keeps ReadBitStream from invalidating caller's enregistered locals
            __declspec(noalias) static bool ReadBitStream(Argument& arArgument, BSBitReader& arReader, unsigned int auiLocalVarBitCount,
                                      unsigned int auiMemberVarBitCount);   // src: PC_PDB_2019 0x142789120

            Type kType;              // 00
            char cValBuffer[8];      // 04
        };

        // src: PC_PDB_2019 (class PackedInstructionStream, its nested class InstructionFunctor and ForEachInstruction)
        class PackedInstructionStream
        {
        public:
            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor() {}
                virtual BSContainer::ForEachResult operator()(Opcode aeOpcode, unsigned int auiBitOffset,
                                                              unsigned int auiNumArguments) = 0;
                virtual BSContainer::ForEachResult operator()(const Argument& arArgument) = 0;
            };

            void ForEachInstruction(InstructionFunctor& apFunctor) const;

            unsigned int uiNumInstructionBits;      // 00
            unsigned short usJumpTargetBitCount;    // 04
            unsigned char ubLocalVariableBitCount;  // 06
            unsigned char ubMemberVariableBitCount; // 07
            void* pkInstructions;                   // 08
        };
    }
}

// src: PC_PDB_2019 0x14278a270
void BSScript::ByteCode::PackedInstructionStream::ForEachInstruction(InstructionFunctor& apFunctor) const
{
    const void* pStart = pkInstructions;
    BSBitReader stream(pStart, 0);
    bool bOK = true;
    bool bContinue = true;
    for (unsigned int uiBitOffset = 0; bOK && bContinue && uiBitOffset < uiNumInstructionBits; uiBitOffset = stream.GetBitOffset(pStart))
    {
        Opcode eOpcode = static_cast<Opcode>(stream.Read(OPCODE_BITS));
        unsigned int uiExtra = 0;
        unsigned int uiJumpArg = 0xFFFFFFFF;
        unsigned int uiNumArgs;
        switch (eOpcode)
        {
        case Noop:
            uiNumArgs = 0;
            break;
        case ArrayFindStruct:
        case ArrayRFindStruct:
            uiNumArgs = 5;
            break;
        case ArrayFindElement:
        case ArrayRFindElement:
            uiNumArgs = 4;
            break;
        case IAdd: case FAdd: case ISubtract: case FSubtract: case IMultiply: case FMultiply: case IDivide:
        case FDivide: case IMod: case CompareEQ: case CompareLT: case CompareLTE: case CompareGT: case CompareGTE:
        case StrCat: case PropGet: case PropSet: case ArrayGetElement: case ArraySetElement: case Is: case StructGet:
        case StructSet: case ArrayAddElements: case ArrayInsertElement: case ArrayRemoveElements:
            uiNumArgs = 3;
            break;
        case Not: case INegate: case FNegate: case Assign: case Cast: case ArrayCreate: case ArrayLength:
            uiNumArgs = 2;
            break;
        case Jump:
            uiJumpArg = 0;
            uiNumArgs = 1;
            break;
        case JumpT:
        case JumpF:
            uiNumArgs = 2;
            uiJumpArg = 1;
            break;
        case CallMethod:
        case CallStatic:
            uiExtra = 1;
        case CallParent:
        {
            unsigned int uiBase = static_cast<unsigned int>(stream.Read(9)) + 2;
            const unsigned int& rBase = uiBase; // Q14: keeps (Read(9) + 2) folded before adding uiExtra
            uiNumArgs = rBase + uiExtra;
            break;
        }
        case Return: case StructCreate: case ArrayRemoveLastElement: case ArrayClearElements:
            uiNumArgs = 1;
            break;
        default:
            bOK = false;
            break;
        }

        if (bOK)
        {
            bContinue = (apFunctor(eOpcode, uiBitOffset, uiNumArgs) == BSContainer::Continue);
            if (bContinue)
            {
                __declspec(align(4)) Argument karg; // Q14: preserves 4-byte stack packing with stream
                bool bArgContinue = true;
                for (unsigned int i = 0; i < uiNumArgs && bOK; ++i)
                {
                    if (i == uiJumpArg)
                        karg = Argument(static_cast<int>(stream.Read(usJumpTargetBitCount)));
                    else
                        bOK = Argument::ReadBitStream(karg, stream, ubLocalVariableBitCount, ubMemberVariableBitCount);
                    if (bOK)
                        bArgContinue = bArgContinue && apFunctor(karg) == BSContainer::Continue;
                }
            }
        }
    }
}
}   // namespace ns_BSScript_ByteCode_PackedInstructionStream_ForEachInstruction
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
