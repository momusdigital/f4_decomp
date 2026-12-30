// Functions of bsscript/BSScriptInternalCodeTasklet in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <functional>
#include <type_traits>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <math.h>
#include <stdint.h>
#include <utility>
#include "shared/BSBitReader.h"

// @f4 0x14276e380  bsscript/BSScriptInternalCodeTasklet.cpp:403
namespace ns_BSScript_Internal_CodeTasklet_GetFunctionCallInfo {
class BSFixedString;
void BSFixedString_ctor(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { BSFixedString_ctor(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

typedef unsigned __int64 BitWord;
class BSBitReader {
public:
  const BitWord *words;
  size_t bitOffset;
  BSBitReader(const void *start, size_t offset)
      : words(static_cast<const BitWord *>(start) + (offset >> 6)),
        bitOffset(offset & 63) {}
  BitWord Read(unsigned width) {
    const size_t end = bitOffset + width;
    BitWord value = words[0] >> bitOffset;
    if (end > 64)
      value += words[1] << (64 - bitOffset);
    bitOffset = end & 63;
    words += end >> 6;
    return value & ((BitWord(1) << width) - 1);
  }
};

namespace BSScript {
class Variable;
class Stack;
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
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  static void SkipBitStream(BSBitReader &, unsigned, unsigned);
  void GetStringLiteral(BSFixedString &) const;
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode

class Object {
public:
  virtual ~Object();
  virtual void Slot1();
  virtual const BSFixedString &GetTypeName() const;
  long refCount;
};
class ObjectTypeInfo;
template <class T> class SmartPtr {
public:
  T *ptr;
  SmartPtr(const SmartPtr &other) : ptr(0) {
    if (other.ptr) {
      ptr = other.ptr;
      _InterlockedIncrement(&ptr->refCount);
    }
  }
  ~SmartPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
};
template <> class SmartPtr<ObjectTypeInfo> {
public:
  ObjectTypeInfo *ptr;
};

class Variable {
public:
  size_t type;
  size_t value;
  Variable &operator=(const Variable &other);
};
class IVirtualMachine {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual bool GetObjectTypeInfo(const BSFixedString &,
                                 SmartPtr<ObjectTypeInfo> &);
};
class StackFrame {
public:
  char pad0[0x10];
  SmartPtr<Object> spSelf;
  void *pad1;
  unsigned uiInstructionPointer;
  Variable kSelf;
};
struct ScrapArray {
  void *allocator;
  Variable *data;
  unsigned capacity;
  unsigned size;
};
} // namespace BSScript
extern void BSScript_Variable_Assign(BSScript::Variable *, const BSScript::Variable *);
inline BSScript::Variable &
BSScript::Variable::operator=(const Variable &other) {
  BSScript_Variable_Assign(this, &other);
  return *this;
}
extern bool BSScript_Variable_IsNone(const BSScript::Variable *);
extern const BSScript::SmartPtr<BSScript::Object> &
BSScript_Variable_AsObjectReference(const BSScript::Variable *);
extern const BSScript::Variable &BSScript_Variable_QNoneValue();
extern bool BSScript_TypeTraits_TypeMatches(const BSScript::Variable *,
                          BSScript::IVirtualMachine &);
extern void BSScript_Object_QObjectType(BSScript::Object *,
                          BSScript::SmartPtr<BSScript::ObjectTypeInfo> &);
extern void BSScript_ObjectTypeInfo_QParent(BSScript::ObjectTypeInfo *,
                          BSScript::SmartPtr<BSScript::ObjectTypeInfo> &);
extern bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(BSScript::ScrapArray *, unsigned);
extern __declspec(thread) unsigned etMemContextS;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext() : previous(etMemContextS) { etMemContextS = 0x15; }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};

namespace BSScript {
namespace Internal {
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  IVirtualMachine &rkVM;
  void *rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  unsigned uiInstructionDataBitCount;
  const void *pInstructionDataStart;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;

public:
  bool GetFunctionCallInfo(unsigned &areCallType,
                           SmartPtr<ObjectTypeInfo> &arkObjectType,
                           BSFixedString &arsName, Variable &arkSelf,
                           ScrapArray &arkArguments) const;
};

// src: PC_PDB_2019 0x14276e380
bool CodeTasklet::GetFunctionCallInfo(unsigned &areCallType,
                                      SmartPtr<ObjectTypeInfo> &arkObjectType,
                                      BSFixedString &arsName,
                                      Variable &arkSelf,
                                      ScrapArray &arkArguments) const {
  bool bresult = false;
  if (pTopFrame->uiInstructionPointer < uiInstructionDataBitCount) {
    BSBitReader callInstruction(pInstructionDataStart,
                                pTopFrame->uiInstructionPointer);
    unsigned opcode = static_cast<unsigned>(callInstruction.Read(6));
    unsigned numArgs = 0;
    ByteCode::Argument funcNameArg;
    bool skipDest = true;
    switch (opcode) {
    case 0x17: {
      numArgs = static_cast<unsigned>(callInstruction.Read(9));
      areCallType = 0;
      if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        ByteCode::Argument selfArg;
        if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction,
                                              ubLocalVarBitCount,
                                              ubMemberVarBitCount)) {
          bresult = true;
          if (ConvertArgument(selfArg, arkSelf) &&
              BSScript_TypeTraits_TypeMatches(&arkSelf, rkVM) && !BSScript_Variable_IsNone(&arkSelf))
            BSScript_Object_QObjectType(BSScript_Variable_AsObjectReference(&arkSelf).ptr, arkObjectType);
        }
      }
      break;
    }
    case 0x18: {
      numArgs = static_cast<unsigned>(callInstruction.Read(9));
      areCallType = 0;
      bresult = ByteCode::Argument::ReadBitStream(
          funcNameArg, callInstruction, ubLocalVarBitCount,
          ubMemberVarBitCount);
      arkSelf = pTopFrame->kSelf;
      SmartPtr<Object> spSelf = pTopFrame->spSelf;
      if (bresult &&
          rkVM.GetObjectTypeInfo(spSelf.ptr->GetTypeName(), arkObjectType) &&
          arkObjectType.ptr) {
        bresult = true;
        BSScript_ObjectTypeInfo_QParent(arkObjectType.ptr, arkObjectType);
      } else
        bresult = false;
      break;
    }
    case 0x19: {
      numArgs = static_cast<unsigned>(callInstruction.Read(9));
      areCallType = 1;
      arkSelf = BSScript_Variable_QNoneValue();
      ByteCode::Argument sobjectNameArg;
      if (ByteCode::Argument::ReadBitStream(sobjectNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        BSFixedString sobjectName;
        sobjectNameArg.GetStringLiteral(sobjectName);
        if (rkVM.GetObjectTypeInfo(sobjectName, arkObjectType))
          bresult = ByteCode::Argument::ReadBitStream(
              funcNameArg, callInstruction, ubLocalVarBitCount,
              ubMemberVarBitCount);
      }
      break;
    }
    case 0x1c: {
      areCallType = 2;
      if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        ByteCode::Argument selfArg;
        if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction,
                                              ubLocalVarBitCount,
                                              ubMemberVarBitCount)) {
          bresult = true;
          if (ConvertArgument(selfArg, arkSelf) &&
              BSScript_TypeTraits_TypeMatches(&arkSelf, rkVM) && !BSScript_Variable_IsNone(&arkSelf))
            BSScript_Object_QObjectType(BSScript_Variable_AsObjectReference(&arkSelf).ptr, arkObjectType);
        }
      }
      break;
    }
    case 0x1d: {
      areCallType = 3;
      numArgs = 1;
      skipDest = false;
      if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        ByteCode::Argument selfArg;
        if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction,
                                              ubLocalVarBitCount,
                                              ubMemberVarBitCount)) {
          bresult = true;
          if (ConvertArgument(selfArg, arkSelf) &&
              BSScript_TypeTraits_TypeMatches(&arkSelf, rkVM) && !BSScript_Variable_IsNone(&arkSelf))
            BSScript_Object_QObjectType(BSScript_Variable_AsObjectReference(&arkSelf).ptr, arkObjectType);
        }
      }
      break;
    }
    default:
      bresult = false;
      break;
    }
    if (bresult) {
      if (skipDest)
        ByteCode::Argument::SkipBitStream(callInstruction, ubLocalVarBitCount,
                                          ubMemberVarBitCount);
      ScopedMemoryContext context;
      funcNameArg.GetStringLiteral(arsName);
      BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arkArguments, numArgs);
      for (unsigned i = 0; bresult && i < numArgs; ++i) {
        ByteCode::Argument funcArg;
        bresult = ByteCode::Argument::ReadBitStream(
                      funcArg, callInstruction, ubLocalVarBitCount,
                      ubMemberVarBitCount) &&
                  ConvertArgument(funcArg, arkArguments.data[i]);
      }
    }
  }
  return bresult;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_GetFunctionCallInfo

