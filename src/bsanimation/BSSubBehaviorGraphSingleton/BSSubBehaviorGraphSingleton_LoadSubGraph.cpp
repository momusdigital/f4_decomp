#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/SubgraphIdentifier.h"
#include "shared/SubgraphHandle.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

template <class T> inline T PassValue(T value) { return value; }


// The thread's memory-context id (.tls + 0x9c0).
extern "C" __declspec(thread) unsigned int etMemContextS;

// src: PC_PDB_2019 IO_TASK_PRIORITY
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};



// src: PC_PDB_2019 BSTObjectArenaScrapAlloc

// src: PC_PDB_2019 BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>
template <class T, class Alloc, unsigned int PAGE_SIZE>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> FixedStringArena;

// src: PC_PDB_2019 IOTask
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    volatile long iRefCount;            // 0x30
    int eState;                         // 0x34
    bool bPausable;                     // 0x38
};

void* AllocateDefaultAlignedBytes(size_t auiSize);

// src: PC_PDB_2019 IOManager
class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern "C" IOManager* pIOManager_2;

// src: PC_PDB_2019 BSSubBehaviorGraphSingletonData (fields used here; the rest of the 0x1a8 bytes are its own)
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    BSSubBehaviorGraphSingletonData(IO_TASK_PRIORITY aePriority, const BSFixedString& arSubRootBehaviorC,
                                    const FixedStringArena& arAnimationPathAC, unsigned char aucID,
                                    const SubgraphIdentifier& arIdentifierC);
    void RequestAdditionalFiles(const FixedStringArena& arAdditionalFilesC);

    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }

    char SharedData[0x118];                                             // 0x040 SharedBehaviorGraphData
    void* spSubBehaviorHandles;                                         // 0x158
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA; // 0x160
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;      // 0x178
    BSFixedString GraphNameC;                                           // 0x190
    SubgraphIdentifier IdentifierC;                                     // 0x198
    unsigned short usUseCount;                                          // 0x1a0
    unsigned char ucID;                                                 // 0x1a2
    bool bFinishedLoading;                                              // 0x1a3
    bool bFoundSubgraphFilenames;                                       // 0x1a4
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aulValue, unsigned int auiStart);
}

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apGraphName, const FixedStringArena& arAnimationPathAC, SubgraphIdentifier& arIdentifier);
}

namespace BSBehaviorGraphSwapUtils
{
    bool ConvertFromSubGraphIDToHandle(const SubgraphIdentifier& arIdentifierC, SubgraphHandle& arHandle);
}

// SubgraphIdentifier::SubgraphIdentifier()
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* apIdentifier);

// BSTHashMap<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTDefaultScatterTable>
struct SubgraphMapEntry
{
    SubgraphHandle key;                                  // 0x00
    NiPointer<BSSubBehaviorGraphSingletonData> value;    // 0x08
    SubgraphMapEntry* pNext;                             // 0x10
};

struct SubgraphMapTraits
{
};

struct SubgraphMapHashPolicy
{
};


struct SubgraphMapKernel : public SubgraphMapTraits, public SubgraphMapHashPolicy
{
    // BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(SubgraphMapEntry* apTable, unsigned int auiHash, const SubgraphHandle& arKey,
                       const NiPointer<BSSubBehaviorGraphSingletonData>& arValue, NoOpPreviousValueFunctor& arFunctor);

    // BSTScatterTableKernel::GetNewEntry
    SubgraphMapEntry* BSTScatterTableKernel_GetNewEntry_SubgraphHandle(SubgraphMapEntry* apTable);

    unsigned int uiSize;            // 0x04
    unsigned int uiFree;            // 0x08
    unsigned int uiLastFree;        // 0x0c
    SubgraphMapEntry* pTerminator;  // 0x10
};

struct SubgraphMapAllocator
{
};

struct SubgraphScatterTable : public SubgraphMapKernel, public SubgraphMapAllocator
{
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_SubgraphHandle();

