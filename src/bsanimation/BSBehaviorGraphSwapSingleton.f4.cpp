// Functions of bsanimation/BSBehaviorGraphSwapSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/IBehaviorGraphSwapSingleton.h"
#include "shared/IBehaviorGraphSymbolSwapSingleton.h"
#include "shared/SubgraphHandle.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSIRagdollDriver.h"
#include "shared/BShkNonTransformController.h"
#include "BSTSingletonSDM.h"
#include "shared/IGCQueue.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/SharedBehaviorGraphData.h"
#include "types/BSSubBehaviorGraphSingleton.h"
#include "types/hkbAnimationBindingWithTriggers.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BSFlattenedBoneRef.h"
#include "types/BSBoneLODSetting.h"
#include "types/hkbEventPayload.h"
#include "NiAVObject.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbEventQueue.h"
#include "types/hkbAttachmentManager.h"
#include "types/hkbSymbolIdMap.h"

// @f4 0x1416f3890  bsanimation/BSBehaviorGraphSwapSingleton.cpp:330
namespace ns_BSBehaviorGraphSwapSingleton_InitializeSubGraph {
enum IO_TASK_PRIORITY;
struct SubgraphHandle { void* ulHandle; };

template <class T, class A, unsigned int N> class BSTObjectArena;

class BSSubBehaviorGraphSingleton
{
public:
    bool LoadSubGraph(BSFixedString const& filename,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& path,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& additional,
                      IO_TASK_PRIORITY const& priority, SubgraphHandle& handle);
    void RemoveSubGraph(SubgraphHandle const& handle);
};

struct BehaviorGraphSwapData
{
    void* object;
    uint8_t pad08[0x38];
    uint8_t useCount;
    uint8_t removeFlag;
    uint8_t pad42[6];
};

struct BShkbAnimationGraphSwapData
{
    BehaviorGraphSwapData* SubBehaviorA_pBuffer;
    BehaviorGraphSwapData& At(uint32_t i) { return SubBehaviorA_pBuffer[i]; }
    uint8_t pad08[8];
    uint32_t SubBehaviorA_iSize;
    uint8_t pad14[4];
    uint8_t listData[0x10];
    BSSpinLock* rInstanceDataLock;
};

class BShkbAnimationGraph
{
public:
    uint8_t pad00[0x3a0];
    BShkbAnimationGraphSwapData* swapData;
};

extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle);
};

bool BehaviorGraphSwapDataIdentifierComparisonFunctor(BehaviorGraphSwapData* entry, SubgraphHandle const* handle);
int BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(BShkbAnimationGraphSwapData* array, void* object);
void RelinkGlobalTransitions(BShkbAnimationGraph* animation, BShkbAnimationGraphSwapData* array, void* field);

static inline uint32_t FindEntry(BShkbAnimationGraphSwapData* array, uint32_t count, SubgraphHandle const& arHandle)
{
    uint32_t index = 0xffffffffu;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != 0xffffffffu)
            break;
        BehaviorGraphSwapData* base = array->SubBehaviorA_pBuffer;
        if (BehaviorGraphSwapDataIdentifierComparisonFunctor(base + i, &arHandle))
            index = i;
    }
    return index;
}

// src: PC_PDB_2019 0x1416f3890
bool BSBehaviorGraphSwapSingleton::InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle)
{
    BShkbAnimationGraphSwapData* array = arAnimationGraphC.swapData;
    bool result = false;
    bool relink = false;

    if (array)
    {
        if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton->LoadSubGraph(arGraphFilenameC, arAnimationPathAC, arAddtionalFileToRequestAC, arePriorityC, arHandle))
        {
            {
                BSAutoLock<BSSpinLock> guard(*array->rInstanceDataLock);

                uint32_t count = array->SubBehaviorA_iSize;
                uint32_t index = FindEntry(array, count, arHandle);

                if (index == 0xffffffffu)
                {
                    uint32_t j = 0;
                    if (count)
                    {
                        do
                        {
                            if (index != 0xffffffffu)
                                break;
                            BehaviorGraphSwapData* entry = &array->SubBehaviorA_pBuffer[j];
                            if (!(entry->useCount > 0) && entry->removeFlag == 0)
                            {
                                entry->object = arHandle.ulHandle;
                                index = j;
                            }
                            ++j;
                        } while (j < array->SubBehaviorA_iSize);
                    }
                    if (index == 0xffffffffu)
                        index = BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(array, arHandle.ulHandle);
                }

                if (index < array->SubBehaviorA_iSize)
                {
                    ++array->SubBehaviorA_pBuffer[index].useCount;
                    if (array->SubBehaviorA_pBuffer[index].removeFlag != 0)
                    {
                        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton->RemoveSubGraph(arHandle);
                        array->SubBehaviorA_pBuffer[index].removeFlag = 0;
                        relink = true;
                    }
                    result = true;
                }
            }

            if (relink)
            {
                BSAutoLock<BSSpinLock> guard(*array->rInstanceDataLock);
                RelinkGlobalTransitions(&arAnimationGraphC, array, &array->listData);
            }
        }
    }
    return result;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_InitializeSubGraph

