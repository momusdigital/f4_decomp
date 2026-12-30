// Functions of bsanimation/BSBehaviorGraphSwapSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <new>
#include <string.h>
#include <windows.h>
#include "Setting.h"
#include <atomic>
#include <xmmintrin.h>
#include <locale.h>
#include "shared/ArenaPage.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/BlockPool.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HandleOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashNode.h"
#include "shared/HkReferencedObject.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/SharedObject.h"
#include "havok_base.h"
#include "shared/SubgraphHandle.h"
#include "shared/RefPtr.h"
#include "fields/hkbSymbolIdMap.h"
#include "types/BSBehaviorGraphSwapSingleton.h"
#include "types/hkbSymbolIdMap.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "enums/BSContainer.h"
#include "enums/ProcessResult.h"

// @f4 0x1416f3220  bsanimation/BSBehaviorGraphSwapSingleton.cpp:230
namespace ns_BSBehaviorGraphSwapSingleton_dtor {
uint64_t IBehaviorGraphSymbolSwapSingleton_dtor(uint64_t);
uint64_t IBehaviorGraphSwapSingleton_dtor(uint64_t);

extern unsigned char BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSwapSingleton[];
extern unsigned char BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSymbolSwapSingleton[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;

uint64_t BSBehaviorGraphSwapSingleton_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSwapSingleton);
    *reinterpret_cast<uint64_t*>((self + 8)) = reinterpret_cast<uintptr_t>(BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSymbolSwapSingleton);
    BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton = 0;
    IBehaviorGraphSymbolSwapSingleton_dtor((self + 8));
    return IBehaviorGraphSwapSingleton_dtor(self);
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_dtor

// @f4 0x1416f32f0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:242

class DispatchInterface_41 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_27 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
extern uint64_t IBehaviorGraphSwapSingleton_pInstance;
extern uint64_t IBehaviorGraphSymbolSwapSingleton_pInstance;
extern uint64_t BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;

void BSBehaviorGraphSwapSingleton::KillSDM()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
    IBehaviorGraphSwapSingleton_pInstance = static_cast<uint64_t>(0);
    IBehaviorGraphSymbolSwapSingleton_pInstance = static_cast<uint64_t>(0);
    if (value1 == 0) {
        const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;
        if (value4 == 0) {
            return;
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface_41*>(value4)->Invoke(0);
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = static_cast<uint64_t>(0);
        return;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_27*>(value1)->Invoke(0);
    BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton = static_cast<uint64_t>(0);
    const uint64_t value7 = BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;
    if (value7 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_41*>(value7)->Invoke(0);
    BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = static_cast<uint64_t>(0);
    return;
}


// @f4 0x1416f3d50  bsanimation/BSBehaviorGraphSwapSingleton.cpp:477
namespace ns_BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Entry
{
    char pad00[0x40];
    uint8_t pending;            // 0x40
    uint8_t started;            // 0x41
    char pad42[0x48 - 0x42];

    bool IsActive() const { return pending > 0 || started; }
};

struct BShkbAnimationGraphSwapData
{
    Entry* SubBehaviorA_pBuffer;   // 0x00
    char pad08[0x10 - 0x08];
    uint32_t SubBehaviorA_iSize;             // 0x10
    char pad14[0x28 - 0x14];
    BSSpinLock* rInstanceDataLock;           // 0x28
};

void DestroyManagedArray(BShkbAnimationGraphSwapData* array);

struct BShkbAnimationGraph
{
    char pad00[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;        // 0x3a0
};

struct Processor
{
    void BSSubBehaviorGraphSingleton_RemoveSubGraph(Entry* entry) throw();
};
extern Processor* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

struct AutoLock
{
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~AutoLock() throw() { if (lock) lock->Unlock(); }
};

uint32_t TryRemoveBehaviorGraphSwap(BShkbAnimationGraph* owner, BShkbAnimationGraphSwapData* array, uint32_t index) throw();

struct BSBehaviorGraphSwapSingleton
{
    void BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(BShkbAnimationGraph& owner);
};

void BSBehaviorGraphSwapSingleton::BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(BShkbAnimationGraph& arAnimationGraph)
{
    if (arAnimationGraph.pSwapData)
    {
        AutoLock guard(arAnimationGraph.pSwapData->rInstanceDataLock);
        for (uint32_t i = 0; i < arAnimationGraph.pSwapData->SubBehaviorA_iSize; )
        {
            if (arAnimationGraph.pSwapData->SubBehaviorA_pBuffer[i].IsActive())
            {
                for (uint32_t j = 1; j < arAnimationGraph.pSwapData->SubBehaviorA_pBuffer[i].pending; ++j)
                    BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton->BSSubBehaviorGraphSingleton_RemoveSubGraph(&arAnimationGraph.pSwapData->SubBehaviorA_pBuffer[i]);
                arAnimationGraph.pSwapData->SubBehaviorA_pBuffer[i].started = 1;
                if (!(TryRemoveBehaviorGraphSwap(&arAnimationGraph, arAnimationGraph.pSwapData, i) & 2))
                    ++i;
            }
        }
    }
    BShkbAnimationGraphSwapData* array = arAnimationGraph.pSwapData;
    if (array)
    {
        DestroyManagedArray(array);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(array, false);
    }
    arAnimationGraph.pSwapData = 0;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs

// @f4 0x1416f4160  bsanimation/BSBehaviorGraphSwapSingleton.cpp:543
namespace ns_BSBehaviorGraphSwapSingleton_GetSubGraphID {
struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long depth;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinBudget);

struct SpinLockScope
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->OwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct QueryKey;
struct QueryResult;

struct BehaviorGraphSwapData
{
    uint64_t payload[9];
};

bool BehaviorGraphSwapDataRootGraphComparisonFunctor(const BehaviorGraphSwapData* entry, const QueryKey* key);
bool BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(const BehaviorGraphSwapData* entry, QueryResult* result);

class hkbStateMachine;
class hkbBehaviorGraph;
struct BShkbAnimationGraphSwapData
{
    BehaviorGraphSwapData* SubBehaviorA_pBuffer;

    BehaviorGraphSwapData* At(size_t index)
    {
        BehaviorGraphSwapData* base = SubBehaviorA_pBuffer;
        return base + index;
    }
    uint32_t SubBehaviorA_iAllocSize;
    uint32_t allocationFlags;
    uint32_t SubBehaviorA_iSize;
    hkbStateMachine* spSwapStateMachineClone;
    hkbBehaviorGraph* spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

struct BShkbAnimationGraph
{
    uint8_t ownerState[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
};

struct BSBehaviorGraphSwapSingleton
{
    bool BSBehaviorGraphSwapSingleton_GetSubGraphID(const BShkbAnimationGraph& owner, const QueryKey* key, QueryResult* result);
};

bool BSBehaviorGraphSwapSingleton::BSBehaviorGraphSwapSingleton_GetSubGraphID(const BShkbAnimationGraph& arAnimationGraph, const QueryKey* auiRootSubGraph,
    QueryResult* arIdentifier)
{
    BShkbAnimationGraphSwapData* registry = arAnimationGraph.pSwapData;
    bool found = false;
    if (registry)
    {
        SpinLockScope scope;
        scope.Enter(registry->rInstanceDataLock);
        const uint32_t count = registry->SubBehaviorA_iSize;
        uint32_t match = uint32_t(-1);
        for (uint32_t index = 0; index < count && match == uint32_t(-1); ++index)
        {
            if (BehaviorGraphSwapDataRootGraphComparisonFunctor(registry->At(index), auiRootSubGraph))
            {
                match = index;
            }
        }
        if (match != uint32_t(-1))
        {
            found = BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(registry->At(match), arIdentifier);
        }
        scope.Leave();
    }
    return found;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetSubGraphID

// @f4 0x1416f4250  bsanimation/BSBehaviorGraphSwapSingleton.cpp:559
namespace ns_BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink {
struct BShkbAnimationGraphSwapData
{
    uint8_t cHeaderData[0x18];      // 0x00
    uint64_t spSwapStateMachineClone;     // 0x18
    uint64_t spLocalBehavior;     // 0x20
    BSSpinLock* rInstanceDataLock;              // 0x28
};

class BShkbAnimationGraph
{
public:
    uint8_t cGraphData[0x3A0];      // 0x000
    BShkbAnimationGraphSwapData* pQueuedRelinkData;  // 0x3A0
};

extern "C" void RelinkGlobalTransitions(BShkbAnimationGraph* apGraph, BShkbAnimationGraphSwapData* apData, uint64_t* apTransitions);

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph);
};

// src: PC_PDB_2019 0x1416f4250
bool BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph)
{
    bool bResult = false;
    BShkbAnimationGraphSwapData* pData = arAnimationGraph.pQueuedRelinkData;
    if (pData)
    {
        BSAutoLock<BSSpinLock> lock(*pData->rInstanceDataLock);
        RelinkGlobalTransitions(&arAnimationGraph, pData, &pData->spSwapStateMachineClone);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink

// @f4 0x1416f42f0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:576
namespace ns_BSBehaviorGraphSwapSingleton_GetInternalEventID {
class BSBehaviorGraphSwapSingleton;
struct hkbBehaviorGraph
{
    uint8_t m_auGap00[0x30];
    void*   m_userData;
};

struct hkbSymbolIdMap
{
    virtual void V0();
    virtual void V1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getExternal();
    virtual int  getInternal(uint32_t a);
};

extern "C" void* BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(void* a1, void* a2, void* a3);

int BSBehaviorGraphSwapSingleton_GetInternalEventID(BSBehaviorGraphSwapSingleton* self, void* arRootBehavior, hkbBehaviorGraph& arLocalTemplate, int aExternalID)
{
    if (arLocalTemplate.m_userData)
    {
        hkbSymbolIdMap* p = (hkbSymbolIdMap*)BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(self, arRootBehavior, &arLocalTemplate);
        if (p)
            return p->getInternal(aExternalID);
    }
    return aExternalID;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetInternalEventID

// @f4 0x1416f4bc0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:742
namespace ns_BSBehaviorGraphSwapSingleton_GetExternalEventIDImpl {
class BSBehaviorGraphSwapSingleton;
extern "C" void* BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(void* self, uint32_t a2, uint32_t a3, uint32_t a4);

// src: reasoned name
typedef uint32_t (*VFunc)(void* self, uint32_t arg);

// src: reasoned name
uint32_t BSBehaviorGraphSwapSingleton_GetExternalEventIDImpl(BSBehaviorGraphSwapSingleton* self, uint32_t arRootBehavior, uint32_t arLocalTemplate, int aiInternalID)
{
    void* p = BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper((char*)self - 8, arRootBehavior, arLocalTemplate, aiInternalID);
    if (p)
        return ((VFunc*)*(void***)p)[4](p, aiInternalID);

    return aiInternalID;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetExternalEventIDImpl

// @f4 0x1416f4c00  bsanimation/BSBehaviorGraphSwapSingleton.cpp:751
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hkbStateMachine;

// src: PC_PDB_2019 (hkbSymbolIdMap, 0x30 bytes)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual ~hkbSymbolIdMap();

    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;             // 0x10
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};

// src: PC_PDB_2019 (hkbNode: m_userData at its offset)
class hkbNode : public hkReferencedObject
{
public:
    uint8_t pad_010[0x30 - 0x10];
    hkUlong m_userData;   // 0x30
};

// src: PC_PDB_2019 (hkbBehaviorGraph: m_eventIdMap at its offset; getNodeClone is bound in the map)
class hkbBehaviorGraph : public hkbNode
{
public:
    hkbNode* getNodeClone(hkbNode* apTemplate) const;

    uint8_t pad_038[0xf0 - 0x38];
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the allocation size with the local-buffer flag in its top bit, then
// the heap pointer or the local buffer); QBuffer: reasoned name, as the kit's BSTArrayHeapAllocator (verified sibling
// SetupNewSharedData 0x1416f5a50)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? Buffer.LocalBuffer : Buffer.pHeapBuffer;
    }

    unsigned int uiAllocSize;   // 00
    union
    {
        void* pHeapBuffer;
        char LocalBuffer[N];
    } Buffer;                   // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the members this function uses)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 (BSTTuple<T, U>)
template <class T, class U>
struct BSTTuple
{
    T First;
    U Second;
};

// src: PC_PDB_2019 (SharedBehaviorGraphData: pRootSubGraph at its offset)
struct SharedBehaviorGraphData
{
    uint8_t pad_000[0xc0];
    hkbBehaviorGraph* pRootSubGraph;   // c0
};

namespace
{
// src: PC_PDB_2019 (the three sub-graph symbol maps, as in the verified SetupNewSharedData 0x1416f5a50; only the base is
// used here)
class SubGraphEventSymbolMap : public hkbSymbolIdMap
{
};

class SubGraphVariableSymbolMap : public hkbSymbolIdMap
{
};

class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap
{
};

// src: PC_PDB_2019 (SymbolMapCollection: the three maps, as in the verified 0x1416f5a50)
struct SymbolMapCollection
{
    hkRefPtr<SubGraphEventSymbolMap> spEventMap;                          // 00
    hkRefPtr<SubGraphVariableSymbolMap> spVariableMap;                    // 08
    hkRefPtr<SubGraphCharacterPropertySymbolMap> spCharacterPropertyMap;   // 10
};

typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> SymbolMapTuple;

// src: PC_PDB_2019 (BehaviorGraphSwapData, 0x48 bytes: the sub-graph handle, the shared data and the symbol maps per
// sub-graph, as the verified 0x1416f5a50 and 0x1416f3a80)
struct BehaviorGraphSwapData
{
    unsigned __int64 uiSubgraphHandle;                                      // 00
    const SharedBehaviorGraphData* pSharedData;                             // 08
    BSTArray<SymbolMapTuple, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
    uint8_t pad_040[0x8];
};
}

// src: PC_PDB_2019 (BShkbAnimationGraphSwapData, 0x30 bytes)
struct BShkbAnimationGraphSwapData
{
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;   // 00
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;                     // 18
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;                            // 20
    BSSpinLock& rInstanceDataLock;                                          // 28
};

// src: PC_PDB_2019 (BShkbAnimationGraph: pSwapData at its offset)
class BShkbAnimationGraph
{
public:
    uint8_t pad_000[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;   // 3a0
};

namespace BShkbAnimationGraphHelpers
{
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& arRootBehavior);
}

class BSBehaviorGraphSwapSingleton
{
public:
    hkbSymbolIdMap* GetEventSymbolMapHelper(const hkbBehaviorGraph& arRootBehavior, hkbBehaviorGraph& arLocalTemplate);
};

// src: PC_PDB_2019 0x1416f4c00
hkbSymbolIdMap* BSBehaviorGraphSwapSingleton::GetEventSymbolMapHelper(const hkbBehaviorGraph& arRootBehavior, hkbBehaviorGraph& arLocalTemplate)
{
    hkbSymbolIdMap* pResult = 0;
    hkbNode* pClone = arRootBehavior.getNodeClone(&arLocalTemplate);
    if (pClone)
    {
        pResult = static_cast<hkbBehaviorGraph*>(pClone)->m_eventIdMap;
    }
    else
    {
        const BShkbAnimationGraph* pAnimationGraph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
        if (pAnimationGraph)
        {
            BShkbAnimationGraphSwapData* pSwapData = pAnimationGraph->pSwapData;
            if (pSwapData)
            {
                BSAutoLock<BSSpinLock> lock(pSwapData->rInstanceDataLock);
                const unsigned int uiCount = pSwapData->SubBehaviorA.size;
                bool bFound = false;
                for (unsigned int i = 0; !bFound && i < uiCount; ++i)
                {
                    const BehaviorGraphSwapData& rData = pSwapData->SubBehaviorA[i];
                    // src: reasoned (a local template's m_userData holds the root sub-graph it was loaded for)
                    if (rData.pSharedData &&
                        rData.pSharedData->pRootSubGraph == reinterpret_cast<hkbBehaviorGraph*>(arLocalTemplate.m_userData))
                    {
                        bFound = true;
                        unsigned int uiIndex = 0xFFFFFFFF;
                        const unsigned int uiMapCount = rData.SymbolMapsA.size;
                        for (unsigned int j = 0; j < uiMapCount && uiIndex == 0xFFFFFFFF; ++j)
                        {
                            if (&arLocalTemplate == rData.SymbolMapsA[j].First)
                                uiIndex = j;
                        }
                        if (uiIndex != 0xFFFFFFFF)
                            pResult = rData.SymbolMapsA[uiIndex].Second.spEventMap;
                        else
                            pResult = arLocalTemplate.m_eventIdMap;
                    }
                }
            }
        }
    }
    return pResult;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f4eb0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:816
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_SubGraphEventSymbolMap_getInternal {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);

// src: reasoned from CRC hashing of interned string handles
inline uint32_t GetStringHandleCRC(const BSFixedString& key)
{
    uint32_t hash;
    GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
    return hash;
}
}

extern const char str_empty[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" void BSFixedString_ctor_char(BSFixedString* string, const char* text);

// src: PC_PDB_2019 static initializer and destructor symbols
inline const BSFixedString& BSShaderDataEmptyPath()
{
    // Q14: Expand the shared empty-string initialization and its exit-time cleanup.
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}


// src: PC_PDB_2019 type and setEventIdMap
class hkbBehaviorGraph : public hkReferencedObject
{
public:
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unknown_020;
    uint64_t unknown_028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unknown_040;
    uint64_t m_nodeInfo;
    uint64_t unknown_050;
    uint64_t unknown_058;
    uint64_t unknown_060;
    uint64_t unknown_068;
    uint64_t unknown_070;
    uint64_t m_syncInfo;
    uint64_t unknown_080;
    uint64_t unknown_088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unknown_098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unknown_0b0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;

    const hkbSymbolIdMap* getEventIdMap() const { return m_eventIdMap; }
};

namespace BShkbHkxDB
{
// src: PC_PDB_2019 BeginPopulateHandles and layout inferred from event name lookup
class ProjectDBData
{
public:
    uint64_t unknown_000;
    uint64_t unknown_008;
    uint64_t unknown_010;
    uint64_t unknown_018;
    uint64_t unknown_020;
    uint64_t unknown_028;
    uint64_t unknown_030;
    uint64_t unknown_038;
    uint64_t unknown_040;
    uint64_t unknown_048;
    uint64_t unknown_050;
    uint64_t unknown_058;
    uint64_t unknown_060;
    uint64_t unknown_068;
    uint64_t unknown_070;
    uint64_t unknown_078;
    uint64_t unknown_080;
    uint64_t unknown_088;
    uint64_t unknown_090;
    uint64_t unknown_098;
    uint64_t unknown_0a0;
    uint64_t unknown_0a8;
    uint64_t unknown_0b0;
    uint64_t unknown_0b8;
    uint64_t unknown_0c0;
    uint64_t unknown_0c8;
    uint64_t unknown_0d0;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventNamesA;
};
}

// src: RTTI and project database access
class BShkbAnimationGraph
{
public:
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>* QEventNameA() const
    {
        return pProjectDBData ? &pProjectDBData->EventNamesA : nullptr;
    }

private:
    uint64_t unknown_000;
    uint64_t unknown_008;
    uint64_t unknown_010;
    uint64_t unknown_018;
    uint64_t unknown_020;
    uint64_t unknown_028;
    uint64_t unknown_030;
    uint64_t unknown_038;
    uint64_t unknown_040;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknown_050;
    uint64_t unknown_058;
    uint64_t unknown_060;
    uint64_t unknown_068;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown_078;
    uint64_t unknown_080;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown_090;
    uint64_t unknown_098;
    uint64_t unknown_0a0;
    uint64_t unknown_0a8;
    uint64_t unknown_0b0;
    uint64_t unknown_0b8;
    uint64_t unknown_0c0;
    uint64_t unknown_0c8;
    uint64_t unknown_0d0;
    uint64_t unknown_0d8;
    uint64_t unknown_0e0;
    uint64_t unknown_0e8;
    uint64_t unknown_0f0;
    uint64_t unknown_0f8;
    uint64_t unknown_100;
    uint64_t unknown_108;
    uint64_t unknown_110;
    uint64_t unknown_118;
    uint64_t unknown_120;
    uint64_t unknown_128;
    uint64_t unknown_130;
    uint64_t unknown_138;
    uint64_t unknown_140;
    uint64_t unknown_148;
    uint64_t unknown_150;
    uint64_t unknown_158;
    uint64_t unknown_160;
    uint64_t unknown_168;
    uint64_t unknown_170;
    uint64_t unknown_178;
    uint64_t unknown_180;
    uint64_t unknown_188;
    uint64_t unknown_190;
    uint64_t unknown_198;
    uint64_t unknown_1a0;
    uint64_t unknown_1a8;
    uint64_t unknown_1b0;
    uint64_t unknown_1b8;
    uint64_t unknown_1c0;
    uint64_t unknown_1c8;
    uint64_t unknown_1d0;
    uint64_t CharacterInstance_m_nearbyCharacters_m_data;
    uint64_t unknown_1e0;
    uint64_t CharacterInstance_m_userData;
    uint64_t unknown_1f0;
    uint64_t CharacterInstance_m_generatorOutput;
    uint64_t CharacterInstance_m_name_m_stringAndFlag;
    uint64_t CharacterInstance_m_ragdollDriver_m_pntr;
    uint64_t CharacterInstance_m_ragdollInterface_m_pntr;
    uint64_t CharacterInstance_m_characterControllerDriver_m_pntr;
    uint64_t CharacterInstance_m_footIkDriver_m_pntr;
    uint64_t CharacterInstance_m_handIkDriver_m_pntr;
    uint64_t CharacterInstance_m_dockingDriver_m_pntr;
    uint64_t CharacterInstance_m_aiControlDriver_m_pntr;
    uint64_t CharacterInstance_m_setup_m_pntr;
    uint64_t CharacterInstance_m_behaviorGraph_m_pntr;
    uint64_t CharacterInstance_m_projectData_m_pntr;
    uint64_t CharacterInstance_m_animationBindingSet_m_pntr;
    uint64_t CharacterInstance_m_spatialQueryInterface;
    uint64_t CharacterInstance_m_world;
    uint64_t CharacterInstance_m_boneAttachments_m_data;
    uint64_t unknown_278;
    uint64_t CharacterInstance_m_eventQueue;
    uint64_t CharacterInstance_m_characterLuaState;
    uint64_t CharacterInstance_m_assetManager;
    uint64_t unknown_298;
    uint64_t BoneMappingA_pBuffer;
    uint64_t unknown_2a8;
    uint64_t unknown_2b0;
    uint64_t NonTransControllerA_pBuffer;
    uint64_t unknown_2c0;
    uint64_t unknown_2c8;
    uint64_t BoneLODA_pBuffer;
    uint64_t unknown_2d8;
    uint64_t unknown_2e0;
    uint64_t unknown_2e8;
    uint64_t unknown_2f0;
    uint64_t unknown_2f8;
    uint64_t unknown_300;
    uint64_t unknown_308;
    uint64_t unknown_310;
    uint64_t unknown_318;
    uint64_t unknown_320;
    uint64_t unknown_328;
    uint64_t unknown_330;
    uint64_t unknown_338;
    uint64_t unknown_340;
    uint64_t unknown_348;
    uint64_t fInterpolationTimeOffsetA;
    uint64_t unknown_358;
    uint64_t ProjectName_pData;
    uint64_t ProjectHandle_pEntry;
    const BShkbHkxDB::ProjectDBData* pProjectDBData;
};

namespace
{
// src: reasoned from the interned string keys and collision chains
struct EventSymbolTable
{
    struct Entry
    {
        BSFixedString key;
        int eventId;
        const Entry* next;
    };

    uint64_t unknown_000;
    uint32_t unknown_008;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t lastFreeEntry;
    const Entry* sentinel;
    uint64_t unknown_020;
    const Entry* entries;

    const Entry* Find(const BSFixedString& key, uint32_t hash) const
    {
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
};

// src: RTTI and PC_PDB_2019 getExternal and getInternal
class SubGraphEventSymbolMap : public hkbSymbolIdMap
{
public:
    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

private:
    const BShkbAnimationGraph& rAnimationGraph;
    const hkbBehaviorGraph& rTemplateSubGraphRoot;
    const EventSymbolTable& rmSubGraphNameToEventID;
    hkRefPtr<hkbBehaviorGraph> pTemplateGraphToReinterpret;
};

// src: PC_PDB_2019 0x1416f4eb0
int SubGraphEventSymbolMap::getInternal(int aiExternalID) const
{
    const BSFixedString& eventName =
        rAnimationGraph.QEventNameA() && aiExternalID >= 0 &&
                aiExternalID < static_cast<int>(rAnimationGraph.QEventNameA()->size)
            ? static_cast<const BSFixedString*>(rAnimationGraph.QEventNameA()->QBuffer())[
                  static_cast<unsigned int>(aiExternalID)]
            : BSShaderDataEmptyPath();

    const EventSymbolTable& symbols = rmSubGraphNameToEventID;
    const EventSymbolTable::Entry* found = symbols.Find(eventName, BSCRC32::GetStringHandleCRC(eventName));
    if (!found) {
        return -1;
    }

    const int eventId = found->eventId;
    if (eventId < 0) {
        return -1;
    }

    const hkbSymbolIdMap* eventIdMap = pTemplateGraphToReinterpret->getEventIdMap();
    if (eventIdMap == nullptr) {
        return found->eventId;
    }
    return eventIdMap->getInternal(eventId);
}
}
}   // namespace ns_SubGraphEventSymbolMap_getInternal
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f5420  bsanimation/BSBehaviorGraphSwapSingleton.cpp:174
namespace ns_BehaviorGraphSwapDataIdentifierComparisonFunctor {
class NiObject {
public:
    bool BehaviorGraphSwapDataIdentifierComparisonFunctor(const NiObject* other);

    void* vtable;
};

bool NiObject::BehaviorGraphSwapDataIdentifierComparisonFunctor(const NiObject* arHandle)
{
    return vtable == arHandle->vtable;
}
}   // namespace ns_BehaviorGraphSwapDataIdentifierComparisonFunctor

// @f4 0x1416f5430  bsanimation/BSBehaviorGraphSwapSingleton.cpp:182
// The object being compared.  src: reasoned name
struct Member {
    uint8_t m_auGap[0xc0];
    void* m_pTarget;   // 0xc0
};

// A holder whose second pointer is the object under test.  src: reasoned name
struct Holder {
    void* m_pField0;
    Member* m_pMember;  // 0x08
};

// Reports whether the holder's member exists and targets the given object.
// src: reasoned name
bool IsTarget(const Holder* self, const void* target)
{
    Member* member = self->m_pMember;
    return member != NULL && member->m_pTarget == target;
}

// @f4 0x1416f5450  bsanimation/BSBehaviorGraphSwapSingleton.cpp:921
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TryRemoveBehaviorGraphSwap {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

struct ChainC
{
    uint8_t pad0[0x40];
    uint16_t m40;
};

struct ChainB
{
    uint8_t pad0[0xc0];
    ChainC* mC0;
};

struct ChainA
{
    uint8_t pad0[0xc0];
    ChainB* mC0;
};

struct SwapEntry
{
    void* m0;
    ChainA* m8;
    uint8_t pad10[0x31];
    uint8_t m41;
    uint8_t pad42[6];
};

struct BShkbAnimationGraph
{
};

struct SwapArray : BSTArray<SwapEntry, BSTArrayHeapAllocator>
{
    SwapEntry& operator[](unsigned int auiIndex) { return ((SwapEntry*)QBuffer())[auiIndex]; }
};

struct BShkbAnimationGraphSwapData
{
    SwapArray m_swapData;
    void* pStateMachine;
};

struct hkbStateMachine
{
    struct ActiveTransitionInfo
    {
        uint64_t field0;
        uint64_t field8;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
    };
};

struct Object4
{
};

struct TransitionArray
{
    hkbStateMachine::ActiveTransitionInfo* mData;
    int32_t mSize;
    int32_t mCapacity;

    int64_t GetSize() const { return mSize; }
    hkbStateMachine::ActiveTransitionInfo* End() const { return mData + mSize; }
};

struct StateMachineClone
{
    uint8_t padF0[0xf0];
    TransitionArray active;
};

Object4* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbBehaviorGraph_getGlobalTransitionData(void*);
void* BSBehaviorGraphSwapUtils_GetTemplateStateMachine(void);
uint64_t hkMapBase_getWithDefault_uint64(void*, void*, uint64_t);
void hkbStateMachine_ActiveTransitionInfo_dtor(void*);
void hkbStateMachine_removeState(void*, int);
void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast(void*, unsigned int, unsigned int);
void BehaviorGraphSwapData_Clear(void*);

unsigned int TryRemoveBehaviorGraphSwap(const BShkbAnimationGraph& arAnimationGraph, BShkbAnimationGraphSwapData& arSwapData, unsigned int auiIndex)
{
    unsigned int result = 0;

    if (arSwapData.m_swapData[auiIndex].m41 != 0)
    {
        void* pState = *(void**)((uint8_t*)&arAnimationGraph + 0x280);
        if (pState == 0 || *(int32_t*)((uint8_t*)pState + 0x14) == 0)
        {
            void* pBehaviorGraph = *(void**)((uint8_t*)&arAnimationGraph + 0x248);
            bool bRemove;
            Object4* pNodeClone;

            if (pBehaviorGraph != 0 && arSwapData.m_swapData[auiIndex].m8 != 0 && arSwapData.m_swapData[auiIndex].m8->mC0 != 0)
            {
                pNodeClone = hkbBehaviorGraph_getNodeClone(pBehaviorGraph, arSwapData.m_swapData[auiIndex].m8->mC0);
            }
            else
            {
                pNodeClone = 0;
            }

            bRemove = pNodeClone == 0;
            if (bRemove)
            {
                if (arSwapData.pStateMachine != 0 &&
                    pBehaviorGraph != 0 &&
                    arSwapData.m_swapData[auiIndex].m8 != 0 &&
                    arSwapData.m_swapData[auiIndex].m8->mC0 != 0)
                {
                    void* pGlobalTransitionData = hkbBehaviorGraph_getGlobalTransitionData(pBehaviorGraph);
                    if (pGlobalTransitionData != 0)
                    {
                        void* pTemplateStateMachine = BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
                        int stateMapIndex = (int)hkMapBase_getWithDefault_uint64(
                            (uint8_t*)pGlobalTransitionData + 0x30,
                            pTemplateStateMachine,
                            UINT64_MAX);

                        if (stateMapIndex != -1)
                        {
                            void* pStates = *(void**)((uint8_t*)pGlobalTransitionData + 0x10);
                            int stateIndex = *(int32_t*)((uint8_t*)pStates + (int64_t)stateMapIndex * 0x30 + 0x28);

                            if (stateIndex != -1)
                            {
                                void* pStateInfo = *(void**)((uint8_t*)pStates + (int64_t)stateIndex * 0x30);
                                if (pStateInfo != 0)
                                {
                                    Object4* pStateClone = hkbBehaviorGraph_getNodeClone(pBehaviorGraph, pStateInfo);
                                    if (pStateClone != 0 &&
                                        *(int32_t*)(pStateClone + 0xf8) > 0 &&
                                        arSwapData.m_swapData[auiIndex].m8->mC0->mC0 != 0)
                                    {
                                        hkbStateMachine::ActiveTransitionInfo* pTransition = ((StateMachineClone*)pStateClone)->active.mData;
                                        hkbStateMachine::ActiveTransitionInfo* pEnd =
                                            ((StateMachineClone*)pStateClone)->active.End();

                                        if (pTransition != pEnd)
                                        {
                                            do
                                            {
                                                hkbStateMachine::ActiveTransitionInfo activeTransitionInfo = *pTransition;
                                                if (bRemove && (((arSwapData.m_swapData[auiIndex].m8->mC0->mC0->m40) ^ (uint16_t)(activeTransitionInfo.field10 >> 32)) & 0xfe00) != 0)
                                                {
                                                    bRemove = true;
                                                }
                                                else
                                                {
                                                    bRemove = false;
                                                }

                                                hkbStateMachine_ActiveTransitionInfo_dtor(&activeTransitionInfo);
                                                ++pTransition;
                                            } while (pTransition != pEnd);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                if (bRemove)
                {
                    if (arSwapData.pStateMachine != 0 &&
                        arSwapData.m_swapData[auiIndex].m8 != 0)
                    {
                        hkbStateMachine_removeState(arSwapData.pStateMachine, (int)(auiIndex + 1));
                        result = 1;
                    }

                    if (arSwapData.pStateMachine == 0)
                    {
                        BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast(&arSwapData, auiIndex, 1);
                        result |= 2;
                    }
                    else
                    {
                        BehaviorGraphSwapData_Clear(&arSwapData.m_swapData[auiIndex]);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace ns_TryRemoveBehaviorGraphSwap
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f59b0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:1164
namespace ns_RetrieveAndSetupSharedData {
struct Inner
{
    char pad[0x38];
    uint64_t tagged;
};

struct Created
{
    char pad[0xc0];
    Inner* inner;
};

struct Request
{
    char pad[8];
    Created* created;
};

struct Owner
{
    bool RetrieveAndSetupSharedData(int id, Request* request, void* target, void* extra, void* arg);
};

extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

Created* BSSubBehaviorGraphSingleton_GetDataIfLoaded(void* pool, Request* request, void* arg) throw();
void SetupNewSharedData(Owner* owner, Request* request) throw();
void SetAnimationSkeletons(Owner* owner, Created* created) throw();
void hkbStateMachine_addState(void* target, int id, Inner* inner, uint64_t tag) throw();

bool Owner::RetrieveAndSetupSharedData(int aiStateID, Request* arSwapData, void* apSwapStateMachineClone, void* apLocalBehavior, void* arePriorityC)
{
    arSwapData->created = BSSubBehaviorGraphSingleton_GetDataIfLoaded(BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton, arSwapData, arePriorityC);
    if (!arSwapData->created)
        return false;
    SetupNewSharedData(this, arSwapData);
    SetAnimationSkeletons(this, arSwapData->created);
    Inner* inner = arSwapData->created->inner;
    if (inner && apSwapStateMachineClone && apLocalBehavior)
        hkbStateMachine_addState(apSwapStateMachineClone, aiStateID, inner, inner->tagged & ~1ULL);
    return true;
}
}   // namespace ns_RetrieveAndSetupSharedData

// @f4 0x1416f6170  bsanimation/BSBehaviorGraphSwapSingleton.cpp:220
namespace ns_CompareBehaviorGraphSwapDataToSubBehaviorRoot {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0xc0];
	unsigned __int64 uc0;
};

unsigned char CompareBehaviorGraphSwapDataToSubBehaviorRoot(Object* arGraphSwapData, unsigned __int64 apSubBehaviorRoot)
{
	Type1_8* v0 = arGraphSwapData->p8;
	if (v0)
	{
	if (v0->uc0 == apSubBehaviorRoot)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_CompareBehaviorGraphSwapDataToSubBehaviorRoot

// @f4 0x1416f6190  bsanimation/BSBehaviorGraphSwapSingleton.cpp:261
namespace ns_BSBehaviorGraphSwapSingleton_lambda_9f609f42_ctor {
void* BSBehaviorGraphSwapSingleton_lambda_9f609f42_ctor(void** self, void* _GraphToUpdateForA) { *self = _GraphToUpdateForA; return self; }
}   // namespace ns_BSBehaviorGraphSwapSingleton_lambda_9f609f42_ctor

// @f4 0x1416f61a0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:257
extern "C" {
void* BShkbAnimationGraph_GetGraphTypeImpl(void* aObject);
void* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve(void* aOwner);
extern void* BShkbAnimationGraph_GraphTypeName;
}

int BSBehaviorGraphSwapSingleton_lambda_9f609f42_operator_call(void** aOwner, void** aObject)
{
    void* object = *aObject;
    if (object) {
        void* found = BShkbAnimationGraph_GetGraphTypeImpl(object);
        if (*(void**)found == BShkbAnimationGraph_GraphTypeName) {
            void* value = *aObject;
            void* slot = BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve(*aOwner);
            if (slot) {
                *(void**)slot = value;
            }
        }
    }
    return 1;
}

// @f4 0x1416f6200  bsanimation/BSBehaviorGraphSwapSingleton.cpp:976
namespace ns_CalculateStateIndexLookup {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0;
    int md8;
};

struct Object2
{
    uint8_t pad0[0x68];
    int32_t m68;
};

struct Object3
{
    int m0;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0xc0];
    void* mc0;
};

Object3* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(void*) throw();
void CalculateStateIndexLookup(Object4* arSubA, Object* __restrict apStateMachineCloneC, void* arIndexLookupA)
{
    if (apStateMachineCloneC)
    {
        int cur = 1;
        if (apStateMachineCloneC->md8 > cur)
        {
            __int64 cur2 = 8;
            int value6;
            do
            {
                Object2* sub = (Object2*)(*(void**)((uint8_t*)apStateMachineCloneC->md0 + cur2));
                value6 = sub->m68;
                if (value6 > 0)
                {
                    int value4 = value6;
                    Object3* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(arIndexLookupA);
                    if (result)
                    {
                        result->m0 = value4 - 1;
                    }
                    value6 = value4;
                }
                cur2 = cur2 + 8;
                cur = cur + 1;
            } while ((cur) < apStateMachineCloneC->md8);
        }
    }
    else
    {
        unsigned int cur3 = 0;
        if (arSubA->m10 > cur3)
        {
            do
            {
                Object5* sub2 = (Object5*)(((void**)arSubA->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]);
                if ((((void**)arSubA->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]) != 0 && sub2->mc0)
                {
                    Object3* result2 = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(arIndexLookupA);
                    if (result2 != 0)
                    {
                        result2->m0 = cur3;
                    }
                }
                cur3 = cur3 + 1;
            } while (((unsigned int)(cur3)) < arSubA->m10);
        }
    }
}
}   // namespace ns_CalculateStateIndexLookup

// @f4 0x1416f6c40  bsanimation/BSBehaviorGraphSwapSingleton.cpp:1107
namespace ns_AddStateMachineTemplateToMap {
class hkbStateMachine;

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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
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

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

struct BSTDefaultScatterTable;

// `anonymous namespace'::AddStateMachineTemplateToMap (the anonymous namespace cannot be named in a matching symbol).
// src: PC_PDB_2019 0x1416f6c40
void AddStateMachineTemplateToMap(const BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& arStoredMap,
                   hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& arIdToStateMachineTemplateMap)
{
    AddToIdMapFunctor kFunctor = {arIdToStateMachineTemplateMap};
    arStoredMap.ForEachImpl(kFunctor);
}
}   // namespace ns_AddStateMachineTemplateToMap

// @f4 0x1416f6d00  bsanimation/BSBehaviorGraphSwapSingleton.cpp:1109
namespace ns_BSBehaviorGraphSwapSingleton_lambda_30b19b2a_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(unsigned __int64, void*, unsigned int, unsigned __int64);

unsigned int BSBehaviorGraphSwapSingleton_lambda_30b19b2a_operator_call(Object* apThis, unsigned short aStateMachineIndex, unsigned __int64 apStateMachine)
{
	hkMapBase_insert_uint64(apThis->u0, hkContainerHeapAllocator_s_alloc, (unsigned short)aStateMachineIndex, apStateMachine);
	return BSContainer::Continue;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_lambda_30b19b2a_operator_call

// @f4 0x1416f6d40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSBehaviorGraphSwapSingleton_lambda_cfda2a66_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSBehaviorGraphSwapSingleton_lambda_cfda2a66_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_lambda_cfda2a66_operator_call

// @f4 0x1416f6dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSBehaviorGraphSwapSingleton_lambda_f72d7ad5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSBehaviorGraphSwapSingleton_lambda_f72d7ad5_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_lambda_f72d7ad5_operator_call

// @f4 0x1416f6e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSBehaviorGraphSwapSingleton_lambda_f72d7ad5_helper_func_cdecl {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ObjectRegistry* registry, Object* object);

bool BSBehaviorGraphSwapSingleton_lambda_f72d7ad5_helper_func_cdecl(Object* const& aHandle)
{
    RegistryOwner* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Object* object = aHandle;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_lambda_f72d7ad5_helper_func_cdecl

// @f4 0x1416f6e80  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_int {
struct Result0;
struct Object;

struct Result0
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve();

unsigned int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_int(Object* apThis, unsigned int aP0)
{
	Result0* reserve = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve();
	Result0* v0 = reserve;
	if (v0)
	{
	v0->u0 = (unsigned int)aP0;
	}
	return apThis->u38 - 1;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_int

// @f4 0x1416f6eb0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BShkbAnimationGraph_32 {
uint64_t BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve();

uint32_t BSTObjectArena_Add_BShkbAnimationGraph_32(uint64_t self, uint64_t aP0)
{
    const uint64_t callResult1 = BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x38);
        return (value2 - 1);
    }
    *reinterpret_cast<uint64_t*>(callResult1) = aP0;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x38);
    return (value3 - 1);
}
}   // namespace ns_BSTObjectArena_Add_BShkbAnimationGraph_32

// @f4 0x1416f6ee0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// A BSTSmallArray with 32 bytes of local storage.
struct Unknown_SmallArray {
    Unknown_SmallArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint64_t local[4];
    };
    BSTArrayBase base;
};


namespace {

// A behavior graph waiting to be swapped in.  src: PC_PDB_2019 (anonymous namespace)::BehaviorGraphSwapData (name)
struct BehaviorGraphSwapData {
    BehaviorGraphSwapData(SubgraphHandle aHandle) : Handle(aHandle), unk08(nullptr), unk40(false), unk41(false) {}

    SubgraphHandle Handle;
    void* unk08;
    Unknown_SmallArray unk10;
    bool unk40;
    bool unk41;
};

} // namespace

// BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>::Add<SubgraphHandle>.
    // src: PC_PDB_2019 0x1416f6ee0
    uint32_t BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(SubgraphHandle aP0);
};

uint32_t Unknown_Array::BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(SubgraphHandle aP0)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BehaviorGraphSwapData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<BehaviorGraphSwapData*>(data) + index) BehaviorGraphSwapData(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle

// @f4 0x1416f6f80  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_hkRefPtr {
class IDDQueueCollection;
struct Arg2;

class IDDQueueCollection
{

public:
	virtual unsigned char IsDeletingDefferred();
public:
    void AddToQueue(unsigned __int64 auiArg1, Arg2* apArg2);
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int etMemContextS;
void QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(void*, unsigned __int64);
void CleanupQueue_CleanupNow_GlobalTransitionDataQueuePolicy(Arg2*, unsigned __int64);

void IDDQueueCollection::AddToQueue(unsigned __int64 aObject, Arg2* aQueue)
{
	unsigned char r0 = IsDeletingDefferred();
	if ((unsigned char)r0)
	{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x73;
	QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(&aQueue->k80, aObject);
	etMemContextS = v0;
	return;
	}
	CleanupQueue_CleanupNow_GlobalTransitionDataQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_hkRefPtr

// @f4 0x1416f7080  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BehaviorGraphSwapData {
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();


template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
public:
    BSTSmallArrayHeapAllocator() : capacityAndLocalFlag(0x80000000u) {}
};

namespace {
    struct BehaviorGraphSwapData {
        SubgraphHandle handle;
        unsigned __int64 graph;
        BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<32>> entries;
        unsigned short state;
        explicit BehaviorGraphSwapData(SubgraphHandle handle) : handle(handle), graph(0), state(0) {}
    };
}

template<> template<>
// src: PC_PDB_2019 0x1416f7080
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::ConstructItems<SubgraphHandle>(
    unsigned aiStartIndex, unsigned aiCount, SubgraphHandle aP0)
{
    BehaviorGraphSwapData* next = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BehaviorGraphSwapData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BehaviorGraphSwapData

// @f4 0x1416f7190  bscore/bstarrayalg.h:197
namespace ns_Find_SubgraphHandle {
struct Entry
{
    char data[0x48];
};

struct EntryArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad;
    uint32_t size;              // 0x10
};

typedef bool (*Predicate)(Entry* entry, void* key);

uint32_t Find_BehaviorGraphSwapData(EntryArray* arArray, void* arValue, uint32_t aiStartIndex, Predicate arFunctor)
{
    uint32_t result = 0xFFFFFFFF;
    uint32_t size = arArray->size;
    for (uint32_t i = aiStartIndex; i < size && result == 0xFFFFFFFF; ++i)
    {
        Entry* base = arArray->data;
        if (arFunctor(&base[i], arValue))
            result = i;
    }
    return result;
}
}   // namespace ns_Find_SubgraphHandle

// @f4 0x1416f7200  bscore/bstarrayalg.h:197
namespace ns_Find_hkbBehaviorGraph {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7200
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace ns_Find_hkbBehaviorGraph

// @f4 0x1416f7270  bscore/bstarrayalg.h:197
namespace ns_Find_BehaviorGraphSwapData_uint64 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7270
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace ns_Find_BehaviorGraphSwapData_uint64

// @f4 0x1416f7400  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_hkbStateMachine {
class hkbStateMachine;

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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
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

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<AddToIdMapFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x1416f7400
void BSTScatterTableBase_ForEachImpl_hkbStateMachine(const TargetTable* apTable, const AddToIdMapFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_hkbStateMachine

// @f4 0x1416f74b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton {
void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton

// @f4 0x1416f75e0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_int {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_int(hkMemoryAllocator* object, int& reqNumInOut)
{
    int scaled = reqNumInOut * 4;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_int

// @f4 0x1416f76e0  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_hkbBehaviorGraph(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}

// @f4 0x1416f7710  bscore/BSTArray.inl:43
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor

// @f4 0x1416f7750  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1416f7790  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1416f78d0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_1_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_1_ctor

// @f4 0x1416f7910  bscore/bsttuple.h:31
namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_ctor {

// Assigns the reference-counted pointer member at offset 8 from another object.
void SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BSTTuple_hkbBehaviorGraph_SymbolMapCollection_ctor(RefCountedHolder* self, const RefCountedHolder* arOtherPair)
{
    self->unk00 = arOtherPair->unk00;
    SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton(&self->unk08, &arOtherPair->unk08);
    return self;
}
}   // namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_ctor

// @f4 0x1416f7960  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_GlobalTransitionDataQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_GlobalTransitionDataQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_GlobalTransitionDataQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_GlobalTransitionDataQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_GlobalTransitionDataQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_GlobalTransitionDataQueuePolicy

// @f4 0x1416f7a20
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_hkRefPtr {
void BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_hkRefPtr(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_hkRefPtr

// @f4 0x1416f7a40  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr {
struct GlobalTransitionDataQueueItem {
    void* object;

    GlobalTransitionDataQueueItem() : object(0) {}
};

struct GlobalTransitionDataPointerQueue {
    GlobalTransitionDataQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    GlobalTransitionDataPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr(GlobalTransitionDataPointerQueue* queue, GlobalTransitionDataQueueItem* item);

// src: Reasoned from the GlobalTransitionDataQueuePolicy caller and the BSTLocklessQueue object layout.
struct GlobalTransitionDataObjectQueue {
    GlobalTransitionDataQueueItem data[64];
    GlobalTransitionDataPointerQueue queued;
    GlobalTransitionDataPointerQueue free;

    GlobalTransitionDataObjectQueue();
};

GlobalTransitionDataObjectQueue::GlobalTransitionDataObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr

// @f4 0x1416f7c50  bscore/bstlocklessqueue.h:193
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>
// src: PDB 1.10.155
struct GlobalTransitionDataQueue
{
    void* QueueA[128];             // 0x000
    unsigned int uiQueueStart;     // 0x400
    unsigned char pad_0x404[0x7C]; // 0x404
    unsigned int uiQueueFetched;   // 0x480
    unsigned char pad_0x484[0x7C]; // 0x484
    unsigned int uiQueueEnd;       // 0x500
    unsigned char pad_0x504[0x7C]; // 0x504
    unsigned int uiQueueAlloced;   // 0x580
};

// memset  // src: PDB 1.10.155
void memset_2(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::
// PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>  // src: PDB 1.10.155
GlobalTransitionDataQueue* BSTLocklessQueue_PtrMultiProdCons_ctor_hkRefPtr(GlobalTransitionDataQueue* queue)
{
    memset_2((__int64)queue, 0, 0x400);
    queue->uiQueueStart = 0;
    queue->uiQueueEnd = 0;
    queue->uiQueueFetched = 0;
    queue->uiQueueAlloced = 0;
    return queue;
}

// @f4 0x1416f7c90  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_hkRefPtr(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_ctor

// @f4 0x1416f8050  bsanimation/BSBehaviorGraphSwapSingleton.cpp:202
namespace ns_BShkbAnimationGraphSwapData_ctor {
extern void BSTArrayBase_ctor(uint64_t);
extern void BSTArrayHeapAllocator_ctor(void);

struct SwapDataFields {
  uint64_t field18;
  uint64_t field20;
  uint64_t field28;
};

int64_t BShkbAnimationGraphSwapData_ctor(int64_t self,uint64_t arInstanceDataLock)
{
  BSTArrayHeapAllocator_ctor();
  BSTArrayBase_ctor((uint64_t)(self + 0x10));
  SwapDataFields* fields = (SwapDataFields*)(self + 0x18);
  uint64_t* tail = (uint64_t*)(self + 0x28);
  fields->field18 = 0;
  fields->field20 = 0;
  *tail = arInstanceDataLock;
  return self;
}
}   // namespace ns_BShkbAnimationGraphSwapData_ctor

// @f4 0x1416f8090  bsanimation/BSBehaviorGraphSwapSingleton.cpp:134
namespace ns_BehaviorGraphSwapData_ctor {
// Initialises the base record.  src: reasoned name
extern "C" void BSTArrayBase_ctor(void* aField);

// The object being constructed.  src: reasoned name
struct BehaviorGraphSwapData
{
    void* m_p0;                  // 0x00
    void* m_p8;                  // 0x08
    unsigned int m_u10;          // 0x10
    char pad014[0x24];
    char m_a38[0x08];            // 0x38
    unsigned char m_b40;         // 0x40
    unsigned char m_b41;         // 0x41
};

// Initialises the object from the source record.
// src: reasoned name
BehaviorGraphSwapData* BehaviorGraphSwapData_ctor(BehaviorGraphSwapData* self, void* arHandle)
{
    void* value = *(void**)arHandle;
    self->m_p8 = NULL;
    void** p0 = &self->m_p0;
    *p0 = value;
    self->m_u10 = 0x80000000;
    BSTArrayBase_ctor(self->m_a38);
    self->m_b40 = 0;
    self->m_b41 = 0;
    return self;
}
}   // namespace ns_BehaviorGraphSwapData_ctor

// @f4 0x1416f8320
namespace ns_SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton {
struct SymbolMapCollection;
struct Object2;

struct SymbolMapCollection
{
    void* spEventSymbolMap_m_pntr; // +0x0
    void* spVariableSymbolMap_m_pntr; // +0x8
    void* spCharacterPropertySymbolMap_m_pntr; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton(Object2* apArg1, SymbolMapCollection* apArg2)
{
    if (apArg2->spEventSymbolMap_m_pntr != 0)
    {
        HkAddReference(apArg2->spEventSymbolMap_m_pntr);
    }
    apArg1->m0 = apArg2->spEventSymbolMap_m_pntr;
    if (apArg2->spVariableSymbolMap_m_pntr != 0)
    {
        HkAddReference(apArg2->spVariableSymbolMap_m_pntr);
    }
    apArg1->m8 = apArg2->spVariableSymbolMap_m_pntr;
    if (apArg2->spCharacterPropertySymbolMap_m_pntr != 0)
    {
        HkAddReference(apArg2->spCharacterPropertySymbolMap_m_pntr);
    }
    apArg1->m10 = apArg2->spCharacterPropertySymbolMap_m_pntr;
    return apArg1;
}
}   // namespace ns_SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f83e0
namespace ns_SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton_2 {
struct BufferEntry;

struct SymbolMapCollection
{
    BufferEntry* spEventSymbolMap;
    BufferEntry* spVariableSymbolMap;
    BufferEntry* spCharacterPropertySymbolMap;

    SymbolMapCollection* SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton_2();
};

SymbolMapCollection* SymbolMapCollection::SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton_2()
{
    spEventSymbolMap = 0;
    spVariableSymbolMap = 0;
    spCharacterPropertySymbolMap = 0;
    return this;
}
}   // namespace ns_SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416f8400
namespace ns_hkbSymbolIdMap_ctor {
struct hkbSymbolIdMap
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
	volatile unsigned int u1c;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	volatile unsigned int u2c;
};
extern void* hkbSymbolIdMap_vftable[];

hkbSymbolIdMap* hkbSymbolIdMap_ctor(hkbSymbolIdMap* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hkbSymbolIdMap_vftable;
	apThis->u1c = 0x80000000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0xffffffff;
	return apThis;
}
}   // namespace ns_hkbSymbolIdMap_ctor

// @f4 0x1416f8440  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_hkbBehaviorGraph {
// src: PC_PDB_2019 0x1416f8440
// BSTArray<BSTTuple<const hkbBehaviorGraph*, (anonymous)::SymbolMapCollection>, BSTSmallArrayHeapAllocator<32> >
// ::~BSTArray() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp): destroys the elements, frees the storage and the
// BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class hkbBehaviorGraph;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The swap singleton's symbol map set (anonymous namespace in the original; its destructor is SymbolMapCollection_dtor).
struct LocalSymbolMapCollection
{
    ~LocalSymbolMapCollection() { SymbolMapCollection_dtor(); }
    void SymbolMapCollection_dtor();

    char data[0x18];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BSTTuple<const hkbBehaviorGraph*, LocalSymbolMapCollection>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace ns_BSTArray_dtor_hkbBehaviorGraph

// @f4 0x1416f84c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor() throw();

    void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count) throw();
};

Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor::~Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor() throw()
{
    if (data)
    {
        BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(0, size);
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor

// @f4 0x1416f8520  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_dtor {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1416f8640  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1416f8760  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_hkRefPtr {

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	~BSTObjectArena();

	__forceinline void PopPage()
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		this->Deallocate(head);
		head = n;
	}
	__forceinline void Clear()
	{
		for (; size; --size) {
			pBegin->~T();
			++pBegin;
			if (pBegin >= head->items + N)
				PopPage();
		}
		while (head)
			PopPage();
		nextLink = &head;
		tail = 0;
		pEnd = 0;
		pBegin = 0;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416f8760
template <>
GlobalTransitionArena::~BSTObjectArena()
{
	Clear();
	while (freePages) {
		Page* n = freePages->next;
		this->Deallocate(freePages);
		freePages = n;
	}
}
}   // namespace ns_BSTObjectArena_dtor_hkRefPtr

// @f4 0x1416f8ae0
namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor {
// QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor: runs BSTObjectArena_dtor_hkRefPtr on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor_hkRefPtr on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_hkRefPtr();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor_hkRefPtr();
    void QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor();
};

void Object::QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor()
{
    part.BSTObjectArena_dtor_hkRefPtr();
    BSTLocklessQueue_ObjQueueBase_dtor_hkRefPtr();
}
}   // namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor

// @f4 0x1416f8b10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbBehaviorGraph_StateMachineInfo_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array)
{
    array->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_hkArray_hkbBehaviorGraph_StateMachineInfo_hkContainerHeapAllocator_dtor

// @f4 0x1416f8b80  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_ushort_hkbStateMachine {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_ushort_hkbStateMachine(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_ushort_hkbStateMachine

// @f4 0x1416f8bb0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_hkArray {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkArray(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkArray

// @f4 0x1416f8be0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_dtor

// @f4 0x1416f8c10  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor_BSBehaviorGraphSwapSingleton {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f8c70  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_dtor

// @f4 0x1416f8cd0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_SubGraphEventSymbolMap_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_SubGraphEventSymbolMap_dtor

// @f4 0x1416f8d30  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_SubGraphVariableSymbolMap_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x1416f8d90  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbStateMachine_dtor {
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkbStateMachine_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbStateMachine_dtor

// @f4 0x1416f8df0
namespace ns_BShkbAnimationGraphSwapData_dtor {
union RefCountWord {
    volatile long m_packed;
    struct {
        uint16_t m_count;
        uint16_t m_valid;
    };
};
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void getClassType();
    virtual void Release();
    RefCountWord m_word;
};
struct ManagedArray {
    BSTArrayHeapAllocator m_alloc;
    BSTArrayBase m_base;
    hkReferencedObject* m_p18;
    hkReferencedObject* m_p20;
};
extern "C" void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(void* array, uint32_t begin, uint32_t count);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);

static __forceinline short DecrementRef(RefCountWord* word)
{
    long old, nw;
    do {
        old = word->m_packed;
        nw = (old & 0xFFFF0000l) | ((old - 1) & 0xFFFFl);
    } while (_InterlockedCompareExchange(&word->m_packed, nw, old) != old);
    return (short)(uint16_t)nw;
}

// Releases the two pointers and destroys the array.  src: reasoned name
void DestroyManagedArray(ManagedArray* self)
{
    hkReferencedObject*& slot20 = self->m_p20;
    hkReferencedObject* p20 = slot20;
    if (p20 != NULL && p20->m_word.m_valid != 0) {
        if (DecrementRef(&p20->m_word) == 0)
            p20->Release();
    }
    slot20 = NULL;

    hkReferencedObject*& slot18 = self->m_p18;
    hkReferencedObject* p18 = slot18;
    if (p18 != NULL && p18->m_word.m_valid != 0) {
        if (DecrementRef(&p18->m_word) == 0)
            p18->Release();
    }
    slot18 = NULL;

    if (self->m_alloc.data != NULL) {
        BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(self, 0, self->m_base.size);
        self->m_alloc.Deallocate();
        self->m_base.size = 0;
    }
    BSTArrayBase_dtor(&self->m_base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BShkbAnimationGraphSwapData_dtor

// @f4 0x1416f8ed0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:137
namespace ns_BehaviorGraphSwapData_dtor {
uint64_t BSSubBehaviorGraphSingleton_RemoveSubGraph(uint64_t, uint64_t);
uint64_t BSTArray_dtor_hkbBehaviorGraph(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

uint64_t BehaviorGraphSwapData_dtor(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x40);
    if (value61 > 0) {
        const uint64_t value241 = BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
        const uint64_t callResult311 = BSSubBehaviorGraphSingleton_RemoveSubGraph(value241, self);
    } else {
        const uint8_t value151 = *reinterpret_cast<const uint8_t*>(self + 0x41);
        if (!(value151 == 0)) {
            const uint64_t value241 = BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
            const uint64_t callResult311 = BSSubBehaviorGraphSingleton_RemoveSubGraph(value241, self);
        }
    }
    return BSTArray_dtor_hkbBehaviorGraph(self + 0x10);
}
}   // namespace ns_BehaviorGraphSwapData_dtor

// @f4 0x1416f9040
namespace ns_hkbSymbolIdMap_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char hkContainerHeapAllocator_s_alloc[];

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};


struct SubObject {
    uint8_t bytes[0x10];
};
extern void hkMapBase_clearAndDeallocate_uint64(SubObject* s, void* allocator);
extern void hkMapBase_dtor_uint64(SubObject* s);

class hkbSymbolIdMap : public hkBaseObject {
public:
    uint64_t unk08;
    HkArray<uint32_t> values;     // +0x10
    SubObject m_externalToInternalMap;                // +0x20
};

void hkbSymbolIdMap_dtor(hkbSymbolIdMap* self)
{
    hkMapBase_clearAndDeallocate_uint64(&self->m_externalToInternalMap, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&self->m_externalToInternalMap);
    self->values.~HkArray();
    self->hkBaseObject::~hkBaseObject();
}
}   // namespace ns_hkbSymbolIdMap_dtor

// @f4 0x1416f90c0  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_short_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkArrayBase_short_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_short_operator_new

// @f4 0x1416f90f0  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_int_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkArrayBase_int_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_int_operator_new

// @f4 0x1416f9120  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPointerMap_int_short_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_operator_new

// @f4 0x1416f9160  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.h:248
namespace ns_hkbBehaviorGraph_GlobalTransitionData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbBehaviorGraph_GlobalTransitionData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbBehaviorGraph_GlobalTransitionData_operator_new

// @f4 0x1416f9190  Havok/behavior/behavior/linker/hkbSymbolIdMap.h:22
namespace ns_hkbSymbolIdMap_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbSymbolIdMap_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbSymbolIdMap_operator_new

// @f4 0x1416f91d0  Havok/behavior/behavior/linker/hkbSymbolIdMap.h:22
namespace ns_hkbSymbolIdMap_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbSymbolIdMap_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbSymbolIdMap_operator_delete

// @f4 0x1416f9220  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object2* BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(Object2* apArg1, Object* aRhs)
{
    if (aRhs->m0 != apArg1->m0)
    {
        void* value3 = aRhs->m0;
        void* value4 = apArg1->m0;
        if (aRhs->m0 != 0)
        {
            void* value = aRhs->m0;
            void* value2 = apArg1->m0;
            HkAddReference(aRhs->m0);
            value3 = value;
            value4 = value2;
        }
        apArg1->m0 = value3;
        if (value4 != 0)
        {
            HkRemoveReference(value4);
        }
    }
    return apArg1;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton

// @f4 0x1416f92b0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign_BSBehaviorGraphSwapSingleton {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct LocalHkRefPtr
{
    void hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// operator=: takes a reference to the other object, drops the old one.
void LocalHkRefPtr::hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign(const LocalHkRefPtr& rp)
{
    if (rp.object)
        rp.object->AddReference();
    if (object)
        object->RemoveReference();
    object = rp.object;

}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign_BSBehaviorGraphSwapSingleton

// @f4 0x1416f9350  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkbStateMachine_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1416f9760
namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void SymbolMapCollection_dtor(void*, int);

void* BSTTuple_hkbBehaviorGraph_SymbolMapCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SymbolMapCollection_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_scalar_deleting_dtor

// @f4 0x1416f97c0
namespace ns_CleanupQueue_scalar_deleting_dtor_GlobalTransitionDataQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_GlobalTransitionDataQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_GlobalTransitionDataQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_GlobalTransitionDataQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_GlobalTransitionDataQueuePolicy

// @f4 0x1416f9820
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor

// @f4 0x1416f9890
namespace ns_BSBehaviorGraphSwapSingleton_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSBehaviorGraphSwapSingleton (src: RTTI)
struct BSBehaviorGraphSwapSingleton {
    const void* const* vtable;
    const void* const* vtableIBehaviorGraphSymbolSwapSingleton;
};

// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6B@
extern const void* const BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSwapSingleton[];
// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6BIBehaviorGraphSymbolSwapSingleton@@@
extern const void* const BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSymbolSwapSingleton[];
extern void* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
void IBehaviorGraphSymbolSwapSingleton_dtor(void* object);
void IBehaviorGraphSwapSingleton_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSBehaviorGraphSwapSingleton vtable)
BSBehaviorGraphSwapSingleton* BSBehaviorGraphSwapSingleton_ScalarDeletingDestructor(BSBehaviorGraphSwapSingleton* object, uint32_t flags)
{
    object->vtable = BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSwapSingleton;
    object->vtableIBehaviorGraphSymbolSwapSingleton = BSBehaviorGraphSwapSingleton_vftable_IBehaviorGraphSymbolSwapSingleton;
    BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton = 0;
    IBehaviorGraphSymbolSwapSingleton_dtor(&object->vtableIBehaviorGraphSymbolSwapSingleton);
    IBehaviorGraphSwapSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_scalar_deleting_dtor

// @f4 0x1416f9920
namespace ns_BShkbAnimationGraphSwapData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BShkbAnimationGraphSwapData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BShkbAnimationGraphSwapData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BShkbAnimationGraphSwapData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BShkbAnimationGraphSwapData_scalar_deleting_dtor

// @f4 0x1416f9980
namespace ns_BehaviorGraphSwapData_scalar_deleting_dtor {
struct BehaviorGraphSwapData;

struct BehaviorGraphSwapData
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
void* BSTArray_dtor_hkbBehaviorGraph(void*);
void* BSSubBehaviorGraphSingleton_RemoveSubGraph(void*, BehaviorGraphSwapData*);
void* MemoryManager_Deallocate(void*, BehaviorGraphSwapData*, int);
void* MemoryManager_UpdateInitState(void*, void*);

BehaviorGraphSwapData* BehaviorGraphSwapData_scalar_deleting_dtor(BehaviorGraphSwapData* apArg1, int apArg2)
{
    if (apArg1->m40 > 0 || apArg1->m41 != 0)
    {
        BSSubBehaviorGraphSingleton_RemoveSubGraph(BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton, apArg1);
    }
    BSTArray_dtor_hkbBehaviorGraph(&apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BehaviorGraphSwapData_scalar_deleting_dtor

// @f4 0x1416f9a00
namespace ns_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


extern void hkbBehaviorGraph_GlobalTransitionData_dtor(hkReferencedObject* self);

void* hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbBehaviorGraph_GlobalTransitionData_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x60);
    }
    return self;
}
}   // namespace ns_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor

// @f4 0x1416f9a60
namespace ns_IBehaviorGraphSwapSingleton_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IBehaviorGraphSwapSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IBehaviorGraphSwapSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IBehaviorGraphSwapSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IBehaviorGraphSwapSingleton_scalar_deleting_dtor

// @f4 0x1416f9ac0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IBehaviorGraphSymbolSwapSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IBehaviorGraphSymbolSwapSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IBehaviorGraphSymbolSwapSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1416f9b20
namespace ns_SubGraphCharacterPropertySymbolMap_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphCharacterPropertySymbolMap_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace ns_SubGraphCharacterPropertySymbolMap_scalar_deleting_dtor

// @f4 0x1416f9b80
namespace ns_SubGraphEventSymbolMap_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphEventSymbolMap_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace ns_SubGraphEventSymbolMap_scalar_deleting_dtor

// @f4 0x1416f9be0
namespace ns_SubGraphVariableSymbolMap_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphVariableSymbolMap_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace ns_SubGraphVariableSymbolMap_scalar_deleting_dtor

// @f4 0x1416f9c40
namespace ns_hkbSymbolIdMap_scalar_deleting_dtor {
struct hkbSymbolIdMap;
struct Object2;
struct hkMemoryAllocator;

struct hkbSymbolIdMap
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void unk0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkbSymbolIdMap_dtor(void*, int);

void* hkbSymbolIdMap_scalar_deleting_dtor(hkbSymbolIdMap* apArg1, int apArg2)
{
    hkbSymbolIdMap_dtor(apArg1, apArg2);
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* result2 = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->blockFree(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace ns_hkbSymbolIdMap_scalar_deleting_dtor

// @f4 0x1416f9cd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_SymbolMapCollection {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

// src: PDB 1.10.155
struct SubGraphCharacterPropertySymbolMap;

// src: PDB 1.10.155
struct SymbolMapCollection {
    void* spEventSymbolMap;
    void* spVariableSymbolMap;
    SubGraphCharacterPropertySymbolMap* spCharacterPropertySymbolMap;
};

// src: PDB 1.10.155
struct SymbolMapTuple {
    const void* First;
    SymbolMapCollection Second;
};

extern "C" void SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton(SymbolMapCollection* dest, const SymbolMapCollection& src);

// src: PDB 1.10.155
struct SmallArrayCore {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    union {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[40];
    } ExtendedBuffer;
};

// src: PDB 1.10.155
struct SymbolMapArray : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
};

uint32_t BSTArray_Add_SymbolMapCollection(SymbolMapArray* thisPtr, const SymbolMapTuple& aValue)  // src: PDB 1.10.155
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(thisPtr);
    uint32_t index = thisPtr->BSTArrayBase::AddUninitialized(
        functor, thisPtr->ExtendedBuffer.Core.uiAllocSize, sizeof(SymbolMapTuple));
    *reinterpret_cast<const void**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFu)
    {
        SmallArrayCore& core = thisPtr->ExtendedBuffer.Core;
        void* storage = core.uiUsingInternalBuffer ? &core.Buffer : core.Buffer.pExternal;
        SymbolMapTuple* element = reinterpret_cast<SymbolMapTuple*>(
            static_cast<unsigned char*>(storage) + index * sizeof(SymbolMapTuple));
        if (element != nullptr)
        {
            element->First = aValue.First;
            SymbolMapCollection_ctor_BSBehaviorGraphSwapSingleton(&element->Second, aValue.Second);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_SymbolMapCollection

// @f4 0x1416f9d70  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSBehaviorGraphSwapSingleton {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSBehaviorGraphSwapSingleton(void* apArg1, void* arElem)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, arElem);
    if (result != 0)
    {
        *(int*)result = *(int*)arElem;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSBehaviorGraphSwapSingleton

// @f4 0x1416f9da0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_hkRefPtr {
class GlobalTransitionData
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref
{
    GlobalTransitionData* object;
};

struct Pool
{
    char pad00[0x30];
    int count;                      // 0x30
};

void* PoolAlloc(Pool* pool);

int BSTObjectArena_Add_hkRefPtr(Pool* pool, Ref* arElem)
{
    Ref* slot = (Ref*)PoolAlloc(pool);
    if (slot)
    {
        GlobalTransitionData* p = arElem->object;
        if (p)
            p->AddRef();
        slot->object = arElem->object;
    }
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_hkRefPtr

// @f4 0x1416f9e00  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_GlobalTransitionDataQueuePolicy {
// CleanupQueue_Add_GlobalTransitionDataQueuePolicy: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(void* object, void* argument);
extern __declspec(thread) int etMemContextS;

void CleanupQueue_Add_GlobalTransitionDataQueuePolicy(char* object, void* aItem)
{
    int previous = etMemContextS;
    etMemContextS = 0x73;
    QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(object + 0x80, aItem);
    etMemContextS = previous;
}
}   // namespace ns_CleanupQueue_Add_GlobalTransitionDataQueuePolicy

// @f4 0x1416f9e50  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr

// @f4 0x1416f9f10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SymbolMapCollection {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

uint64_t BSTArray_AddUninitialized_hkbBehaviorGraph(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((self + 0x28), reinterpret_cast<uintptr_t>(&localState1), (value1 & ~(1u << 31)), 0x20);
    return callResult1;
}
}   // namespace ns_BSTArray_AddUninitialized_SymbolMapCollection

// @f4 0x1416f9f50  bscore/BSTArray.inl:731
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_BehaviorGraphSwapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1416f9f90  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

void* BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr(void*, Object3*);
Object3* BSTLocklessQueue_PtrMultiProdCons_Next_hkRefPtr(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTrans in the 2019 PC symbols; placeholder name kept (template: BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionD)
bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr(Object* apArg1, Object2* apObj)
{
    Object3* result = (Object3*)(BSTLocklessQueue_PtrMultiProdCons_Next_hkRefPtr(&apArg1->m800, apObj));
    if (result == 0)
    {
        return 0;
    }
    if (apObj->m0 != 0)
    {
        HkAddReference(apObj->m0);
    }
    if (result->m0 != 0)
    {
        HkRemoveReference(result->m0);
    }
    result->m0 = apObj->m0;
    BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr(&apArg1->m200, result);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr

// @f4 0x1416fa0b0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Begin {
struct ChunkedQueueOwner;

// Position in a chunked queue; a position without an owner is a raw chunk cursor.
struct ChunkedQueueCursor {
    explicit ChunkedQueueCursor(uint8_t* position) : position(position), owner(nullptr) {}
    ChunkedQueueCursor(uint8_t* position, ChunkedQueueOwner* owner) : position(owner ? position : nullptr), owner(owner) {}
    ChunkedQueueCursor(const ChunkedQueueCursor& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    ChunkedQueueOwner* owner;
};

struct ChunkedQueue {
    ChunkedQueueCursor Begin();

    // The read position; at the end of the first chunk it moves on to the linked chunk.
    uint8_t* HeadPosition() const
    {
        uint8_t* position = head;
        if (firstChunk) {
            uint8_t** link = reinterpret_cast<uint8_t**>(firstChunk + 0x80);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link) {
                position = *link;
            }
        }
        return position;
    }

    uint8_t unknown00[0x8];
    ChunkedQueueOwner* owner;
    uint8_t unknown10[0x8];
    uint8_t* firstChunk;
    uint8_t unknown20[0x8];
    uint8_t* head;
    uint8_t* tail;
};

// src: reasoned name (cursor at the queue's current position; when empty, steps past a full first chunk)
ChunkedQueueCursor ChunkedQueue::Begin()
{
    return tail == head ? ChunkedQueueCursor(HeadPosition()) : ChunkedQueueCursor(tail, owner);
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1416fa120  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1416fa210  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_GlobalTransitionDataQueuePolicy {
// src: PC_PDB_2019 0x141719aa0

class hkbBehaviorGraph;

class BSTSmartPointerHavokRefCount {};

union RefCountWord {
    uint32_t value;
    struct Halves {
        uint16_t count;
        uint16_t lockFlag;
    } halves;
};

typedef volatile long InterlockedLong;

class hkbBehaviorGraphImpl {
public:
    void** vtable;
    RefCountWord refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;

    void release()
    {
        hkbBehaviorGraphImpl* graph = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
        if (graph != 0 && graph->refCount.halves.lockFlag != 0) {
            uint32_t newCount = 0;
            for (;;) {
                const uint32_t oldCount = graph->refCount.value;
                newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange(&graph->refCount.value,
                                                static_cast<long>(newCount), static_cast<long>(oldCount))
                    == static_cast<long>(oldCount))
                    break;
            }
            if ((newCount & 0xffffu) == 0) {
                typedef void(__fastcall* DestroyFn)(hkbBehaviorGraphImpl*);
                hkbBehaviorGraphImpl* target = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
                (reinterpret_cast<DestroyFn>(target->vtable[3]))(target);
            }
        }
    }
};

template <class T, size_t N>
struct QueueWithOverflow {};

class CleanupQueue {
public:
    uint8_t padding[128];
    QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, 64> ItemQueue;

    bool CleanNextItem();
};

bool QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop(void* queue, void* item);

// src: PC_PDB_2019 0x141719aa0
bool CleanupQueue_CleanNextItem_GlobalTransitionDataQueuePolicy(CleanupQueue* self)
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> topItem;
    topItem.pPtr = 0;
    const bool popped = QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop(&self->ItemQueue, &topItem);
    topItem.release();
    return popped;
}
}   // namespace ns_CleanupQueue_CleanNextItem_GlobalTransitionDataQueuePolicy

// @f4 0x1416fa2a0  bssystem/IDeferredDeleter.h:553
namespace ns_CleanupQueue_CleanupNow_GlobalTransitionDataQueuePolicy {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    };
};

// The no-op policies of a cleanup queue.
class DoNothingCleanupPolicy {
public:
    template <class T> void Cleanup(T& arItem) {}
};
class DoNothingProcessPolicy {
public:
    template <class T> void Process(T& arItem) {}
};
class DoNothingPostCleanupPolicy {
public:
    void PostCleanup() {}
};

namespace {
// The queue policy of the behavior-graph swap singleton: its items are global transition data.
struct GlobalTransitionDataQueuePolicy {
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
};
}

// A queue of items to clean up later, built from four policies.
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
class CleanupQueue {
public:
    typedef typename QueuePolicy::ItemType ItemType;

    ProcessPolicy ItemProcessPolicy;
    PostCleanupPolicy ItemPostCleanupPolicy;

private:
    void CleanupNow(const ItemType& aItem);
    __declspec(nothrow) __forceinline void ProcessItem(const ItemType& aItem)
    {
        // An empty item that is then assigned, not a copy: the assignment's release of the old (null) pointer is
        // what leaves the game's padding before the pointer is stored.
        ItemType aprocessedItem;
        aprocessedItem = aItem;
        ItemType& rItem = aprocessedItem;
        ItemProcessPolicy.Process(rItem);
    }
};

// src: PC_PDB_2019 0x1416fa2a0
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
void CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanupNow(const ItemType& aItem)
{
    MemoryContextScope Context(0x73);
    ProcessItem(aItem);
}

template class CleanupQueue<GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>;
}   // namespace ns_CleanupQueue_CleanupNow_GlobalTransitionDataQueuePolicy

// @f4 0x1416fa370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_hkbBehaviorGraph {
struct ReferencedObject;
struct EntryReferences
{
    ReferencedObject* first;
    ReferencedObject* second;
    ReferencedObject* third;
};

struct ReferenceEntry
{
    uint64_t key;
    EntryReferences references;
};

union ReferenceStorage
{
    ReferenceEntry inlineEntry;
    ReferenceEntry* allocation;
};

struct ReferenceArray
{
    uint32_t capacityAndFlags;
    ReferenceStorage storage;
    uint32_t count;

    ReferenceEntry* Data(uint32_t usesInlineStorage)
    {
        ReferenceEntry* data = &storage.inlineEntry;
        if (!usesInlineStorage)
            data = storage.allocation;
        return data;
    }
};

void SymbolMapCollection_dtor(EntryReferences* references);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ReferenceArray* array);

void BSTArray_Clear_hkbBehaviorGraph(ReferenceArray* array, bool abFreeMemory)
{
    const uint32_t usesInlineStorage = array->capacityAndFlags >> 31;
    if (array->Data(usesInlineStorage))
    {
        const uint32_t count = array->count;
        ReferenceEntry* entry = array->Data(usesInlineStorage);
        if (count)
        {
            size_t remaining = count;
            do
            {
                SymbolMapCollection_dtor(&entry->references);
                ++entry;
            }
            while (--remaining);
        }
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_hkbBehaviorGraph

// @f4 0x1416fa400  bscore/BSTArray.inl:1188
// BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear: empties a heap array: when it has a buffer, destroys its elements (BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear(bool release);
    void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear(bool release)
{
    if (allocator.data)
    {
        BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}

// @f4 0x1416fa440  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Clear {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1416fa590  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1416fa6e0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_hkRefPtr {

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	void Clear(bool abFreeMemory);

	__forceinline void PopPage(bool abFreeMemory)
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		if (abFreeMemory) {
			this->Deallocate(head);
		} else {
			head->next = freePages;
			freePages = head;
		}
		head = n;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416fa6e0
template <>
void GlobalTransitionArena::Clear(bool abFreeMemory)
{
	for (; size; --size) {
		pBegin->~hkRefPtr();
		++pBegin;
		if (pBegin >= head->items + 256)
			PopPage(abFreeMemory);
	}
	while (head)
		PopPage(abFreeMemory);
	nextLink = &head;
	tail = 0;
	pEnd = 0;
	pBegin = 0;
	if (abFreeMemory) {
		while (freePages) {
			Page* n = freePages->next;
			this->Deallocate(freePages);
			freePages = n;
		}
	}
}
}   // namespace ns_BSTObjectArena_Clear_hkRefPtr

// @f4 0x1416fa870  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_hkRefPtr {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_hkRefPtr(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_hkRefPtr

// @f4 0x1416fa8b0  bsanimation/BSBehaviorGraphSwapSingleton.cpp:153
namespace ns_BehaviorGraphSwapData_Clear {
// src: PC_PDB_2019 0x1416fa8b0
// void (anonymous)::BehaviorGraphSwapData::Clear() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp): removes the swapped
// sub-graph from the sub-behaviour graph singleton, forgets it, clears the symbol maps and the active flag.

class hkbBehaviorGraph;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The swap singleton's symbol map set (anonymous namespace in the original; its destructor is SymbolMapCollection_dtor).
struct SymbolMapCollection
{
    ~SymbolMapCollection() { SymbolMapCollection_dtor(); }
    void SymbolMapCollection_dtor();

    char data[0x18];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    uint64_t uiHandle;
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingleton)
class BSSubBehaviorGraphSingleton
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandle);
};

extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;   // BSSubBehaviorGraphSingleton::pinstanceS

// The swap data (anonymous namespace in the original; reduced).
struct BehaviorGraphSwapData
{
    void BehaviorGraphSwapData_Clear();   // Clear

    SubgraphHandle hSubGraph;                                                                            // 00
    void* pGraph;                                                                                         // 08
    BSTArray<BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
    bool bLoaded;                                                                                         // 40
    bool bActive;                                                                                         // 41
};

void BehaviorGraphSwapData::BehaviorGraphSwapData_Clear()
{
    BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton->RemoveSubGraph(hSubGraph);
    hSubGraph.uiHandle = 0;
    pGraph = 0;
    SymbolMapsA.Clear(true);
    bActive = false;
}
}   // namespace ns_BehaviorGraphSwapData_Clear

// @f4 0x1416fa970  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ClearFront {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for uint (4 bytes, read from the page size).  src: reasoned
struct UintItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<UintItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool abFreeMemory)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<UintItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1416faa00  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_32 {
// BSTObjectArena_ClearFront_BShkbAnimationGraph_32: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BShkbAnimationGraph_32(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BShkbAnimationGraph_32(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_32

// @f4 0x1416faa90  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_hkRefPtr {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};

void* BSTObjectArena_RemoveHeadPage_hkRefPtr(Object*, int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_hkRefPtr(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value2 = apArg1->m28;
    if (apArg1->m28->m0 != 0)
    {
        void* value = apArg1->m28;
        HkRemoveReference(apArg1->m28->m0);
        value2 = (Object2*)value;
    }
    value2->m0 = 0;
    Object3* value3 = apArg1->m0;
    (*(__int64*)&apArg1->m28) += 8;
    if (apArg1->m28 >= (void*)&value3->m800)
    {
        BSTObjectArena_RemoveHeadPage_hkRefPtr(apArg1, abFreeMemory);
    }
    --apArg1->m30;
}
}   // namespace ns_BSTObjectArena_ClearFront_hkRefPtr

// @f4 0x1416fab90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_hkbBehaviorGraph {
struct SlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SlotArrayHeader
{
    uint32_t flags;
    uint32_t unk04;
    SlotEntry* heapEntries;
};

static inline SlotEntry* GetSlotEntries(SlotArrayHeader* header)
{
    if (header->flags & 0x80000000u)
        return reinterpret_cast<SlotEntry*>(reinterpret_cast<uint8_t*>(header) + 8);
    return header->heapEntries;
}

void SymbolMapCollection_dtor(uint64_t* value);

void BSTArray_DestructItems_hkbBehaviorGraph(SlotArrayHeader* header, uint32_t aiStartIndex, uint32_t aiCount)
{
    SlotEntry* entry = &GetSlotEntries(header)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        SymbolMapCollection_dtor(&entry->unk08);
        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_hkbBehaviorGraph

// @f4 0x1416fabe0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems {
struct SubgraphHandle {
    uint64_t handleLow;
    uint64_t handleHigh;
};

struct BSSubBehaviorGraphSingleton {
    void RemoveSubGraph(const SubgraphHandle& aHandle);
};

struct SymbolMapEntry {
    uint64_t key;
    uint8_t symbolMap[0x18];
};

struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    SymbolMapEntry* data;
    uint8_t inlineStorage[0x18];
};

extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
void SymbolMapCollection_dtor(void* apSymbolMap);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace {
struct BehaviorGraphSwapData {
    SubgraphHandle handle;                      // 0x00
    BSTSmallArrayHeapAllocatorCore allocator;   // 0x10
    BSTArrayBase arrayBase;                     // 0x38
    uint32_t pad3C;                             // 0x3C
    uint8_t swapState;                          // 0x40
    uint8_t swapFlag;                           // 0x41
    uint8_t pad42[6];                           // 0x42

    void Destroy()
    {
        if (swapState > 0 || swapFlag != 0) {
            BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton->RemoveSubGraph(handle);
        }
        SymbolMapEntry* block = (allocator.capacityAndFlags >> 31)
            ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
            : allocator.data;
        if (block) {
            uint32_t count = arrayBase.size;
            SymbolMapEntry* entry = (allocator.capacityAndFlags >> 31)
                ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
                : allocator.data;
            for (uint32_t i = 0; i < count; ++i) {
                SymbolMapCollection_dtor(entry[i].symbolMap);
            }
            allocator.Deallocate();
            arrayBase.size = 0;
        }
        BSTArrayBase_dtor(&arrayBase);
    }
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1416fabe0
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BehaviorGraphSwapData* item = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        item->Destroy();
        ++item;
    }
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1416fadf0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416fae50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSBehaviorGraphSwapSingleton {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSBehaviorGraphSwapSingleton(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSBehaviorGraphSwapSingleton

// @f4 0x1416faf30  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_GlobalTransitionDataQueuePolicy {
extern char str_DeferredDeleter_hkbBehaviorGraph_GlobalT;

class BGSProcedureRangeExecState
{
public:
    const void* CleanupQueue_GetName_GlobalTransitionDataQueuePolicy() const;
};

const void* BGSProcedureRangeExecState::CleanupQueue_GetName_GlobalTransitionDataQueuePolicy() const
{
    return &str_DeferredDeleter_hkbBehaviorGraph_GlobalT;
}
}   // namespace ns_CleanupQueue_GetName_GlobalTransitionDataQueuePolicy

// @f4 0x1416faf40  bscore/bstlocklessqueue.h:211
uint32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements_hkRefPtr(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x500);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x400);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}

// @f4 0x1416faf60  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_hkRefPtr {
uint32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_hkRefPtr(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x700);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x600);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_hkRefPtr

// @f4 0x1416faf80  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_hkbStateMachine {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_hkbStateMachine(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_hkbStateMachine

// @f4 0x1416fafa0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_hkbAnimationBindingWithTriggers {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_hkbAnimationBindingWithTriggers(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_hkbAnimationBindingWithTriggers

// @f4 0x1416fafc0  bssystem/BSTSmartPointer.h:74
__int64 GetPtr_hkbAnimationBindingWithTriggers(const __int64* value)
{
    return *value;
}

// @f4 0x1416fafd0  bscore/bsthashmap.h:394
namespace ns_BSTHashMapBase_GetValue_BSTSmartPointer {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* target, uint8_t* field);

void BSTHashMapBase_GetValue_BSTSmartPointer(void* object, Node* const& aWhere, void* aValue)
{
    if (aWhere == nullptr)
        return;
    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(aValue, &aWhere->unknown008);
}
}   // namespace ns_BSTHashMapBase_GetValue_BSTSmartPointer

// @f4 0x1416faff0  bscore/BSTScatterTable.h:1369
namespace ns_BSTScatterTableBase_GetValueImpl_BSTSmartPointer {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* target, uint8_t* field);

void BSTScatterTableBase_GetValueImpl_BSTSmartPointer(void* object, Node* const& aWhere, void* aValue)
{
    if (aWhere == nullptr)
        return;
    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(aValue, &aWhere->unknown008);
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_BSTSmartPointer

// @f4 0x1416fb010  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_GlobalTransitionDataQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_GlobalTransitionDataQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_GlobalTransitionDataQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_GlobalTransitionDataQueuePolicy

// @f4 0x1416fb050  bssystem/IDeferredDeleter.h:410
// Always false (a trivial override).
bool DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_HasItems()
{
    return false;
}

// @f4 0x1416fb060  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_HasItems_hkRefPtr {
// 128-slot ring buffer shared between threads; the indices are volatile shared state.
struct Queue
{
    bool QueueWithOverflow_HasItems() const;

    int Count() const
    {
        int w = writeIndex & 0x7f;
        int r = readIndex & 0x7f;
        return w >= r ? w - r : w - r + 0x80;
    }

    char pad000[0x600];
    volatile uint32_t readIndex;     // 0x600
    char pad604[0x700 - 0x604];
    volatile uint32_t writeIndex;    // 0x700
    char pad704[0xe38 - 0x704];
    uint32_t extra;                  // 0xe38
};

bool Queue::QueueWithOverflow_HasItems() const
{
    bool has = Count() > 0;
    if (!has)
        has = extra != 0;
    return has;
}
}   // namespace ns_QueueWithOverflow_HasItems_hkRefPtr

// @f4 0x1416fb0a0  bscore/BSTScatterTable.h:215
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_hkbAnimationBindingWithTriggers(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}

// @f4 0x1416fb0c0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_hkbAnimationBindingWithTriggers(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1416fb0d0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_GlobalTransitionDataQueuePolicy {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_GlobalTransitionDataQueuePolicy[];
extern void* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;
void* CleanupQueue_ctor_GlobalTransitionDataQueuePolicy(void*);

void BSTSingletonSDM_InitSDM_GlobalTransitionDataQueuePolicy()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy == 0)
    {
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = CleanupQueue_ctor_GlobalTransitionDataQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_GlobalTransitionDataQueuePolicy);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_GlobalTransitionDataQueuePolicy

// @f4 0x1416fb140  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_GlobalTransitionDataQueuePolicy {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_GlobalTransitionDataQueuePolicy[];
extern void* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;
void* CleanupQueue_ctor_GlobalTransitionDataQueuePolicy(void*);

void BSTSingletonSDMBase_InitSDM_GlobalTransitionDataQueuePolicy()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy == 0)
    {
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = CleanupQueue_ctor_GlobalTransitionDataQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_GlobalTransitionDataQueuePolicy);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_GlobalTransitionDataQueuePolicy

// @f4 0x1416fb1b0  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_GlobalTransitionDataQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_GlobalTransitionDataQueuePolicy() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_GlobalTransitionDataQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_GlobalTransitionDataQueuePolicy

// @f4 0x1416fb1e0  bssystem/IDeferredDeleter.h:414
namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ItemCount {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ItemCount()
{
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ItemCount

// @f4 0x1416fb1f0  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_ItemCount_hkRefPtr {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_hkRefPtr() const;
};

int Owner::QueueWithOverflow_ItemCount_hkRefPtr() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_hkRefPtr

// @f4 0x1416fb220  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_GlobalTransitionDataQueuePolicy {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_GlobalTransitionDataQueuePolicy() {
    if (BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_GlobalTransitionDataQueuePolicy

// @f4 0x1416fb250  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapSingleton {

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSBehaviorGraphSwapSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton) {
        BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->~BSBehaviorGraphSwapSingleton();
        BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb280  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_GlobalTransitionDataQueuePolicy {
struct GlobalService {
    virtual void Destroy(unsigned flags);
};

extern "C" GlobalService* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;

void BSTSingletonSDMBase_KillSDM_GlobalTransitionDataQueuePolicy()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_GlobalTransitionDataQueuePolicy

// @f4 0x1416fb2b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapSingleton {

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>
struct BSBehaviorGraphSwapSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton) {
        BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->~BSBehaviorGraphSwapSingleton();
        BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb300  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_BehaviorGraphSwapDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1416fb330  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_hkRefPtr {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_hkRefPtr

// @f4 0x1416fb3e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSSubGraphActivationUpdate_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSSubGraphActivationUpdate_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_Notify

// @f4 0x1416fb740  bssystem/IDeferredDeleter.h:294
namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop {
class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    public:
        int m_pad[4];
    };
};
typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> TransitionPtr;

extern void *BSTLocklessQueue_PtrMultiProdCons_Next_hkRefPtr(void *self) throw();
extern void QueueInternals_ClearItem_Run_hkRefPtr(TransitionPtr &arItem) throw();
extern void BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr(void *self, void *apElement) throw();
extern void BSTObjectArena_ClearFront_hkRefPtr(void *self, bool abFreeMemory) throw();

struct ItemQueueData {
    char m_pad[0x200];
    char m_items[0x600];
    char m_free[0x600];

    __forceinline bool Pop(TransitionPtr &arItem) throw() {
        TransitionPtr *p = static_cast<TransitionPtr *>(BSTLocklessQueue_PtrMultiProdCons_Next_hkRefPtr(m_items));
        if (p) {
            arItem = *p;
            QueueInternals_ClearItem_Run_hkRefPtr(*p);
            BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr(m_free, p);
            return true;
        }
        return false;
    }
};
struct ItemArena {
    char m_head[0x28];
    TransitionPtr *m_pBegin;
    unsigned m_size;
    unsigned m_pad;
};

struct QueueWithOverflow {
    ItemQueueData ItemQueue;
    BSSpinLock OverflowLock;
    ItemArena OverflowA;
    bool Pop(TransitionPtr &arItem) throw();
};

// src: PC_PDB_2019 0x1416fb740
bool QueueWithOverflow::Pop(TransitionPtr &arItem) {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.m_size) {
            arItem = *OverflowA.m_pBegin;
            BSTObjectArena_ClearFront_hkRefPtr(&OverflowA, true);
            popped = true;
        }
    }
    return popped;
}
}   // namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop

// @f4 0x1416fb910  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_GlobalTransitionDataQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;
void CleanupQueue_GlobalTransitionData_TouchMemoryContext() { etMemContextS = etMemContextS; }
}   // namespace ns_CleanupQueue_PostCleanup_GlobalTransitionDataQueuePolicy

// @f4 0x1416fb930  bssystem/IDeferredDeleter.h:622
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem_GlobalTransitionDataQueuePolicy()
{
    return false;
}

// @f4 0x1416fb940  bssystem/IDeferredDeleter.h:398
namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ProcessNow {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes the new reference, drops the old one.
    __forceinline LocalHkRefPtr& operator=(const LocalHkRefPtr& other)
    {
        if (other.object)
            other.object->addReference();
        if (object)
            object->removeReference();
        object = other.object;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (copy callback: assigns source to destination and reports success; the context is unused)
int AssignHavokReference(void* context, const LocalHkRefPtr& aItem, LocalHkRefPtr& arProcessedItem)
{
    arProcessedItem = aItem;
    return Success;
}
}   // namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ProcessNow

// @f4 0x1416fbd00  bssystem/IDeferredDeleter.h:603
// src: reasoned - constant getter
int CleanupQueue_QueueSize_GlobalTransitionDataQueuePolicy()
{
    return 0x40;
}

// @f4 0x1416fbd10  bssystem/IDeferredDeleter.h:418
namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize {
// DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize: returns zero.
int DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize()
{
	return 0;
}
}   // namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize

// @f4 0x1416fbd20  bssystem/BSTSmartPointer.h:509

// src: reasoned name (drops one reference of a Havok object, if any)
void RemoveHavokReference(hkReferencedObject* object)
{
    if (object)
        object->removeReference();
}

// @f4 0x1416fbd60  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast {
struct Object;

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    int unknown010;
};

void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(Object*, uint32_t, uint32_t);
void BSTArrayBase_MoveItems(int*, void*, uint32_t, uint32_t, uint32_t, uint32_t);  // BSTArrayBase::MoveItems (src: f4decomp symbol map)

void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast(Object* object, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t index;
    uint32_t flags;

    index = object->unknown010 - aiIndex - aiHowMany;
    flags = aiHowMany;
    if (index < aiHowMany)
    {
        flags = index;
    }
    BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(object, aiIndex, aiHowMany);
    BSTArrayBase_MoveItems(&object->unknown010, object->unknown000, aiIndex, object->unknown010 - flags, flags, 0x48);
    object->unknown010 = object->unknown010 - aiHowMany;
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1416fbde0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object* object, bool abFreeMemory)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x1416fbe60  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_32 {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_32(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_32

// @f4 0x1416fbee0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_hkRefPtr {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_hkRefPtr

// @f4 0x1416fbf60  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve {
// One 32-entry block of a ChunkedQueue.
struct ChunkedQueueBlock {
    uint32_t items[32];
    ChunkedQueueBlock* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue {
    ChunkedQueueAllocator allocator;
    ChunkedQueueBlock** tailLink;
    ChunkedQueueBlock* writeBlock;
    ChunkedQueueBlock* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1416fbff0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1416fc080  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_hkRefPtr {
struct Pool;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x800];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x8];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x800)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x808);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_hkRefPtr

// @f4 0x1416fc110  bssystem/IDeferredDeleter.h:248
namespace ns_QueueInternals_ClearItem_Run_hkRefPtr {
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void QueueInternals_ClearItem_Run_hkRefPtr(SharedObject** arItem)
{
    SharedObject* previous = *arItem;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *arItem = nullptr;
}
}   // namespace ns_QueueInternals_ClearItem_Run_hkRefPtr

// @f4 0x1416fc1e0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_short_append {
// _append: appends a run of 16-bit elements to a Havok array (the SDK's hkArrayBase::_append): the array grows
// first when the new size passes its capacity (to the larger of the new size and twice the capacity, through
// hkArrayUtil::_reserve, hkArrayUtil_reserve), then the elements are copied in and the size grows. Written after the Havok
// 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl, hkBaseTypes.h), whose HK_FORCE_INLINE is __forceinline
// on this compiler; private stand-ins of those classes until include/ has them. The element type is 16-bit plain
// data; which one cannot be told from this code.

typedef unsigned short hkUint16;   // src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h


// The SDK's type traits, as far as this plain-data element needs them.
namespace hkTrait
{
    struct TypeIsPod {};

    template <typename T>
    struct IsPodType
    {
        typedef TypeIsPod type;
    };
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl
struct hkArrayUtil
{
    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TypeIsPod)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy[i];
        }
    }

    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);   // hkArrayUtil::_reserve
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = int(0x3FFFFFFF),
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    __forceinline int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::hkArrayUtil_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }

    // The SDK's _append.
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
{
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
    {
        _reserve(alloc, newsize);
    }
    hkArrayUtil::constructWithArray(m_data + m_size, numtoinsert, a, typename hkTrait::IsPodType<T>::type());
    m_size = newsize;
}

template void hkArrayBase<hkUint16>::_append(hkMemoryAllocator& alloc, const hkUint16* a, int numtoinsert);
}   // namespace ns_hkArrayBase_short_append

// @f4 0x1416fc280  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_clearAndDeallocate {

// src: RTTI (class key)
class hkbBehaviorGraph {
public:
    // class key unknown (no RTTI)
    struct StateMachineInfo {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbBehaviorGraph::StateMachineInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_clearAndDeallocate

// @f4 0x1416fc350  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_short_reserve {
// Moves the elements of the container into a new block.  src: reasoned name
extern "C" void hkArrayUtil_reserve(void* container, void* source, void* table, int32_t count,
                              int32_t elementSize);

// The table whose capacity word is at 0x0c.  src: reasoned name
struct Table {
    uint8_t pad000[0x0c];
    uint32_t capacityFlags;  // 0x0c
};

// The container being grown: its element count is the first word.  src: reasoned name
struct Container {
    uint32_t count;  // 0x00
};

// Appends one element, doubling the table capacity when it is too small.  src: reasoned name
Container* hkArrayBase_short_reserve(Table* table, Container* container, void* alloc, int32_t n)
{
    int32_t capacity = (int32_t)(table->capacityFlags & 0x3fffffff);
    if (capacity < n) {
        int32_t grown = capacity + capacity;
        if (n < grown)
            n = grown;

        hkArrayUtil_reserve(container, alloc, table, n, 2);
        return container;
    }

    container->count = 0;
    return container;
}
}   // namespace ns_hkArrayBase_short_reserve

// @f4 0x1416fc3a0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_int_reserveExactly {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkArrayBase_int_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t alloc, uint64_t n)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(n)))) {
        hkArrayUtil_reserve(arg2, alloc, arg1, n, 4);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArrayBase_int_reserveExactly

// @f4 0x1416fc440  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1416fc4e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_StateMachineInfo {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element
{
    char data[0x30];
};


void hkArray_clearAndDeallocate_hkbBehaviorGraph(hkArray<Element>* array)
{
    array->clearAndDeallocate();
}
}   // namespace ns_hkArray_clearAndDeallocate_StateMachineInfo

// @f4 0x1416fc620  Havok/behavior/behavior/linker/hkbSymbolIdMap.inl:10
int hkbSymbolIdMap_getExternal(int64_t self,int internal)
{
  if (internal < 0) {
    return internal;
  }
  return *(int *)(*(int64_t *)&((fields::hkbSymbolIdMap *)self)->m_internalToExternalMap_m_data + (int64_t)internal * 4);
}

// @f4 0x1416fc640  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:160

class hkbBehaviorGraph
{
public:
    uint8_t unknown000[0xf0];
    hkbSymbolIdMap* m_eventIdMap;
public:
    uint32_t getExternalEventId(int value);
};

uint32_t hkbBehaviorGraph::getExternalEventId(int value)
{
    hkbSymbolIdMap* target = m_eventIdMap;
    if (target == NULL)
        return value;
    return target->getExternal(value);
}

// @f4 0x1416fc660  Havok/behavior/behavior/linker/hkbSymbolIdMap.inl:20
namespace ns_hkbSymbolIdMap_getInternal {
int64_t hkMapBase_getWithDefault_uint64(void* self, int64_t index, int64_t count);

int hkbSymbolIdMap_getInternal(void* self, int external, int64_t count)
{
    if (external < 0)
        return external;

    return (int)hkMapBase_getWithDefault_uint64((char*)self + 0x20, external, -1);
}
}   // namespace ns_hkbSymbolIdMap_getInternal

// @f4 0x1416fc680  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:148
namespace ns_hkbBehaviorGraph_getInternalEventId {
struct hkbSymbolIdMap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getExternal();
    virtual uint32_t getInternal();
};

struct hkbBehaviorGraph
{
    uint8_t unknown000[0xf0];
    hkbSymbolIdMap* m_eventIdMap;
    uint32_t getInternalEventId(int value);
};

uint32_t hkbBehaviorGraph::getInternalEventId(int externalEventId)
{
    hkbSymbolIdMap* node = m_eventIdMap;
    if (node == NULL)
        return externalEventId;
    return node->getInternal();
}
}   // namespace ns_hkbBehaviorGraph_getInternalEventId

// @f4 0x1416fc6a0  Havok/common/base/container/pointermap/hkpointermap.h:245
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getIterator {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_int_short_hkContainerHeapAllocator_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getIterator

// @f4 0x1416fc6d0  Havok/common/base/container/pointermap/hkpointermap.h:251
uint32_t hkPointerMap_int_short_hkContainerHeapAllocator_getKey(uint64_t self, uint64_t i)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(i)))) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(i))))) * 8));
    return value2;
}

// @f4 0x1416fc6e0  Havok/common/base/container/pointermap/hkpointermap.h:269
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getNext {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_int_short_hkContainerHeapAllocator_getNext(Container* object, int32_t i)
{
    int64_t count = object->count;
    int32_t nextIndex = i + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getNext

// @f4 0x1416fc720  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:235
namespace ns_hkbStateMachine_getNumStates {
struct hkbStateMachine {
    char m_pad[0xd8];
    int m_states_m_size;
    int getNumStates();
};

int hkbStateMachine::getNumStates() { return m_states_m_size; }
}   // namespace ns_hkbStateMachine_getNumStates

// @f4 0x1416fc730  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:98
namespace ns_hkbBehaviorGraph_getRootGenerator {
class hkbGenerator;
struct hkbBehaviorGraph {
    char m_pad_0x0[0xc0];
    hkbGenerator* m_rootGenerator;
    hkbGenerator* getRootGenerator();
};

hkbGenerator* hkbBehaviorGraph::getRootGenerator() { return m_rootGenerator; }
}   // namespace ns_hkbBehaviorGraph_getRootGenerator

// @f4 0x1416fc740  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkbStateMachine_StateInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_getSize

// @f4 0x1416fc750  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkbStateMachine_ActiveTransitionInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_getSize

// @f4 0x1416fc760  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkbBehaviorGraph_StateMachineInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_getSize

// @f4 0x1416fc770  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:103
namespace ns_hkbStateMachine_StateInfo_getStateId {
struct StateInfo
{
    int unk00;
    int unk04;
    int m_memSizeAndRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int m_cachedBindables_m_size;
    int m_cachedBindables_m_capacityAndFlags;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int m_listeners_m_size;
    int m_listeners_m_capacityAndFlags;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int m_stateId;
    int getStateId() const;
};
int StateInfo::getStateId() const
{
    return m_stateId;
}
}   // namespace ns_hkbStateMachine_StateInfo_getStateId

// @f4 0x1416fc780  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:245
namespace ns_hkbStateMachine_getStateInfoByIndex {
// Forward declarations for Havok Behavior types (not in shared headers yet) // src: PDB 1.10.155

struct hkbStateMachine__StateInfo; // src: PDB 1.10.155

struct hkArrayPtr_StateInfo // src: PDB 1.10.155
{
    hkbStateMachine__StateInfo **m_data;
};

struct hkbStateMachine // src: PDB 1.10.155
{
    char _pad[0xd0];
    const hkbStateMachine__StateInfo **m_states;
    const hkbStateMachine__StateInfo * getStateInfoByIndex(int stateIndex);
};

/* hkbStateMachine::getStateInfoByIndex // src: PDB 1.10.155 */
const hkbStateMachine__StateInfo *hkbStateMachine::getStateInfoByIndex(int stateIndex)
{
    return m_states[stateIndex];
}
}   // namespace ns_hkbStateMachine_getStateInfoByIndex

// @f4 0x1416fc790  Havok/common/base/container/pointermap/hkpointermap.h:257
// Reads the 16-bit value at offset 8 of entry `index` in the table the object points to.
uint16_t hkPointerMap_int_short_hkContainerHeapAllocator_getValue(uint8_t** owner, int index) {
    return *(uint16_t*)(*owner + (int64_t)index * 16 + 8);
}

// @f4 0x1416fc7a0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:138
namespace ns_hkbBehaviorGraph_getVariableIdMap {
class hkbSymbolIdMap;
struct hkbBehaviorGraph {
    char m_pad_0x0[0x100];
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* getVariableIdMap();
};

hkbSymbolIdMap* hkbBehaviorGraph::getVariableIdMap() { return m_variableIdMap; }
}   // namespace ns_hkbBehaviorGraph_getVariableIdMap

// @f4 0x1416fc7b0  Havok/common/base/container/pointermap/hkpointermap.h:185
// hkPointerMap_getWithDefault_hkArray: 8 bytes.
// src: disasm analysis - sign-extend and tail call (member function, second param)
struct SomeClass {
    void hkMapBase_getWithDefault_uint64(int64_t);
    void hkPointerMap_getWithDefault_hkArray(int32_t val);
};

void SomeClass::hkPointerMap_getWithDefault_hkArray(int32_t val)
{
    this->hkMapBase_getWithDefault_uint64(static_cast<int64_t>(val));
}

// @f4 0x1416fc7c0  Havok/common/base/container/pointermap/hkpointermap.h:185
namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault {
__int64 hkMapBase_getWithDefault_uint64(void* table, unsigned __int64 key, __int64 defaultValue);

// hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault: widens the default value to 64 bits and forwards to the lookup.
__int64 hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault(void* table, unsigned __int64 key, int def)
{
    return hkMapBase_getWithDefault_uint64(table, key, def);
}
}   // namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault

// @f4 0x1416fc7d0  Havok/common/base/container/pointermap/hkpointermap.h:150
namespace ns_hkPointerMap_insert_ushort {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(unsigned __int64, void*, unsigned int, unsigned __int64);

void hkPointerMap_insert_ushort(unsigned __int64 auiArg0, unsigned short key, unsigned __int64 val)
{
	hkMapBase_insert_uint64(auiArg0, hkContainerHeapAllocator_s_alloc, (unsigned short)key, val);
}
}   // namespace ns_hkPointerMap_insert_ushort

// @f4 0x1416fc7f0  Havok/common/base/container/pointermap/hkpointermap.h:150
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_insert {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_int_short_hkContainerHeapAllocator_insert(unsigned __int64 auiArg0, unsigned int key, unsigned short val)
{
	hkMapBase_insert_uint64(auiArg0, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)key), (short)((unsigned short)val));
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_insert

// @f4 0x1416fc810  Havok/common/base/container/pointermap/hkpointermap.h:150
namespace ns_hkPointerMap_insert_int {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_insert_int(unsigned __int64 auiArg0, unsigned int key, unsigned __int64 val)
{
	hkMapBase_insert_uint64(auiArg0, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)key), val);
}
}   // namespace ns_hkPointerMap_insert_int

// @f4 0x1416fc830  Havok/common/base/container/pointermap/hkpointermap.h:150
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_insert(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	hkMapBase_insert_uint64(auiArg0, hkContainerHeapAllocator_s_alloc, auiArg1, (int)((unsigned int)auiArg2));
}

// @f4 0x1416fc850  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:266
namespace ns_hkbStateMachine_isInTransition {
struct hkbStateMachine
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 m_variableBindingSet;
    unsigned __int64 m_cachedBindables_m_data;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 m_userData;
    unsigned __int64 m_name;
    unsigned __int64 unk40;
    unsigned __int64 m_nodeInfo;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 m_syncInfo;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 m_eventToSendWhenStateOrTransitionChanges_m_payload;
    unsigned __int64 m_eventToSendWhenStateOrTransitionChanges_m_sender;
    unsigned __int64 m_startStateIdSelector;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 m_states_m_data;
    unsigned __int64 unkd8;
    unsigned __int64 m_wildcardTransitions;
    unsigned __int64 m_stateIdToIndexMap;
    unsigned __int64 m_activeTransitions_m_data;
    int m_activeTransitions_m_size;
    unsigned int isInTransition() const;
};
unsigned int hkbStateMachine::isInTransition() const
{
    return m_activeTransitions_m_size > 0;
}
}   // namespace ns_hkbStateMachine_isInTransition

// @f4 0x1416fc860  Havok/common/base/container/pointermap/hkpointermap.h:275
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_isValid {
uint64_t hkPointerMap_int_short_hkContainerHeapAllocator_isValid(uint64_t arg1, uint64_t arg2, uint64_t i)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(i)) <= static_cast<int32_t>(value1));
    return arg2;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_isValid

// @f4 0x1416fc870  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_StateMachineInfo {
struct StateMachineInfo
{
    uint64_t m_stateMachineTemplate;
    uint64_t m_behaviorTemplate;
    uint64_t m_eventlessGlobalTransitions;
    uint64_t m_eventToGlobalTransitionMap;
    uint64_t m_childStateMachineInfoIndices;
    uint64_t unk28;
};

struct SixQwordEntryArray
{
    StateMachineInfo* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_pushBack_StateMachineInfo(SixQwordEntryArray* array, const StateMachineInfo* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x30);

    StateMachineInfo* slot = array->data + array->size;
    if (slot != 0)
        *slot = *e;

    array->size++;
}
}   // namespace ns_hkArray_pushBack_StateMachineInfo

// @f4 0x1416fc8f0  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_int_hkContainerHeapAllocator_reserveExactly {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;


// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<int, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if (getCapacity() < size) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, size, sizeof(int));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_reserveExactly

// @f4 0x1416fc940  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class GlobalTransitionData
{
public:
    virtual ~GlobalTransitionData();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(GlobalTransitionData** slot, GlobalTransitionData* e)
{
    GlobalTransitionData* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_setAndDontIncrementRefCount

// @f4 0x1416fc9b0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class SubGraphCharacterPropertySymbolMap
{
public:
    virtual ~SubGraphCharacterPropertySymbolMap();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_SubGraphCharacterPropertySymbolMap_setAndDontIncrementRefCount(SubGraphCharacterPropertySymbolMap** slot, SubGraphCharacterPropertySymbolMap* e)
{
    SubGraphCharacterPropertySymbolMap* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_setAndDontIncrementRefCount

// @f4 0x1416fca20  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_SubGraphEventSymbolMap_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class SubGraphEventSymbolMap
{
public:
    virtual ~SubGraphEventSymbolMap();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_SubGraphEventSymbolMap_setAndDontIncrementRefCount(SubGraphEventSymbolMap** slot, SubGraphEventSymbolMap* e)
{
    SubGraphEventSymbolMap* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_SubGraphEventSymbolMap_setAndDontIncrementRefCount

// @f4 0x1416fca90  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount {
struct SubGraphVariableSymbolMap
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct ReferencePointer
{
    SubGraphVariableSymbolMap* object;

    void hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount(SubGraphVariableSymbolMap* replacement);
};

void ReferencePointer::hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount(SubGraphVariableSymbolMap* e)
{
    SubGraphVariableSymbolMap* previous = object;
    if (previous && previous != e)
        previous->Release();
    object = e;
}
}   // namespace ns_hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount

// @f4 0x142ae0fc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSBehaviorGraphSwapSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSBehaviorGraphSwapSingleton, 0);
}
