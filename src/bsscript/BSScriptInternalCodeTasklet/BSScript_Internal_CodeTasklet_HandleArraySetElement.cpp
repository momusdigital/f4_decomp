// src: PC_PDB_2019 0x1427749d0
#include "f4_common.h"
#include <string.h>
#include "shared/BSBitReader.h"
#include "BSFixedString.h"

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_vftable[];
extern const void* const std_Func_impl_vftable_lambda_4651b87c[];
extern const void* const std_Func_impl_vftable_lambda_c295031e[];
extern const void* const std_Func_impl_vftable_lambda_a448cbea[];
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class ScrapHeap;
void BSFixedString_ctor(BSFixedString*);
void BSFixedString_dtor(BSFixedString*);
ScrapHeap* MemoryManager_GetThreadScrapHeap(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void* ScrapHeap_Allocate(ScrapHeap*, uint64_t, uint64_t);

inline ScrapHeap* GetThreadScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
}

#pragma pack(push, 4)
struct Argument {
    enum Type { kNone = 0, kIdentifier = 1, kString = 2, kInt = 3, kLiteral8 = 8 };
    Argument() : eType(kNone) { data.i = 0; memset(&data, 0, sizeof(data)); }
    ~Argument() { Release(); }
    void Release()
    {
        if (eType == kIdentifier || eType == kString || eType == kLiteral8)
            BSFixedString_dtor(reinterpret_cast<BSFixedString*>(&data));
    }
    Type eType;
    union { int i; void* p; } data;
};
#pragma pack(pop)

struct TypeInfo {
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3 };
    TypeInfo() { data.raw = 0; }
    TypeInfo(RawType aeType) { data.raw = 0; data.eRawType = aeType; }
    bool operator==(const TypeInfo& arOther) const { return data.raw == arOther.data.raw; }
    bool operator!=(const TypeInfo& arOther) const { return data.raw != arOther.data.raw; }
    union { uint64_t raw; RawType eRawType; } data;
};

struct Variable {
    Variable() { value.p = 0; varType.data.eRawType = TypeInfo::kNone; }
    ~Variable();
    TypeInfo varType;
    union { void* p; } value;
};
void BSScript_Variable_Cleanup(Variable*);
inline Variable::~Variable() { BSScript_Variable_Cleanup(this); }

struct ICachedErrorMessage { const void* const* pVTable; };
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage*);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage*);
class ErrorLogger;
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger*, const ICachedErrorMessage&, int);

namespace BSScript {
namespace Internal {
class CodeTasklet;
}
}
using BSScript::Internal::CodeTasklet;
struct NotIntMessageFn { CodeTasklet* pThis; };
struct NotIntMessage : ICachedErrorMessage {
    explicit NotIntMessage(const NotIntMessageFn& arFn)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_lambda_e24d17b2_vftable;
        pFn = &arFn;
        BSFixedString_ctor(&sCached);
    }
    ~NotIntMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const NotIntMessageFn* pFn;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    void PostError(const NotIntMessageFn& arFn, int aeSeverity) { BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(this, NotIntMessage(arFn), aeSeverity); }
};

struct FuncImpl {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void DeleteThis(bool abDeallocate);
};

struct ScrapFunction {
    ~ScrapFunction()
    {
        if (pImpl) {
            pImpl->DeleteThis(pImpl != reinterpret_cast<FuncImpl*>(this));
            pImpl = 0;
        }
    }
    void* space[3];
    FuncImpl* pImpl;
};

struct LocalFunction : ScrapFunction {
    explicit LocalFunction(const void* const* apVTable)
    {
        space[0] = const_cast<void*>(static_cast<const void*>(apVTable));
        pImpl = reinterpret_cast<FuncImpl*>(this);
    }
};