// @f4 0x1416f3a80  bsanimation/BSBehaviorGraphSwapSingleton.cpp:397
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSBehaviorGraphSwapSingleton_IsSubGraphLoaded {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hkbStateMachine;
class hkbBehaviorGraph;
enum IO_TASK_PRIORITY {};

namespace
{
// One sub-graph swap entry (0x48 bytes); only the members used here are modelled, and their names are reasoned.
struct BehaviorGraphSwapData
{
    SubgraphHandle Handle;        // 0x00
    void*          pSharedData;   // 0x08: set once the sub-graph's shared data is set up
    char           unk10[0x38];
};
}

// A graph's swapped-in sub-graphs; only the members used here are modelled, and their names are reasoned.
struct BShkbAnimationGraphSwapData
{
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SwapDataA;   // 0x00
    hkRefPtr<hkbStateMachine>                              spRoot;      // 0x18
    hkRefPtr<hkbBehaviorGraph>                             spGraph;     // 0x20
    BSSpinLock*                                            pLock;       // 0x28
};

// Only the swap data pointer is modelled (layout from the 2019 PC symbols).
class BShkbAnimationGraph
{
public:
    char                         unk000[0x3A0];
    BShkbAnimationGraphSwapData* pSwapData;   // 0x3A0
};

namespace
{
// `anonymous namespace'::BehaviorGraphSwapDataIdentifierComparisonFunctor: whether the entry has the handle. Its
// body is carried under its address: the caller's code depends on it being known.
bool BehaviorGraphSwapDataIdentifierComparisonFunctor(const BehaviorGraphSwapData& arData, const SubgraphHandle& arHandle)
{
    return arData.Handle.ulHandle == arHandle.ulHandle;
}

bool RetrieveAndSetupSharedData(const BShkbAnimationGraph& arGraph, int aiIndex, BehaviorGraphSwapData& arData, hkbStateMachine* apRoot, hkbBehaviorGraph* apGraph, const IO_TASK_PRIORITY& arePriority);
void RelinkGlobalTransitions(const BShkbAnimationGraph& arGraph, const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arSwapDataA, hkRefPtr<hkbStateMachine>& arspRoot);
}

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// The item at an index (the array's inline accessor).
template <class T, class A>
inline T& ItemAt(BSTArray<T, A>& arArray, unsigned int auiIndex)
{
    return static_cast<T*>(arArray.QBuffer())[auiIndex];
}

class BSBehaviorGraphSwapSingleton
{
public:
    enum SubGraphLoadedResponse
    {
        SGLR_NOT_FOUND,   // the names are reasoned
        SGLR_LOADING,
        SGLR_LOADED
    };

    SubGraphLoadedResponse IsSubGraphLoaded(BShkbAnimationGraph& arAnimationGraphC, const SubgraphHandle& arHandleC, const IO_TASK_PRIORITY& arePriorityC) const;
};

// src: PC_PDB_2019 0x1416f3a80
BSBehaviorGraphSwapSingleton::SubGraphLoadedResponse BSBehaviorGraphSwapSingleton::IsSubGraphLoaded(BShkbAnimationGraph& arAnimationGraphC, const SubgraphHandle& arHandleC, const IO_TASK_PRIORITY& arePriorityC) const
{
    SubGraphLoadedResponse eResult = SGLR_NOT_FOUND;
    BShkbAnimationGraphSwapData* pSwapData = arAnimationGraphC.pSwapData;
    if (pSwapData)
    {
        BSAutoLock<BSSpinLock> lock(*pSwapData->pLock);
        const unsigned int uiIndex = FindIndexInArray(pSwapData->SwapDataA, &BehaviorGraphSwapDataIdentifierComparisonFunctor, arHandleC);
        if (uiIndex != 0xFFFFFFFF)
        {
            if (!ItemAt(pSwapData->SwapDataA, uiIndex).pSharedData)
            {
                if (RetrieveAndSetupSharedData(arAnimationGraphC, uiIndex + 1, ItemAt(pSwapData->SwapDataA, uiIndex), pSwapData->spRoot, pSwapData->spGraph, arePriorityC))
                    RelinkGlobalTransitions(arAnimationGraphC, pSwapData->SwapDataA, pSwapData->spRoot);
            }
            eResult = ItemAt(pSwapData->SwapDataA, uiIndex).pSharedData ? SGLR_LOADED : SGLR_LOADING;
        }
    }
    return eResult;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_IsSubGraphLoaded
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f3bc0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:429
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSBehaviorGraphSwapSingleton_ReleaseSubGraph {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1416f3bc0 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: QSize and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};

struct BShkbAnimationGraphSwapData;
class BShkbAnimationGraph;
class hkbBehaviorGraph;
class hkbStateMachine;

namespace
{
    // src: PDB 1.10.155 (struct, the members at their offsets)
    struct BehaviorGraphSwapData
    {
        SubgraphHandle SubgraphHandle;
        const SharedBehaviorGraphData* pSharedData;
        uint8_t unknown010[0x30];
        unsigned char ucUseCount;
        bool bWaitingForRemove;
    };

    // `anonymous namespace'::BehaviorGraphSwapDataIdentifierComparisonFunctor (src: PDB 1.10.155): the shared map has no name
    // at this address.
    bool BehaviorGraphSwapDataIdentifierComparisonFunctor(const BehaviorGraphSwapData& arSwapData, const SubgraphHandle& arHandle);

    // src: PC_PDB_2019 0x1416f5450
    unsigned int TryRemoveBehaviorGraphSwap(const BShkbAnimationGraph& arAnimationGraph, BShkbAnimationGraphSwapData& arSwapData, unsigned int auiIndex);

    // src: PC_PDB_2019 0x1416f56f0
    void RelinkGlobalTransitions(const BShkbAnimationGraph& arAnimationGraphC, const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                                 hkRefPtr<hkbStateMachine>& aspStateMachineClone);
}

// src: PDB 1.10.155 (struct, the members at their offsets)
struct BShkbAnimationGraphSwapData
{
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;
    BSSpinLock& rInstanceDataLock;
};

// src: PDB 1.10.155 (class, the members at their offsets)
class BShkbAnimationGraph
{
public:
    BShkbAnimationGraphSwapData*& QSwapData() { return pSwapData; }

    uint8_t unknown000[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
    uint8_t unknown3a8[0x22];
    bool bQueuedRelinkGlobalTransitions;
};


// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// loads where the code calls QInstance().
extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

class BSBehaviorGraphSwapSingleton;

namespace BSBehaviorGraphSwapUtils
{
    // src: PC_PDB_2019 0x1416fce30
    bool ConvertFromSubGraphHandleToID(const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier);
}

// src: PDB 1.10.155 (class BSBehaviorGraphSwapSingleton: the member ReleaseSubGraph with its parameters; the bases, the size 0x18 and the rest of the layout are left out)
class BSBehaviorGraphSwapSingleton
{
public:
    // src: PC_PDB_2019 0x1416f3bc0
    bool ReleaseSubGraph(BShkbAnimationGraph& arAnimationGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier, const bool abShouldPerformRelinkC);
};

// ours: the first index whose entry the predicate accepts, or the all-ones sentinel when none does: the array search the caller
// inlines, calling the predicate through a copy of the function pointer.
template <class TArrayItem, class TArrayAllocator, class TSearchKey>
inline unsigned int FindIndexInArray(BSTArray<TArrayItem, TArrayAllocator>& arArray, bool (*apFunc)(const TArrayItem&, const TSearchKey&), const TSearchKey& arKey)
{
    bool (*pFunc)(const TArrayItem&, const TSearchKey&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.QSize();
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(arArray[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

bool BSBehaviorGraphSwapSingleton::ReleaseSubGraph(BShkbAnimationGraph& arAnimationGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier,
                                                   const bool abShouldPerformRelinkC)
{
    bool bRemovedSwap = false; // whether the entry was removed from the swap array, read after the lock scope by the relink handling (the PDB lists no such local)
    bool bFound = false; // Q14: whether an entry matched the handle, kept for the bytes (the PDB lists no such local); declared inside the swap-data block it is 393 B with a tail jump, at function scope 387 B
    BShkbAnimationGraphSwapData* pSwapData = arAnimationGraph.QSwapData();
    if (pSwapData)
    {
        {
            BSAutoLock<BSSpinLock> lock(pSwapData->rInstanceDataLock);
            const unsigned int uiIndex = FindIndexInArray(pSwapData->SubBehaviorA, &BehaviorGraphSwapDataIdentifierComparisonFunctor, arHandle);
            if (uiIndex != 0xFFFFFFFF)
            {
                bFound = true;
                --pSwapData->SubBehaviorA[uiIndex].ucUseCount;
                if (!pSwapData->SubBehaviorA[uiIndex].ucUseCount)
                {
                    pSwapData->SubBehaviorA[uiIndex].bWaitingForRemove = true;
                    TryRemoveBehaviorGraphSwap(arAnimationGraph, *pSwapData, uiIndex);
                    bRemovedSwap = true;
                }
                else
                {
                    BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton->RemoveSubGraph(pSwapData->SubBehaviorA[uiIndex].SubgraphHandle);
                }
            }
        }
        if (bRemovedSwap)
        {
            if (abShouldPerformRelinkC)
            {
                BSAutoLock<BSSpinLock> lock(pSwapData->rInstanceDataLock);
                RelinkGlobalTransitions(arAnimationGraph, pSwapData->SubBehaviorA, pSwapData->spSwapStateMachineClone);
            }
            else
            {
                arAnimationGraph.bQueuedRelinkGlobalTransitions = true;
            }
        }
    }
    return bFound ? static_cast<unsigned char>(BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(arHandle, arIdentifier)) : false;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_ReleaseSubGraph
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f3ed0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:509
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* apString);
    ~BSFixedString();

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitial = 0);
}

template <class T, uint32_t N>
class FixedLengthMemoryManagementPol {
public:
    T m_buffer[N];
};

template <class T, uint32_t N, template <class, uint32_t> class Allocator>
class BSStringT : public Allocator<T, N> {
public:
    BSStringT() : m_data(0), m_size(0), m_max(0) {}
    ~BSStringT() { m_data = 0; }

    bool Set(const char* apText, size_t auiMaxLen = 0);

    const char* c_str() const { return m_data ? m_data : ""; }
    operator const char*() const { return c_str(); }

    T* m_data;
    uint16_t m_size;
    uint16_t m_max;
};

template <uint32_t N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
public:
    BSStaticStringT() {}
    explicit BSStaticStringT(const char* apText) { this->Set(apText, 0); }
};

namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arDir, BSStaticStringT<260>& arFile);
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

template <class T, class Pred, class Alloc, class Key>
uint32_t FindInArray(const BSTArray<T, Alloc>& arArray, const Key& arKey, uint32_t auiStartIndex, Pred apPred) {
    const uint32_t count = arArray.size;
    uint32_t result = static_cast<uint32_t>(-1);
    for (uint32_t i = auiStartIndex; i < count && result == static_cast<uint32_t>(-1); ++i) {
        if (apPred(static_cast<const T*>(arArray.QBuffer())[i], arKey)) {
            result = i;
        }
    }
    return result;
}

class hkaAnimationBinding;

struct BSTSmartPointerHavokRefCount {
    static void Acquire(hkbAnimationBindingWithTriggers* apObj) {
        if (apObj) {
            apObj->addReference();
        }
    }
    static void Release(hkbAnimationBindingWithTriggers* apObj) {
        if (apObj) {
            apObj->removeReference();
        }
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pData(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pData(arOther.pData) {
        RefCountPolicy::Acquire(pData);
    }
    ~BSTSmartPointer() {
        RefCountPolicy::Release(pData);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        if (pData != arOther.pData) {
            if (pData) {
                RefCountPolicy::Release(pData);
            }
            pData = arOther.pData;
            if (pData) {
                RefCountPolicy::Acquire(pData);
            }
        }
        return *this;
    }

    T* get() const { return pData; }
    operator T*() const { return pData; }

    T* pData;
};

template <class Key, class Val>
struct ClipBindingEntry {
    Key key;
    Val value;
    ClipBindingEntry* next;
};

template <class Key, class Val>
class ClipBindingTable {
public:
    typedef ClipBindingEntry<Key, Val> Entry;

    const Entry* GetAt(const Entry* apEntries, uint32_t auiHash, const Key& arKey) const {
        const Entry* found = 0;
        if (apEntries) {
            const Entry* entry = &apEntries[auiHash & (capacity - 1)];
            if (entry && entry->next != 0) {
                do {
                    if (entry->key == arKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        return found;
    }

    bool GetAt(const Key& arKey, Val& arValue) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* entry = GetAt(pEntries, hash, arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

struct BehaviorGraphSwapSubData {
    void* unk00;
    ClipBindingTable<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> > clipBindings;
};

struct BehaviorGraphSwapData {
    uint64_t handle;
    BehaviorGraphSwapSubData* pSubData;
    uint64_t unk10[7];
};

bool BehaviorGraphSwapDataRootGraphComparisonFunctor(const BehaviorGraphSwapData& arSwapData, unsigned __int64 auiRootSubGraph);

class hkbStateMachine;
class hkbBehaviorGraph;
struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> swapDataA;
    hkbStateMachine* pSwapStateMachine;
    hkbBehaviorGraph* pUnk20;
    BSSpinLock* pLock;
};



struct BSActiveGraphIfInactiveEvent;
struct BSTransformDeltaEvent;

class hkbCharacter {
public:
    uint64_t fields[27];
};

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
public:
    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    uint64_t LoadedEventPayloadA[3];
    uint64_t iStateQueueA[5];
    uint64_t SpeedContourQueueA[5];
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    uint64_t ProjectHandle;
    void* pProjectDBData;
    hkbBehaviorGraph* sphkbBehaviorGraph;
    uint64_t uiHolderID;
    NiAVObject* spSkeletonRoot;
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
};





class BSBehaviorGraphSwapSingleton :
    public IBehaviorGraphSwapSingleton,
    public IBehaviorGraphSymbolSwapSingleton,
    public BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    hkbAnimationBindingWithTriggers* GetClipGeneratorBinding(
        BShkbAnimationGraph& arAnimationGraph,
        unsigned __int64 auiRootSubGraph,
        char const* apAnimationName);
};

// src: PC_PDB_2019 0x1416f3ed0
hkbAnimationBindingWithTriggers* BSBehaviorGraphSwapSingleton::GetClipGeneratorBinding(
    BShkbAnimationGraph& arAnimationGraph,
    unsigned __int64 auiRootSubGraph,
    char const* apAnimationName) {
    BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> result;
    BShkbAnimationGraphSwapData* swapData = arAnimationGraph.pSwapData;
    if (swapData) {
        BSAutoLock<BSSpinLock> lock(*swapData->pLock);
        uint32_t idx = FindInArray(swapData->swapDataA, auiRootSubGraph, 0, BehaviorGraphSwapDataRootGraphComparisonFunctor);
        if (idx != static_cast<uint32_t>(-1)) {
            BSStaticStringT<260> animationPath;
            BSStaticStringT<260> animationFile;
            animationFile.Set(apAnimationName, 0);
            FilePathUtilities::SplitPath(animationFile, animationPath, animationFile);
            FilePathUtilities::SplitExt(animationFile, animationFile, animationPath);
            BSFixedString animationName(animationFile);
            static_cast<const BehaviorGraphSwapData*>(swapData->swapDataA.QBuffer())[idx].pSubData->clipBindings.GetAt(animationName, result);
        }
    }
    return result;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f4330  bsanimation/BSBehaviorGraphSwapSingleton.cpp:584
namespace ns_BSBehaviorGraphSwapSingleton_OnActivateImpl {
// src: PC_PDB_2019 0x1416f4330
// The behavior-graph swap singleton's activate pass: clone the default generator into the animation graph's
// swap data, remember the graph being activated, and re-register every swapped generator with the state machine
// (or drop the swap when the entry is a swap target that no longer applies).

class hkbBehaviorGraph;
class hkbNode;
class hkbGenerator;
class hkbStateMachine;
class hkbCharacter;
class BShkbAnimationGraph;

class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbPhysicsInterface;
class hkbContext
{
public:
    hkbCharacter* m_character;            // 00
    hkbBehaviorGraph* m_rootBehavior;     // 08
    hkbBehaviorGraph* m_behavior;         // 10
    void* m_nodeToIndexMap;               // 18
    hkbEventQueue* m_eventQueue;                   // 20
    hkbSharedEventQueue* m_sharedEventQueue;             // 28
    hkbGeneratorOutputListener* m_generatorOutputListener;      // 30
    hkbSyncVariableSetup* m_syncVariableSetup;            // 38
    bool m_eventTriggeredTransition;      // 40
    void* m_nodeIdToInternalState;        // 48
    hkbPhysicsInterface* m_physicsInterface;             // 50
    hkbAttachmentManager* m_attachmentManager;            // 58
};

class hkbCharacter
{
public:
    char m_pad00[0x80];                   // 00
    hkbBehaviorGraph* m_pBehaviorGraph;   // 80
};

class hkbNodeInfo
{
public:
    char m_pad00[0x38];                   // 00
    unsigned __int64 m_name;              // 38
};

class hkbGenerator;

class hkbNode : public hkReferencedObject
{
public:
    char m_pad10[0x28];                   // 10
    unsigned __int64 m_name;              // 38
};

class hkbGenerator : public hkbNode
{
};

class BehaviorGraphSwapInstance
{
public:
    char m_pad00[0xc0];                   // 00
    hkbGenerator* m_pReplacement;         // c0
};

class hkbStateMachine : public hkbGenerator
{
public:
    void addState(int iStateId, hkbGenerator* pGenerator, const char* pName);   // 0x14189b350
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    hkbNode* getOrCreateNodeClone(hkbContext const& arContext, hkbNode* pNode, bool bRecursive);   // 0x14173d8a0
};

struct BShkbAnimationGraphSwapData
{
    struct Entry
    {
        char m_pad00[8];                  // 00
        BehaviorGraphSwapInstance* m_pInstance;   // 08
        char m_pad10[0x31];               // 10
        bool m_bSwapTarget;               // 41
        char m_pad42[6];                  // 42
    };

    Entry* m_pEntries;                            // 00
    void* m_pUnk08;                               // 08
    unsigned int m_uiCount;                       // 10
    char m_pad14[4];                              // 14
    hkRefPtr<hkbStateMachine> m_pStateMachine;    // 18
    hkRefPtr<hkbBehaviorGraph> m_pBehavior;       // 20
    BSSpinLock* m_pLock;                          // 28
    char m_pad30[0x18];                           // 30
};

class BShkbAnimationGraph
{
public:
    char m_pad00[0x3a0];                          // 00
    BShkbAnimationGraphSwapData* m_pSwapData;     // 3a0
    char m_pad3a8[0x22];                          // 3a8
    bool m_bSwapDataChanged;                      // 3ca
};

class BSBehaviorGraphSwapGenerator
{
public:
    char m_pad00[0x90];                   // 00
    hkbNode* m_pDefaultGenerator;         // 90
};

namespace BShkbAnimationGraphHelpers
{
    BShkbAnimationGraph* GetGraphFromContext(hkbContext const& arContext);   // 0x141627da0
}

unsigned int TryRemoveBehaviorGraphSwap(BShkbAnimationGraph const& arGraph, BShkbAnimationGraphSwapData& arSwapData,
                           unsigned int uiIndex);   // 0x1416f5450


class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~BSBehaviorGraphSwapSingleton();

private:
    virtual void OnActivateImpl(hkbContext const& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator);
};

__forceinline hkbBehaviorGraph* GetRootBehavior(hkbContext const& arContext)
{
    if (arContext.m_rootBehavior)
        return arContext.m_rootBehavior;
    return arContext.m_character->m_pBehaviorGraph;
}

void BSBehaviorGraphSwapSingleton::OnActivateImpl(hkbContext const& arContext,
                                                  BSBehaviorGraphSwapGenerator& arSwapGenerator)
{
    hkbBehaviorGraph* pRoot = GetRootBehavior(arContext);
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    if (!pRoot || !pGraph)
        return;

    BShkbAnimationGraphSwapData* pSwapData = pGraph->m_pSwapData;
    if (!pSwapData)
        return;

    BSAutoLock<BSSpinLock> kLock(*pSwapData->m_pLock);

    pSwapData->m_pStateMachine = static_cast<hkbStateMachine*>(
        GetRootBehavior(arContext)->getOrCreateNodeClone(arContext, arSwapGenerator.m_pDefaultGenerator, false));
    pSwapData->m_pBehavior = arContext.m_behavior;

    if (pSwapData->m_pStateMachine)
    {
        for (unsigned int i = 0; i < pSwapData->m_uiCount; ++i)
        {
            if (!pSwapData->m_pEntries[i].m_pInstance)
                continue;
            if (!pSwapData->m_pEntries[i].m_pInstance->m_pReplacement)
                continue;

            if (pSwapData->m_pEntries[i].m_bSwapTarget && TryRemoveBehaviorGraphSwap(*pGraph, *pSwapData, i))
            {
                pGraph->m_bSwapDataChanged = true;
                continue;
            }

            hkbGenerator* pGen = pSwapData->m_pEntries[i].m_pInstance->m_pReplacement;
            pSwapData->m_pStateMachine->addState(i + 1, pGen, (const char*)(pGen->m_name & ~(unsigned __int64)1));
        }
    }
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_OnActivateImpl

// @f4 0x1416f4700  bsanimation/BSBehaviorGraphSwapSingleton.cpp:661
namespace ns_BSBehaviorGraphSwapSingleton_OnCloneImpl {

class hkbBehaviorGraph {
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap);

    char pad00[0x30];
    unsigned __int64 m_userData;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    unsigned int capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * N];
    };
    unsigned int size;

    const T* GetData() const { return (capacity & 0x80000000) ? reinterpret_cast<const T*>(local) : heap; }
    const T& operator[](unsigned i) const { return GetData()[i]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};

struct BehaviorGraphSymbolMaps {
    const hkbBehaviorGraph* pSubBehaviorTemplate;
    hkbSymbolIdMap* pEventIdMap;
    hkbSymbolIdMap* pVariableIdMap;
    hkbSymbolIdMap* pCharacterPropertyIdMap;

    bool operator==(const hkbBehaviorGraph* const& apTemplate) const { return apTemplate == pSubBehaviorTemplate; }
};

struct BehaviorGraphSwapData {
    SubgraphHandle handle;
    const void* pSharedData;
    BSTSmallArray<BehaviorGraphSymbolMaps, 1> SymbolMapsA;
    unsigned char ucUseCount;
    bool bWaitingForRemove;
    char flags[6];
};

class hkbStateMachine;
struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    hkbStateMachine* spSwapStateMachineClone;
    hkbBehaviorGraph* spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

class BShkbAnimationGraph {
public:
    char animationState[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& arRootBehavior);
}

extern bool CompareBehaviorGraphSwapDataToSubBehaviorRoot(const BehaviorGraphSwapData& arGraphSwapData, const hkbBehaviorGraph* apSubBehaviorRoot);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

template <class T, unsigned N, class Value>
unsigned Find(const BSTSmallArray<T, N>& arArray, const Value& arValue, unsigned aiStartIndex) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arArray[i] == arValue)
            found = i;
    }
    return found;
}

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
    virtual void OnCloneImpl(const hkbBehaviorGraph& arRootBehavior, const hkbBehaviorGraph& arSubBehaviorTemplate, hkbBehaviorGraph& arSubBehaviorClone);
    char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f4700
void BSBehaviorGraphSwapSingleton::OnCloneImpl(const hkbBehaviorGraph& arRootBehavior, const hkbBehaviorGraph& arSubBehaviorTemplate, hkbBehaviorGraph& arSubBehaviorClone)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
    if (pGraph) {
        BShkbAnimationGraphSwapData* pSwapData = pGraph->pSwapData;
        if (pSwapData) {
            BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
            const hkbBehaviorGraph* pSubBehaviorRoot = reinterpret_cast<const hkbBehaviorGraph*>(arSubBehaviorTemplate.m_userData);
            unsigned uiIndex = Find(pSwapData->SubBehaviorA, pSubBehaviorRoot, 0, CompareBehaviorGraphSwapDataToSubBehaviorRoot);
            if (uiIndex != ~0u) {
                const hkbBehaviorGraph* pTemplate = &arSubBehaviorTemplate;
                unsigned uiMapIndex = Find(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA, pTemplate, 0);
                if (uiMapIndex != ~0u) {
                    arSubBehaviorClone.setEventIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pEventIdMap);
                    arSubBehaviorClone.setVariableIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pVariableIdMap);
                    arSubBehaviorClone.setCharacterPropertyIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pCharacterPropertyIdMap);
                }
            }
        }
    }
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_OnCloneImpl

// @f4 0x1416f48e0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:693
namespace ns_BSBehaviorGraphSwapSingleton_OnSubBehaviorActivateImpl {
class hkbNode {
public:
  char pad00[0x30];
  unsigned __int64 m_userData;
};
class hkbBehaviorGraph : public hkbNode {
public:
  hkbNode *getNodeTemplate(const hkbNode *nodeClone) const;
};
class hkbCharacter {
public:
  char pad00[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior != 0 ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
};

struct BSSubGraphActivationUpdate {
  SubgraphIdentifier IdentifierC;
  bool bActivatedC;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};

struct BehaviorGraphSwapData {
  SubgraphHandle handle;
  const void *pSharedData;
  char symbolMapStorage[0x30];
  unsigned char ucUseCount;
  bool bWaitingForRemove;
  char flags[6];
};


class hkbStateMachine;
struct BShkbAnimationGraphSwapData {
  BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
  hkbStateMachine* spSwapStateMachineClone;
  hkbBehaviorGraph* spLocalBehavior;
  BSSpinLock *rInstanceDataLock;
};

class BShkbAnimationGraph {
public:
  char animationState[0x118];
  BSTEventSource<BSSubGraphActivationUpdate> SubGraphActivationSource;   // 0x118
  char pad[0x3a0 - 0x118 - 1];
  BShkbAnimationGraphSwapData *pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph *GetGraphFromContext(const hkbContext &arContext);
}
namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle &arulHandle, SubgraphIdentifier &arIdentifier);
}
extern bool CompareBehaviorGraphSwapDataToSubBehaviorRoot(const BehaviorGraphSwapData &arGraphSwapData, const hkbBehaviorGraph *apSubBehaviorRoot);
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *self);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator> &arArray, const Value &arValue, unsigned aiStartIndex,
              Predicate &arFunctor) {
  unsigned found = ~0u;
  const unsigned size = arArray.size;
  for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
    const T *entries = static_cast<const T *>(arArray.data);
    if (arFunctor(entries[i], arValue))
      found = i;
  }
  return found;
}

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
public:
  virtual void OnSubBehaviorActivateImpl(const hkbContext &arContext, hkbBehaviorGraph &arSubBehavior);
  char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f48e0
