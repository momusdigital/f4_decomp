#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>

// src: PC_PDB_2019 0x142704d40

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kSuccess = 0
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, char* apData) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);

    template <class T>
    __forceinline bool ReadData(T& arValue) const
    {
        __declspec(align(8)) T kTemp;
        if (Read(sizeof(T), reinterpret_cast<char*>(&kTemp)) == BSStorageDefs::kSuccess) {
            arValue = kTemp;
            return true;
        }
        return false;
    }

    template <class T>
    __forceinline bool ReadValue(T& arValue) const
    {
        __declspec(align(8)) T kTemp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<char*>(&kTemp));
        if (eResult == BSStorageDefs::kSuccess) {
            arValue = kTemp;
        }
        return eResult == BSStorageDefs::kSuccess;
    }

    unsigned int uiRefCount;
    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T0, template <class> class T1>
class BSTSmartPointer {
public:
    BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T0* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
    void Reset()
    {
        T0* p = pPtr;
        if (p) {
            pPtr = 0;
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }
    T0* operator->() const { return pPtr; }
    operator T0*() const { return pPtr; }
    T0* pPtr;
};

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 (class name)
template <>
class CachedErrorMessageImpl<char*> : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(char* apMessage) : Message(apMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    char* Message;
    BSFixedString sCachedValue;
};

// src: PC_PDB_2019 (class name)
class CodeTasklet {
public:
    bool LoadTasklet(const BSStorage& arStorage, IVirtualMachine& arVM);
    unsigned int uiRefCount;
};
}

class Stack;

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual bool GetObjectForSaveID(unsigned __int64 auiID, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject);
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual bool GetStackForSaveID(unsigned int auiID, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arStack);
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual bool CreateTasklet(Stack* apStack, BSTSmartPointer<Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>& arTasklet);
};

// src: PC_PDB_2019 (class name)
class IStackCallbackSaveInterface {
public:
    virtual ~IStackCallbackSaveInterface();
    virtual void unk01() const;
    virtual bool LoadStackCallback(const BSStorage& arStorage, bool& arbDataValid, BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback) const;
};

// src: PC_PDB_2019 (class name)
class Variable {
public:
    bool ReadVariable(const BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);
    unsigned __int64 uiType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 (class name)
class StackFrame {
    friend class Stack;
public:
    char pad00[8];
    StackFrame* pParent;

private:
    bool LoadFrame(const BSStorage& arStorage, IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arStack, unsigned int auiIndex, bool& arbDataValid);
};

struct StackHolder {
    Stack* pPtr;
};

class IMemoryPagePolicy;
class IProfilePolicy;

// src: PC_PDB_2019 (class name)
class Stack : public BSIntrusiveRefCounted {
public:
    enum State { kState0 };
    enum FreezeState { kFreeze0 };
    enum StackType { kType0 };
    enum PushResult { kPushSuccess = 0 };

    ~Stack();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool LoadStack(const BSStorage& arkStorage, IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, const IStackCallbackSaveInterface& akStackCallbackSaveInterface, bool& arbDataValid);

private:
    PushResult PushBlankFrame(unsigned int auiPageHint, bool abFromLoad);

public:
    IMemoryPagePolicy* rkPolicy;
    IProfilePolicy* pProfilePolicy;
    char kPages[0x40];
    unsigned int uiFrames;
    StackFrame* pTop;
    State eState;
    FreezeState eFreezeState;
    Variable kReturnValue;
    unsigned int uiStackID;
    StackType eStackType;
    BSTSmartPointer<Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> pOwningTasklet;
    BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> kCallback;
    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> kObjToUnbind;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kNextStack;
};

// src: PC_PDB_2019 0x142704d40
bool Stack::LoadStack(const BSStorage& arkStorage, IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, const IStackCallbackSaveInterface& akStackCallbackSaveInterface, bool& arbDataValid)
{
    MemoryContextScope kScope(0x12);
    unsigned char ucValue = 0;
    bool bResult = arkStorage.ReadData(ucValue) && ucValue < 9;
    eState = static_cast<State>(ucValue);
    bResult = bResult && arkStorage.ReadData(ucValue) && ucValue < 3;
    eFreezeState = static_cast<FreezeState>(ucValue);
    bResult = bResult && kReturnValue.ReadVariable(arkStorage, akSaveLoadInterface, arkVM, arbDataValid);
    unsigned char ucFlags = 0;
    bResult = bResult && arkStorage.ReadData(ucFlags) && arkStorage.ReadData(ucValue) && ucValue < 3;
    eStackType = static_cast<StackType>(ucValue);
    if (ucFlags & 1) {
        unsigned int uiNextStackID = 0;
        bResult = bResult && arkStorage.ReadData(uiNextStackID);
        arbDataValid = akSaveLoadInterface.GetStackForSaveID(uiNextStackID, kNextStack) && arbDataValid;
    } else {
        kNextStack.Reset();
    }
    unsigned __int64 uiObjectID;
    if (bResult && akStackCallbackSaveInterface.LoadStackCallback(arkStorage, arbDataValid, kCallback) && arkStorage.Read(sizeof(uiObjectID), reinterpret_cast<char*>(&uiObjectID)) == BSStorageDefs::kSuccess) {
        bResult = true;
        if (uiObjectID) {
            arbDataValid = akSaveLoadInterface.GetObjectForSaveID(uiObjectID, kObjToUnbind) && arbDataValid;
        }
    } else {
        bResult = false;
    }
    unsigned int uiFrameCount = 0;
    bResult = bResult && arkStorage.ReadData(uiFrameCount);
    unsigned int uiPageHint = 0;
    for (unsigned int i = 0; i < uiFrameCount && bResult; ++i) {
        bResult = arkStorage.ReadValue(uiPageHint);
        if (bResult) {
            bResult = PushBlankFrame(uiPageHint, true) == kPushSuccess;
            StackFrame* pFrame = pTop;
            if (bResult && pFrame) {
                bool bframeValid = true;
                StackHolder kThis;
                kThis.pPtr = this;
                _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
                bResult = pFrame->LoadFrame(arkStorage, akSaveLoadInterface, arkVM, *reinterpret_cast<const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>*>(&kThis), i, bframeValid);
                if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
                    delete this;
                }
                if (!bResult || !bframeValid) {
                    char serrorText[1024];
                    FormatTextBuffer(serrorText, 1024, "Failed to load frame %u data for stack %u from save game", i, uiStackID);
                    arkVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
                    arbDataValid = false;
                }
            } else {
                char serrorText[1024];
                FormatTextBuffer(serrorText, 1024, "Failed to create and put frame %u data for stack %u", i, uiStackID);
                arkVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
            }
        } else {
            char serrorText[1024];
            FormatTextBuffer(serrorText, 1024, "Failed read frame %u size for stack %u from save game", i, uiStackID);
            arkVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
        }
    }
    if (bResult && (ucFlags & 2)) {
        if (akSaveLoadInterface.CreateTasklet(this, pOwningTasklet) && pOwningTasklet) {
            bResult = pOwningTasklet->LoadTasklet(arkStorage, arkVM);
        } else {
            bResult = false;
            char serrorText[1024];
            FormatTextBuffer(serrorText, 1024, "Failed to create and set up tasklet for stack %u while loading from save game", uiStackID);
            arkVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
        }
    }
    return bResult;
}
}
