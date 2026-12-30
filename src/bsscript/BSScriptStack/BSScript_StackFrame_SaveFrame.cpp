#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"

// Papyrus stack frame save: writes the frame size and flags, the owning function's identity (or its
// unlinked body), the instruction pointer, self, and every frame variable from the stack's pages.
// src: PC_PDB_2019 0x142702290

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    struct StreamBuffer
    {
        char pad00[0x10];
        char* pPos;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteInl(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(aValue));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = aValue;
                pBuffer->pPos += sizeof(aValue);
            }
        }
        else
        {
            eResult = Write(sizeof(aValue), reinterpret_cast<const char*>(&aValue));
        }
        return eResult;
    }

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T0> struct BSTSmartPointerIntrusiveRefCount {};
template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    T0* operator->() const { return pPtr; }
    T0* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        template <>
        class CachedErrorMessageImpl<char*> : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(char* apMessage) : Message(apMessage) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            char* Message;
            BSFixedString sCachedValue;
        };

        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arStorage, const BSFixedString& asString) const;
        };
    }

    namespace ByteCode
    {
        class PackedInstructionStream
        {
        public:
            unsigned int GetInstructionNumberForOffset(unsigned int auiOffset) const;
        };
    }

    namespace UnlinkedTypes
    {
        class Function
        {
        public:
            Function();
            ~Function();
            bool WriteToStorage(const Internal::WritableStringTable& arTable, BSStorage& arStorage) const;

            char cData[0xe8];
        };
    }

    class IFunction
    {
    public:
        enum FunctionType { kNormal = 0 };

        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual void GetReturnType() const = 0;
        virtual unsigned int GetParamCount() const = 0;
        virtual void GetParam() const = 0;
        virtual unsigned int GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual FunctionType GetFunctionType() const = 0;

        unsigned int uiRefCount;
    };

    namespace Internal
    {
        class ScriptFunction : public IFunction
        {
        public:
            char cPad10[0x38];
            ByteCode::PackedInstructionStream kInstructions;   // 0x48
        };
    }

    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ObjectTypeInfo();
        BSFixedString sName;   // 0x10
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void U01() const; virtual void U02() const; virtual void U03() const; virtual void U04() const;
        virtual void U05() const; virtual void U06() const; virtual void U07() const; virtual void U08() const;
        virtual void U09() const; virtual void U10() const; virtual void U11() const; virtual void U12() const;
        virtual void U13() const; virtual void U14() const; virtual void U15() const; virtual void U16() const;
        virtual void U17() const; virtual void U18() const;
        virtual const Internal::WritableStringTable& GetWritableStringTable() const = 0;   // +0x98
    };

    class Variable
    {
    public:
        bool WriteVariable(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface) const;
        unsigned __int64 uiType;
        unsigned __int64 uiValue;
    };

    struct MemoryPage
    {
        unsigned int uiPageSize;
        char cMemory[4];

        bool Contains(const void* apAddr) const { return apAddr >= cMemory && apAddr < cMemory + uiPageSize; }
        unsigned int GetOffset(const void* apAddr) const { return (unsigned int)(reinterpret_cast<const char*>(apAddr) - cMemory); }
    };

    struct StackMemoryPageData
    {
        MemoryPage* pPage;
        unsigned int uiAvailableMemoryInBytes;
    };

    template <class T, unsigned int N>
    class SmallArray
    {
    public:
        T* QData() const { return bLocal ? (T*)cLocal : pHeap; }
        T& operator[](unsigned int i) const { return QData()[i]; }
        unsigned int QSize() const { return uiSize; }

        unsigned int uiCapacity : 31;
        unsigned int bLocal : 1;
        union
        {
            T* pHeap;
            char cLocal[sizeof(T) * N];
        };
        unsigned int uiSize;
    };

    class StackFrame;

    class Stack : public BSIntrusiveRefCounted
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kStackMemory.QSize() && !bFound)
            {
                bFound = kStackMemory[uiPage].pPage->Contains(apFrame);
                if (!bFound)
                    ++uiPage;
            }
            return uiPage;
        }

        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint) const;

        void* rkPolicy;
        void* pProfilePolicy;
        SmallArray<StackMemoryPageData, 3> kStackMemory;   // 0x18
        unsigned int uiFrames;
    };

    class StackFrame
    {
    public:
        bool SaveFrame(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface, const IVirtualMachine& akVM, unsigned int auiStackID, unsigned int auiFrameIndex) const;

        Stack& rkParent;
        StackFrame* pPreviousFrame;
        BSTSmartPointer<IFunction, ::BSTSmartPointerIntrusiveRefCount> pOwningFunction;
        BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> pOwningObjectType;
        unsigned int uiIP;
        Variable kSelf;
        unsigned int uiSize;
        bool bInstructionsValid;
    };

    __forceinline Variable& Stack::GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint) const
    {
        unsigned int uiPage = auiPageHint;
        if (uiPage >= kStackMemory.QSize() || !kStackMemory[uiPage].pPage->Contains(apFrame))
            uiPage = GetPageForFrame(apFrame);
        unsigned int uiOffset = kStackMemory[uiPage].pPage->GetOffset(reinterpret_cast<const Variable*>(apFrame + 1) + auiIndex);
        while (uiOffset + sizeof(Variable) > kStackMemory[uiPage].pPage->uiPageSize)
        {
            unsigned int uiPageSize = kStackMemory[uiPage].pPage->uiPageSize;
            uiOffset += kStackMemory[uiPage].uiAvailableMemoryInBytes - uiPageSize;
            ++uiPage;
        }
        MemoryPage* pPage = kStackMemory[uiPage].pPage;
        return *reinterpret_cast<Variable*>(pPage->cMemory + uiOffset);
    }

    bool BuildUnlinkedFunction(const BSTSmartPointer<IFunction, ::BSTSmartPointerIntrusiveRefCount>& arFunction, const BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>& arType, const IVirtualMachine& arVM, UnlinkedTypes::Function& arUnlinked);
}