void BSBehaviorGraphSwapSingleton::OnSubBehaviorActivateImpl(const hkbContext &arContext,
                                                             hkbBehaviorGraph &arSubBehavior) {
  BShkbAnimationGraph *pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
  hkbBehaviorGraph *pRoot = arContext.getRootBehavior();
  const hkbBehaviorGraph *pTemplate =
      static_cast<const hkbBehaviorGraph *>(pRoot ? pRoot->getNodeTemplate(&arSubBehavior) : 0);
  BShkbAnimationGraphSwapData *pSwapData = pGraph ? pGraph->pSwapData : 0;
  if (pTemplate && pTemplate == reinterpret_cast<const hkbBehaviorGraph *>(arSubBehavior.m_userData) && pSwapData) {
    BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
    unsigned uiIndex = Find(pSwapData->SubBehaviorA, pTemplate, 0, CompareBehaviorGraphSwapDataToSubBehaviorRoot);
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);
    if (uiIndex != ~0u) {
      const BehaviorGraphSwapData *entries = static_cast<const BehaviorGraphSwapData *>(pSwapData->SubBehaviorA.data);
      if (BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(entries[uiIndex].handle, identifier) && pGraph) {
        BSSubGraphActivationUpdate event;
        event.IdentifierC = identifier;
        event.bActivatedC = true;
        pGraph->SubGraphActivationSource.Notify(event);
      }
    }
  }
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_OnSubBehaviorActivateImpl

