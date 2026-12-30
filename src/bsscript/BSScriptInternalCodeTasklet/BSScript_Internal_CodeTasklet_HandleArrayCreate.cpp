#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/BSBitReader.h"

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    template <class T, class R> friend class BSTSmartPointer;
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_ptr(0) {}
    ~BSTSmartPointer()
    {
        T* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0) {
            ptr->~T();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(ptr, false);
        }
    }

    T* m_ptr;
};

namespace BSScript {

struct ScrapTop;
struct ScrapBot;
namespace Internal { class CodeTasklet; }

class Array {
public:
    ~Array();

    volatile long uiRefCount;
};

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
    void Init(RawType eType)
    {
        rawType = 0;
        rawType32 = static_cast<uint32_t>(eType);
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
    friend struct ScrapTop;
    friend struct ScrapBot;
    friend class Internal::CodeTasklet;

public:
    Variable() {}
    ~Variable() {}

    void InitZero()
    {
        VarType.rawType = 0;
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    void AssignTypeAndClear(const TypeInfo& kType, Variable& kTemp)
    {
        kTemp.VarType = VarType;
        VarType = kType;
        kTemp.uiValue = uiValue;
        uiValue = 0;
        kTemp.Cleanup();
    }

    void FromArray(const ::BSTSmartPointer<Array>& arArray);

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

struct ScrapArgs {
    ByteCode::Argument destArg;
    ByteCode::Argument arraySizeArg;
};

}  // namespace BSScript

struct CachedMessage {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

struct SizeCapture {
    const void* tasklet;
    int size;
};

namespace BSScript {

struct ScrapTop {
    ScrapTop()
    {
        args.destArg.Init();
        args.arraySizeArg.Init();
    }
    ~ScrapTop()
    {
        arraySizeVar.Cleanup();
        args.arraySizeArg.Destroy();
        args.destArg.Destroy();
    }

    ScrapArgs args;
    Variable newArrayVar;
    Variable arraySizeVar;
};

struct ScrapBot {
    Variable* ptargetVar;
    TypeInfo intType;
    CachedMessage kMsg4;
    CachedMessage kMsg1;
    CachedMessage kMsg3;
    CachedMessage kMsg2;
    const void* pCap4;
    const void* pCap1;
    SizeCapture kCap2;
    SizeCapture kCap3;
    Variable kTemp;
    BSTThreadScrapFunction<Variable*(Variable&)> sf1;
    BSTThreadScrapFunction<void(Variable&)> sf2;
    BSTThreadScrapFunction<Variable*(Variable&)> sf3;
};

namespace Internal {

class VirtualMachine {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual bool CreateArray(const TypeInfo& arElementType, unsigned int auiSize, ::BSTSmartPointer<Array>& arOutArray) = 0;
};

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[8];
    VirtualMachine* pkVM;
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleArrayCreate(BSBitReader& arArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
    bool SetVariable(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_vftable[];

#define POST_ERR_THIS_142773E80(kMsgField, pCapField, vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; (pCapField) = this; ::new (&(kMsgField)) BSScript::ICachedErrorMessage(); (kMsgField).vtable = (vtablePtr); (kMsgField).captured = &(pCapField); ::new ((kMsgField).textBuf) BSFixedString(); pLogger->PostCachedError(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField)), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>((kMsgField).textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField))->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)
#define POST_ERR_SIZE_142773E80(kMsgField, kCapField, vtablePtr, sz) do { (kCapField).tasklet = this; (kCapField).size = (sz); BSScript::ErrorLogger* pLogger = pkErrorLogger; ::new (&(kMsgField)) BSScript::ICachedErrorMessage(); (kMsgField).vtable = (vtablePtr); (kMsgField).captured = &(kCapField); ::new ((kMsgField).textBuf) BSFixedString(); pLogger->PostCachedError(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField)), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>((kMsgField).textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField))->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142773e80
void BSScript::Internal::CodeTasklet::HandleArrayCreate(BSBitReader& arArgStream)
{
    ScrapTop top;
    ScrapBot bot;

    bool bRead = (ByteCode::Argument::ReadBitStream(top.args.destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(top.args.arraySizeArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    top.arraySizeVar.InitZero();
    if (!bRead || !ConvertArgument(top.args.arraySizeArg, top.arraySizeVar))
        return;

    bot.intType.Init(TypeInfo::kInt);
    if (bot.intType != top.arraySizeVar.VarType) {
        POST_ERR_THIS_142773E80(bot.kMsg1, bot.pCap1, BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_vftable);
        return;
    }

    uint32_t uiArraySize;
    if (top.arraySizeVar.VarType.GetRawType() == TypeInfo::kInt) {
        int iSize = static_cast<int>(top.arraySizeVar.uiValue);
        if (iSize < 0) {
            POST_ERR_SIZE_142773E80(bot.kMsg2, bot.kCap2, BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_vftable, iSize);
            return;
        }
        if (static_cast<uint32_t>(iSize) > 0x80) {
            POST_ERR_SIZE_142773E80(bot.kMsg3, bot.kCap3, BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_vftable, iSize);
            return;
        }
        uiArraySize = static_cast<uint32_t>(iSize);
    } else {
        uiArraySize = 0;
    }

    bot.ptargetVar = 0;
    bool bisSelf;
    bool bisState;
    TypeInfo arrayType;
    bool bSet = GetVarForArgument(top.args.destArg, bisSelf, bisState, bot.ptargetVar);
    top.newArrayVar.InitZero();
    if (bSet) {
        if (bot.ptargetVar != 0) {
            arrayType = bot.ptargetVar->VarType;
            uint32_t uiRaw = arrayType.rawType32;
            if ((uiRaw - 0xb) <= 6 || (uiRaw >= 0x12 && (uiRaw & 1))) {
                ::BSTSmartPointer<Array> pnewArray;
                if (pkVM->CreateArray(arrayType, uiArraySize, pnewArray) && pnewArray.m_ptr != 0) {
                    bSet = true;
                    top.newArrayVar.AssignTypeAndClear(arrayType, bot.kTemp);
                    top.newArrayVar.FromArray(pnewArray);
                } else {
                    bSet = false;
                }
            } else {
                POST_ERR_THIS_142773E80(bot.kMsg4, bot.pCap4, BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_vftable);
                bSet = false;
            }
        }
        if (bSet) {
            bot.sf3.Init();
            bot.sf2.Init();
            bot.sf1.Init();
            SetVariable(top.args.destArg, top.newArrayVar, false, bot.sf1, bot.sf2, bot.sf3);
            bot.sf1.Destroy();
            bot.sf2.Destroy();
            bot.sf3.Destroy();
        }
    }
    top.newArrayVar.Cleanup();
}
