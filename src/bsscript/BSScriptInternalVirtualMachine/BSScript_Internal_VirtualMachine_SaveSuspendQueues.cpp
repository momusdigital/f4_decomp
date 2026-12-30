#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

// src: PC_PDB_2019 (class name)
class BSStorage
{
public:
    struct StreamBuffer
    {
        char pad00[0x10];
        char* pPos;   // 10
    };

    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);   // 28

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = aValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    char pad08[8];
    StreamBuffer* upStreamBuffer;   // 10
    bool UseStreamBuffer;           // 18
};

namespace BSScript
{
    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    namespace Internal
    {
        class SuspendedStack
        {
        public:
            bool WriteStack(BSStorage& akStorage, const IVMSaveLoadInterface& arSaveLoad) const;

            void* pStack;           // 00
            void* spFuncCallQuery;  // 08
        };

        // lock-free queue cursors (BSTCommonLLMessageQueue)
        struct SuspendedStackLLQueue
        {
            char pad0000[0x1000];
            volatile unsigned int uiQueueStart;   // 1000
            char pad1004[0x1100 - 0x1004];
            volatile unsigned int uiQueueEnd;     // 1100
        };

        struct SuspendedStackQueue
        {
            char pad0000[0x1c80];
            SuspendedStackLLQueue* pLLQueue;   // 1c80

            unsigned int GetCount() const
            {
                const SuspendedStackLLQueue* pQueue = pLLQueue;
                unsigned int uiEnd = pQueue->uiQueueEnd;
                unsigned int uiStart = pQueue->uiQueueStart;
                int iStart = static_cast<unsigned char>(uiStart);
                int iEnd = static_cast<unsigned char>(uiEnd);
                if (iEnd >= iStart)
                    return iEnd - iStart;
                return iEnd - iStart + 0x100;
            }
        };

        struct WriteSuspendedStackFunctor
        {
            WriteSuspendedStackFunctor(BSStorage& akStorage, const IVMSaveLoadInterface* apSaveLoad)
                : pStorage(&akStorage), pSaveLoad(apSaveLoad), bSuccess(true)
            {
            }

            bool operator()(const SuspendedStack& arStack)
            {
                bSuccess = bSuccess && arStack.WriteStack(*pStorage, *pSaveLoad);
                return bSuccess;
            }

            BSStorage* pStorage;                    // 00
            const IVMSaveLoadInterface* pSaveLoad;  // 08
            bool bSuccess;                          // 10
        };

        typedef BSTArray<SuspendedStack, BSTArrayHeapAllocator> SuspendedStackArray;

        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface
        {
        public:
            bool SaveSuspendQueues(BSStorage& akStorage);

            char pad0028[0xbd38 - 0x28];
            SuspendedStackQueue* pStacksToResume;            // bd38
            SuspendedStackArray* pStacksToResumeOverflow;    // bd40
            SuspendedStackQueue* pStacksToSuspend;           // bd48
            SuspendedStackArray* pStacksToSuspendOverflow;   // bd50
        };
    }
}

// BSTCommonStaticMessageQueue<SuspendedStack,128>::ForEach<`anonymous namespace'::WriteSuspendedStackFunctor>
__declspec(noalias) void BSTCommonStaticMessageQueue_ForEach_WriteSuspendedStackFunctor(const BSScript::Internal::SuspendedStackQueue* apQueue, BSScript::Internal::WriteSuspendedStackFunctor& arFunctor);

__forceinline const BSScript::Internal::SuspendedStack* ArrayBegin(const BSScript::Internal::SuspendedStackArray& arArray)
{
    if (!arArray.size)
        return 0;
    return static_cast<const BSScript::Internal::SuspendedStack*>(arArray.data);
}

__forceinline const BSScript::Internal::SuspendedStack* ArrayEnd(const BSScript::Internal::SuspendedStackArray& arArray)
{
    if (!arArray.size)
        return 0;
    return static_cast<const BSScript::Internal::SuspendedStack*>(arArray.data) + arArray.size;
}

__forceinline void WriteOverflow(const BSScript::Internal::SuspendedStackArray& arArray, BSScript::Internal::WriteSuspendedStackFunctor& arFunctor)
{
    for (const BSScript::Internal::SuspendedStack* pIter = ArrayBegin(arArray), *pEnd = ArrayEnd(arArray); pIter != pEnd; ++pIter)
    {
        if (!arFunctor(*pIter))
            break;
    }
}

// src: PC_PDB_2019 0x14274a6c0
bool BSScript::Internal::VirtualMachine::SaveSuspendQueues(BSStorage& akStorage)
{
    WriteSuspendedStackFunctor kwriteFunctor(akStorage, this);
    bool bResult;
    bool bOk = akStorage.Write(pStacksToSuspend->GetCount() + pStacksToSuspendOverflow->size) == BSStorageDefs::kSuccess;
    if (!bOk)
        kwriteFunctor.bSuccess = false;
    if (bOk)
    {
        BSTCommonStaticMessageQueue_ForEach_WriteSuspendedStackFunctor(pStacksToSuspend, kwriteFunctor);
        WriteOverflow(*pStacksToSuspendOverflow, kwriteFunctor);
        if (kwriteFunctor.bSuccess && akStorage.Write(pStacksToResume->GetCount() + pStacksToResumeOverflow->size) == BSStorageDefs::kSuccess)
        {
            BSTCommonStaticMessageQueue_ForEach_WriteSuspendedStackFunctor(pStacksToResume, kwriteFunctor);
            WriteOverflow(*pStacksToResumeOverflow, kwriteFunctor);
            bResult = kwriteFunctor.bSuccess;
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        bResult = false;
    }
    if (!bResult)
        PostCachedErrorToLogger(CachedErrorMessageImpl<const char*>("Failed to write suspended stack to save game"), ErrorLogger::ERR_ERROR);
    return bResult;
}