// @f4 0x1416f4a50  bsanimation/BSBehaviorGraphSwapSingleton.cpp:716
namespace ns_BSBehaviorGraphSwapSingleton_OnSubBehaviorDeactivateImpl {
class hkbNode {
public:
    char pad00[0x30];
    unsigned __int64 m_userData;
};

class hkbBehaviorGraph : public hkbNode {
public:
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
};

class hkbCharacter {
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    unsigned int capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * N];
    };
    unsigned int size;
};


extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* self);


struct BehaviorGraphSwapData {
    SubgraphHandle handle;
    const void* pSharedData;
    BSTSmallArray<void*, 4> SymbolMapsA;
    unsigned char ucUseCount;
    bool bWaitingForRemove;
    char flags[6];
};

class hkbStateMachine;
struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    hkbStateMachine* spSwapStateMachineClone;
    hkbBehaviorGraph* spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

template <class E>
class BSTEventSource {
    char eventSourceState[0x58];
public:
    void Notify(const E& arEvent);
};

class BShkbAnimationGraph {
public:
    char animationState[0x118];
    BSTEventSource<BSSubGraphActivationUpdate> SubGraphActivationUpdateEvent;
    char animationState2[0x3a0 - 0x118 - 0x58];
    BShkbAnimationGraphSwapData* pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}

namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle& arulHandle, SubgraphIdentifier& arIdentifier);
}

extern bool CompareBehaviorGraphSwapDataToSubBehaviorRoot(const BehaviorGraphSwapData& arGraphSwapData, const hkbBehaviorGraph* apSubBehaviorRoot);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
    virtual void OnSubBehaviorDeactivateImpl(const hkbContext& arContext, hkbBehaviorGraph& arSubBehavior);
    char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f4a50
void BSBehaviorGraphSwapSingleton::OnSubBehaviorDeactivateImpl(const hkbContext& arContext, hkbBehaviorGraph& arSubBehavior)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    hkbBehaviorGraph* pRootBehavior = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph;
    const hkbBehaviorGraph* pTemplate = pRootBehavior ? static_cast<const hkbBehaviorGraph*>(pRootBehavior->getNodeTemplate(&arSubBehavior)) : 0;
    BShkbAnimationGraphSwapData* pSwapData = pGraph ? pGraph->pSwapData : 0;
    if (pTemplate && pTemplate == reinterpret_cast<const hkbBehaviorGraph*>(arSubBehavior.m_userData) && pSwapData) {
        BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
        unsigned uiIndex = Find(pSwapData->SubBehaviorA, pTemplate, 0, CompareBehaviorGraphSwapDataToSubBehaviorRoot);
        SubgraphIdentifier identifier;
        SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);
        if (uiIndex != ~0u) {
            BehaviorGraphSwapData* pEntries = static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data);
            if (BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(pEntries[uiIndex].handle, identifier) && pGraph) {
                BSSubGraphActivationUpdate event = { identifier, false };
                pGraph->SubGraphActivationUpdateEvent.Notify(event);
            }
        }
    }
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_OnSubBehaviorDeactivateImpl

// @f4 0x1416f4da0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:794
namespace ns_SubGraphEventSymbolMap_getExternal {
// (anonymous)::SubGraphEventSymbolMap::getExternal (0x1416f4da0): maps a sub graph's internal event id to the project's
// event id through the event's name; -1 when the project does not know it.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    __forceinline bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool BSTHashMapBase_Remove_WaitingOnQuestStageScripts(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

// A key string built through the engine's BSFixedString constructor and destructor.
class KeyString : public BSFixedString
{
public:
    explicit KeyString(const char* apString) { BSFixedString_ctor_char(apString); }
    ~KeyString() { BSFixedString_dtor(); }

    void BSFixedString_ctor_char(const char* apString);   // BSFixedString::BSFixedString(const char*)
    void BSFixedString_dtor();                       // BSFixedString::~BSFixedString()
};

extern const char str_empty[];   // ""

class hkbBehaviorGraphStringData
{
public:
    // the event names: an hkArray of hkStringPtr, each a char pointer whose low bit is an ownership flag
    const char* GetEventName(int i) const { return reinterpret_cast<const char*>(reinterpret_cast<unsigned __int64>(m_eventNames[i]) & ~1ull); }

    char cPad00[0x10];
    const char** m_eventNames;              // 10
    int m_eventNamesSize;                   // 18
    int m_eventNamesCapacityAndFlags;       // 1c
};

class hkbBehaviorGraphData
{
public:
    char cPad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;   // 68
};

class hkbBehaviorGraph
{
public:
    char cPad000[0xc8];
    hkbBehaviorGraphData* m_data;               // c8
};


class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void Vfunc08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getExternal(int aiInternalID) const;     // 20
};

class hkbProjectData
{
public:
    char cPad000[0xf0];
    hkbSymbolIdMap* m_eventIdMap;                 // f0
};

namespace BShkbHkxDB
{
    struct ProjectDBData
    {
        char cPad000[0xa8];
        BSTHashMap<BSFixedString, int> kEventNameToID;     // a8
    };
}

class BShkbAnimationGraph
{
public:
    BShkbHkxDB::ProjectDBData* GetProjectDBData() const { return pProjectDBData; }
    BSTHashMap<BSFixedString, int>* GetEventNameMap() const { return pProjectDBData ? &pProjectDBData->kEventNameToID : 0; }

    char cPad000[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 370
};

namespace
{
    class SubGraphEventSymbolMap : public hkbSymbolIdMap
    {
    public:
        virtual int getExternal(int aiInternalID) const;

        const BSTHashMap<BSFixedString, int>* GetEventMap() const
        {
            BShkbHkxDB::ProjectDBData* pData = pGraph->pProjectDBData;
            return pData ? &pData->kEventNameToID : 0;
        }

        char cPad08[0x28];
        BShkbAnimationGraph* pGraph;            // 30
        hkbBehaviorGraph* pBehaviorGraph;       // 38
        char cPad40[0x8];
        hkbProjectData* pProjectData;           // 48
    };
}

// src: PC_PDB_2019 0x1416f4da0
int SubGraphEventSymbolMap::getExternal(int aiInternalID) const
{
    const int* const& rpID = &aiInternalID;
    int iID = *rpID;
    if (pProjectData->m_eventIdMap)
        iID = pProjectData->m_eventIdMap->getExternal(*rpID);
    const char* pName;
    hkbBehaviorGraphData* pData = pBehaviorGraph->m_data;
    hkbBehaviorGraphStringData* pStrings;
    if (pData && (pStrings = pData->m_stringData) != 0 && iID < pStrings->m_eventNamesSize)
        pName = pStrings->GetEventName(iID);
    else
        pName = str_empty;
    KeyString eventName(pName);
    int iResult = -1;
    if (pGraph->GetEventNameMap())
        pGraph->GetEventNameMap()->GetValue(eventName, iResult);
    return iResult;
}
}   // namespace ns_SubGraphEventSymbolMap_getExternal

// @f4 0x1416f5010  bsanimation/BSBehaviorGraphSwapSingleton.cpp:831
namespace ns_SubGraphVariableSymbolMap_getExternal {
// src: PC_PDB_2019 0x1416f5010
// `anonymous namespace'::SubGraphVariableSymbolMap::getExternal

extern const char str_empty[];

struct BSFixedString {
    BSFixedString(const char* s);
    ~BSFixedString();
    const char* data;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

struct hkbSymbolIdMap {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual int getIndex() = 0;
};

struct ProviderHolder {
    char pad0[0x100];
    hkbSymbolIdMap* provider;
};

struct NameArray {
    char pad0[0x30];
    const char* const* data;
    int count;
};

struct StringArrayHolder {
    char pad0[0x68];
    NameArray* array;
};

struct StringHolder {
    char pad0[0xc8];
    StringArrayHolder* names;
};

struct Node {
    const char* key;
    int value;
    char padC[4];
    Node* next;
};

struct Map {
    char pad0[0xc];
    uint32_t bucketCount;
    char pad10[0x8];
    Node* sentinel;
    char pad20[0x8];
    Node* buckets;
};

struct Table {
    char pad0[0x78];
    Map map;
};

struct SymbolTableHolder {
    char pad0[0x370];
    Table* table;
    Map* getMap() const { return table ? (Map*)((char*)table + 0x78) : 0; }
};

namespace {

struct SubGraphVariableSymbolMap {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual int getExternal(int aiInternalID) const;