    static unsigned int Hash(const SubgraphHandle& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.ulHandle, 0);
        return uiCRC;
    }

    __forceinline SubgraphMapEntry* Find(const SubgraphHandle& arKey)
    {
        unsigned int uiHash = Hash(arKey);
        SubgraphMapEntry* pFound = 0;
        if (pTable)
        {
            SubgraphMapEntry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.ulHandle == arKey.ulHandle)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const SubgraphHandle& arKey, NiPointer<BSSubBehaviorGraphSingletonData>& arValue)
    {
        SubgraphMapEntry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline void SetAt(const SubgraphHandle& arKey, const NiPointer<BSSubBehaviorGraphSingletonData>& arValue)
    {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(pTable, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_SubgraphHandle();
    }

    SubgraphMapEntry* pTable;       // 0x20
};

struct SubgraphHashMapTraits
{
};

struct SubgraphMap : public SubgraphHashMapTraits, public SubgraphScatterTable
{
};

// @f4-second-body 0x141712540
// BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>: puts the key's value in its slot, moving a squatter
// from another chain out of the way. False when there is no table or no free entry, so the caller grows it.
bool SubgraphMapKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(SubgraphMapEntry* apTable, unsigned int auiHash, const SubgraphHandle& arKey,
                                      const NiPointer<BSSubBehaviorGraphSingletonData>& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apTable)
        return false;

    SubgraphMapEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->key = arKey;
        new (&pEntry->value) NiPointer<BSSubBehaviorGraphSingletonData>(arValue);
        pEntry->pNext = pTerminator;
        --uiFree;
        return true;
    }

    for (SubgraphMapEntry* pCurr = pEntry; pCurr != pTerminator; pCurr = pCurr->pNext)
    {
        if (pCurr->key.ulHandle == arKey.ulHandle)
        {
            pCurr->value = arValue;
            return true;
        }
    }

    SubgraphMapEntry* pFree = BSTScatterTableKernel_GetNewEntry_SubgraphHandle(apTable);
    if (!pFree)
        return false;

    unsigned int uiHomeHash = SubgraphScatterTable::Hash(pEntry->key);
    SubgraphMapEntry* pHome = &apTable[uiHomeHash & (uiSize - 1)];
    if (pHome == pEntry)
    {
        pFree->key = arKey;
        new (&pFree->value) NiPointer<BSSubBehaviorGraphSingletonData>(arValue);
        pFree->pNext = pEntry->pNext;
        pEntry->pNext = pFree;
    }
    else
    {
        SubgraphMapEntry* pPrev = pHome;
        while (pPrev->pNext != pEntry)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(SubgraphMapEntry), pEntry, sizeof(SubgraphMapEntry));
        pPrev->pNext = pFree;
        pEntry->key = arKey;
        new (&pEntry->value) NiPointer<BSSubBehaviorGraphSingletonData>(arValue);
        pEntry->pNext = pTerminator;
    }
    return true;
}

// The last item of a heap array.
template <class T>
inline T& LastItem(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return static_cast<T*>(arArray.data)[arArray.size - 1];
}

// Saves the thread's memory context, sets a new one and puts the old one back at scope exit.
struct MemoryContextScope
{
    explicit MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    unsigned int uiSaved;
};

class BSSubBehaviorGraphSingleton : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool LoadSubGraph(const BSFixedString& arGraphFilenameC, const FixedStringArena& arAnimationPathAC,
                      const FixedStringArena& arAddtionalFileToRequestAC, const IO_TASK_PRIORITY& arePriorityC,
                      SubgraphHandle& arHandle);


    SubgraphMap SubBehaviorMap;                                       // 0x08
    BSTArray<unsigned char, BSTArrayHeapAllocator> SubBehaviorIDSetA; // 0x38
    BSSpinLock InternalsLock;                                         // 0x50
};

// src: PC_PDB_2019 0x141710ae0
bool BSSubBehaviorGraphSingleton::LoadSubGraph(const BSFixedString& arGraphFilenameC, const FixedStringArena& arAnimationPathAC,
                                               const FixedStringArena& arAddtionalFileToRequestAC, const IO_TASK_PRIORITY& arePriorityC,
                                               SubgraphHandle& arHandle)
{
    MemoryContextScope context(0x73);
    bool bResult = false;
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);
    if (arAnimationPathAC.Size != 0
        && BSSubBehaviorUtils::CreateID(PassValue(arGraphFilenameC.QString()), arAnimationPathAC, identifier)
        && BSBehaviorGraphSwapUtils::ConvertFromSubGraphIDToHandle(identifier, arHandle))
    {
        NiPointer<BSSubBehaviorGraphSingletonData> spsubGraphData;
        bool bNewGraph = false;
        {
            BSAutoLock<BSSpinLock> lock(InternalsLock);
            if (SubBehaviorMap.GetAt(arHandle, spsubGraphData))
            {
                if (spsubGraphData)
                    ++spsubGraphData->usUseCount;
            }
            else
            {
                spsubGraphData = new BSSubBehaviorGraphSingletonData(arePriorityC, arGraphFilenameC, arAnimationPathAC,
                    LastItem(SubBehaviorIDSetA), identifier);
                --SubBehaviorIDSetA.size;
                SubBehaviorMap.SetAt(arHandle, spsubGraphData);
                bNewGraph = true;
            }
        }
        if (bNewGraph)
        {
            spsubGraphData->RequestAdditionalFiles(arAddtionalFileToRequestAC);
            pIOManager_2->AddTask(spsubGraphData);
        }
        bResult = true;
    }
    return bResult;
}