// @f4 0x14276f080  bsscript/BSScriptInternalCodeTasklet.cpp:613
namespace ns_BSScript_Internal_CodeTasklet_CompleteFunctionCall {
// src: PC_PDB_2019 0x14276f080

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader {
public:
    uint64_t* curWord;
    uint64_t bitPos;
    uint64_t Read(uint64_t count);

    uint64_t ReadBits(uint64_t count) {
        uint64_t pos = bitPos;
        uint64_t nextBit = pos + count;
        uint64_t* word = curWord;
        uint64_t val = (*word) >> pos;
        if (nextBit > 64) {
            val += word[1] << (64 - pos);
        }
        bitPos = nextBit & 0x3f;
        curWord = word + (nextBit >> 6);
        return val & ((1ULL << count) - 1);
    }

    BSBitReader(uint64_t* base, uint64_t bitOffset) : curWord(base + (bitOffset >> 6)), bitPos(bitOffset & 0x3f) {}
};

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Variable;
class Stack {
public:
    uint8_t unk00[0x70];
    uint8_t returnValRaw[0x10];
};
class IVirtualMachine;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);
class TypeInfo;
bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& outType);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const Variable& rhs) : varType(TypeInfo::kNone) {
        value.u = 0;
        Assign(rhs);
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
    void Assign(const Variable& rhs);
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetBool(bool v) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.u = v ? 1 : 0;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    void GetTypeName(BSFixedString& out) const;
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
    static void SkipBitStream(BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    IVirtualMachine* vm;
    ErrorLogger* errorLogger;
    uint8_t unk28[0x14];
    uint8_t jumpBits;
    uint8_t majorVer;
    uint8_t minorVer;
    uint8_t unk3f[0x01];
    uint32_t numInstructionBits;
    uint8_t unk44[0x04];
    uint64_t* instructionData;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool IsTrue(const Variable& var) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void CompleteFunctionCall(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::CompleteFunctionCall(BSBitReader& arCallInstruction)
{
    uint32_t bitOffset = static_cast<uint32_t>(
        (reinterpret_cast<uint8_t*>(arCallInstruction.curWord) - reinterpret_cast<uint8_t*>(instructionData)) * 8 + arCallInstruction.bitPos);
    if (bitOffset >= numInstructionBits) {
        char serrorText[1024];
        FormatError(stack, "Instruction pointer went beyond the end of the function after returning from a function call.", ErrorLogger::kError, serrorText, sizeof(serrorText));
        errorLogger->PostError(serrorText, ErrorLogger::kError);
        return;
    }

    int32_t op = static_cast<int32_t>(arCallInstruction.ReadBits(6));
    ByteCode::Argument returnArg;
    uint64_t skipArgs = 0;

    bool hasRet = true;
    switch (op) {
    case 0x17:
    case 0x18:
    case 0x19:
        skipArgs = arCallInstruction.Read(9);
        ByteCode::Argument::SkipBitStream(arCallInstruction, majorVer, minorVer);
        if (op == 0x17 || op == 0x19) {
            ByteCode::Argument::SkipBitStream(arCallInstruction, majorVer, minorVer);
        }
        ByteCode::Argument::ReadBitStream(returnArg, arCallInstruction, majorVer, minorVer);
        break;
    case 0x1c:
    case 0x1d:
        ByteCode::Argument::SkipBitStream(arCallInstruction, majorVer, minorVer);
        ByteCode::Argument::SkipBitStream(arCallInstruction, majorVer, minorVer);
        if (op == 0x1c) {
            ByteCode::Argument::ReadBitStream(returnArg, arCallInstruction, majorVer, minorVer);
        } else {
            hasRet = false;
            skipArgs = 1;
        }
        break;
    default: {
        char serrorText[1024];
        FormatError(stack, "Instruction pointer is invalid after returning from a function call.", ErrorLogger::kError, serrorText, sizeof(serrorText));
        errorLogger->PostError(serrorText, ErrorLogger::kError);
        break;
    }
    }

    if (hasRet) {
        SetVariable(returnArg, Variable(*reinterpret_cast<const Variable*>(stack->returnValRaw)));
    }

    for (uint32_t i = 0; i < skipArgs; ++i) {
        ByteCode::Argument::SkipBitStream(arCallInstruction, majorVer, minorVer);
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_CompleteFunctionCall

// @f4 0x14276f3d0  bsscript/BSScriptInternalCodeTasklet.cpp:687
namespace ns_BSScript_Internal_CodeTasklet_HandleIAdd {
// src: PC_PDB_2019 0x14276f3d0

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleIAdd(BSBitReader& reader);
};

static __forceinline Variable MakeIntVar(int32_t v) {
    Variable res((TypeInfo(TypeInfo::kInt)));
    res.SetInt(v);
    return res;
}

void CodeTasklet::HandleIAdd(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, majorVer, minorVer) && ok;

    Variable ksource1;
    Variable ksource2;

    if (ok && ConvertArgument(srcArg1, ksource1) && ConvertArgument(srcArg2, ksource2)) {
        if (TypeInfo(TypeInfo::kInt) == ksource1.varType && TypeInfo(TypeInfo::kInt) == ksource2.varType) {
            int32_t a = ksource1.GetInt();
            int32_t b = ksource2.GetInt();
            SetVariable(destArg, MakeIntVar(a + b));
        } else {
            char serrorText[1024];
            FormatError(stack, "Cannot do integer addition on non-integers", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIAdd

// @f4 0x14276f710  bsscript/BSScriptInternalCodeTasklet.cpp:721
namespace ns_BSScript_Internal_CodeTasklet_HandleFAdd {
// src: PC_PDB_2019 0x14276f710

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFAdd(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFAdd(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, majorVer, minorVer) && ok;

    Variable ksource1;
    Variable ksource2;

    if (ok && ConvertArgument(srcArg1, ksource1) && ConvertArgument(srcArg2, ksource2)) {
        if (TypeInfo(TypeInfo::kFloat) == ksource1.varType && TypeInfo(TypeInfo::kFloat) == ksource2.varType) {
            float a = ksource1.GetFloat();
            float b = ksource2.GetFloat();
            SetVariable(destArg, MakeFloatVar(a + b));
        } else {
            char serrorText[1024];
            FormatError(stack, "Cannot do float addition on non-floats", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleFAdd

// @f4 0x14276fa90  bsscript/BSScriptInternalCodeTasklet.cpp:755
namespace ns_BSScript_Internal_CodeTasklet_HandleISubtract {
// src: modding community
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString() throw();

private:
    const char* entry;
};

void BSFixedString_ctor(BSFixedString* string) throw();

inline BSFixedString::BSFixedString()
{
    BSFixedString_ctor(this);
}

namespace BSScript {
namespace ByteCode {

// src: reasoned name for a decoded instruction operand
#pragma pack(push, 4)
struct Operand {
    enum Kind {
        None,
        Identifier,
        String,
        Integer,
        Float,
        Boolean,
        StringArray = 8
    };

    void Reset()
    {
        header = 0;
        memset(&data, 0, sizeof(data));
    }
    void DestroyValue()
    {
        if (kind == Identifier || kind == String || kind == StringArray)
            reinterpret_cast<BSFixedString*>(&data)->~BSFixedString();
    }

    union Data {
        uint64_t bits;
        int32_t integer;
        float real;
        bool boolean;
    };

    union {
        uint64_t header;
        struct {
            Kind kind;
            Data data;
        };
    };
};
#pragma pack(pop)


// src: reasoned name for the operands of a binary instruction
struct BinaryOperands {
    Operand left;
    Operand destination;
    Operand right;

    BinaryOperands()
    {
        destination.Reset();
        left.Reset();
        right.Reset();
    }

    ~BinaryOperands()
    {
        right.DestroyValue();
        left.DestroyValue();
        destination.DestroyValue();
    }
};

class PackedInstructionStream; // src: RTTI

} // namespace ByteCode

// src: modding community
union TypeInfo {
    enum RawType { None, Object, String, Integer };

    TypeInfo(RawType type) : bits(0) { rawType = type; }

    uint64_t bits;
    RawType rawType;
};

struct Variable;
TypeInfo::RawType BSScript_TypeInfo_GetRawType(const Variable* value) throw();
void BSScript_Variable_Cleanup(Variable* value) throw();

// src: modding community
struct Variable {
    Variable() : type(TypeInfo::None), data(0) {}
    explicit Variable(TypeInfo valueType) : type(valueType), data(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }

    int GetInt() const // src: reasoned name
    {
        return BSScript_TypeInfo_GetRawType(this) == TypeInfo::Integer ? static_cast<int>(data) : 0;
    }

    void SetInt(int value) // src: reasoned name
    {
        if (BSScript_TypeInfo_GetRawType(this) == TypeInfo::Integer)
            data = static_cast<uint32_t>(value);
    }

    TypeInfo type;
    uint64_t data;
};

namespace Internal {

struct CachedErrorMessage;
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message) throw();
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;

// src: reasoned name for the base of a cached diagnostic
struct CachedErrorMessage {
    explicit CachedErrorMessage(const void* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        dispatch = table;
    }

    ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* dispatch;
};

// src: RTTI
template <class Source>
struct CachedErrorMessageImpl : CachedErrorMessage {
    explicit CachedErrorMessageImpl(Source source)
        : CachedErrorMessage(&BSScript_Internal_CachedErrorMessageImpl_char_vftable_2), text(source)
    {
    }

    Source text;
    BSFixedString cachedText;
};

class VirtualMachine; // src: RTTI
class ErrorLogger; // src: reasoned name for the error reporting interface
class CodeTasklet;

enum Severity { Error = 2 }; // src: reasoned name

void BSScript_FormatError_Stack(VirtualMachine* vm, const char* message, int operandCount,
    char* buffer, unsigned int bufferSize) throw();
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger* logger, CachedErrorMessage* message, Severity severity) throw();
unsigned char BSScript_ByteCode_Argument_ReadBitStream(ByteCode::Operand* operand,
    ByteCode::PackedInstructionStream* instructions, unsigned int operandWidth,
    unsigned int stringWidth) throw();
bool BSScript_Internal_CodeTasklet_ConvertArgument(CodeTasklet* tasklet, const ByteCode::Operand* operand, Variable* value) throw();


// src: reasoned name for the inline storage and erased implementation of an assignment callback
template <class Result, class Argument>
class CallbackStorage {
public:
    void Reset() { implementation = nullptr; }
    void Destroy()
    {
        if (implementation)
            implementation->_Delete_this(static_cast<void*>(implementation) != &inlineStorage);
    }

private:
    typedef std::_Func_base<Result, Argument, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>
        Implementation;

    std::aligned_storage<3 * sizeof(void*), sizeof(void*)>::type inlineStorage;
    Implementation* implementation;
};

typedef CallbackStorage<Variable*, Variable&> OperandResolver; // src: reasoned name
typedef CallbackStorage<void, Variable&> OperandUpdater; // src: reasoned name
typedef CallbackStorage<bool, const Variable&> OperandFilter; // src: reasoned name

void BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(CodeTasklet* tasklet, const ByteCode::Operand* destination,
    const Variable* value, bool allowConversion, const OperandResolver& resolve,
    const OperandUpdater& update, const OperandFilter& filter) throw();


// src: reasoned name for the optional assignment callbacks
struct AssignmentCallbacks {
    AssignmentCallbacks()
    {
        filter.Reset();
        update.Reset();
        resolve.Reset();
    }

    ~AssignmentCallbacks()
    {
        resolve.Destroy();
        update.Destroy();
        filter.Destroy();
    }

    OperandUpdater update;
    OperandFilter filter;
    OperandResolver resolve;
};

// src: RTTI
class CodeTasklet {
public:
    void HandleIntegerSubtract(ByteCode::PackedInstructionStream* instructions);

private:
    virtual void Run();
    void* stack;
    VirtualMachine* vm;
    void* frame;
    ErrorLogger* logger;
    void* currentFunction;
    void* instructionData;
    uint32_t instructionOffset;
    uint8_t opcode;
    uint8_t operandWidth;
    uint8_t stringWidth;
};

// src: reasoned name from "Cannot do integer subtraction on non-integers"
void CodeTasklet::HandleIntegerSubtract(ByteCode::PackedInstructionStream* akArgStream)
{
    ByteCode::BinaryOperands srcArg1;
    bool decoded = BSScript_ByteCode_Argument_ReadBitStream(&srcArg1.destination, akArgStream, operandWidth, stringWidth) != 0;
    decoded = BSScript_ByteCode_Argument_ReadBitStream(&srcArg1.left, akArgStream, operandWidth, stringWidth) && decoded;
    decoded = BSScript_ByteCode_Argument_ReadBitStream(&srcArg1.right, akArgStream, operandWidth, stringWidth) && decoded;

    Variable ksource1;
    Variable ksource2;
    if (decoded && BSScript_Internal_CodeTasklet_ConvertArgument(this, &srcArg1.left, &ksource1) &&
        BSScript_Internal_CodeTasklet_ConvertArgument(this, &srcArg1.right, &ksource2)) {
        if (TypeInfo(TypeInfo::Integer).bits == ksource1.type.bits &&
            TypeInfo(TypeInfo::Integer).bits == ksource2.type.bits) {
            int minuend = ksource1.GetInt();
            int subtrahend = ksource2.GetInt();
            AssignmentCallbacks callbacks;
            Variable result(TypeInfo::Integer);
            result.SetInt(minuend - subtrahend);
            BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(this, &srcArg1.destination, &result, false, callbacks.resolve, callbacks.update, callbacks.filter);
        } else {
            char serrorText[1024];
            BSScript_FormatError_Stack(vm, "Cannot do integer subtraction on non-integers", 2, serrorText,
                sizeof(serrorText));
            ErrorLogger* errorLogger = logger;
            CachedErrorMessageImpl<char*> error(serrorText);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(errorLogger, &error, Error);
        }
    }
}

} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleISubtract

// @f4 0x14276fdd0  bsscript/BSScriptInternalCodeTasklet.cpp:789
namespace ns_BSScript_Internal_CodeTasklet_HandleFSubtract {
// src: PC_PDB_2019 0x14276fdd0

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFSubtract(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFSubtract(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, majorVer, minorVer) && ok;

    Variable ksource1;
    Variable ksource2;

    if (ok && ConvertArgument(srcArg1, ksource1) && ConvertArgument(srcArg2, ksource2)) {
        if (TypeInfo(TypeInfo::kFloat) == ksource1.varType && TypeInfo(TypeInfo::kFloat) == ksource2.varType) {
            float a = ksource1.GetFloat();
            float b = ksource2.GetFloat();
            SetVariable(destArg, MakeFloatVar(a - b));
        } else {
            char serrorText[1024];
            FormatError(stack, "Cannot do float subtraction on non-floats", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleFSubtract

// @f4 0x142770150  bsscript/BSScriptInternalCodeTasklet.cpp:823
namespace ns_BSScript_Internal_CodeTasklet_HandleIMultiply {
// src: PC_PDB_2019 0x142770150

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *&v;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleIMultiply(BSBitReader& reader);
};

static __forceinline Variable MakeIntVar(int32_t v) {
    Variable res((TypeInfo(TypeInfo::kInt)));
    res.SetInt(v);
    return res;
}

void CodeTasklet::HandleIMultiply(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, majorVer, minorVer) && ok;

    Variable ksource1;
    Variable ksource2;

    if (ok && ConvertArgument(srcArg1, ksource1) && ConvertArgument(srcArg2, ksource2)) {
        if (TypeInfo(TypeInfo::kInt) == ksource1.varType && TypeInfo(TypeInfo::kInt) == ksource2.varType) {
            int32_t a = ksource1.GetInt();
            int32_t b = ksource2.GetInt();
            SetVariable(destArg, MakeIntVar(a * b));
        } else {
            char serrorText[1024];
            FormatError(stack, "Cannot do integer multiplication on non-integers", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIMultiply

// @f4 0x142770490  bsscript/BSScriptInternalCodeTasklet.cpp:857
namespace ns_BSScript_Internal_CodeTasklet_HandleFMultiply {
// src: PC_PDB_2019 0x142770490

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFMultiply(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFMultiply(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, majorVer, minorVer) && ok;

    Variable ksource1;
    Variable ksource2;

    if (ok && ConvertArgument(srcArg1, ksource1) && ConvertArgument(srcArg2, ksource2)) {
        if (TypeInfo(TypeInfo::kFloat) == ksource1.varType && TypeInfo(TypeInfo::kFloat) == ksource2.varType) {
            float a = ksource1.GetFloat();
            float b = ksource2.GetFloat();
            SetVariable(destArg, MakeFloatVar(a * b));
        } else {
            char serrorText[1024];
            FormatError(stack, "Cannot do float multiplication on non-floats", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleFMultiply

// @f4 0x142770810  bsscript/BSScriptInternalCodeTasklet.cpp:891
namespace ns_BSScript_Internal_CodeTasklet_HandleIDivide {
struct BSFixedString;
void BSFixedString_ctor(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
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
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  enum RawType { None, Integer = 3 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
extern void BSScript_Variable_Cleanup(BSScript::Variable *);
inline BSScript::Variable::~Variable() { BSScript_Variable_Cleanup(this); }
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void BSScript_FormatError_Stack(BSScript::Stack *, const char *, int, char *,
                          unsigned);
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::ErrorLogger *,
                          const BSScript::ICachedErrorMessage &, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleIDivide(BSBitReader &);
};

// src: PC_PDB_2019 0x142770810
void CodeTasklet::HandleIDivide(BSBitReader &akArgStream) {
  ByteCode::Argument destArg, srcArg1, srcArg2;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  Variable ksource1, ksource2;
  if (ok && ConvertArgument(srcArg1, ksource1) &&
      ConvertArgument(srcArg2, ksource2)) {

    if (TypeInfo(TypeInfo::Integer) == ksource1.VarType &&
        TypeInfo(TypeInfo::Integer) == ksource2.VarType) {
      int dividend = ksource1.GetInt();
      int divisor = ksource2.GetInt();
      if (divisor) {
        SetVariable(destArg, Variable(TypeInfo::Integer, dividend / divisor),
                    false);
      } else {
        char serrorText[1024];
        BSScript_FormatError_Stack(pStack, "Cannot divide by zero", 2, serrorText,
                      sizeof(serrorText));
        ErrorLogger &logger = rkErrorLogger;
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
      }
    } else {
      char serrorText[1024];
      BSScript_FormatError_Stack(pStack, "Cannot do integer division on non-integers", 2,
                    serrorText, sizeof(serrorText));
      ErrorLogger &logger = rkErrorLogger;
      BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIDivide

// @f4 0x142770b60  bsscript/BSScriptInternalCodeTasklet.cpp:934
namespace ns_BSScript_Internal_CodeTasklet_HandleFDivide {
// src: PC_PDB_2019 0x142770b60

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFDivide(BSBitReader& reader);
};

static __forceinline float abs_f(float x) {
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(x), _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
}

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFDivide(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, majorVer, minorVer) && ok;

    Variable ksource1;
    Variable ksource2;

    if (ok && ConvertArgument(srcArg1, ksource1) && ConvertArgument(srcArg2, ksource2)) {
        if (TypeInfo(TypeInfo::kFloat) == ksource1.varType && TypeInfo(TypeInfo::kFloat) == ksource2.varType) {
            float a = ksource1.GetFloat();
            float b = ksource2.GetFloat();
            if (!(abs_f(b) >= 0.0001f)) {
                char serrorText[1024];
                FormatError(stack, "Cannot divide by zero", ErrorLogger::kError, serrorText, sizeof(serrorText));
                errorLogger->PostError(serrorText, ErrorLogger::kError);
            } else {
                SetVariable(destArg, MakeFloatVar(a / b));
            }
        } else {
            char serrorText[1024];
            FormatError(stack, "Cannot do float division on non-floats", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleFDivide

// @f4 0x142770f00  bsscript/BSScriptInternalCodeTasklet.cpp:977
namespace ns_BSScript_Internal_CodeTasklet_HandleIMod {
struct BSFixedString;
void BSFixedString_ctor(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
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
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  enum RawType { None, Integer = 3 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
extern void BSScript_Variable_Cleanup(BSScript::Variable *);
inline BSScript::Variable::~Variable() { BSScript_Variable_Cleanup(this); }
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void BSScript_FormatError_Stack(BSScript::Stack *, const char *, int, char *,
                          unsigned);
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::ErrorLogger *,
                          const BSScript::ICachedErrorMessage &, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleIMod(BSBitReader &);
};

// src: PC_PDB_2019 0x142770f00
void CodeTasklet::HandleIMod(BSBitReader &akArgStream) {
  ByteCode::Argument destArg, srcArg1, srcArg2;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  Variable ksource1, ksource2;
  if (ok && ConvertArgument(srcArg1, ksource1) &&
      ConvertArgument(srcArg2, ksource2)) {

    if (TypeInfo(TypeInfo::Integer) == ksource1.VarType &&
        TypeInfo(TypeInfo::Integer) == ksource2.VarType) {
      int dividend = ksource1.GetInt();
      int divisor = ksource2.GetInt();
      if (divisor) {
        SetVariable(destArg, Variable(TypeInfo::Integer, dividend % divisor),
                    false);
      } else {
        char serrorText[1024];
        BSScript_FormatError_Stack(pStack, "Cannot divide by zero", 2, serrorText,
                      sizeof(serrorText));
        ErrorLogger &logger = rkErrorLogger;
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
      }
    } else {
      char serrorText[1024];
      BSScript_FormatError_Stack(pStack, "Cannot do integer division on non-integers", 2,
                    serrorText, sizeof(serrorText));
      ErrorLogger &logger = rkErrorLogger;
      BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIMod

// @f4 0x142771250  bsscript/BSScriptInternalCodeTasklet.cpp:1020
namespace ns_BSScript_Internal_CodeTasklet_HandleNot {
// src: PC_PDB_2019 0x142771250

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;
class IVirtualMachine;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);
class TypeInfo;
bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& outType);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetBool(bool v) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.u = v ? 1 : 0;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    void GetTypeName(BSFixedString& out) const;
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    IVirtualMachine* vm;
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool IsTrue(const Variable& var) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleNot(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleNot(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, majorVer, minorVer) && ok;

    Variable ksource;

    if (ok && ConvertArgument(srcArg, ksource)) {
        SetVariable(destArg, MakeBoolVar(!IsTrue(ksource)));
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleNot

// @f4 0x142771420  bsscript/BSScriptInternalCodeTasklet.cpp:1041
namespace ns_BSScript_Internal_CodeTasklet_HandleINegate {
// src: PC_PDB_2019 0x142771420

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
    bool operator!=(const TypeInfo& rhs) const {
        return data.raw != rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *&v;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleINegate(BSBitReader& reader);
};

static __forceinline Variable MakeIntVar(int32_t v) {
    Variable res((TypeInfo(TypeInfo::kInt)));
    res.SetInt(v);
    return res;
}

void CodeTasklet::HandleINegate(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, majorVer, minorVer) && ok;

    Variable ksource;

    if (ok && ConvertArgument(srcArg, ksource)) {
        if (TypeInfo(TypeInfo::kInt) != ksource.varType) {
            char serrorText[1024];
            FormatError(stack, "Cannot do integer negation on a non-integer", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        } else {
            int32_t a = ksource.GetInt();
            SetVariable(destArg, MakeIntVar(-a));
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleINegate

// @f4 0x1427716b0  bsscript/BSScriptInternalCodeTasklet.cpp:1073
namespace ns_BSScript_Internal_CodeTasklet_HandleFNegate {
// src: PC_PDB_2019 0x1427716b0

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
    bool operator!=(const TypeInfo& rhs) const {
        return data.raw != rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFNegate(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFNegate(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, majorVer, minorVer) && ok;

    Variable ksource;

    if (ok && ConvertArgument(srcArg, ksource)) {
        if (TypeInfo(TypeInfo::kFloat) != ksource.varType) {
            char serrorText[1024];
            FormatError(stack, "Cannot do float negation on a non-float", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        } else {
            float a = ksource.GetFloat();
            SetVariable(destArg, MakeFloatVar(-a));
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleFNegate

// @f4 0x142771b80  bsscript/BSScriptInternalCodeTasklet.cpp:1128
namespace ns_BSScript_Internal_CodeTasklet_HandleCast {

class BSFixedString {
public:
    void* pData;
    ~BSFixedString();
};

template <class F>
class BSTThreadScrapFunction {
public:
    struct ImplBase {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() {}

    char cStorage[0x18];
    ImplBase* pImpl;

    void Init() { pImpl = 0; }
    void Release()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }
};

namespace BSScript {

class TypeInfo {
public:
    TypeInfo() : rawType(0) {}

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    Variable()
    {
        VarType.rawType32 = 0;
        uiValue = 0;
    }
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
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

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    ~Argument()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapArgs {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x2d];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCast(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool CastAndSetVariable(const ByteCode::Argument& arDest, const Variable& arValue);
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern "C" unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern "C" BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit(void (*)());

// src: PC_PDB_2019 0x142771b80
void BSScript::Internal::CodeTasklet::HandleCast(BSBitReader& akArgStream)
{
    ScrapArgs args;

    bool bDest = (ByteCode::Argument::ReadBitStream(args.destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bool bSrc = (ByteCode::Argument::ReadBitStream(args.srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    if (bSrc && bDest) {
        Variable ksource;
        if (ConvertArgument(args.srcArg, ksource)) {
            CastAndSetVariable(args.destArg, ksource);
        } else {
            uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
            BSTThreadScrapFunction<Variable*(Variable&)> retain;
            BSTThreadScrapFunction<Variable*(Variable&)> getVar;
            BSTThreadScrapFunction<void(Variable&)> cleanup;
            retain.Init();
            cleanup.Init();
            getVar.Init();
            if (!(flags & 1)) {
                new (&BSScript_Variable_QNoneValue_noneVar) Variable();
                BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
                atexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
            }
            SetVariable(args.destArg, BSScript_Variable_QNoneValue_noneVar, false, getVar, cleanup, retain);
            getVar.Release();
            if (BSScript_Variable_QNoneValue_local_static_guard) {
                cleanup.Release();
            } else {
                cleanup.Release();
            }
            retain.Release();
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleCast

// @f4 0x142771d50  bsscript/BSScriptInternalCodeTasklet.cpp:1154
namespace ns_BSScript_Internal_CodeTasklet_HandleIs {
// src: PC_PDB_2019 0x142771d50

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;
class IVirtualMachine;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);
class TypeInfo;
bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& outType);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetBool(bool v) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.u = v ? 1 : 0;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    void GetTypeName(BSFixedString& out) const;
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    IVirtualMachine* vm;
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool VarIsType(const TypeInfo& type, const Variable& var) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleIs(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleIs(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;
    ByteCode::Argument typeArg;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(typeArg, akArgStream, majorVer, minorVer) && ok;

    if (ok) {
        bool result = false;
        Variable ksource;
        if (ConvertArgument(srcArg, ksource)) {
            BSFixedString stypeName;
            typeArg.GetTypeName(stypeName);
            TypeInfo kdestType;
            if (StringAsType(stypeName, *vm, kdestType)) {
                result = VarIsType(kdestType, ksource);
            } else {
                char serrorText[1024];
                FormatError(stack, "Type %s unknown, cannot do an is-check, returning false", ErrorLogger::kError, serrorText, sizeof(serrorText));
                errorLogger->PostError(serrorText, ErrorLogger::kError);
            }
        }
        SetVariable(destArg, MakeBoolVar(result));
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleIs

// @f4 0x142772050  bsscript/BSScriptInternalCodeTasklet.cpp:1190
namespace ns_BSScript_Internal_CodeTasklet_HandleCompareEQ {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


namespace BSScript {

struct ScrapFrame;
class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo {
public:
    enum RawType {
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

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
    friend struct ScrapFrame;
    friend class Internal::CodeTasklet;

public:
    Variable() {}

    void InitZero()
    {
        VarType.rawType = 0;
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() {}

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void PostCachedError(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

void FormatError(Stack* apStack, const char* apFormat, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

template <class F>
class BSTThreadScrapFunction {
public:
    struct ImplBase {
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

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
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

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() {}

    void Init()
    {
        kType = kTypeEmpty;
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    void Destroy()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapDest {
    ScrapDest() { arg.Init(); }
    ~ScrapDest() { arg.Destroy(); }
    ByteCode::Argument arg;
};

struct ScrapFrame {
    ScrapFrame()
    {
        srcArg1.Init();
        srcArg2.Init();
    }
    void InitVars()
    {
        ksource1.InitZero();
        ksource2.InitZero();
    }
    ~ScrapFrame()
    {
        ksource2.Cleanup();
        ksource1.Cleanup();
        srcArg2.Destroy();
        srcArg1.Destroy();
    }
    BSScript::Variable ksource1;
    BSScript::Variable ksource2;
    BSScript::ByteCode::Argument srcArg2;
    BSScript::ByteCode::Argument srcArg1;
};

struct ScrapFuncs {
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t1;
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t2;
    BSScript::BSTThreadScrapFunction<void(BSScript::Variable&)> t3;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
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

    void HandleCompareEQ(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    int CompareVariables(const Variable& akLeft, const Variable& akRight) const;
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];

struct CachedMessage {
    const void* vtable;
    const void* textPtr;
    char textBuf[8];
};

static inline bool IsNullComparable(const BSScript::Variable& kVar)
{
    BSScript::TypeInfo::RawType eRaw = kVar.VarType.GetRawType();
    if (eRaw == BSScript::TypeInfo::kNone)
        return true;

    uint32_t uiType = kVar.VarType.rawType32;
    if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1)) ||
        eRaw == BSScript::TypeInfo::kObject ||
        (eRaw >= BSScript::TypeInfo::kArray && eRaw <= BSScript::TypeInfo::kStruct)) {
        if (kVar.uiValue != 0)
            return false;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x142772050
void BSScript::Internal::CodeTasklet::HandleCompareEQ(BSBitReader& akArgStream)
{
    ScrapDest destArg;
    ScrapFrame vars;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg.arg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(vars.srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::ReadBitStream(vars.srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    vars.InitVars();
    if (bRead && ConvertArgument(vars.srcArg1, vars.ksource1) && ConvertArgument(vars.srcArg2, vars.ksource2)) {
        if (vars.ksource2.VarType != vars.ksource1.VarType) {
            if (TypeInfo(TypeInfo::kNone) == vars.ksource1.VarType || TypeInfo(TypeInfo::kNone) == vars.ksource2.VarType) {
                ScrapFuncs sf;
                sf.t2.Init();
                sf.t3.Init();
                sf.t1.Init();
                bool bEqual;
                if (IsNullComparable(vars.ksource1) && IsNullComparable(vars.ksource2))
                    bEqual = true;
                else
                    bEqual = false;
                {
                    Variable kResult((TypeInfo(TypeInfo::kBool)));
                    if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                        kResult.uiValue = bEqual ? 1 : 0;
                    SetVariable(destArg.arg, kResult, false, sf.t1, sf.t3, sf.t2);
                    kResult.Cleanup();
                }
                sf.t1.Destroy();
                sf.t3.Destroy();
                sf.t2.Destroy();
            } else {
                char serrorText[0x400];
                FormatError(pStack, "Cannot compare non-identical types", ErrorLogger::kSeverityError, serrorText, sizeof(serrorText));
                ErrorLogger* pLogger = pkErrorLogger;
                CachedMessage kMsg;
                ::new (&kMsg) ICachedErrorMessage();
                kMsg.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
                kMsg.textPtr = serrorText;
                ::new (kMsg.textBuf) BSFixedString();
                pLogger->PostCachedError(*reinterpret_cast<ICachedErrorMessage*>(&kMsg), ErrorLogger::kSeverityError);
                reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString();
                reinterpret_cast<ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage();
            }
        } else {
            int iCmp = CompareVariables(vars.ksource1, vars.ksource2);
            ScrapFuncs sf;
            sf.t1.Init();
            sf.t3.Init();
            sf.t2.Init();
            {
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp == 0);
                SetVariable(destArg.arg, kResult, false, sf.t2, sf.t3, sf.t1);
                kResult.Cleanup();
            }
            sf.t2.Destroy();
            sf.t3.Destroy();
            sf.t1.Destroy();
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleCompareEQ

// @f4 0x1427724b0  bsscript/BSScriptInternalCodeTasklet.cpp:1231
#pragma push_macro("POST_COMPARE_ERROR_1427724B0")
namespace ns_BSScript_Internal_CodeTasklet_HandleCompareLT {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    TypeInfo() : rawType(0) {}
    TypeInfo(RawType eType) : rawType(0) { rawType32 = static_cast<uint32_t>(eType); }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    Variable()
    {
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void PostCachedError(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

template <class F>
class BSTThreadScrapFunction {
public:
    struct ImplBase {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() : pImpl(0) {}
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }

    char cStorage[0x18];
    ImplBase* pImpl;
};

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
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

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    ~Argument()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapArgs {
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x10];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCompareLT(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    int CompareVariables(const Variable& akLeft, const Variable& akRight) const;
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_vftable[];

struct CachedMessage {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR_1427724B0(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->PostCachedError(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x1427724b0
void BSScript::Internal::CodeTasklet::HandleCompareLT(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ScrapArgs args;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable ksource1;
    Variable ksource2;
    if (bRead && ConvertArgument(args.srcArg1, ksource1) && ConvertArgument(args.srcArg2, ksource2)) {
        if (ksource2.VarType != ksource1.VarType) {
            if (TypeInfo(TypeInfo::kNone) == ksource1.VarType || TypeInfo(TypeInfo::kNone) == ksource2.VarType) {
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = 0;
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            } else {
                POST_COMPARE_ERROR_1427724B0(BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_vftable);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR_1427724B0(BSScript_Internal_CachedErrorMessageImpl_lambda_0bf7f2a0_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR_1427724B0(BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR_1427724B0(BSScript_Internal_CachedErrorMessageImpl_lambda_0036e789_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR_1427724B0(BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_vftable);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp < 0);
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleCompareLT
#pragma pop_macro("POST_COMPARE_ERROR_1427724B0")

// @f4 0x1427728f0  bsscript/BSScriptInternalCodeTasklet.cpp:1318
#pragma push_macro("POST_COMPARE_ERROR_1427728F0")
namespace ns_BSScript_Internal_CodeTasklet_HandleCompareLTE {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    TypeInfo() : rawType(0) {}
    TypeInfo(RawType eType) : rawType(0) { rawType32 = static_cast<uint32_t>(eType); }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    Variable()
    {
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void PostCachedError(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

template <class F>
class BSTThreadScrapFunction {
public:
    struct ImplBase {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() : pImpl(0) {}
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }

    char cStorage[0x18];
    ImplBase* pImpl;
};

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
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

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    ~Argument()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapArgs {
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x10];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCompareLTE(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    int CompareVariables(const Variable& akLeft, const Variable& akRight) const;
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_vftable[];

struct CachedMessage {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR_1427728F0(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->PostCachedError(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x1427728f0
void BSScript::Internal::CodeTasklet::HandleCompareLTE(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ScrapArgs args;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable ksource1;
    Variable ksource2;
    if (bRead && ConvertArgument(args.srcArg1, ksource1) && ConvertArgument(args.srcArg2, ksource2)) {
        if (ksource2.VarType != ksource1.VarType) {
            if (TypeInfo(TypeInfo::kNone) == ksource1.VarType || TypeInfo(TypeInfo::kNone) == ksource2.VarType) {
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = 0;
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            } else {
                POST_COMPARE_ERROR_1427728F0(BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_vftable);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR_1427728F0(BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR_1427728F0(BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR_1427728F0(BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR_1427728F0(BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_vftable);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp <= 0);
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleCompareLTE
#pragma pop_macro("POST_COMPARE_ERROR_1427728F0")

// @f4 0x142772d30  bsscript/BSScriptInternalCodeTasklet.cpp:1405
#pragma push_macro("POST_COMPARE_ERROR_142772D30")
namespace ns_BSScript_Internal_CodeTasklet_HandleCompareGT {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    TypeInfo() : rawType(0) {}
    TypeInfo(RawType eType) : rawType(0) { rawType32 = static_cast<uint32_t>(eType); }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    Variable()
    {
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void PostCachedError(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

template <class F>
class BSTThreadScrapFunction {
public:
    struct ImplBase {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() : pImpl(0) {}
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }

    char cStorage[0x18];
    ImplBase* pImpl;
};

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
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

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    ~Argument()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapArgs {
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x10];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCompareGT(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    int CompareVariables(const Variable& akLeft, const Variable& akRight) const;
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_vftable[];

struct CachedMessage {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR_142772D30(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->PostCachedError(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142772d30
void BSScript::Internal::CodeTasklet::HandleCompareGT(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ScrapArgs args;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable ksource1;
    Variable ksource2;
    if (bRead && ConvertArgument(args.srcArg1, ksource1) && ConvertArgument(args.srcArg2, ksource2)) {
        if (ksource2.VarType != ksource1.VarType) {
            if (TypeInfo(TypeInfo::kNone) == ksource1.VarType || TypeInfo(TypeInfo::kNone) == ksource2.VarType) {
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = 0;
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            } else {
                POST_COMPARE_ERROR_142772D30(BSScript_Internal_CachedErrorMessageImpl_lambda_1f696009_vftable);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR_142772D30(BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR_142772D30(BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR_142772D30(BSScript_Internal_CachedErrorMessageImpl_lambda_03f40d5b_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR_142772D30(BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_vftable);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp > 0);
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleCompareGT
#pragma pop_macro("POST_COMPARE_ERROR_142772D30")

// @f4 0x142773170  bsscript/BSScriptInternalCodeTasklet.cpp:1492
#pragma push_macro("POST_COMPARE_ERROR")
namespace ns_BSScript_Internal_CodeTasklet_HandleCompareGTE {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    TypeInfo() : rawType(0) {}
    TypeInfo(RawType eType) : rawType(0) { rawType32 = static_cast<uint32_t>(eType); }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    Variable()
    {
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void PostCachedError(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

template <class F>
class BSTThreadScrapFunction {
public:
    struct ImplBase {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() : pImpl(0) {}
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }

    char cStorage[0x18];
    ImplBase* pImpl;
};

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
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

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    ~Argument()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapArgs {
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x10];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCompareGTE(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    int CompareVariables(const Variable& akLeft, const Variable& akRight) const;
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_vftable[];

struct CachedMessage {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->PostCachedError(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142773170
void BSScript::Internal::CodeTasklet::HandleCompareGTE(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ScrapArgs args;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::ReadBitStream(args.srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable ksource1;
    Variable ksource2;
    if (bRead && ConvertArgument(args.srcArg1, ksource1) && ConvertArgument(args.srcArg2, ksource2)) {
        if (ksource2.VarType != ksource1.VarType) {
            if (TypeInfo(TypeInfo::kNone) == ksource1.VarType || TypeInfo(TypeInfo::kNone) == ksource2.VarType) {
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = 0;
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            } else {
                POST_COMPARE_ERROR(BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_vftable);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR(BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR(BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR(BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_vftable);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR(BSScript_Internal_CachedErrorMessageImpl_lambda_05e45791_vftable);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp >= 0);
                SetVariable(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleCompareGTE
#pragma pop_macro("POST_COMPARE_ERROR")

// @f4 0x142773640  bsscript/BSScriptInternalCodeTasklet.cpp:1590
namespace ns_BSScript_Internal_CodeTasklet_HandleJumpT {
// src: PC_PDB_2019 0x142773640

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader {
public:
    uint64_t* curWord;
    uint64_t bitPos;

    uint64_t ReadBits(uint64_t count) {
        uint64_t pos = bitPos;
        uint64_t* word = curWord;
        uint64_t val = (*word) >> pos;
        uint64_t nextBit = pos + count;
        if (nextBit > 64) {
            val += word[1] << (64 - pos);
        }
        bitPos = nextBit & 0x3f;
        curWord = word + (nextBit >> 6);
        return val & ((1ULL << count) - 1);
    }

    BSBitReader(uint64_t* base, uint64_t bitOffset) : curWord(base + (bitOffset >> 6)), bitPos(bitOffset & 0x3f) {}
};

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != storage);
        }
    }
};

namespace BSScript {

class Stack;
class IVirtualMachine;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);
class TypeInfo;
bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& outType);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetBool(bool v) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.u = v ? 1 : 0;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    void GetTypeName(BSFixedString& out) const;
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    IVirtualMachine* vm;
    ErrorLogger* errorLogger;
    uint8_t unk28[0x14];
    uint8_t jumpBits;
    uint8_t majorVer;
    uint8_t minorVer;
    uint8_t unk3f[0x09];
    uint64_t* instructionData;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool IsTrue(const Variable& var) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleJumpT(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleJumpT(BSBitReader& akArgStream)
{
    ByteCode::Argument srcArg;
    bool ok = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, majorVer, minorVer);
    uint64_t target = akArgStream.ReadBits(jumpBits);
    Variable ksource;
    if (ok && ConvertArgument(srcArg, ksource) && IsTrue(ksource)) {
        akArgStream = BSBitReader(instructionData, target);
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleJumpT

// @f4 0x142773780  bsscript/BSScriptInternalCodeTasklet.cpp:1609
namespace ns_BSScript_Internal_CodeTasklet_HandleJumpF {
// src: PC_PDB_2019 0x142773780

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader {
public:
    uint64_t* curWord;
    uint64_t bitPos;

    uint64_t ReadBits(uint64_t count) {
        uint64_t pos = bitPos;
        uint64_t* word = curWord;
        uint64_t val = (*word) >> pos;
        uint64_t nextBit = pos + count;
        if (nextBit > 64) {
            val += word[1] << (64 - pos);
        }
        bitPos = nextBit & 0x3f;
        curWord = word + (nextBit >> 6);
        return val & ((1ULL << count) - 1);
    }

    BSBitReader(uint64_t* base, uint64_t bitOffset) : curWord(base + (bitOffset >> 6)), bitPos(bitOffset & 0x3f) {}
};

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != storage);
        }
    }
};

namespace BSScript {

class Stack;
class IVirtualMachine;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);
class TypeInfo;
bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& outType);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetBool(bool v) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.u = v ? 1 : 0;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    void GetTypeName(BSFixedString& out) const;
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    IVirtualMachine* vm;
    ErrorLogger* errorLogger;
    uint8_t unk28[0x14];
    uint8_t jumpBits;
    uint8_t majorVer;
    uint8_t minorVer;
    uint8_t unk3f[0x09];
    uint64_t* instructionData;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool IsTrue(const Variable& var) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleJumpF(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleJumpF(BSBitReader& akArgStream)
{
    ByteCode::Argument srcArg;
    bool ok = ByteCode::Argument::ReadBitStream(srcArg, akArgStream, majorVer, minorVer);
    uint64_t target = akArgStream.ReadBits(jumpBits);
    Variable ksource;
    if (ok && ConvertArgument(srcArg, ksource) && !IsTrue(ksource)) {
        akArgStream = BSBitReader(instructionData, target);
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleJumpF

// @f4 0x1427738c0  bsscript/BSScriptInternalCodeTasklet.cpp:1631
namespace ns_BSScript_Internal_CodeTasklet_HandleCall {
// BSScript::Internal::CodeTasklet::HandleCall: records the call instruction's bit position in the top frame, asks
// the VM to start the call, then either sets the callee up from the stack or, if the call already finished,
// rewinds the reader to the call and completes it. No exception frame in the game: builds without /EHsc.

class BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* pPtr;
};

// src: PC_PDB_2019 (class BSBitReader, 16 bytes)
class BSBitReader
{
public:
    BSBitReader(unsigned __int64* apPtr, unsigned __int64 auiBitOffset) : pPtr(apPtr), uiBitOffset(auiBitOffset) {}
    unsigned int GetBitPosition(const void* apStart) const
    {
        return (unsigned int)((const char*)pPtr - (const char*)apStart) * 8 + (unsigned int)uiBitOffset;
    }
    void SetBitPosition(const void* apStart, unsigned int auiBit)
    {
        *this = BSBitReader((unsigned __int64*)apStart + (auiBit >> 6), auiBit & 0x3f);
    }

    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

namespace BSScript
{
    class Stack;
    class ErrorLogger;

    // Field names guessed except uiIP's offset (the frame's instruction pointer, in bits).
    class StackFrame
    {
    public:
        Stack* pParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        unsigned int uiIP;
    };

    namespace Internal
    {
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
        };

        class VirtualMachine
        {
        public:
            enum FunctionCallStatus
            {
                kFunctionCallReady = 0,
                kFunctionCallComplete,
                kFunctionCallWaiting
            };

            FunctionCallStatus AttemptFunctionCall(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& aspQuery, bool abFlag);
        };

        // src: PC_PDB_2019 (class BSScript::Internal::CodeTasklet, 80 bytes)
        class CodeTasklet : public IFuncCallQuery
        {
        public:
            enum ResumeReason
            {
                kNone = 0
            };

            bool HandleCall(BSBitReader& akArgStream);

        private:
            void CompleteFunctionCall(BSBitReader& akArgStream);
            void SetupFromStack(BSBitReader& akArgStream);

            Stack* pStack;
            VirtualMachine& rkVM;
            ErrorLogger& rkErrorLogger;
            ResumeReason eResumeReason;
            StackFrame* pTopFrame;
            unsigned int uiFrameMemoryPage;
            unsigned char ubJumpBitCount;
            unsigned char ubLocalVarBitCount;
            unsigned char ubMemberVarBitCount;
            unsigned int uiInstructionDataBitCount;
            const void* pInstructionDataStart;
        };

        // src: PC_PDB_2019 0x1427738c0
        bool CodeTasklet::HandleCall(BSBitReader& akArgStream)
        {
            unsigned int uiCallIP = akArgStream.GetBitPosition(pInstructionDataStart) - 6;
            pTopFrame->uiIP = uiCallIP;
            // Q14: the status is widened into a 64-bit local and switched on as 32 bits again. The widening makes the
            // copy out of eax a real zero-extension (mov ebx,eax) instead of a plain register copy, which leaves eax
            // free at the release of the temporary smart pointer: VC2012 then releases with or eax,-1 / lock xadd /
            // dec eax and loads the vtable into rax, as the game does (with a plain copy it emits lock dec and r8).
            unsigned __int64 uiStatus = static_cast<unsigned int>(rkVM.AttemptFunctionCall(pStack, BSTSmartPointer<IFuncCallQuery>(this), true));
            switch (static_cast<unsigned int>(uiStatus))
            {
            case VirtualMachine::kFunctionCallReady:
                SetupFromStack(akArgStream);
                break;
            case VirtualMachine::kFunctionCallComplete:
                akArgStream.SetBitPosition(pInstructionDataStart, uiCallIP);
                CompleteFunctionCall(akArgStream);
                break;
            case VirtualMachine::kFunctionCallWaiting:
                return false;
            }
            return true;
        }
    }
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleCall

// @f4 0x1427739a0  bsscript/BSScriptInternalCodeTasklet.cpp:1679
namespace ns_BSScript_Internal_CodeTasklet_HandleReturn {

class BSFixedString {
public:
    void* pData;
    ~BSFixedString();
};

namespace BSScript {

class TypeInfo {
public:
    TypeInfo() : rawType(0) {}

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    Variable()
    {
        VarType.rawType32 = 0;
        uiValue = 0;
    }
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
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

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    ~Argument()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x2d];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

private:
    bool HandleReturn(BSBitReader& akArgStream);
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool ReturnFromFunction(const Variable& akValue, BSBitReader& arStream);
};

}  // namespace Internal
}  // namespace BSScript

extern "C" unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern "C" BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit(void (*)());

// src: PC_PDB_2019 0x1427739a0
bool BSScript::Internal::CodeTasklet::HandleReturn(BSBitReader& akArgStream)
{
    ByteCode::Argument returnArg;
    Variable returnVar;

    const Variable* pValue;
    bool bRead = (ByteCode::Argument::ReadBitStream(returnArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    if (bRead && ConvertArgument(returnArg, returnVar)) {
        pValue = &returnVar;
    } else {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        if (!(flags & 1)) {
            new (&BSScript_Variable_QNoneValue_noneVar) Variable();
            BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
            atexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        pValue = &BSScript_Variable_QNoneValue_noneVar;
    }
    return ReturnFromFunction(*pValue, akArgStream);
}
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleReturn

// @f4 0x142773a90  bsscript/BSScriptInternalCodeTasklet.cpp:1693
namespace ns_BSScript_Internal_CodeTasklet_HandleStrCat {
// src: PC_PDB_2019 0x142773a90

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* s);
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;
    const char* data;
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        void* buf;
    };
};


template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    const BSFixedString& AsStringReference() const;
    void FromString(const BSFixedString& s);
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleStrCat(BSBitReader& reader);
};

static __forceinline Variable MakeStringVar(const BSFixedString& s) {
    Variable res((TypeInfo(TypeInfo::kString)));
    res.FromString(s);
    return res;
}

void CodeTasklet::HandleStrCat(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(destArg, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg1, akArgStream, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(srcArg2, akArgStream, majorVer, minorVer) && ok;

    Variable ksource1;
    Variable ksource2;

    if (ok && ConvertArgument(srcArg1, ksource1) && ConvertArgument(srcArg2, ksource2)) {
        if (TypeInfo(TypeInfo::kString) == ksource1.varType && TypeInfo(TypeInfo::kString) == ksource2.varType) {
            const BSFixedString& s1 = ksource1.AsStringReference();
            const BSFixedString& s2 = ksource2.AsStringReference();
            uint32_t len1 = s1.QLength();
            uint32_t len2 = s2.QLength();
            MemoryManager::AutoScrapBuffer tempString(len1 + len2 + 1, 8);
            char* serrorText = static_cast<char*>(tempString.buf);
            strcpy_s(serrorText, len1 + 1, s1.QString());
            strcpy_s(serrorText + len1, len2 + 1, s2.QString());
            BSFixedString sresult(serrorText);
            SetVariable(destArg, MakeStringVar(sresult));
        } else {
            char serrorText[1024];
            FormatError(stack, "Cannot concatenate non-strings", ErrorLogger::kError, serrorText, sizeof(serrorText));
            errorLogger->PostError(serrorText, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleStrCat

// @f4 0x142775170  bsscript/BSScriptInternalCodeTasklet.cpp:2079
namespace ns_BSScript_Internal_CodeTasklet_HandleArrayFindStruct {
namespace BSStringPool { class Entry; }
class BSFixedString;
void BSFixedString_ctor(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);
void BSFixedString_ctor_2(BSFixedString *, const BSFixedString *);

class BSFixedString {
public:
  BSStringPool::Entry *pData;
  BSFixedString() { BSFixedString_ctor(this); }
  BSFixedString(const BSFixedString &other) { BSFixedString_ctor_2(this, &other); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

void BSScript_ICachedErrorMessage_ctor(void *);
void BSScript_ICachedErrorMessage_dtor(void *);

extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_vftable;
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_vftable;

// Cached error message whose vtable is set by address.
struct ErrorMessageBase {
  const void *vtable;
  explicit ErrorMessageBase(const char *vt) {
    BSScript_ICachedErrorMessage_ctor(this);
    vtable = vt;
  }
  ~ErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};
template <class T> struct ErrorMessage : ErrorMessageBase {
  const T *message;
  BSFixedString cache;
  ErrorMessage(const char *vt, const T &text)
      : ErrorMessageBase(vt), message(&text) {}
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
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
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class StructTypeInfo;
class TypeInfo {
public:
  enum RawType { None, String = 2, Integer = 3, ArrayStruct = 0x11 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  bool operator!=(const TypeInfo &other) const {
    return uData.bits != other.uData.bits;
  }
  RawType GetRawType() const;
  StructTypeInfo *GetArrayStructTypeInfo() const;
};
class StructTypeInfo {
public:
  bool HasVariable(const BSFixedString &asName, bool abCheckValid) const;
  TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
  unsigned GetVariableIndex(const BSFixedString &asName) const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
namespace BSScript {
class Object {
public:
  char objectData[48];
  Variable variables[1];
};
class ErrorLogger;
class Stack;
class StackFrame {
public:
  Stack *pStack;
  char frameState[32];
  Variable self;
};
}
extern void BSScript_Variable_Cleanup(BSScript::Variable *);
inline BSScript::Variable::~Variable() { BSScript_Variable_Cleanup(this); }
extern const BSFixedString &BSScript_Variable_AsStringReference(BSScript::Variable *);
extern void *BSScript_Variable_AsArrayReference(BSScript::Variable *);
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void BSScript_ByteCode_Argument_GetLocalVarIndex(const void *self, unsigned int &auiIndex);
extern void *BSScript_Stack_GetStackFrameVariable(void *self, void *apFrame, unsigned int auiIndex,
                           unsigned int auiPageHint);
extern void BSScript_ByteCode_Argument_GetMemberVarIndex(const void *self, unsigned int &auiIndex);
extern bool BSScript_TypeTraits_TypeMatches(void *akVar, void *arVM);
extern bool BSScript_Variable_IsNone(void *self);
extern void *BSScript_Variable_AsObjectReference(void *self);
extern void BSScript_FormatError_Stack(void *apStack, char const *asText, int aeSeverity,
                          char *apOut, unsigned int auiStringSize);
extern void BSScript_ByteCode_Argument_GetVarName(const void *self, class BSFixedString &arsVar);
extern char const *BSFixedString_QString(BSFixedString const *self);
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);

extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::ErrorLogger *, const void *, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet;
struct SelfLambda {
  CodeTasklet *self;
};
struct NamedLambda {
  CodeTasklet *self;
  BSFixedString name;
};
struct FindLambda {
  unsigned *index;
  bool *searchForNone;
  CodeTasklet *self;
  Variable *element;
  FindLambda(unsigned *i, bool *s, CodeTasklet *t, Variable *e)
      : index(i), searchForNone(s), self(t), element(e) {}
  const FindLambda *address() const { return this; }
};
struct FindFunc {
  void *storage[3];
  void *callable;
  FindFunc() {}
  FindFunc *address() { return this; }
};
extern FindFunc *BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_ctor_lambda_14bc8f35(FindFunc *, const FindLambda *);

class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool GetVarForArgument(const ByteCode::Argument &, bool &, bool &, Variable *&) const;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleArrayFindStruct(BSBitReader &, bool);
};

extern int BSScript_Internal_CodeTasklet_FindArrayElementImpl(CodeTasklet *, void *, int, bool, FindFunc *);

// @f4-second-body 0x142779240
bool CodeTasklet::GetVarForArgument(const ByteCode::Argument &akArg,
                                    bool &arbIsSelfVar, bool &arbIsStateVar,
                                    Variable *&arpVariable) const {
  bool success = false;
  arbIsSelfVar = false;
  arbIsStateVar = false;
  if (akArg.kType == ByteCode::Argument::Local) {
    unsigned uivarIndex = 0;
    BSScript_ByteCode_Argument_GetLocalVarIndex(&akArg, uivarIndex);
    arpVariable = static_cast<Variable *>(BSScript_Stack_GetStackFrameVariable(
        pTopFrame->pStack, pTopFrame, uivarIndex, uiFrameMemoryPage));
    success = true;
  } else if (akArg.kType == ByteCode::Argument::Member) {
    unsigned uivarIndex = 0;
    BSScript_ByteCode_Argument_GetMemberVarIndex(&akArg, uivarIndex);
    switch (uivarIndex) {
    case 0:
      arpVariable = &pTopFrame->self;
      arbIsSelfVar = true;
      success = true;
      break;
    case 1:
      if (*static_cast<Object **>(BSScript_Variable_AsObjectReference(&pTopFrame->self))) {
        arpVariable = 0;
        arbIsStateVar = true;
        success = true;
      } else {
        char serrorText[1024];
        BSScript_FormatError_Stack(pStack, "Static functions cannot set state", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &msg, 2);
      }
      break;
    default:
      Variable &self = pTopFrame->self;
      if (BSScript_TypeTraits_TypeMatches(&self, &rkVM) && !BSScript_Variable_IsNone(&self)) {
        Object *obj = *static_cast<Object **>(BSScript_Variable_AsObjectReference(&self));
        arpVariable = &obj->variables[uivarIndex - 2];
        success = true;
      } else {
        char serrorText[1024];
        BSScript_FormatError_Stack(pStack, "Static functions cannot set member variables", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &msg, 2);
      }
      break;
    }
  } else if (akArg.kType == ByteCode::Argument::Identifier) {
    BSFixedString svarName;
    BSScript_ByteCode_Argument_GetVarName(&akArg, svarName);
    char serror[1024], serrorText[1024];
    BSsprintf_char_uint64(serror, sizeof serror,
                  "Attempting to manipulate variable \"%s\" was not "
                  "successfully looked up",
                  BSFixedString_QString(&svarName));
    BSScript_FormatError_Stack(pStack, serror, 2, serrorText, sizeof serrorText);
    ErrorLogger &logger = rkErrorLogger;
    CachedErrorMessageImpl<char *> msg(serrorText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &msg, 2);
  }
  return success;
}

// src: PC_PDB_2019 0x142775170
void CodeTasklet::HandleArrayFindStruct(BSBitReader &arArgStream,
                                        bool abReverseFind) {
  ByteCode::Argument arrayArg, destArg, structVarNameArg, elementToFindArg,
      startIndexArg;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(structVarNameArg, arArgStream,
                                         ubLocalVarBitCount,
                                         ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(elementToFindArg, arArgStream,
                                         ubLocalVarBitCount,
                                         ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(startIndexArg, arArgStream,
                                         ubLocalVarBitCount,
                                         ubMemberVarBitCount) &&
       ok;
  Variable structVarNameVar, elementToFindVar, startIndexVar;
  if (ok && ConvertArgument(structVarNameArg, structVarNameVar) &&
      ConvertArgument(elementToFindArg, elementToFindVar) &&
      ConvertArgument(startIndexArg, startIndexVar)) {
    if (TypeInfo(TypeInfo::String) != structVarNameVar.VarType) {
      ErrorLogger &logger = rkErrorLogger;
      SelfLambda lambda = {this};
      ErrorMessage<SelfLambda> error(&BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_vftable, lambda);
      BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &error, 2);
    } else if (TypeInfo(TypeInfo::Integer) != startIndexVar.VarType) {
      ErrorLogger &logger = rkErrorLogger;
      SelfLambda lambda = {this};
      ErrorMessage<SelfLambda> error(&BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_vftable, lambda);
      BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &error, 2);
    } else {
      Variable *parrayVar = 0;
      bool found;
      {
        bool bisState, bisSelf;
        found = GetVarForArgument(arrayArg, bisSelf, bisState, parrayVar);
      }
      if (found) {
        Variable *arrayVar = parrayVar;
        if (arrayVar &&
            arrayVar->VarType.GetRawType() == TypeInfo::ArrayStruct) {
          BSFixedString svarName(BSScript_Variable_AsStringReference(&structVarNameVar));
          StructTypeInfo *info = arrayVar->VarType.GetArrayStructTypeInfo();
          if (info && info->HasVariable(svarName, true)) {
            TypeInfo targetVarType = info->GetVariable(svarName, true);
            bool bsearchForNone = TypeInfo(TypeInfo::None) == elementToFindVar.VarType;
            if (!bsearchForNone && targetVarType != elementToFindVar.VarType) {
              ErrorLogger &logger = rkErrorLogger;
              SelfLambda lambda = {this};
              ErrorMessage<SelfLambda> error(&BSScript_Internal_CachedErrorMessageImpl_lambda_135c095b_vftable, lambda);
              BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &error, 2);
            } else {
              unsigned ivarIndex = info->GetVariableIndex(svarName);
              int found = BSScript_Internal_CodeTasklet_FindArrayElementImpl(this, BSScript_Variable_AsArrayReference(arrayVar),
                                        startIndexVar.GetInt(), abReverseFind,
                                        BSTThreadScrapFunction_bool_cdecl_BSScript_Variable_ctor_lambda_14bc8f35(FindFunc().address(),
                                          FindLambda(&ivarIndex, &bsearchForNone, this, &elementToFindVar).address()));
              SetVariable(destArg, Variable(TypeInfo::Integer, found), false);
            }
          } else {
            NamedLambda lambda = {this, svarName};
            ErrorLogger &logger = rkErrorLogger;
            ErrorMessage<NamedLambda> error(&BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_vftable, lambda);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &error, 2);
          }
        } else {
          ErrorLogger &logger = rkErrorLogger;
          SelfLambda lambda = {this};
          ErrorMessage<SelfLambda> error(&BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_vftable, lambda);
          BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &error, 2);
        }
      }
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_HandleArrayFindStruct

// @f4 0x142777530  bsscript/BSScriptInternalCodeTasklet.cpp:2777
namespace ns_BSScript_Internal_CodeTasklet_ValidateType {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
	BSFixedString();
	BSFixedString(const BSFixedString& arOther);
	~BSFixedString();
	BSFixedString& operator=(const BSFixedString& arOther);

	BSStringPool::Entry* pData;   // +0x00
};

namespace BSScript
{
class IComplexType;
class ObjectTypeInfo;
class Stack;
class StackFrame;
class IVirtualMachine;

namespace Internal
{
class CodeTasklet;
class VirtualMachine;
}

namespace ByteCode
{
class Argument
{
public:
	enum Type
	{
		kLocalVar = 6,
		kMemberVar = 7,
	};

	Type eType;             // +0x00
	char cValBuffer[8];     // +0x04
};
}

class TypeInfo
{
public:
	enum RawType
	{
		NONE = 0x0,
		OBJECT = 0x1,
		STRING = 0x2,
		INT = 0x3,
		FLOAT = 0x4,
		BOOL = 0x5,
		VAR = 0x6,
		STRUCT = 0x7,
		ARRAY_TYPE_START = 0xA,
		ARRAY_OBJECT = 0xB,
		ARRAY_TYPE_MAX = 0x12,
	};

	RawType GetRawType() const;

	bool IsArray() const
	{
		unsigned int uiType = (unsigned int)uData.uiRawType;
		return (uiType >= ARRAY_OBJECT && uiType <= 0x11) || (uiType >= ARRAY_TYPE_MAX && (uData.uiRawType & 1) != 0);
	}

	bool operator!=(const TypeInfo& arOther) const
	{
		return uData.uiRawType != arOther.uData.uiRawType;
	}

	union UData
	{
		RawType eRawType;
		unsigned long long uiRawType;
		IComplexType* pComplexTypeInfo;
	};

	UData uData;   // +0x00
};

class Variable
{
public:
	TypeInfo VarType;               // +0x00
	unsigned long long uiValue;     // +0x08
};

class IFunction
{
public:
	virtual void* DeleteThis(unsigned int auiFlags);
	virtual void F01();
	virtual void F02();
	virtual void F03();
	virtual void F04();
	virtual void F05();
	virtual void F06();
	virtual void F07();
	virtual void F08();
	virtual void F09();
	virtual void F10();
	virtual void F11();
	virtual void F12();
	virtual void F13();
	virtual void F14();
	virtual void F15();
	virtual void F16();
	virtual void F17();
	virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& arName) const;

	long lRefCount;   // +0x08
};

class StackFrame
{
public:
	Stack* pParent;                     // +0x00
	StackFrame* pPreviousFrame;         // +0x08
	IFunction* pOwningFunction;         // +0x10
	ObjectTypeInfo* pOwningObjectType;  // +0x18
	unsigned int uiIP;                  // +0x20
	unsigned int uiUnused;              // +0x24
	Variable kSelf;                     // +0x28
};

class ICachedErrorMessage
{
public:
	const void* __vftable;   // +0x00
};

class ICachedErrorMessage;
}
extern void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* apMessage);   // ICachedErrorMessage::ICachedErrorMessage
extern void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* apMessage);   // ICachedErrorMessage::~ICachedErrorMessage
namespace BSScript
{
class ErrorLogger
{
public:
	enum Severity
	{
		ERR_INFO = 0,
		ERR_WARNING = 1,
		ERR_ERROR = 2,
	};

	template <class T>
	void PostError(const T& arFunc, Severity aeSeverity);

private:
	friend class Internal::CodeTasklet;
	void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

namespace Internal
{
class CachedErrorMessageBase : public ICachedErrorMessage
{
public:
	CachedErrorMessageBase(const void* apVtable)
	{
		BSScript_ICachedErrorMessage_ctor(this);
		__vftable = apVtable;
	}
	~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

template <class F>
class CachedErrorMessageImpl : public CachedErrorMessageBase
{
public:
	CachedErrorMessageImpl(const F& arFunc) : CachedErrorMessageBase(F::GetVtable()), rFunc(arFunc) {}

	const F& rFunc;               // +0x08
	BSFixedString sCachedMsg;     // +0x10
};

}

template <class T>
__forceinline void ErrorLogger::PostError(const T& arFunc, Severity aeSeverity)
{
	PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunc), aeSeverity);
}

namespace Internal
{
class CodeTasklet
{
public:
	bool ValidateType(const ByteCode::Argument& aDestArgument, const TypeInfo& aDestType,
		const TypeInfo& aSourceType, bool abAssignNoneOnMismatch, bool& arbForceNone);

	void* __vftable;                  // +0x00
	long lRefCount;                   // +0x08
	Stack* pStack;                    // +0x10
	VirtualMachine* rkVM;             // +0x18
	ErrorLogger* rkErrorLogger;       // +0x20
	int eResumeReason;                // +0x28
	StackFrame* pTopFrame;            // +0x30
};
}
}

extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_vftable[];
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_vftable[];
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_vftable[];

struct InvalidDestNameCapture
{
	InvalidDestNameCapture(BSScript::Internal::CodeTasklet* apThis, const BSFixedString& arName) : pThis(apThis), svarName(arName) {}
	static const void* GetVtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_vftable; }
	BSScript::Internal::CodeTasklet* pThis;
	BSFixedString svarName;
};

struct AssignErrorNameCapture
{
	AssignErrorNameCapture(BSScript::Internal::CodeTasklet* apThis, const BSFixedString& arName) : pThis(apThis), svarName(arName) {}
	static const void* GetVtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_vftable; }
	BSScript::Internal::CodeTasklet* pThis;
	BSFixedString svarName;
};

struct ForceNoneNameCapture
{
	ForceNoneNameCapture(BSScript::Internal::CodeTasklet* apThis, const BSFixedString& arName) : pThis(apThis), svarName(arName) {}
	static const void* GetVtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_vftable; }
	BSScript::Internal::CodeTasklet* pThis;
	BSFixedString svarName;
};

struct ObjectRef { struct ObjectData { unsigned int uiFlags; BSScript::ObjectTypeInfo* pType; }* pObject; };

extern bool BSScript_Variable_IsNone(const BSScript::Variable* apVariable);   // Variable::IsNone
extern const ObjectRef& BSScript_Variable_AsObjectReference(const BSScript::Variable* apVariable);   // Variable::AsObjectReference
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(BSScript::ObjectTypeInfo* apType, BSFixedString& arName, unsigned int auiIndex);   // ObjectTypeInfo::GetNameForVariable
extern bool BSScript_TypeTraits_TypeMatches(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM);   // TypeTraits<...>::TypeMatches
extern void BSScript_ByteCode_Argument_GetLocalVarIndex(const BSScript::ByteCode::Argument* apArg, unsigned int& aruiIndex);
extern void BSScript_ByteCode_Argument_GetMemberVarIndex(const BSScript::ByteCode::Argument* apArg, unsigned int& aruiIndex);

extern BSFixedString sStateVarNameC_BSScriptInternalCodeTasklet;
extern BSFixedString sSelfVarNameC_BSScriptInternalCodeTasklet;

// src: PC_PDB_2019 0x142777530
bool BSScript::Internal::CodeTasklet::ValidateType(const ByteCode::Argument& aDestArgument, const TypeInfo& aDestType,
	const TypeInfo& aSourceType, bool abAssignNoneOnMismatch, bool& arbForceNone)
{
	bool bResult = true;
	arbForceNone = false;
	if (aSourceType != aDestType)
	{
		BSFixedString svarName;
		TypeInfo::RawType eDestType = aDestType.GetRawType();
		TypeInfo::RawType eSourceType = aSourceType.GetRawType();
		if (eSourceType != TypeInfo::NONE
			|| (!aDestType.IsArray() && eDestType != TypeInfo::OBJECT && eDestType != TypeInfo::STRUCT))
		{
			if (aDestArgument.eType == ByteCode::Argument::kLocalVar)
			{
				IFunction* pFunc = 0;
				unsigned int uivarIndex = 0;
				BSScript_ByteCode_Argument_GetLocalVarIndex(&aDestArgument, uivarIndex);
				IFunction* pSrc = pTopFrame->pOwningFunction;
				if (pSrc)
				{
					pFunc = pSrc;
					_InterlockedIncrement(&pSrc->lRefCount);
				}
				pFunc->GetVarNameForStackIndex(uivarIndex, svarName);
				if (_InterlockedDecrement(&pFunc->lRefCount) == 0)
					pFunc->DeleteThis(1);
			}
			else if (aDestArgument.eType == ByteCode::Argument::kMemberVar)
			{
				unsigned int uivarIndex = 0;
				BSScript_ByteCode_Argument_GetMemberVarIndex(&aDestArgument, uivarIndex);
				switch (uivarIndex)
				{
				case 0:
					svarName = sSelfVarNameC_BSScriptInternalCodeTasklet;
					break;
				case 1:
					svarName = sStateVarNameC_BSScriptInternalCodeTasklet;
					break;
				default:
					{
						Variable& rSelf = pTopFrame->kSelf;
						if (BSScript_TypeTraits_TypeMatches(rSelf, *rkVM) && !BSScript_Variable_IsNone(&rSelf))
							BSScript_ObjectTypeInfo_GetNameForVariable(BSScript_Variable_AsObjectReference(&rSelf).pObject->pType, svarName, uivarIndex - 2);
					}
					break;
				}
			}
		}

		if (eSourceType == TypeInfo::NONE)
		{
			if (!aDestType.IsArray() && eDestType != TypeInfo::OBJECT && eDestType != TypeInfo::STRUCT)
			{
				rkErrorLogger->PostError(InvalidDestNameCapture(this, svarName), ErrorLogger::ERR_WARNING);
			}
		}
		else if (!abAssignNoneOnMismatch)
		{
			rkErrorLogger->PostError(AssignErrorNameCapture(this, svarName), ErrorLogger::ERR_ERROR);
			bResult = false;
		}
		else
		{
			rkErrorLogger->PostError(ForceNoneNameCapture(this, svarName), ErrorLogger::ERR_WARNING);
			arbForceNone = true;
		}
	}
	return bResult;
}
}   // namespace ns_BSScript_Internal_CodeTasklet_ValidateType

// @f4 0x142777850  bsscript/BSScriptInternalCodeTasklet.cpp:2892
namespace ns_BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSStringPool::Entry* pData;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPointer;
};

template <class Sig>
class BSTThreadScrapFunction;

template <class R, class Arg>
class BSTThreadScrapFunction<R(Arg)> {
public:
    struct IFunction {
        virtual ~IFunction();
        virtual void Clone();
        virtual R Invoke(Arg) const = 0;
    };
    uint8_t pad[0x18];
    IFunction* pImpl;

    bool HasTarget() const { return pImpl != 0; }
    R operator()(Arg aArg) const { return pImpl->Invoke(aArg); }
};

extern "C" void* const BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_vftable[];
extern "C" void* const BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_vftable[];

namespace BSScript {
    namespace ByteCode {
        class Argument;
    }

    namespace Internal {
        class CodeTasklet;
    }

    class Object {
    public:
        uint8_t pad00[0x10];
        BSFixedString currentState;
    };

    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kObject = 1,
            kString = 2
        };
        uint64_t rawType;
        RawType GetRawType() const;
    };

    class Variable {
        friend class Internal::CodeTasklet;
    public:
        TypeInfo varType;
        uint64_t value;

        const BSTSmartPointer<Object>& AsObjectReference() const;
        const BSFixedString& AsStringReference() const;
        bool IsNone() const;
        void SetToNone();

    private:
        void Assign(const Variable& arOther);
    };

    class ICachedErrorMessage {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    class ErrorLogger {
    public:
        enum Severity {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        struct __declspec(novtable) CachedMsgBase : public ICachedErrorMessage {
            CachedMsgBase(const void* apVtbl) {
                *reinterpret_cast<const void**>(this) = apVtbl;
            }
        };

        struct __declspec(novtable) CachedMsg : public CachedMsgBase {
            const void* pClosure;
            BSFixedString kCachedString;
            CachedMsg(const void* apVtbl, const void* apClosure)
                : CachedMsgBase(apVtbl), pClosure(apClosure) {}
        };

        template <class T>
        void PostError(const void* apVtbl, const T& arFunc, Severity aeSeverity) {
            CachedMsg kMsg(apVtbl, &arFunc);
            PostCachedError(kMsg, aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMsg, Severity aeSeverity);
    };

    class StackFrame {
    public:
        uint8_t pad00[0x28];
        Variable kSelf;
    };

    namespace Internal {
        class CodeTasklet {
        public:
            uint8_t pad00[0x20];
            ErrorLogger* pErrorLogger;
            uint8_t pad28[0x08];
            StackFrame* pTopFrame;

        private:
            bool GetVarForArgument(
                const ByteCode::Argument& arArg,
                bool& arbIsSelf,
                bool& arbIsState,
                Variable*& arpVar) const;

            bool ValidateType(
                const ByteCode::Argument& arArg,
                const TypeInfo& arDestType,
                const TypeInfo& arSrcType,
                bool abFlag,
                bool& arbSetToNone);

            bool SetVariable(
                const ByteCode::Argument& arArg,
                const Variable& arValue,
                bool abFlag,
                const BSTThreadScrapFunction<Variable*(Variable&)>& arTransformFunc,
                const BSTThreadScrapFunction<void(Variable&)>& arPreFunc,
                const BSTThreadScrapFunction<void(Variable&)>& arPostFunc);
        };
    }
}

struct TaskletClosure {
    BSScript::Internal::CodeTasklet* pThis;
    TaskletClosure(BSScript::Internal::CodeTasklet* apThis) : pThis(apThis) {}
};

// Sets a script variable on a CodeTasklet with pre/transform/post hooks, state handling, and type validation.
// src: PC_PDB_2019 0x142777850
bool BSScript::Internal::CodeTasklet::SetVariable(
    const ByteCode::Argument& aDestArgument,
    const Variable& aNewValue,
    bool aAssignNoneOnMismatch,
    const BSTThreadScrapFunction<Variable*(Variable&)>& aGetDestVar,
    const BSTThreadScrapFunction<void(Variable&)>& arPreFunc,
    const BSTThreadScrapFunction<void(Variable&)>& aUnlockFunc)
{
    Variable* ptarget = 0;
    bool isSelf = false;
    bool isState = false;

    bool bSuccess = GetVarForArgument(aDestArgument, isSelf, isState, ptarget);
    Variable* pVar = ptarget;
    Variable* pOrigVar = ptarget;

    const BSTThreadScrapFunction<void(Variable&)>& rPreFunc = arPreFunc;
    if (pVar && rPreFunc.HasTarget()) {
        rPreFunc(*pVar);
    }

    if (bSuccess && pVar && aGetDestVar.HasTarget()) {
        pVar = aGetDestVar(*pVar);
        bSuccess = (pVar != 0);
    }

    if (isSelf) {
        pErrorLogger->PostError(BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_vftable, TaskletClosure(this), ErrorLogger::kError);
        bSuccess = false;
    } else if (isState) {
        const BSTSmartPointer<Object>& rObj = pTopFrame->kSelf.AsObjectReference();
        if (rObj.pPointer) {
            if (aNewValue.varType.GetRawType() == TypeInfo::kString) {
                rObj.pPointer->currentState = aNewValue.AsStringReference();
            } else {
                pErrorLogger->PostError(BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_vftable, TaskletClosure(this), ErrorLogger::kError);
                bSuccess = false;
            }
        }
    }

    if (bSuccess && pVar) {
        bool bSetToNone = false;
        bSuccess = ValidateType(aDestArgument, pVar->varType, aNewValue.varType, aAssignNoneOnMismatch, bSetToNone);
        if (bSuccess) {
            if (bSetToNone || aNewValue.IsNone()) {
                pVar->SetToNone();
            } else {
                pVar->Assign(aNewValue);
            }
        }
    }

    if (pOrigVar && aUnlockFunc.HasTarget()) {
        aUnlockFunc(*pOrigVar);
    }

    return bSuccess;
}
}   // namespace ns_BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet

// @f4 0x142777b10  bsscript/BSScriptInternalCodeTasklet.cpp:2989
namespace ns_BSScript_Internal_CodeTasklet_CastAndSetVariable {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {

class Stack;

class Object {
public:
    uint64_t unk00;
    uint64_t unk08;
    BSFixedString sCurrentState;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2
    };

    TypeInfo() : uiRawType(0) {}
    TypeInfo(RawType aeType) : uiRawType(0) {
        eRawType = aeType;
    }

    RawType GetRawType() const;

    union {
        uint64_t uiRawType;
        RawType eRawType;
    };
};

class Variable {
public:
    ~Variable() {
        Cleanup();
    }

    Variable& operator=(Variable&& arOther) {
        TypeInfo tempType = arOther.VarType;
        arOther.VarType = VarType;
        VarType = tempType;

        uint64_t tempVal = arOther.uiValue;
        arOther.uiValue = uiValue;
        uiValue = tempVal;
        return *this;
    }

    const BSFixedString& AsStringReference() const;
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

    TypeInfo VarType;
    uint64_t uiValue;

private:
    void Cleanup();
};

class StackFrame {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Variable kSelf;
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}

    T kMessage;
    BSFixedString sCachedMessage;
};

class VirtualMachine;
class IFuncCallQuery {
public:
    virtual ~IFuncCallQuery();
    uint32_t uiRefCount;
};

}  // namespace Internal

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    template <class T>
    void PostError(T aMessage, Severity aeSeverity) {
        Internal::CachedErrorMessageImpl<T> kCached(aMessage);
        PostCachedError(kCached, aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

void FormatError(Stack* apStack, const char* apMessage, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

namespace ByteCode {

class Argument {
public:
    enum Type {
        kInvalid = 0
    };

    Type kType;
    char cValBuffer[8];
};

}  // namespace ByteCode

namespace Internal {

class CodeTasklet : public IFuncCallQuery {
public:
    enum ResumeReason {
        kNotResuming = 0
    };

    Stack* pStack;
    VirtualMachine& rkVM;
    ErrorLogger& rkErrorLogger;
    ResumeReason eResumeReason;
    StackFrame* pTopFrame;
    unsigned int uiFrameMemoryPage;
    unsigned char ubJumpBitCount;
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

private:
    bool GetVarForArgument(
        const ByteCode::Argument& arArgument,
        bool& arbIsSelf,
        bool& arbIsState,
        Variable*& arpVariable) const;

    Variable CastVariable(
        const TypeInfo& arDestType,
        const Variable& arValue,
        bool abAllowAutoCast) const;

    bool CastAndSetVariable(
        const ByteCode::Argument& arDestArgument,
        const Variable& akNewValue);
};

// src: PC_PDB_2019 0x142777b10
bool CodeTasklet::CastAndSetVariable(
    const ByteCode::Argument& arDestArgument,
    const Variable& akNewValue) {
    Variable* ktarget = 0;
    bool bisState;
    bool bSuccess;
    bool bWasSelf;
    {
        bool bisSelf = false;
        bisState = false;
        bSuccess = GetVarForArgument(arDestArgument, bisSelf, bisState, ktarget);
        bWasSelf = bisSelf;
    }
    if (bWasSelf) {
        char serrorText[1024];
        FormatError(
            pStack,
            "Self variable is read-only, cannot assign a value to it",
            ErrorLogger::kError,
            serrorText,
            sizeof(serrorText));
        rkErrorLogger.PostError(serrorText, ErrorLogger::kError);
        bSuccess = false;
    } else {
        if (bisState) {
            const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spSelf = pTopFrame->kSelf.AsObjectReference();
            if (spSelf.pPtr) {
                Variable kcastedValue = CastVariable(TypeInfo(TypeInfo::kString), akNewValue, false);
                if (kcastedValue.VarType.GetRawType() == TypeInfo::kString) {
                    spSelf.pPtr->sCurrentState = kcastedValue.AsStringReference();
                }
            }
        }

        if (bSuccess && ktarget) {
            Variable& rTarget = *ktarget;
            rTarget = CastVariable(rTarget.VarType, akNewValue, false);
        }
    }

    return bSuccess;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_CastAndSetVariable

// @f4 0x142778980  bsscript/BSScriptInternalCodeTasklet.cpp:3280
namespace ns_BSScript_Internal_CodeTasklet_VarIsType {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(this->data)[aIndex]; }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (apPtr) RefManager<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr) { if (aOther.pPtr) RefManager<T>::Acquire(aOther.pPtr); }
    ~BSTSmartPointer() { T* pObject = pPtr; if (pObject) RefManager<T>::Release(pObject); }
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther) { if (aOther.pPtr != pPtr) { T* pOld = pPtr; pPtr = aOther.pPtr; if (pPtr) RefManager<T>::Acquire(pPtr); if (pOld) RefManager<T>::Release(pOld); } return *this; }
    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

namespace BSScript {

class IComplexType;
class ObjectTypeInfo;
class Object;

class TypeInfo {
public:
    enum RawType : uint32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kNoneArray = 11,
        kVarArray = 17,
        kComplexBase = 18,
    };

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;

    // src: reasoned (raw arrays 11..17; complex types flag an array with bit 0)
    bool IsArray() const
    {
        if (uData.eRawType >= kNoneArray && uData.eRawType <= kVarArray)
            return true;
        return uData.eRawType >= kComplexBase && (uData.uiRaw & 1) != 0;
    }

    union {
        RawType eRawType;
        IComplexType* pComplexType;
        uint64_t uiRaw;
    } uData;
};

class Variable {
public:
    ~Variable() { Cleanup(); }

    Variable AsVar() const;
    const BSTSmartPointer<Object>& AsObjectReference() const;
    const BSTSmartPointer<class Array>& AsArrayReference() const;

    TypeInfo VarType;
    uint64_t uiValue;

private:
    void Cleanup();
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
};

class ObjectTypeInfo : public IComplexType {
public:
    void* sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

namespace Internal {

class VirtualMachine {
public:
    bool CanCastObject(const BSTSmartPointer<ObjectTypeInfo>& aTargetType, const BSTSmartPointer<Object>& aSourceObj) const;
};

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    virtual ~IFuncCallQuery();
};

class CodeTasklet : public IFuncCallQuery {
private:
    bool VarIsType(const TypeInfo& aTargetType, const Variable& aSource) const;

public:
    void* pStack;
    VirtualMachine& rkVM;
};

// src: PC_PDB_2019 0x142778980
bool CodeTasklet::VarIsType(const TypeInfo& aTargetType, const Variable& aSource) const
{
    bool bResult = aSource.VarType.uData.uiRaw == aTargetType.uData.uiRaw;
    if (!bResult) {
        TypeInfo::RawType eSourceType = aSource.VarType.GetRawType();
        if (eSourceType == TypeInfo::kVar) {
            bResult = VarIsType(aTargetType, aSource.AsVar());
        } else if (aSource.VarType.IsArray() && aTargetType.IsArray()) {
            BSTSmartPointer<Array> spArray(aSource.AsArrayReference());
            if (spArray.pPtr) {
                spArray.pPtr->ElementsLock.Lock();
                if (spArray.pPtr->ElementsA.QSize() > 0) {
                    bResult = true;
                    TypeInfo elementType = aTargetType;
                    if (elementType.IsArray()) {
                        if (elementType.uData.eRawType >= TypeInfo::kComplexBase)
                            elementType.uData.uiRaw &= ~1ull;
                        else {
                            TypeInfo::RawType eElementRawType = elementType.uData.eRawType;
                            if (eElementRawType >= TypeInfo::kNoneArray && eElementRawType <= TypeInfo::kVarArray)
                                eElementRawType = TypeInfo::RawType(eElementRawType - 10);
                            elementType.uData.eRawType = eElementRawType;
                        }
                    }
                    for (uint32_t i = 0; bResult && i < spArray.pPtr->ElementsA.QSize(); ++i)
                        bResult = VarIsType(elementType, spArray.pPtr->ElementsA[i]);
                }
                spArray.pPtr->ElementsLock.Unlock();
            }
        } else if (aTargetType.GetRawType() == TypeInfo::kObject) {
            bResult = eSourceType == TypeInfo::kNone;
            if (!bResult && eSourceType == TypeInfo::kObject) {
                BSTSmartPointer<ObjectTypeInfo> ptargetObjType(aTargetType.GetObjectTypeInfo());
                const BSTSmartPointer<Object>& spSourceObj = aSource.AsObjectReference();
                if (spSourceObj.pPtr) {
                    bResult = rkVM.CanCastObject(ptargetObjType, spSourceObj);
                } else {
                    BSTSmartPointer<ObjectTypeInfo> spSourceType(aSource.VarType.GetObjectTypeInfo());
                    BSTSmartPointer<ObjectTypeInfo> spCurrent(spSourceType);
                    while (!bResult && spCurrent.pPtr) {
                        bResult = spCurrent.pPtr == ptargetObjType.pPtr;
                        spCurrent = spCurrent.pPtr->pParentTypeInfo;
                    }
                    spCurrent = ptargetObjType;
                    while (!bResult && spCurrent.pPtr) {
                        bResult = spCurrent.pPtr == spSourceType.pPtr;
                        spCurrent = spCurrent.pPtr->pParentTypeInfo;
                    }
                }
            }
        } else if (aTargetType.GetRawType() == TypeInfo::kStruct) {
            bResult = eSourceType == TypeInfo::kNone;
        }
    }
    return bResult;
}

}

}
}   // namespace ns_BSScript_Internal_CodeTasklet_VarIsType

// @f4 0x142779240  bsscript/BSScriptInternalCodeTasklet.cpp:3480
namespace ns_BSScript_Internal_CodeTasklet_GetVarForArgument {
class BSFixedString {
public:
  const char *entry;
  BSFixedString();
  ~BSFixedString();
};
namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

namespace BSScript {
class Variable {
public:
  size_t type, value;
};
class Object {
public:
  char objectData[48];
  Variable variables[1];
};
class ErrorLogger;
class Stack;
class StackFrame {
public:
  Stack *pStack;
  char frameState[32];
  Variable self;
};
namespace ByteCode {
class Argument {
public:
  enum Type { Identifier = 1, Local = 6, Member = 7 };
  Type kType;
};
} // namespace ByteCode
namespace Internal {
class CodeTasklet {
public:
  char queryState[16];
  Stack *pStack;
  void *rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  bool GetVarForArgument(const ByteCode::Argument &akArg, bool &arbIsSelfVar,
                         bool &arbIsStateVar, Variable *&arpVariable) const;
};
} // namespace Internal
} // namespace BSScript
extern void BSScript_ByteCode_Argument_GetLocalVarIndex(const void *self, unsigned int &auiIndex);
extern void *BSScript_Stack_GetStackFrameVariable(void *self, void *apFrame, unsigned int auiIndex,
                           unsigned int auiPageHint);
extern void BSScript_ByteCode_Argument_GetMemberVarIndex(const void *self, unsigned int &auiIndex);
extern bool BSScript_TypeTraits_TypeMatches(void *akVar, void *arVM);
extern bool BSScript_Variable_IsNone(void *self);
extern void *BSScript_Variable_AsObjectReference(void *self);
extern void BSScript_FormatError_Stack(void *apStack, char const *asText, int aeSeverity,
                          char *apOut, unsigned int auiStringSize);
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void *self,
                          const BSScript::ICachedErrorMessage &aErrorFunctor,
                          int aeSeverity);
extern void BSScript_ByteCode_Argument_GetVarName(const void *self, class BSFixedString &arsVar);
extern char const *BSFixedString_QString(BSFixedString const *self);
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 0x142779240
bool CodeTasklet::GetVarForArgument(const ByteCode::Argument &akArg,
                                    bool &arbIsSelfVar, bool &arbIsStateVar,
                                    Variable *&arpVariable) const {
  bool success = false;
  arbIsSelfVar = false;
  arbIsStateVar = false;
  if (akArg.kType == ByteCode::Argument::Local) {
    unsigned uivarIndex = 0;
    BSScript_ByteCode_Argument_GetLocalVarIndex(&akArg, uivarIndex);
    arpVariable = static_cast<Variable *>(BSScript_Stack_GetStackFrameVariable(
        pTopFrame->pStack, pTopFrame, uivarIndex, uiFrameMemoryPage));
    success = true;
  } else if (akArg.kType == ByteCode::Argument::Member) {
    unsigned uivarIndex = 0;
    BSScript_ByteCode_Argument_GetMemberVarIndex(&akArg, uivarIndex);
    switch (uivarIndex) {
    case 0:
      arpVariable = &pTopFrame->self;
      arbIsSelfVar = true;
      success = true;
      break;
    case 1:
      if (*static_cast<Object **>(BSScript_Variable_AsObjectReference(&pTopFrame->self))) {
        arpVariable = 0;
        arbIsStateVar = true;
        success = true;
      } else {
        char serrorText[1024];
        BSScript_FormatError_Stack(pStack, "Static functions cannot set state", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, msg, 2);
      }
      break;
    default:
      Variable &self = pTopFrame->self;
      if (BSScript_TypeTraits_TypeMatches(&self, rkVM) && !BSScript_Variable_IsNone(&self)) {
        Object *obj = *static_cast<Object **>(BSScript_Variable_AsObjectReference(&self));
        arpVariable = &obj->variables[uivarIndex - 2];
        success = true;
      } else {
        char serrorText[1024];
        BSScript_FormatError_Stack(pStack, "Static functions cannot set member variables", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, msg, 2);
      }
      break;
    }
  } else if (akArg.kType == ByteCode::Argument::Identifier) {
    BSFixedString svarName;
    BSScript_ByteCode_Argument_GetVarName(&akArg, svarName);
    char serror[1024], serrorText[1024];
    BSsprintf_char_uint64(serror, sizeof serror,
                  "Attempting to manipulate variable \"%s\" was not "
                  "successfully looked up",
                  BSFixedString_QString(&svarName));
    BSScript_FormatError_Stack(pStack, serror, 2, serrorText, sizeof serrorText);
    ErrorLogger &logger = rkErrorLogger;
    CachedErrorMessageImpl<char *> msg(serrorText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, msg, 2);
  }
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_GetVarForArgument

// @f4 0x142779830  bsscript/BSScriptInternalCodeTasklet.cpp:3614
namespace ns_BSScript_Internal_CodeTasklet_GetStructVariable {
// BSScript::Internal::CodeTasklet::GetStructVariable: clears the out pointer, then, when the variable holds a
// struct that has a member named asVarName, points arpVariable at that member's Variable inside the struct and
// returns true. A variable that is not a struct, an unknown member name or a none struct posts an error (kError).
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_...>'s vtables cannot bind by name (VC2012 lambda hashes depend on the source
// path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable / BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable / BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable as the vptr
// (user OK 2026-12-03).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSIntrusiveRefCounted {
public:
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class StructTypeInfo {
public:
    unsigned int GetVariableIndex(const BSFixedString& asVarName) const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };
    RawType GetRawType() const;
    StructTypeInfo* GetStructTypeInfo() const;

    unsigned __int64 uiData;
};

class Struct;

class Variable {
public:
    const BSTSmartPointer<Struct>& AsStructReference() const;

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08
};

class Struct : public BSIntrusiveRefCounted {
public:
    ~Struct();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSSpinLock StructLock;                          // 04
    void* spType;                                   // 10
    bool bConstructed;                              // 18
    bool bValid;                                    // 19
    Variable Variables[1];                          // 20
};

class Stack;
class StackFrame;

namespace Internal {
class VirtualMachine;

class CodeTasklet {
public:
    virtual ~CodeTasklet();
private:
    bool GetStructVariable(Variable& arStructVar, const BSFixedString& asVarName, Variable*& arpVariable) const;

    unsigned int uiRefCount;               // 08
    Stack* pStack;                         // 10
    VirtualMachine& rkVM;                  // 18
    ErrorLogger& rkErrorLogger;            // 20
    unsigned int eResumeReason;            // 28
    StackFrame* pTopFrame;                 // 30
    unsigned int uiFrameMemoryPage;        // 38
    unsigned char ubJumpBitCount;          // 3c
    unsigned char ubLocalVarBitCount;      // 3d
    unsigned char ubMemberVarBitCount;     // 3e
    unsigned int uiInstructionDataBitCount;   // 40
    const void* pInstructionDataStart;     // 48
};
}
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable[];   // vtable of CachedErrorMessageImpl<lambda_db105bbcf6b344a998e2a712c4aaf918>
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable[];   // vtable of CachedErrorMessageImpl<lambda_df72233bb555817fc5d61a5aef375967>
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable[];   // vtable of CachedErrorMessageImpl<lambda_55b0c554b1350278029c169d86615681>

namespace BSScript {
namespace Internal {
// the none-struct lambda's closure: [this]
struct GetStructVariableNoneClosure {
    GetStructVariableNoneClosure(const CodeTasklet* apThis) : pThis(apThis) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_vftable; }

    const CodeTasklet* pThis;
};

// the unknown-member lambda's closure: [&pstructTypeInfo, &asVarName, this]
struct GetStructVariableNameClosure {
    GetStructVariableNameClosure(StructTypeInfo*& arpstructTypeInfo, const BSFixedString& arVarName, const CodeTasklet* apThis)
        : pstructTypeInfo(arpstructTypeInfo), asVarName(arVarName), pThis(apThis) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_vftable; }

    StructTypeInfo*& pstructTypeInfo;
    const BSFixedString& asVarName;
    const CodeTasklet* pThis;
};

// the not-a-struct lambda's closure: [this]
struct GetStructVariableTypeClosure {
    GetStructVariableTypeClosure(const CodeTasklet* apThis) : pThis(apThis) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_vftable; }

    const CodeTasklet* pThis;
};

// src: PC_PDB_2019 0x142779830
bool CodeTasklet::GetStructVariable(Variable& arStructVar, const BSFixedString& asVarName, Variable*& arpVariable) const {
    bool bResult = false;
    arpVariable = 0;
    if (arStructVar.VarType.GetRawType() == TypeInfo::kStruct) {
        StructTypeInfo* pstructTypeInfo = arStructVar.VarType.GetStructTypeInfo();
        unsigned int uiIndex = pstructTypeInfo->GetVariableIndex(asVarName);
        if (uiIndex != static_cast<unsigned int>(-1)) {
            BSTSmartPointer<Struct> spStruct(arStructVar.AsStructReference());
            if (spStruct) {
                arpVariable = &spStruct->Variables[uiIndex];
                bResult = true;
            } else {
                rkErrorLogger.PostError(GetStructVariableNoneClosure(this), ErrorLogger::kError);
            }
        } else {
            rkErrorLogger.PostError(GetStructVariableNameClosure(pstructTypeInfo, asVarName, this), ErrorLogger::kError);
        }
    } else {
        rkErrorLogger.PostError(GetStructVariableTypeClosure(this), ErrorLogger::kError);
    }
    return bResult;
}
}
}
}   // namespace ns_BSScript_Internal_CodeTasklet_GetStructVariable

// @f4 0x142779a30  bsscript/BSScriptInternalCodeTasklet.cpp:3670
namespace ns_BSScript_Internal_CodeTasklet_IsTrue {
// src: PC_PDB_2019 0x142779a30

class BSFixedString {
public:
    static const BSFixedString& QEmptyString();
    const char* data;
    bool operator!=(const BSFixedString& rhs) const { return data != rhs.data; }
};


extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct MemoryManagerHelper : public MemoryManager {
    static __forceinline void Free(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {

class Object;
class Struct;

class Array {
public:
    volatile long refCount;
    uint8_t unk04[0x0c];
    BSSpinLock elementsLock;
    void* elements;
    uint64_t unk20;
    uint32_t size;

    ~Array();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~Array();
            MemoryManagerHelper::Free(this);
        }
    }
};

} // namespace BSScript

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    ~BSTSmartPointer() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    RawType GetRawType() const;
    bool IsArray() const {
        uint32_t t = static_cast<uint32_t>(data.rawType);
        return (t >= 11 && t <= 17) || (t >= 18 && (t & 1) != 0);
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    ~Variable() { Cleanup(); }

    const BSTSmartPointer<Object>& AsObjectReference() const;
    const BSTSmartPointer<Struct>& AsStructReference() const;
    const BSFixedString& AsStringReference() const;
    const BSTSmartPointer<Array>& AsArrayReference() const;
    Variable AsVar() const;

    __forceinline int32_t GetInt() const { return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0; }
    __forceinline float GetFloat() const { return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f; }
    __forceinline bool GetBool() const { return (varType.GetRawType() == TypeInfo::kBool) ? (value.u != 0) : false; }

private:
    void Cleanup();
};

namespace Internal {

static __forceinline float abs_f(float x) {
    return (x >= 0.0f) ? x : -x;
}

class CodeTasklet {
private:
    bool IsTrue(const Variable& var) const;
};

bool CodeTasklet::IsTrue(const Variable& aVariable) const
{
    bool result = false;
    if (aVariable.varType.IsArray()) {
        BSTSmartPointer<Array> arr(aVariable.AsArrayReference());
        result = (arr.ptr != 0);
        if (result) {
            arr.ptr->elementsLock.Lock();
            result = (arr.ptr->size > 0);
            arr.ptr->elementsLock.Unlock();
        }
    } else {
    switch (aVariable.varType.GetRawType()) {
    case TypeInfo::kObject:
        result = (aVariable.AsObjectReference().ptr != 0);
        break;
    case TypeInfo::kStruct:
        result = (aVariable.AsStructReference().ptr != 0);
        break;
    case TypeInfo::kString: {
        const BSFixedString& str = aVariable.AsStringReference();
        result = (str != BSFixedString::QEmptyString());
        break;
    }
    case TypeInfo::kInt:
        result = (aVariable.GetInt() != 0);
        break;
    case TypeInfo::kFloat: {
        float f = aVariable.GetFloat();
        result = (abs_f(f) >= 0.0001f);
        break;
    }
    case TypeInfo::kBool:
        result = aVariable.GetBool();
        break;
    case TypeInfo::kVar: {
        Variable internalVar = aVariable.AsVar();
        result = IsTrue(internalVar);
        break;
    }
    default:
        break;
    }
    }
    return result;
}

} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_IsTrue

// @f4 0x14277a240  bsscript/BSScriptInternalCodeTasklet.cpp:3894
namespace ns_BSScript_Internal_CodeTasklet_FindArrayElementImpl {
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_vftable;

class BSFixedString {
public:
  const char *pString;
  BSFixedString();
  ~BSFixedString();
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  operator bool() const { return pPtr != 0; }
  T *operator->() const { return pPtr; }
  T &operator*() const { return *pPtr; }
  T *get() const { return pPtr; }
};

template <class F> class BSTThreadScrapFunction {
public:
  std::function<F> Functor;
  template <class A> bool operator()(const A &arg) const { return Functor(arg); }
};

namespace BSScript {
class Variable {
public:
  size_t VarType;
  unsigned __int64 uiValue;
};

class Array {
public:
  unsigned uiRefCount;
  size_t ElementType;
  BSSpinLock ElementsLock;
  BSTArrayHeapAllocator ElementsAllocator;
  BSTArrayBase ElementsBase;
  Variable &operator[](unsigned i) const {
    Variable *pdata = static_cast<Variable *>(ElementsAllocator.data);
    return pdata[i];
  }
  unsigned size() const { return ElementsBase.size; }
};

// The array's scoped element lock: holds the array only when there was one to lock.
struct ArrayAutoLock {
  Array *pArray;
  ArrayAutoLock(const BSTSmartPointer<Array> &aspArray) : pArray(0) {
    if (aspArray.pPtr) {
      pArray = aspArray.pPtr;
      pArray->ElementsLock.Lock();
    }
  }
  ~ArrayAutoLock() {
    if (pArray)
      pArray->ElementsLock.Unlock();
  }
};

class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
class CodeTasklet;
}

class ErrorLogger {
public:
  enum Severity { Info, Warning, Error, Fatal };

private:
  friend class Internal::CodeTasklet;
  void PostCachedError(const ICachedErrorMessage &aErrorFunctor,
                       Severity aeSeverity);
};

namespace Internal {
class VirtualMachine;
class Stack;
class StackFrame;

// Q14: stand-in for CachedErrorMessageImpl<lambda_59e0bd90...>: the lambda's
// generated functions cannot be built, so the vptr is stored by address.
class __declspec(novtable) CachedLambdaErrorMessageBase : public ICachedErrorMessage {
public:
  CachedLambdaErrorMessageBase() {
    *reinterpret_cast<const void **>(this) = &BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_vftable;
  }
};

template <class T>
class __declspec(novtable) CachedLambdaErrorMessage
    : public CachedLambdaErrorMessageBase {
  const T *pFunctor;
  BSFixedString sCache;

public:
  explicit CachedLambdaErrorMessage(const T &aFunctor) : pFunctor(&aFunctor) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};

class CodeTasklet {
public:
  char queryState[16];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;

  int FindArrayElementImpl(
      const BSTSmartPointer<Array> &aspArray, int aStartIndex,
      bool aReverseFind,
      BSTThreadScrapFunction<bool(const Variable &)> aIsTarget);
};

// Q14: the lambda's captures ([&] in the game's source).
struct FindArrayElementCaptures {
  int *pStartIndex;
  bool *pReverseFind;
  const BSTSmartPointer<Array> *pspArray;
  CodeTasklet *pThis;
};

// src: PC_PDB_2019 0x14277a240
int CodeTasklet::FindArrayElementImpl(
    const BSTSmartPointer<Array> &aspArray, int aStartIndex, bool aReverseFind,
    BSTThreadScrapFunction<bool(const Variable &)> aIsTarget) {
  int iresult = -1;
  if (aspArray) {
    ArrayAutoLock lock(aspArray);
    if (aspArray->size() != 0) {
      if (aReverseFind && aStartIndex == -1)
        aStartIndex = aspArray->size() - 1;
      if (aStartIndex >= 0 && static_cast<unsigned>(aStartIndex) < aspArray->size()) {
        int iindex = aStartIndex;
        while (iresult < 0 &&
               (aReverseFind ? iindex >= 0 : static_cast<unsigned>(iindex) < aspArray->size())) {
          if (aIsTarget((*aspArray)[iindex]))
            iresult = iindex;
          if (aReverseFind)
            --iindex;
          else
            ++iindex;
        }
      } else {
        ErrorLogger &logger = rkErrorLogger;
        FindArrayElementCaptures captures = {&aStartIndex, &aReverseFind, &aspArray, this};
        CachedLambdaErrorMessage<FindArrayElementCaptures> error(captures);
        logger.PostCachedError(error, ErrorLogger::Error);
      }
    }
  }
  return iresult;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_CodeTasklet_FindArrayElementImpl

// @f4 0x14277a420  bsscript/BSScriptInternalCodeTasklet.cpp:3944
namespace ns_BSScript_Internal_CodeTasklet_SetupFromStack {
class BSBitReader {
public:
    void SetPosition(const void* apBase, uint32_t auiBitOffset)
    {
        uint64_t uiWord = static_cast<uint64_t>(auiBitOffset) >> 6;
        uint64_t uiBit = auiBitOffset & 0x3F;
        pPtr = reinterpret_cast<const uint64_t*>(apBase) + uiWord;
        uiBitOffset = uiBit;
    }

    const uint64_t* pPtr;
    uint64_t uiBitOffset;
};

namespace BSScript {

class StackFrame;

class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;

    uint8_t pad00[0x60];
    StackFrame* pTopFrame;
};

struct ByteCodeChunk {
    uint32_t uiInstructionDataBitCount;
    uint8_t ubJumpBitCount;
    uint8_t pad05;
    uint8_t ubLocalVarBitCount;
    uint8_t ubMemberVarBitCount;
    const void* pInstructionDataStart;
};

class IFunction {
public:
    virtual ~IFunction();

    volatile long uiRefCount;
    uint8_t pad0C[0x3C];
    ByteCodeChunk kByteCode;
};

class StackFrame {
public:
    uint8_t pad00[0x10];
    IFunction* pFunction;
    uint8_t pad18[8];
    uint32_t uiIP;
    uint8_t pad24[0x18];
    uint8_t ucValid;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    Stack* pStack;
    uint8_t pad18[0x18];
    StackFrame* pTopFrame;
    uint32_t uiFrameMemoryPage;
    uint8_t ubJumpBitCount;
    uint8_t ubLocalVarBitCount;
    uint8_t ubMemberVarBitCount;
    uint8_t pad3F;
    uint32_t uiInstructionDataBitCount;
    uint32_t pad44;
    const void* pInstructionDataStart;

    void SetupFromStack(BSBitReader& arOutInstructionStream);
};

}  // namespace Internal
}  // namespace BSScript

template <class T>
class SmartPtr {
public:
    SmartPtr() : m_ptr(0) {}
    ~SmartPtr()
    {
        if (m_ptr && _InterlockedDecrement(&m_ptr->uiRefCount) == 0)
            delete m_ptr;
    }
    SmartPtr& operator=(T* apPtr)
    {
        if (apPtr) {
            m_ptr = apPtr;
            _InterlockedIncrement(&apPtr->uiRefCount);
        }
        return *this;
    }

    T* m_ptr;
};

// src: PC_PDB_2019 0x14277a420
void BSScript::Internal::CodeTasklet::SetupFromStack(BSBitReader& arOutInstructionStream)
{
    SmartPtr<IFunction> pFunction;

    pInstructionDataStart = 0;
    ubJumpBitCount = 0;
    ubLocalVarBitCount = 0;
    ubMemberVarBitCount = 0;
    uiInstructionDataBitCount = 0;
    uiFrameMemoryPage = 0;

    StackFrame* pFrame = pStack->pTopFrame;
    if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
        pTopFrame = pFrame;
    else
        pTopFrame = pFrame;

    if (pFrame == 0 || pFrame->ucValid == 0)
        return;

    pFunction = pFrame->pFunction;

    IFunction* pCodeFunction = pFunction.m_ptr;
    if (pCodeFunction) {
        ByteCodeChunk* pCode = &pCodeFunction->kByteCode;
        if (pCode) {
            const void* pData = pCode->pInstructionDataStart;
            pInstructionDataStart = pData;
            if (pData) {
                ubJumpBitCount = pCode->ubJumpBitCount;
                ubLocalVarBitCount = pCode->ubLocalVarBitCount;
                ubMemberVarBitCount = pCode->ubMemberVarBitCount;
                uiInstructionDataBitCount = pCode->uiInstructionDataBitCount;

                BSBitReader kReader;
                kReader.pPtr = reinterpret_cast<const uint64_t*>(pData) + (pTopFrame->uiIP >> 6);
                kReader.uiBitOffset = pTopFrame->uiIP & 0x3f;
                arOutInstructionStream = kReader;
            }
        }
    }

    uiFrameMemoryPage = pStack->GetPageForFrame(pTopFrame);
}
}   // namespace ns_BSScript_Internal_CodeTasklet_SetupFromStack

// @f4 0x142786160  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_GetErrorMsg {
// BSFixedString: a pooled engine string, one pointer wide (the game's own constructor and assignment are called).
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	const char* m_data;
};

// A function-local static empty string, guarded by hand: the string, then its guard word.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern int BSFixedString_QEmptyString_local_static_guard;

void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*a_function)());

struct CodeTasklet
{
	void* m_unk00;
	void* m_unk08;
	void* pStack;
};

struct ScriptOwner
{
	CodeTasklet* m_context;
};

void BSScript_FormatError_Stack(void* a_source, const char* a_message, int a_kind, char* a_buffer, int a_bufferSize);
void BSFixedString_operator_assign(void* a_result, BSFixedString* a_value);

// The value it describes: when its name is still the empty string, it is set to an error text for a comparison of
// Boolean values. Then the result is built from the name.
struct BooleanComparisonError
{
	void* m_unk00;
	ScriptOwner* m_owner;
	BSFixedString m_name;

	void BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_GetErrorMsg(void* a_result);
};

void BooleanComparisonError::BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_GetErrorMsg(void* arMessage)
{
	if (!(BSFixedString_QEmptyString_local_static_guard & 1))
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		new (&BSFixedString_QEmptyString_empty) BSFixedString("");
		atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
	}

	if (m_name.m_data == BSFixedString_QEmptyString_empty.m_data)
	{
		char buffer[1024];
		BSScript_FormatError_Stack(m_owner->m_context->pStack, "Boolean values cannot be greater than another", 2, buffer, 1024);
		m_name = buffer;
	}
	BSFixedString_operator_assign(arMessage, &m_name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a13136b0_GetErrorMsg

// @f4 0x142786290  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Array start index must be an integer", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ab282576_GetErrorMsg

// @f4 0x142786520  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Struct values cannot be greater than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b33dd30f_GetErrorMsg

// @f4 0x1427865d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Array add count must be an integer", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_bd382ebe_GetErrorMsg

// @f4 0x1427868e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Variable isn't an array and cannot cleared", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cb6ba699_GetErrorMsg

// @f4 0x142786990  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Object values cannot be less than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d81cd7ed_GetErrorMsg

// @f4 0x142786a40  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Cannot access a variable of a None struct", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_db105bbc_GetErrorMsg

// @f4 0x142786ca0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Object values cannot be greater than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e13128af_GetErrorMsg

// @f4 0x142786d50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Array element index must be an integer", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_GetErrorMsg

// @f4 0x142786f60  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Struct values cannot be less than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ea75c84e_GetErrorMsg

// @f4 0x142787010  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Variable isn't an array and cannot be added to", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eaaf9a1e_GetErrorMsg

// @f4 0x142787140  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Variable isn't an array and cannot be indexed", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f264e7f2_GetErrorMsg

// @f4 0x1427871f0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to BSFixedString_operator_assign with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char str_empty[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class MessageTable;

struct CodeTasklet
{
    uint8_t unknown000[0x10];
    MessageTable* pStack;
};

struct MessageSource
{
    CodeTasklet* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void BSScript_FormatError_Stack(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void BSFixedString_operator_assign(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_GetErrorMsg(ErrorValue* value, Destination* arMessage)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(value->source->messages->pStack, "Cannot compare non-identical types", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    BSFixedString_operator_assign(arMessage, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2db2796_GetErrorMsg

// @f4 0x142787350  bscore/BSTArray.inl:763
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Insert {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor built for the insertion).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142787350 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.

namespace BSScript
{
class IComplexType;

// src: PDB 1.10.155 (the type union, the constructors and the assignment, with the bodies of the game's own copies
// 0x1404dd1a0, 0x1404dd190 and 0x14054b410); a private stand-in until include/ has it
class TypeInfo
{
public:
    enum RawType
    {
        NONE = 0
    };

    TypeInfo()
    {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = NONE;
    }

    TypeInfo(const TypeInfo& arOther) { uData.pComplexTypeInfo = arOther.uData.pComplexTypeInfo; }

    TypeInfo& operator=(const TypeInfo& arOther)
    {
        uData.pComplexTypeInfo = arOther.uData.pComplexTypeInfo;
        return *this;
    }

private:
    union
    {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};

// src: PDB 1.10.155 (members, the default and move constructors and Swap with their parameters, with the bodies of
// the game's own copies 0x1404dd1b0, 0x140549a30 and 0x140551700); a private stand-in until include/ has it
class Variable
{
public:
    Variable() : uiValue(0) {}
    Variable(Variable&& arOther) : uiValue(0) { Swap(arOther); }

    void Swap(Variable& arOther)
    {
        std::swap(arOther.VarType, VarType);
        std::swap(arOther.uiValue, uiValue);
    }

private:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Insert and InsertUninitialized with
// their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    bool Insert(unsigned int aiIndex, T&& amValue);

private:
    bool InsertUninitialized(unsigned int aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QBuffer(),
                                                 QAllocSize(), aiIndex, sizeof(T));
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A slot is opened at the given index
// (growing the block when it is full) and the given variable is moved into it; the result says whether it was.
template <>
bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Insert(unsigned int aiIndex, BSScript::Variable&& amValue)
{
    bool result = InsertUninitialized(aiIndex);
    if (result)
        new (static_cast<BSScript::Variable*>(QBuffer()) + aiIndex) BSScript::Variable(std::move(amValue));
    return result;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Insert
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