    char pad8[0x28];
    SymbolTableHolder* symbols;
    StringHolder* strings;
    char pad40[0x8];
    ProviderHolder* provider;
};

// src: PC_PDB_2019 0x1416f5010
int SubGraphVariableSymbolMap::getExternal(int aiInternalID) const {
    int index = provider->provider ? provider->provider->getIndex() : aiInternalID;

    unsigned int crc;
    const char* variableName;
    StringArrayHolder* names = strings->names;
    if (names) {
        NameArray* array = names->array;
        if (array && index < array->count)
            variableName = (const char*)((uintptr_t)array->data[index] & ~(uintptr_t)1);
        else
            variableName = str_empty;
    } else {
        variableName = str_empty;
    }

    BSFixedString variableNameString(variableName);

    int result = -1;
    if (symbols->table && (Map*)((char*)symbols->table + 0x78)) {
        {
            Map* map = symbols->getMap();
            BSCRC32::GenerateCRC(crc, (uint64_t)variableNameString.data, 0);
            Node* buckets = map->buckets;
            if (buckets) {
                size_t hash = (size_t)crc & (size_t)(map->bucketCount - 1);
                Node* node = buckets + hash;
                if (node && node->next) {
                    const char* key = variableNameString.data;
                    Node* it = node;
                    while (it->key != key) {
                        it = it->next;
                        if (!it)
                            break;
                        if (it != map->sentinel)
                            continue;
                        it = 0;
                        break;
                    }
                    union { Node* nodePtr; uintptr_t bits; } hit;
                    hit.nodePtr = it;
                    if (hit.bits)
                        result = hit.nodePtr->value;
                }
            }
        }
    }

    return result;
}

} // namespace
}   // namespace ns_SubGraphVariableSymbolMap_getExternal

// @f4 0x1416f5120  bsanimation/BSBehaviorGraphSwapSingleton.cpp:853
namespace ns_SubGraphVariableSymbolMap_getInternal {
class BSFixedString
{
public:
    BSFixedString(const char* apText);
    ~BSFixedString();

    const char* m_pData;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, uint64_t auiData, uint32_t auiSeed);
}

struct VariableNameTable
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28;
    uintptr_t* m_pNames;
    int m_iCount;
};

struct BehaviorGraphData
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    VariableNameTable* m_pNameTable;
};

struct BehaviorGraphHolder
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0;
    BehaviorGraphData* m_pData;
};

extern "C" const char str_empty[];

struct BehaviorGraphRoot
{
    uint8_t m_kData[0x248];
    BehaviorGraphHolder* m_pHolder;

    const char* GetVariableName(int aiExternalID) const
    {
        if (m_pHolder && m_pHolder->m_pData && m_pHolder->m_pData->m_pNameTable)
        {
            VariableNameTable* pTable = m_pHolder->m_pData->m_pNameTable;
            if (aiExternalID >= 0 && aiExternalID < pTable->m_iCount)
                return reinterpret_cast<const char*>(pTable->m_pNames[aiExternalID] & ~static_cast<uintptr_t>(1));
        }
        return str_empty;
    }
};

struct VariableHashEntry
{
    const char* m_pKey;
    int m_iValue;
    int m_iPad;
    VariableHashEntry* m_pNext;
};

struct VariableHashTable
{
    uint64_t m_kField00;
    uint32_t m_kField08;
    uint32_t m_uiSize;
    uint64_t m_kField10;
    VariableHashEntry* m_pSentinel;
    uint64_t m_kField20;
    VariableHashEntry* m_pEntries;

    VariableHashEntry* Find(const BSFixedString& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.m_pData), 0);
        if (!m_pEntries)
            return 0;
        VariableHashEntry* pEntry = &m_pEntries[uiHash & (m_uiSize - 1)];
        if (!pEntry || !pEntry->m_pNext)
            return 0;
        VariableHashEntry* pFound = 0;
        do
        {
            if (pEntry->m_pKey == arKey.m_pData)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->m_pNext;
        } while (pEntry && pEntry != m_pSentinel);
        return pFound;
    }
};

class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getExternal();
    virtual int getInternal(int aiExternalID) const;
};

struct BehaviorGraphProvider
{
    uint8_t m_kData[0x100];
    hkbSymbolIdMap* m_pInnerMap;
};

namespace
{
    class SubGraphVariableSymbolMap : public hkbSymbolIdMap
    {
    public:
        virtual int getInternal(int aiExternalID) const;

        uint64_t m_kField08;
        uint64_t m_kField10;
        uint64_t m_kField18;
        uint64_t m_kField20;
        uint64_t m_kField28;
        BehaviorGraphRoot* m_pRoot;
        uint64_t m_kField38;
        VariableHashTable* m_pTable;
        BehaviorGraphProvider* m_pProvider;
    };

    // src: PC_PDB_2019 0x1416f5120
    int SubGraphVariableSymbolMap::getInternal(int aiExternalID) const
    {
        BSFixedString variableName(m_pRoot->GetVariableName(aiExternalID));
        VariableHashEntry* pEntry = m_pTable->Find(variableName);
        if (pEntry)
        {
            int iSlot = pEntry->m_iValue;
            if (iSlot >= 0)
            {
                hkbSymbolIdMap* pInnerMap = m_pProvider->m_pInnerMap;
                if (pInnerMap)
                    return pInnerMap->getInternal(iSlot);
            }
        }
        return -1;
    }
}
}   // namespace ns_SubGraphVariableSymbolMap_getInternal

// @f4 0x1416f5320  bsanimation/BSBehaviorGraphSwapSingleton.cpp:901
namespace ns_SubGraphCharacterPropertySymbolMap_getInternal {
class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    const char* data;
};
namespace BSCRC32 { void GenerateCRC(unsigned int&, uint64_t, unsigned int); }
extern const char str_empty[];

struct hkbBehaviorGraphStringData {
    char pad00[0x40];
    hkArrayBase<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
    char pad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
};
struct hkbBehaviorGraph {
    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;
    char padD0[0x30];
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* m_characterPropertyIdMap;
};
struct BShkbAnimationGraph {
    char pad00[0x248];
    hkbBehaviorGraph* behaviorGraph;
    const char* characterPropertyName(int id) const {
        if (behaviorGraph && behaviorGraph->m_data && behaviorGraph->m_data->m_stringData) {
            const hkArrayBase<hkStringPtr>& names = behaviorGraph->m_data->m_stringData->m_characterPropertyNames;
            if (id >= 0 && id < names.getSize())
                return names[id].cString();
        }
        return str_empty;
    }
};

struct PropertyMap {
    struct Property { BSFixedString name; int id; };
    struct Entry { Property value; Entry* next; };
    char pad00[12];
    unsigned capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    const Entry* find(const BSFixedString& name) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(name.data), 0);
        const Entry* entry = entries ? &entries[(capacity - 1) & hash] : 0;
        if (!entry || !entry->next)
            return 0;
        do {
            if (entry->value.name.data == name.data)
                break;
            entry = entry->next;
            // Q14: A null link ends the loop; a non-null sentinel returns a miss directly.
            if (entry && entry == sentinel)
                return 0;
        } while (entry);
        return entry;
    }
};

namespace {
class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap {
    char pad10[0x20];
    BShkbAnimationGraph* animationGraph;
    char pad38[8];
    PropertyMap* properties;
    hkbBehaviorGraph* parentGraph;
public:
    virtual int getInternal(int aiExternalID) const;
};
}

// src: PC_PDB_2019 0x1416f5320
int SubGraphCharacterPropertySymbolMap::getInternal(int aiExternalID) const
{
    BSFixedString characterPropertyName(animationGraph->characterPropertyName(aiExternalID));
    const PropertyMap::Entry* entry = properties->find(characterPropertyName);
    if (entry && entry->value.id >= 0 && parentGraph->m_variableIdMap)
        return parentGraph->m_characterPropertyIdMap->getInternal(entry->value.id);
    return -1;
}
}   // namespace ns_SubGraphCharacterPropertySymbolMap_getInternal

// @f4 0x1416f56f0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:1122
namespace ns_RelinkGlobalTransitions {
// src: PC_PDB_2019 0x1416f56f0

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class hkbStateMachine;

class hkbBehaviorGraph : public hkReferencedObject {
public:
    // The global transition data shared by a behavior graph's state machines.
    class GlobalTransitionData : public hkReferencedObject {
    public:
        hkArray<void*> m_transitions;
        hkArray<void*> m_wildcardTransitions;
        hkPointerMap<void*, int> m_stateMachineToIndexMap;
        hkPointerMap<void*, int> m_templateToIndexMap;
        hkPointerMap<void*, int> m_stateMachineTemplateToIndexMap;
    };

    void setGlobalTransitionData(GlobalTransitionData* apGlobalTransitionData);

    char cPad10[0xe8 - 0x10];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;   // 0xe8
};

typedef hkbBehaviorGraph::GlobalTransitionData GlobalTransitionData;
typedef hkPointerMap<void*, int> TemplateMap;

struct hkbCharacter {
    char cPad00[0x80];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;              // 0x80
};

// The state machine templates of a behavior project (only the parts used here).
struct StateMachineTemplates {
    char cPad00[0xc0];
    void* pTemplates;                                         // 0xc0
    char cPadC8[0xe0 - 0xc8];
    char kTemplateSet[8];                                     // 0xe0
};

namespace BShkbHkxDB {
    struct ProjectDBData {
        char cPad00[0x30];
        char kTemplateSet[0x170 - 0x30];                      // 0x30
        char kGlobalTransitionCache[8];                       // 0x170
    };
}

class BShkbAnimationGraph {
public:
    char cPad00[0x1c8];
    hkbCharacter CharacterInstance;                           // 0x1c8
    char cPad250[0x370 - 0x1c8 - sizeof(hkbCharacter)];
    BShkbHkxDB::ProjectDBData* pProjectDBData;                // 0x370
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

namespace {
    struct BehaviorGraphSwapData {
        uint64_t uiPad00;
        StateMachineTemplates* pTemplates;                    // 0x08
        char cPad10[0x48 - 0x10];
    };
}

// `anonymous namespace'::CopyCachedGlobalTransitionDataIntoCurrent
void CopyCachedGlobalTransitionDataIntoCurrent(void* apCache, GlobalTransitionData* apData, void* apUnknown1, void* apUnknown2, bool abUnknown);
// `anonymous namespace'::InitializeGlobalTransitionDataForSwapStates
void InitializeGlobalTransitionDataForSwapStates(GlobalTransitionData* apData, const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                   hkbStateMachine* apStateMachineClone);
// `anonymous namespace'::AddStateMachineTemplateToMap
void AddStateMachineTemplateToMap(void* apTemplateSet, TemplateMap* apMap);

struct IDDQueueCollection {
    virtual bool QueueingEnabled();
};
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;   // IDDQueueCollection::pInstanceS

struct GlobalTransitionDataCleanupQueue;
void QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(void* apQueue, const hkRefPtr<GlobalTransitionData>& arItem);   // QueueWithOverflow::Push
void CleanupQueue_CleanupNow_GlobalTransitionDataQueuePolicy(GlobalTransitionDataCleanupQueue* apQueue, const hkRefPtr<GlobalTransitionData>& arItem);   // CleanupQueue::CleanupNow

// CleanupQueue<GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>
struct GlobalTransitionDataCleanupQueue {
    // Queues an item for cleanup, or cleans up at once when the queue collection is not queueing.
    void Add(const hkRefPtr<GlobalTransitionData>& arItem) {
        if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS->QueueingEnabled()) {
            MemoryContextScope kPushScope(0x73);
            QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(kQueue, arItem);
        } else {
            CleanupQueue_CleanupNow_GlobalTransitionDataQueuePolicy(this, arItem);
        }
    }