struct GetElementFn {
    Variable* pIndex;
    CodeTasklet* pThis;
};

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct FuncImplBase {
    explicit FuncImplBase(const void* const* apVTable) : pVTable(apVTable) {}
    const void* const* pVTable;
};
struct GetElementCallable {
    explicit GetElementCallable(const GetElementFn& arFn) : fn(arFn) {}
    GetElementFn fn;
};
struct GetElementImpl : FuncImplBase {
    explicit GetElementImpl(const GetElementFn& arFn) : FuncImplBase(std_Func_impl_vftable_lambda_4651b87c), callee(arFn) {}
    GetElementCallable callee;
    void* pad;
};

struct GetElementFunction {
    explicit GetElementFunction(GetElementFn aFn)
    {
        GetElementImpl* p = new (ScrapHeap_Allocate(GetThreadScrapHeap(), sizeof(GetElementImpl), 8)) GetElementImpl(aFn);
        pImpl = reinterpret_cast<FuncImpl*>(p);
    }
    ~GetElementFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<FuncImpl*>(this));
    }
    void* space[3];
    FuncImpl* pImpl;
};

namespace BSScript {
namespace Internal {
class CodeTasklet {
public:
    char pad0[0x20];
    ErrorLogger* rkErrorLogger;
    char pad28[0x3d - 0x28];
    uint8_t ubLocalVarBitCount;
    uint8_t ubMemberVarBitCount;

private:
    void HandleArraySetElement(BSBitReader& arArgStream);
};
}
}

bool BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(CodeTasklet*, const Argument&, const Variable&, bool, const GetElementFunction&, const ScrapFunction&, const ScrapFunction&);
bool BSScript_Internal_CodeTasklet_ConvertArgument(CodeTasklet*, const Argument&, Variable&);
bool BSScript_ByteCode_Argument_ReadBitStream(Argument&, BSBitReader&, uint32_t, uint32_t);

// Reads the three operands, converts index and source, then stores the source into the array element.
__forceinline void SetArrayElement(CodeTasklet* self, BSBitReader& arArgStream, Argument& sourceArg, Argument& destIndexArg, Argument& destArrayArg)
{
    bool bvalid = true;
    bvalid = BSScript_ByteCode_Argument_ReadBitStream(destArrayArg, arArgStream, self->ubLocalVarBitCount, self->ubMemberVarBitCount) && bvalid;
    bvalid = BSScript_ByteCode_Argument_ReadBitStream(destIndexArg, arArgStream, self->ubLocalVarBitCount, self->ubMemberVarBitCount) && bvalid;
    bvalid = BSScript_ByteCode_Argument_ReadBitStream(sourceArg, arArgStream, self->ubLocalVarBitCount, self->ubMemberVarBitCount) && bvalid;
    Variable destIndexVar;
    Variable sourceVar;
    if (bvalid && BSScript_Internal_CodeTasklet_ConvertArgument(self, destIndexArg, destIndexVar) && BSScript_Internal_CodeTasklet_ConvertArgument(self, sourceArg, sourceVar)) {
        if (TypeInfo(TypeInfo::kInt) != destIndexVar.varType) {
            NotIntMessageFn fn = { self };
            self->rkErrorLogger->PostError(fn, 2);
        } else {
            GetElementFn fnGet = { &destIndexVar, self };
            bvalid = bvalid && BSScript_Internal_CodeTasklet_SetVariable_BSScriptInternalCodeTasklet(self, destArrayArg, sourceVar, false, GetElementFunction(fnGet),
                                           LocalFunction(std_Func_impl_vftable_lambda_c295031e), LocalFunction(std_Func_impl_vftable_lambda_a448cbea));
        }
    }
}

void BSScript::Internal::CodeTasklet::HandleArraySetElement(BSBitReader& arArgStream)
{
#ifdef __clang__
    Argument source, index, array;
    SetArrayElement(this, arArgStream, source, index, array);
#else
    SetArrayElement(this, arArgStream, Argument(), Argument(), Argument());
#endif
}
