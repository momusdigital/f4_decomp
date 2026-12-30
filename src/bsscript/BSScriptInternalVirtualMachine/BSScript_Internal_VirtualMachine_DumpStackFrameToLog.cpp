#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager init fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* p)
{
    MemoryManager::GetSingleton().Deallocate(p, false);
}

namespace BSStringPool { class Entry; }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* p) { _InterlockedIncrement(&p->iRefCount); }
    template <class T> static void Release(T* p)
    {
        if (!_InterlockedDecrement(&p->iRefCount))
            delete p;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        T* pOld = pPtr;
        if (pOld != arPointer.pPtr)
        {
            pPtr = arPointer.pPtr;
            if (pPtr)
                RefManager::Acquire(pPtr);
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class ErrorLogger;
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        ~Stack();
        void DumpDebugInfo(unsigned int auiFrame, ErrorLogger& aLogger, bool abVerbose) const;
    };
}

// Scatter table holding the running stacks by id. Only the members this function uses are declared.
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key                   key;    // 00
    Value                 value;  // 08
    BSTScatterTableEntry* pNext;  // 10
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    entry_type* GetEntry(unsigned int auiHash) const
    {
        return pTable ? &pTable[auiHash & (uiSize - 1)] : 0;
    }

    bool GetAt(const Key& aKey, Value& aValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        entry_type* pFound = 0;
        entry_type* pEntry = GetEntry(uiHash);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
        bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    uint64_t     uiUnknown00;   // meaning unknown
    uint32_t     uiUnknown08;   // meaning unknown
    unsigned int uiSize;        // 0C
    unsigned int uiFree;        // 10
    unsigned int uiLastFree;    // 14
    entry_type*  pTerminator;   // 18
    uint64_t     uiUnknown20;   // allocator, meaning unknown
    entry_type*  pTable;        // 28
};

namespace BSScript
{
namespace Internal
{
    class VirtualMachine
    {
    public:
        virtual void DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame, bool abVerbose);

        char cPadTemp[0x58];   // members before the logger are not modeled yet
        ErrorLogger* pLogger;                                                    // 60
        char cPadBd[0xbd38 - 0x68];                                              // to lock
        BSSpinLock kRunningStacksLock;                                           // BD38
        BSTHashMap<unsigned int, BSTSmartPointer<Stack> > kAllRunningStacks;     // BD40
    };

    // src: PC_PDB_2019 0x14273cf40
    void VirtualMachine::DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame, bool abVerbose)
    {
        BSTSmartPointer<Stack> spStack;
        BSAutoLock<BSSpinLock> kLock(kRunningStacksLock);
        if (kAllRunningStacks.GetAt(auiStackID, spStack) && spStack)
            spStack->DumpDebugInfo(auiFrame, *pLogger, abVerbose);
    }
}
}