    char cPad00[0x80];
    char kQueue[8];                                           // 0x80: QueueWithOverflow<hkRefPtr<GlobalTransitionData>,64>
};
extern GlobalTransitionDataCleanupQueue* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;     // CleanupQueue<...>::pinstanceS

void RelinkGlobalTransitions(const BShkbAnimationGraph& arAnimationGraphC,
                   const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                   hkRefPtr<hkbStateMachine>& aspStateMachineClone) {
    MemoryContextScope kScope(0x73);
    hkbBehaviorGraph* pBehaviorGraph = arAnimationGraphC.CharacterInstance.m_behaviorGraph;
    if (pBehaviorGraph) {
        hkRefPtr<GlobalTransitionData> spData;
        spData.setAndDontIncrementRefCount(new GlobalTransitionData());

        BShkbHkxDB::ProjectDBData* pDBData = arAnimationGraphC.pProjectDBData;
        void* pCache = pDBData ? pDBData->kGlobalTransitionCache : 0;
        if (pCache)
            CopyCachedGlobalTransitionDataIntoCurrent(pCache, spData, 0, 0, true);

        InitializeGlobalTransitionDataForSwapStates(spData, arStateA, aspStateMachineClone);

        pDBData = arAnimationGraphC.pProjectDBData;
        void* pTemplateSet = pDBData ? pDBData->kTemplateSet : 0;
        if (pTemplateSet)
            AddStateMachineTemplateToMap(pTemplateSet, &spData->m_stateMachineTemplateToIndexMap);

        for (uint32_t i = 0; i < arStateA.GetSize(); ++i) {
            StateMachineTemplates* pTemplates = arStateA[i].pTemplates;
            if (pTemplates && pTemplates->pTemplates)
                AddStateMachineTemplateToMap(pTemplates->kTemplateSet, &spData->m_stateMachineTemplateToIndexMap);
        }

        if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS) {
            hkRefPtr<GlobalTransitionData> spoldGloblaTransitionData(pBehaviorGraph->m_globalTransitionData.val());
            // the queue gets a plain copy of the pointer; the reference is held by spoldGloblaTransitionData
            GlobalTransitionData* pOld = spoldGloblaTransitionData;
            if (spoldGloblaTransitionData)
                BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy->Add(reinterpret_cast<const hkRefPtr<GlobalTransitionData>&>(pOld));
        }

        pBehaviorGraph->setGlobalTransitionData(spData);
    }
}
}   // namespace ns_RelinkGlobalTransitions

// @f4 0x1416f5a50  bsanimation/BSBehaviorGraphSwapSingleton.cpp:1188
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SetupNewSharedData {
#define BSTARRAY_SPECIAL_MEMBERS

// src: reasoned name (the thread's current memory context, a thread-local the memory manager reads)
extern __declspec(thread) uint32_t etMemContextS;

class BShkbAnimationGraph;
class hkbBehaviorGraph;
class hkbAnimationBindingWithTriggers;
struct BSTSmartPointerHavokRefCount;

template <class T, class RefManager>
class BSTSmartPointer;

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>: only the layout is used here)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::EntryType Entry;

    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    Entry* pSentinel;           // 10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typename Traits::EntryType* pTable;   // 20
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the allocation size with the local-buffer flag in its top bit, then
// the heap pointer or the local buffer); QBuffer and QAllocSize: reasoned names, as the kit's BSTArrayHeapAllocator
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? Buffer.LocalBuffer : Buffer.pHeapBuffer; }
    const void* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? Buffer.LocalBuffer : Buffer.pHeapBuffer;
    }
    unsigned int QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    unsigned int uiAllocSize;   // 00
    union
    {
        void* pHeapBuffer;
        char LocalBuffer[N];
    } Buffer;                   // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the members this function uses, as in the verified AppendTo 0x140beccf0)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

private:
    // src: PC_PDB_2019 (BSTArray::AddUninitialized(), private, no arguments)
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T, U>)
template <class T, class U>
struct BSTTuple
{
    T First;
    U Second;
};

// src: reasoned layout (LoadedBehavior: the loaded sub-behavior's graph first)
struct LoadedBehavior
{
    const hkbBehaviorGraph* pSubGraph;   // 00
};

// src: PC_PDB_2019 (SharedBehaviorGraphData, 0x118 bytes; the fields up to LoadedSubBehaviorA)
struct SharedBehaviorGraphData
{
    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> > AnimationBindingMap;   // 00
    BSTHashMap<BSFixedString, int> mNameToEventID;               // 30
    BSTHashMap<BSFixedString, int> mNameToVariableID;            // 60
    BSTHashMap<BSFixedString, int> mNameToCharacterPropertyID;   // 90
    hkbBehaviorGraph* pRootSubGraph;                             // c0
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;         // c8
};

// src: PC_PDB_2019 (hkbSymbolIdMap, 0x30 bytes)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual ~hkbSymbolIdMap();
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;

    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;                // 10
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;      // 20
};

// src: PC_PDB_2019 (AutoMemContext: sets the thread's memory context for its scope; its constructor is bound in the
// map at 0x1400078e0)
enum MEM_CONTEXT
{
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool, const char*, int) : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace
{
// src: PC_PDB_2019 (the three sub-graph symbol maps: the animation graph, the template root, the name table and the
// loaded sub-graph follow hkbSymbolIdMap; getExternal 0x1416f4da0 and getInternal 0x1416f4eb0 are bound in the map)
class SubGraphEventSymbolMap : public hkbSymbolIdMap
{
public:
    SubGraphEventSymbolMap(const BShkbAnimationGraph& arAnimationGraph, const hkbBehaviorGraph* apTemplateSubGraphRoot,
                           const BSTHashMap<BSFixedString, int>& armSubGraphNameToEventID, const hkbBehaviorGraph* apSubGraph)
        : rAnimationGraph(arAnimationGraph), pTemplateSubGraphRoot(apTemplateSubGraphRoot),
          rmSubGraphNameToEventID(armSubGraphNameToEventID), pSubGraph(apSubGraph)
    {
    }

    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

    const BShkbAnimationGraph& rAnimationGraph;                       // 30
    const hkbBehaviorGraph* pTemplateSubGraphRoot;                    // 38
    const BSTHashMap<BSFixedString, int>& rmSubGraphNameToEventID;    // 40
    const hkbBehaviorGraph* pSubGraph;                                // 48
};

class SubGraphVariableSymbolMap : public hkbSymbolIdMap
{
public:
    SubGraphVariableSymbolMap(const BShkbAnimationGraph& arAnimationGraph, const hkbBehaviorGraph* apTemplateSubGraphRoot,
                              const BSTHashMap<BSFixedString, int>& armSubGraphNameToVariableID, const hkbBehaviorGraph* apSubGraph)
        : rAnimationGraph(arAnimationGraph), pTemplateSubGraphRoot(apTemplateSubGraphRoot),
          rmSubGraphNameToVariableID(armSubGraphNameToVariableID), pSubGraph(apSubGraph)
    {
    }

    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

    const BShkbAnimationGraph& rAnimationGraph;                          // 30
    const hkbBehaviorGraph* pTemplateSubGraphRoot;                       // 38
    const BSTHashMap<BSFixedString, int>& rmSubGraphNameToVariableID;    // 40
    const hkbBehaviorGraph* pSubGraph;                                   // 48
};

class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap
{
public:
    SubGraphCharacterPropertySymbolMap(const BShkbAnimationGraph& arAnimationGraph, const hkbBehaviorGraph* apTemplateSubGraphRoot,
                                       const BSTHashMap<BSFixedString, int>& armSubGraphNameToCharacterPropertyID,
                                       const hkbBehaviorGraph* apSubGraph)
        : rAnimationGraph(arAnimationGraph), pTemplateSubGraphRoot(apTemplateSubGraphRoot),
          rmSubGraphNameToCharacterPropertyID(armSubGraphNameToCharacterPropertyID), pSubGraph(apSubGraph)
    {
    }

    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

    const BShkbAnimationGraph& rAnimationGraph;                                   // 30
    const hkbBehaviorGraph* pTemplateSubGraphRoot;                                // 38
    const BSTHashMap<BSFixedString, int>& rmSubGraphNameToCharacterPropertyID;    // 40
    const hkbBehaviorGraph* pSubGraph;                                            // 48
};

// src: PC_PDB_2019 (SymbolMapCollection: the three maps; its copy constructor 0x1416f8320 and destructor 0x1416f8f60
// are the compiler-generated ones, kept out of line)
struct SymbolMapCollection
{
    hkRefPtr<SubGraphEventSymbolMap> spEventMap;                          // 00
    hkRefPtr<SubGraphVariableSymbolMap> spVariableMap;                    // 08
    hkRefPtr<SubGraphCharacterPropertySymbolMap> spCharacterPropertyMap;   // 10
};

typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> SymbolMapTuple;

// src: PC_PDB_2019 (BehaviorGraphSwapData: the sub-graph handle, the shared data and the symbol maps per sub-graph)
struct BehaviorGraphSwapData
{
    unsigned __int64 uiSubgraphHandle;                                      // 00
    const SharedBehaviorGraphData* pSharedData;                             // 08
    BSTArray<SymbolMapTuple, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
};

// src: PC_PDB_2019 0x1416f5a50
void SetupNewSharedData(const BShkbAnimationGraph& arAnimationGraph, BehaviorGraphSwapData& arSwapData)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, nullptr, 0);
    for (uint32_t uiIndex = 0; arSwapData.pSharedData && arSwapData.pSharedData->pRootSubGraph &&
                               uiIndex < arSwapData.pSharedData->LoadedSubBehaviorA.size;
         ++uiIndex)
    {
        SymbolMapTuple tupleData;
        if (arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph)
        {
            const hkbBehaviorGraph* pSubGraph = arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph;
            tupleData.First = pSubGraph;
            tupleData.Second.spEventMap = hkRefNew<SubGraphEventSymbolMap>(new SubGraphEventSymbolMap(
                arAnimationGraph, arSwapData.pSharedData->pRootSubGraph, arSwapData.pSharedData->mNameToEventID,
                arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph));
            tupleData.Second.spVariableMap = hkRefNew<SubGraphVariableSymbolMap>(new SubGraphVariableSymbolMap(
                arAnimationGraph, arSwapData.pSharedData->pRootSubGraph, arSwapData.pSharedData->mNameToVariableID,
                arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph));
            tupleData.Second.spCharacterPropertyMap = hkRefNew<SubGraphCharacterPropertySymbolMap>(new SubGraphCharacterPropertySymbolMap(
                arAnimationGraph, arSwapData.pSharedData->pRootSubGraph, arSwapData.pSharedData->mNameToCharacterPropertyID,
                arSwapData.pSharedData->LoadedSubBehaviorA[uiIndex].pSubGraph));
            arSwapData.SymbolMapsA.Add(tupleData);
        }
    }
}
}
}   // namespace ns_SetupNewSharedData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1416f5dd0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:1208
namespace ns_SetAnimationSkeletons {
// src: PC_PDB_2019 0x1416f5dd0

class BSFixedString
{
public:
    void const* pData;   // 0x0

    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const& arOther);
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual bool UnknownVirtual90() const;
    virtual const hkaSkeleton* getSkeleton() const;   // 98
    virtual void UnknownVirtualA0(hkaSkeleton* apSkeleton);
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    const char*            m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;              // 0x18
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;   // 0x10
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<void*>        m_retargetingSkeletonMappers;   // 0x10
    hkRefPtr<hkaSkeleton> m_animationSkeleton;            // 0x20
};