extern const char str_Failed_to_write_stack_frame_u_in_stack_u[];

// src: PC_PDB_2019 0x142702290
bool BSScript::StackFrame::SaveFrame(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface, const IVirtualMachine& akVM, unsigned int auiStackID, unsigned int auiFrameIndex) const
{
    char serrorText[1024];

    bool bResult = arkStorage.WriteInl<unsigned int>(uiSize) == BSStorageDefs::kSuccess;
    bool bIsStatic = pOwningFunction->GetIsStatic();
    unsigned char ucFlags = 0;
    if (bIsStatic)
        ucFlags |= 1;
    if (bInstructionsValid)
        ucFlags |= 2;
    bResult = bResult && arkStorage.WriteInl<unsigned char>(ucFlags) == BSStorageDefs::kSuccess
        && arkStorage.WriteInl<unsigned char>(static_cast<unsigned char>(pOwningFunction->GetFunctionType())) == BSStorageDefs::kSuccess;

    const Internal::WritableStringTable& kTable = akSaveLoadInterface.GetWritableStringTable();
    bResult = bResult && kTable.WriteString(arkStorage, pOwningObjectType->sName)
        && kTable.WriteString(arkStorage, pOwningFunction->GetObjectTypeName())
        && kTable.WriteString(arkStorage, pOwningFunction->GetName());

    if (!bIsStatic && pOwningFunction->GetFunctionType() == IFunction::kNormal)
        bResult = bResult && kTable.WriteString(arkStorage, pOwningFunction->GetStateName());

    if (bResult)
    {
        UnlinkedTypes::Function kunlinkedFunction;
        bResult = BuildUnlinkedFunction(pOwningFunction, pOwningObjectType, akVM, kunlinkedFunction);
        if (bResult)
            bResult = arkStorage.WriteInl<unsigned char>(3) == BSStorageDefs::kSuccess
                && arkStorage.Write<unsigned char>(9) == BSStorageDefs::kSuccess
                && kunlinkedFunction.WriteToStorage(kTable, arkStorage);
    }

    unsigned int uiInstruction = uiIP;
    if (!pOwningFunction->GetIsNative())
        uiInstruction = static_cast<Internal::ScriptFunction*>(pOwningFunction.pPtr)->kInstructions.GetInstructionNumberForOffset(uiIP);
    bResult = bResult && arkStorage.WriteInl<unsigned int>(uiInstruction) == BSStorageDefs::kSuccess
        && kSelf.WriteVariable(arkStorage, akSaveLoadInterface);

    unsigned int uiPageHint = rkParent.GetPageForFrame(this);
    for (unsigned int i = 0; i < uiSize && bResult; ++i)
        bResult = rkParent.GetStackFrameVariable(this, i, uiPageHint).WriteVariable(arkStorage, akSaveLoadInterface);

    if (!bResult)
    {
        FormatTextBuffer(serrorText, sizeof(serrorText), str_Failed_to_write_stack_frame_u_in_stack_u, auiFrameIndex, auiStackID);
        akVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
    }
    return bResult;
}
