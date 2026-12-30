// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x14274a0c0  bsscript/BSScriptInternalVirtualMachine.cpp:7773
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable;
void BSFixedString_ctor(BSFixedString* apThis);
void BSFixedString_dtor(BSFixedString* apThis);
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSScript_ICachedErrorMessage_dtor(void* apThis);
}

namespace BSStorageDefs {
enum ErrorCode {
    kNoError = 0
};
class StreamBuffer;
}


class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t aOffset, int aMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apData) const = 0;

    template <class T>
    bool Read(T& arValue) const {
        __declspec(align(8)) T kTemp;
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &kTemp);
        if (eErr == BSStorageDefs::kNoError) {
            arValue = kTemp;
        }
        return eErr == BSStorageDefs::kNoError;
    }

    BSIntrusiveRefCounted kRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool bUseStreamBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();

    uint32_t Add(const T& arItem) {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = reinterpret_cast<T*>(this->data) + uiIndex;
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const = 0;

    uint64_t uiRefCount;
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
};

class Variable {
public:
    struct TypeInfo {
        TypeInfo() : data(0) {
            rawType = 0;
        }
        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    Variable() : varType(), value(0) {}

    Variable(const Variable& arOther) : varType(), value(0) {
        Assign(arOther);
    }

    ~Variable() {
        Cleanup();
    }

    void Swap(Variable& arOther) {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        uint64_t uiVal = value;
        value = arOther.value;
        arOther.value = uiVal;
    }

    void SetNone() {
        Variable kTemp;
        kTemp.Swap(*this);
    }

    bool ReadVariable(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& akVM, bool& arbValid);

private:
    void Cleanup();
    void Assign(const Variable& arOther);

public:
    TypeInfo varType;
    uint64_t value;
};

namespace Internal {

struct CachedErrorMessageRaw {
    void* vftable;
    const uint32_t* pCapture;
    BSFixedString kCachedMsg;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface {
public:
    struct PendingLatentReturn {
        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        PendingLatentReturn(uint32_t auiStackID, const Variable& arReturnVal)
            : uiStackID(auiStackID), kReturnVal(arReturnVal) {}

        uint32_t uiStackID;
        Variable kReturnVal;
    };

    uint64_t kStatsEventSource[11];
    uint64_t kFieldsBeforeLatent[6058];
    BSTArray<PendingLatentReturn*> PendingLatentReturns;

private:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const {}
    bool LoadPendingLatentReturns(BSStorage const& aStorage, bool& arDataValid);
};

} // namespace Internal
} // namespace BSScript

struct AutoMemoryContext {
    AutoMemoryContext(uint32_t auiContext) : uiPrevContext(etMemContextS) {
        etMemContextS = auiContext;
    }
    ~AutoMemoryContext() {
        etMemContextS = uiPrevContext;
    }
    uint32_t uiPrevContext;
};

// src: PC_PDB_2019 0x14274a0c0
bool BSScript::Internal::VirtualMachine::LoadPendingLatentReturns(BSStorage const& aStorage, bool& arDataValid) {
    uint32_t uiCount = 0;
    bool bSuccess = aStorage.Read(uiCount);
    AutoMemoryContext kMemContext(0x12);

    for (uint32_t i = 0; bSuccess && i < uiCount; ++i) {
        uint32_t uiStackID = 0;
        bool bReadID = aStorage.Read(uiStackID);
        Variable latentReturnVal;
        bool varValid = false;
        if (bReadID && latentReturnVal.ReadVariable(aStorage, *this, *this, varValid)) {
            bSuccess = true;
            if (!varValid) {
                const uint32_t uiFailedStackID = uiStackID;
                CachedErrorMessageRaw kErrorMsg;
                BSScript_ICachedErrorMessage_ctor(&kErrorMsg);
                kErrorMsg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable;
                kErrorMsg.pCapture = &uiFailedStackID;
                BSFixedString_ctor(&kErrorMsg.kCachedMsg);
                PostCachedErrorToLogger(*reinterpret_cast<const ICachedErrorMessage*>(&kErrorMsg), ErrorLogger::kError);
                BSFixedString_dtor(&kErrorMsg.kCachedMsg);
                BSScript_ICachedErrorMessage_dtor(&kErrorMsg);
                latentReturnVal.SetNone();
            }
            PendingLatentReturn* pReturn = new PendingLatentReturn(uiStackID, latentReturnVal);
            PendingLatentReturns.Add(pReturn);
        } else {
            bSuccess = false;
        }
        arDataValid = arDataValid && varValid;
    }

    return bSuccess;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