class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char               m_pad10[0x68];
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
};

class BShkbAnimationGraph
{
public:
    unsigned char m_pad0[0x1c8];
    hkbCharacter  CharacterInstance;   // 0x1c8
};

struct BSTSmartPointerHavokRefCount
{
    static void Acquire(hkReferencedObject* apObject) { apObject->addReference(); }
    static void Release(hkReferencedObject* apObject) { apObject->removeReference(); }
};

template<class T, class RefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr = 0) : pPtr(apPtr)
    {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCount::Release(pPtr);
    }
    BSTSmartPointer& operator=(BSTSmartPointer const& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                RefCount::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefCount::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

struct BindingEntry
{
    BSFixedString                             first;    // 0x00
    BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> second;   // 0x08
    BindingEntry*                             pNext;    // 0x10
};

class BindingMap
{
public:
    unsigned char m_pad[0xc];
    unsigned int  uiCapacity;   // 0x0c
    unsigned char m_pad2[0x18];
    BindingEntry* pEntries;     // 0x28
};

namespace
{
void SetAnimationSkeletons(BShkbAnimationGraph const& arAnimationGraph, BindingMap const& arAnimationBindingMap)
{
    BindingEntry* pEntry = 0;
    BindingEntry* pEnd = 0;
    if (arAnimationBindingMap.pEntries)
    {
        pEntry = arAnimationBindingMap.pEntries;
        pEnd = arAnimationBindingMap.pEntries + arAnimationBindingMap.uiCapacity;
        while (arAnimationBindingMap.pEntries && pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
    }

    while (pEntry != (arAnimationBindingMap.pEntries ? arAnimationBindingMap.pEntries + arAnimationBindingMap.uiCapacity : 0))
    {
        // the smart pointers are released before moving to the next entry
        {
            BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> spBinding;
            if (pEntry)
                spBinding = pEntry->second;
            hkbCharacterSetup* pSetup = arAnimationGraph.CharacterInstance.m_setup;
            hkRefPtr<hkaSkeleton> spSkeleton(pSetup ? pSetup->m_animationSkeleton : hkRefPtr<hkaSkeleton>());
            if (spBinding && spBinding->m_binding && spBinding->m_binding->m_animation
                && spBinding->m_binding->m_animation->UnknownVirtual90())
            {
                if (spSkeleton)
                {
                    const hkaSkeleton* pSkeleton = spBinding->m_binding->m_animation->getSkeleton();
                    if (pSkeleton)
                    {
                        hkRefPtr<const hkaSkeleton> spCurrent(pSkeleton);
                        if (spCurrent != spSkeleton)
                        {
                            BSFixedString bindingName;
                            if (pEntry)
                                bindingName = pEntry->first;
                        }
                    }
                    else
                    {
                        spBinding->m_binding->m_animation->UnknownVirtualA0(spSkeleton);
                    }
                }
            }
        }

        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}
}   // namespace ns_SetAnimationSkeletons

// @f4 0x1416f62d0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:1009
namespace ns_CopyCachedGlobalTransitionDataIntoCurrent {
class hkbStateMachine;
class hkbBehaviorGraph {
public:
    struct StateMachineInfo {
        hkbStateMachine *m_stateMachineTemplate;
        hkbBehaviorGraph *m_behaviorTemplate;
        hkArray<short> *m_eventlessGlobalTransitions;
        hkPointerMap<int, short> *m_eventToGlobalTransitionMap;
        hkArray<int> *m_childStateMachineInfoIndices;
        int m_parentStateMachineInfoIndex, m_stateIndexInParent;
    };
    class GlobalTransitionData : public hkReferencedObject {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkArray<int> m_eventlessGlobalTransitionStateMachineIndices;
        hkPointerMap<hkbStateMachine *, int> m_stateMachineTemplateToIndexMap;
        hkPointerMap<int, hkArray<int> *> m_eventToStateMachineInfoIndices;
        hkPointerMap<unsigned short, hkbStateMachine *> m_idToStateMachineTemplateMap;
    };
};
class BShkbGlobalTransitionData : public hkbBehaviorGraph::GlobalTransitionData {};
struct BSTSmartPointerHavokRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T *pPointer;
    T *operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};
namespace {
class SubGraphEventSymbolMap : public hkReferencedObject {
public:
    virtual int getExternal(int aiInternalID) const;
};
}

// src: PC_PDB_2019 0x1416f62d0
int CopyCachedGlobalTransitionDataIntoCurrent(
    const BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> &aspCachedGlobalTransitionData,
    hkbBehaviorGraph::GlobalTransitionData &arNewGlobalTransitionData,
    hkbBehaviorGraph *apBehaviorTemplateForRoot, const SubGraphEventSymbolMap *apEventMappingC,
    bool abLinkGlobalTransitionsC)
{
    int offset = -1;
    if (aspCachedGlobalTransitionData) {
        offset = arNewGlobalTransitionData.m_stateMachineInfos.getSize();
        for (const auto &cached : aspCachedGlobalTransitionData->m_stateMachineInfos) {
            const int index = arNewGlobalTransitionData.m_stateMachineInfos.getSize();
            hkbBehaviorGraph::StateMachineInfo info;
            memset(&info, 0, sizeof(info));
            info.m_stateMachineTemplate = cached.m_stateMachineTemplate;
            info.m_behaviorTemplate = !cached.m_behaviorTemplate ? apBehaviorTemplateForRoot : cached.m_behaviorTemplate;
            info.m_parentStateMachineInfoIndex = cached.m_parentStateMachineInfoIndex != -1
                ? cached.m_parentStateMachineInfoIndex + offset : -1;
            info.m_stateIndexInParent = cached.m_stateIndexInParent;
            if (abLinkGlobalTransitionsC) {
                if (cached.m_eventlessGlobalTransitions) {
                    info.m_eventlessGlobalTransitions = new hkArray<short>;
                    arNewGlobalTransitionData.m_eventlessGlobalTransitionStateMachineIndices.pushBack(index);
                    info.m_eventlessGlobalTransitions->append(cached.m_eventlessGlobalTransitions->begin(),
                                                              cached.m_eventlessGlobalTransitions->getSize());
                }
                if (cached.m_eventToGlobalTransitionMap) {
                    info.m_eventToGlobalTransitionMap = new hkPointerMap<int,short>;
                    const hkPointerMap<int,short> &map = *cached.m_eventToGlobalTransitionMap;
                    for (auto it = map.getIterator(); map.isValid(it); it = map.getNext(it)) {
                        int event = map.getKey(it);
                        if (apEventMappingC)
                            event = apEventMappingC->getExternal(event);
                        info.m_eventToGlobalTransitionMap->insert(event, map.getValue(it));
                        hkArray<int> *indices = arNewGlobalTransitionData.m_eventToStateMachineInfoIndices.getWithDefault(event, 0);
                        if (!indices) {
                            indices = new hkArray<int>;
                            arNewGlobalTransitionData.m_eventToStateMachineInfoIndices.insert(event, indices);
                        }
                        indices->pushBack(index);
                    }
                }
            }
            if (cached.m_childStateMachineInfoIndices) {
                info.m_childStateMachineInfoIndices = new hkArray<int>;
                info.m_childStateMachineInfoIndices->reserveExactly(cached.m_childStateMachineInfoIndices->getSize());
                for (int child : *cached.m_childStateMachineInfoIndices) {
                    int adjusted = child != -1 ? child + offset : -1;
                    info.m_childStateMachineInfoIndices->pushBack(adjusted);
                }
            }
            arNewGlobalTransitionData.m_stateMachineInfos.pushBack(info);
            arNewGlobalTransitionData.m_stateMachineTemplateToIndexMap.insert(cached.m_stateMachineTemplate,index);
        }
    }
    return offset;
}
}   // namespace ns_CopyCachedGlobalTransitionDataIntoCurrent

// @f4 0x1416f7010  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SymbolMapCollection {
class hkbBehaviorGraph;

class SymbolMapCollection {   // `anonymous namespace'::SymbolMapCollection
public:
    SymbolMapCollection(const SymbolMapCollection& arOther) { SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton(arOther); }
    void SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton(const SymbolMapCollection& arOther);   // SymbolMapCollection copy constructor
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};
typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> GraphSymbols;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    enum { kLocal = 0x80000000 };
    void* GetBuffer() { return (uiCapacity & kLocal) ? &kData : kData.pHeap; }
    uint32_t uiCapacity;   // 00
    uint32_t pad04;
    union {
        void* pHeap;
        char cLocal[N];
    } kData;               // 08
};

class GraphSymbolsArray : public BSTSmallArrayHeapAllocator<32> {
public:
    // BSTArray<GraphSymbols, BSTSmallArrayHeapAllocator<32>>::ConstructItems<const GraphSymbols&>
    void BSTArray_ConstructItems_SymbolMapCollection(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0);
};

void GraphSymbolsArray::BSTArray_ConstructItems_SymbolMapCollection(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0) {
    GraphSymbols* pItem = static_cast<GraphSymbols*>(GetBuffer()) + aiStartIndex;
    if (aiCount) {
        size_t uiRemaining = aiCount;
        do {
            new (pItem) GraphSymbols(aP0);
            ++pItem;
        } while (--uiRemaining);
    }
}
}   // namespace ns_BSTArray_ConstructItems_SymbolMapCollection

// @f4 0x1416f72f0  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_9f609f42 {
class BShkbAnimationGraph;

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// src: PC_PDB_2019 (BSTSmartPointer: the pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArray<T, 1>: the high bit of the capacity word says the item is stored inline)
template <class T>
class BSTSmallArray
{
public:
    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const
    {
        const T* pData = (uiCapacityAndFlag & 0x80000000) ? reinterpret_cast<const T*>(&pHeapData) : pHeapData;
        return pData[auiIndex];
    }

    unsigned int uiCapacityAndFlag;    // 0x00
    T* pHeapData;                      // 0x08 (the inline item when local)
    unsigned int uiSize;               // 0x10
};

class BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
public:
    void* Reserve();   // Reserve: room for one more item, or null

    void push_back(const T& arValue)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arValue);
    }
};

const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* apGraph);   // a name of the graph
extern BSFixedString BShkbAnimationGraph_GraphTypeName;   // the name the lambda looks for

// src: PC_PDB_2019 (BSAnimationGraphManager, 224 bytes: its graphs at 0x40 and the update lock at 0xc8)
class BSAnimationGraphManager
{
public:
    template <class F>
    void ForEachAnimationGraph(const F& arFunctorC) const;

    char cData00[0x40];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph> > spGraphA;   // 0x40
    char cData58[0xc8 - 0x58];
    mutable BSSpinLock slUpdateLock;                                  // 0xc8
};

// The lambda that collects the graphs whose name matches into an arena.
class lambda_9f609f42a18d705985ccca5b40baa3d7
{
public:
    void operator()(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const
    {
        if (BShkbAnimationGraph_GetGraphTypeImpl(arspGraph.get()) == BShkbAnimationGraph_GraphTypeName)
            rGraphs.push_back(arspGraph.get());
    }

    BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>& rGraphs;
};

// Calls the functor on each graph, with the update lock held.
// src: PC_PDB_2019 0x1416f72f0
template <class F>
void BSAnimationGraphManager::ForEachAnimationGraph(const F& arFunctorC) const
{
    ScopedMemoryContext kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (unsigned int i = 0; i < spGraphA.size(); ++i)
    {
        const BSTSmartPointer<BShkbAnimationGraph>& rspGraph = spGraphA[i];
        if (rspGraph)
            arFunctorC(rspGraph);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<lambda_9f609f42a18d705985ccca5b40baa3d7>(
    const lambda_9f609f42a18d705985ccca5b40baa3d7& arFunctorC) const;
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_9f609f42

// @f4 0x1416f8980  bssystem/IDeferredDeleter.h:524
namespace ns_CleanupQueue_dtor_GlobalTransitionDataQueuePolicy {
// src: PDB 1.10.155 0x1416f8980 (function name; the shared map does not name this address)
// src: PDB 1.10.155 (class, struct, member, method, parameter and local names, layouts and template arguments of the stand-in types)

// src: PDB 1.10.155 (the class and its nested class with its base)
class hkbBehaviorGraph
{
public:
    class GlobalTransitionData : public hkReferencedObject
    {
    };
};

namespace BSTLocklessQueue
{
// src: PDB 1.10.155 (member, Add, Next); a private stand-in until include/ has it
template <class T, unsigned int Capacity, unsigned int Flags>
class PtrMultiProdCons
{
public:
    void Add(T* apItem);
    T* Next();

    T* QueueA[Capacity];
    uint8_t unknown400[0x200];
};

// src: PDB 1.10.155 (members, Consume, FreeObject); a private stand-in until include/ has it
template <class Queue, class T, unsigned int Capacity, unsigned int Flags>
class ObjQueueBase
{
public:
    T* Consume() { return Queued.Next(); }
    void FreeObject(T* apObject) { Free.Add(apObject); }

    T ObjectA[Capacity];
    Queue Queued;
    Queue Free;
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int Capacity, unsigned int Flags>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Capacity * 2, Flags>, T, Capacity, Flags>
{
};
}


// src: PDB 1.10.155 (base, members, Page with its members, PageEnd, RemoveHeadPage, QEmpty, QFront, ClearFront and
// their parameters, the destructor); a private stand-in until include/ has it
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (members, Pop and its parameter); a private stand-in until include/ has it
template <class T, int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& arItem);

    BSTLocklessQueue::ObjMultiProdCons<T, Capacity, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};


class IDDQueueCollection;

// QinstancePtr's function-local static pinstanceS (src: PDB 1.10.155): the queue collection; the shared map does not
// name it
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;

// src: PDB 1.10.155 (QinstancePtr, QInstance, QInitialized)
template <class T>
struct BSTSingletonExplicit
{
    // The function-local static of QinstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here).
    static T*& QinstancePtr() { return BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS; }
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized() { return QinstancePtr() != 0; }
};

// src: PDB 1.10.155 (base, UnregisterQueue and its parameter); a private stand-in until include/ has it
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    void UnregisterQueue(IGCQueue& arQueue);
};



template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T*& QInstancePtr();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    ~BSTSingletonSDM() { this->QInstancePtr() = 0; }
};


// The queue's Pop, a class template member defined beside the class as the original's header defines it. The game
// keeps it out of line (a call) but compiled its callers with this body in view.
template <class T, int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& arItem)
{
    bool bresult = false;
    T* pItem = ItemQueue.Consume();
    if (pItem)
    {
        arItem = *pItem;
        *pItem = T();
        ItemQueue.FreeObject(pItem);
        bresult = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(OverflowLock);
        if (!OverflowA.QEmpty())
        {
            arItem = OverflowA.QFront();
            OverflowA.ClearFront(true);
            bresult = true;
        }
    }

    return bresult;
}

// src: PDB 1.10.155 (the do-nothing policies and CleanupItem with its parameter)
template <class QueuePolicy>
class DoNothingCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem) { return true; }
};

template <class QueuePolicy>
class DoNothingProcessPolicy
{
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy
{
};

namespace
{
// src: PDB 1.10.155 (the policy)
struct GlobalTransitionDataQueuePolicy
{
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
    enum { QueueSizeC = 64 };
};
}

// src: PDB 1.10.155 (bases, members, the virtual functions, CleanNextItem); a private stand-in until include/ has it.
// The item type and the queue's size are reached through the policy (the names ItemType and QueueSizeC are ours: the
// PDB lists only the policy's QName)
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue,
      public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>,
                             BSTSingletonSDMOpStaticBuffer>
{
public:
    typedef typename QueuePolicy::ItemType ItemType;

    virtual ~CleanupQueue();
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();

private:
    bool CleanNextItem();

public:
    uint8_t unknown009[0x77];
    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::QueueSizeC> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// CleanNextItem, the class template's member: pops one item, hands it to the cleanup policy, and the local releases it
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
bool CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanNextItem()
{
    ItemType topItem;
    bool bresult = ItemQueue.Pop(topItem);
    if (bresult)
        ItemCleanupPolicy.CleanupItem(topItem);
    return bresult;
}

typedef CleanupQueue<GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>
    GlobalTransitionDataCleanupQueue;

// QInstancePtr's function-local static for this queue (src: PDB 1.10.155); the shared map does not name it
extern GlobalTransitionDataCleanupQueue* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;

template <>
inline GlobalTransitionDataCleanupQueue*& BSTSingletonSDMBase<BSTSDMTraits<GlobalTransitionDataCleanupQueue, BSTSingletonSDMOpStaticBuffer<GlobalTransitionDataCleanupQueue> > >::QInstancePtr()
{
    return BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;
}

// Pops and releases every queued item, takes the queue out of the collection, then the members and bases go.
template <>
GlobalTransitionDataCleanupQueue::~CleanupQueue()
{
    while (CleanNextItem())
    {
    }

    if (IDDQueueCollection::QInitialized())
        IDDQueueCollection::QInstance().UnregisterQueue(*this);
}
}   // namespace ns_CleanupQueue_dtor_GlobalTransitionDataQueuePolicy

// @f4 0x1416f8a60

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct LocalHkRefPtr {
    // Drops the reference.
    ~LocalHkRefPtr()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An object holding 64 reference-counted Havok objects.  src: reasoned
struct HavokReferenceTable {
    ~HavokReferenceTable();

    LocalHkRefPtr entries[64];
};

// src: reasoned (destructor: releases the entries, last first)
HavokReferenceTable::~HavokReferenceTable()
{
}

// @f4 0x1416f8f60
namespace ns_SymbolMapCollection_dtor {
// src: PC_PDB_2019 0x1416f8f60
// `anonymous namespace'::SymbolMapCollection::~SymbolMapCollection() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp):
// the implicit destructor; it releases the collection's three Havok references in reverse member order.



namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SymbolMapCollection, reduced to its three Havok references)
    class SymbolMapCollection
    {
    public:
        ~SymbolMapCollection();

        hkRefPtr<hkReferencedObject> spFirst;    // 00
        hkRefPtr<hkReferencedObject> spSecond;   // 08
        hkRefPtr<hkReferencedObject> spThird;    // 10
    };

    SymbolMapCollection::~SymbolMapCollection()
    {
    }
}
}   // namespace ns_SymbolMapCollection_dtor

// @f4 0x1416fb9f0  bssystem/IDeferredDeleter.h:567
namespace ns_CleanupQueue_PumpQueue_GlobalTransitionDataQueuePolicy {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>: a queue of objects released a few at a time.  src: modding community (Buffout 4 PDB)
class GlobalTransitionDataCleanupQueue {
public:
    bool PumpQueue();

    // CleanupQueue::CleanNextItem  // src: modding community (Buffout 4 PDB)
    bool CleanupQueue_CleanNextItem_GlobalTransitionDataQueuePolicy();
};

// Releases the next queued item in memory context 115; returns whether there was one.  src: modding community
// (Buffout 4 PDB)
bool GlobalTransitionDataCleanupQueue::PumpQueue()
{
    MemoryContextScope context(115);
    return CleanupQueue_CleanNextItem_GlobalTransitionDataQueuePolicy() ? true : false;
}
}   // namespace ns_CleanupQueue_PumpQueue_GlobalTransitionDataQueuePolicy

// @f4 0x1416fba60  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push {
class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    public:
        int m_pad[4];
    };
};
typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> TransitionPtr;

struct ItemQueueData {
    char m_storage[3584];
};
struct ItemArena {
    char m_storage[8];
};

extern bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr(ItemQueueData *self, const TransitionPtr &apObj);
extern void *BSTObjectArena_Reserve_hkRefPtr(ItemArena *self);

struct QueueWithOverflow {
    ItemQueueData ItemQueue;
    BSSpinLock OverflowLock;
    ItemArena OverflowA;
    void Push(const TransitionPtr &aItem);
};

// src: PC_PDB_2019 0x1416fba60
void QueueWithOverflow::Push(const TransitionPtr &aItem) {
    if (!BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr(&ItemQueue, aItem)) {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        TransitionPtr *slot = static_cast<TransitionPtr *>(BSTObjectArena_Reserve_hkRefPtr(&OverflowA));
        if (slot) {
            new (slot) TransitionPtr(aItem);
        }
    }
}
}   // namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push
