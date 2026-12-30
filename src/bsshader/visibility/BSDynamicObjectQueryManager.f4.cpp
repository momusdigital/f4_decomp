// Functions of bsshader/visibility/BSDynamicObjectQueryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiAVObject.h"

// @f4 0x14286e580  bsshader/visibility/BSDynamicObjectQueryManager.cpp:334
namespace ns_BSDynamicObjectQueryManager_InitSDM {
extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) void* BSDynamicObjectQueryManager_pJobDataTLS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* operator new(size_t size, MemoryManager& manager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

// Sets this thread's allocation context for its lifetime and puts the previous one back afterwards.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray on the heap allocator whose items are itemSize bytes.
template <uint32_t itemSize>
struct Unknown_Array {
    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, itemSize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The two arrays every list keeps, of 16-byte and of 12-byte items.
struct Unknown_Lists {
    Unknown_Array<0x10> unk00;
    Unknown_Array<0xc> unk18;
};

// An entry of the three-entry table.
struct Unknown_Entry {
    Unknown_Lists lists;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

class Unknown_Object;

Unknown_Object* BSJobs_JobList_ctor(void* memory, void* unk08, void* unk10, uint32_t unk18, uint32_t unk20, uint32_t unk28, bool unk30, void* unk38, bool unk40) throw();

extern Unknown_Object* BSDynamicObjectQueryManager_pJobList;
extern uint8_t JobListNameC_BSDynamicObjectQueryManager;
extern uint8_t BSDynamicObjectQueryManager_FinishedEvent;
extern uint8_t BSDynamicObjectQueryManager_Data;
extern Unknown_Lists BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer;
extern Unknown_Entry BSDynamicObjectQueryManager_JobDataA_0_DynamicObjectA_pBuffer[3];

// The size of the object created first.
static const size_t kUnknown_ObjectSize = 8;
// The number of items each list reserves up front.
static const uint32_t kUnknown_Reserve = 0x1000;

// Creates the shared object, publishes this thread's table and reserves room in every list.
void BSDynamicObjectQueryManager_InitSDM()
{
    Unknown_ContextScope context(0x1e);
    void* memory = operator new(kUnknown_ObjectSize, MemoryManager_Instance_cbuffer);
    if (memory) {
        BSDynamicObjectQueryManager_pJobList = BSJobs_JobList_ctor(memory, &JobListNameC_BSDynamicObjectQueryManager, nullptr, 3, 3, 1, false, &BSDynamicObjectQueryManager_FinishedEvent, false);
    } else {
        BSDynamicObjectQueryManager_pJobList = nullptr;
    }
    BSDynamicObjectQueryManager_pJobDataTLS = &BSDynamicObjectQueryManager_Data;
    BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer.unk00.Reserve(kUnknown_Reserve);
    BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer.unk18.Reserve(kUnknown_Reserve);
    for (uint32_t i = 0; i < 3; ++i) {
        BSDynamicObjectQueryManager_JobDataA_0_DynamicObjectA_pBuffer[i].lists.unk00.Reserve(kUnknown_Reserve);
        BSDynamicObjectQueryManager_JobDataA_0_DynamicObjectA_pBuffer[i].lists.unk18.Reserve(kUnknown_Reserve);
    }
}
}   // namespace ns_BSDynamicObjectQueryManager_InitSDM

// @f4 0x14286f3e0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:293
namespace ns_BSDynamicObjectQueryManager_ExecuteQueries_Umbra_OcclusionBuffer {
extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

class NiCamera;

namespace Umbra
{
class ShadowCullerExt;
class OcclusionBuffer;
class Vector3;
}

namespace BSPreCulledObjects
{
struct ObjectRecord;
}

namespace BSPrecomputedVisibility
{
// src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
class MultiCellVisibilityData
{
public:
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
};
}

// The visibility data singleton (BSPrecomputedVisibility::MultiCellVisibilityData::pInstance).
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 (BSDynamicObjectQueryManager::DeferredTasks, size only)
class DeferredTasks
{
public:
    char m_data[0x70];
};

// src: PC_PDB_2019 (BSDynamicObjectQueryManager::JobData)
class JobData
{
public:
    DeferredTasks Deferred;                                                          // 00
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> DynamicObjectA; // 70
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> DynamicBoundsA;                   // 88
};

// One queued object query and where its results went in the job's arrays.
struct QueryData
{
    NiAVObject* pObject;        // 00
    bool bVisible;              // 08
    JobData* pJobData;          // 10
    uint32_t uiObjectStart;     // 18
    uint32_t uiObjectCount;     // 1c
    uint32_t uiBoundsStart;     // 20
    uint32_t uiBoundsCount;     // 24
};

template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject);
}

// src: PC_PDB_2019 (BSDynamicObjectQueryManager_QueryDataArrayScrap, the members used here)
struct BSDynamicObjectQueryManager_QueryDataArrayScrapBlock
{
    BSDynamicObjectQueryManager::QueryData* pData;   // 00
    uint32_t uiAllocSize;                            // 08
};

struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSDynamicObjectQueryManager_QueryDataArrayScrapBlock, BSTArrayBase
{
};

extern const NiCamera* BSDynamicObjectQueryManager_pCamera;                                     // camera of the current queries
extern bool BSDynamicObjectQueryManager_UpdateFadeNodes;                                                // passed through to each query
extern bool BSDynamicObjectQueryManager_WantDynamicBounds;                                                // collect the dynamic object bounds too
extern volatile long BSDynamicObjectQueryManager_QueryIndex;                                       // next query to run
extern BSDynamicObjectQueryManager_QueryDataArrayScrap BSDynamicObjectQueryManager_QueriesA_pBuffer;     // queued queries

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f3e0
template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject)
{
    MemoryContextScope memoryContext(30);
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>& rObjectA = arJobData.DynamicObjectA;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>& rBoundsA = arJobData.DynamicBoundsA;
    for (uint32_t uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1); uiIndex < BSDynamicObjectQueryManager_QueriesA_pBuffer.size;
         uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1))
    {
        QueryData& rQuery = BSDynamicObjectQueryManager_QueriesA_pBuffer.pData[uiIndex];
        rQuery.pJobData = &arJobData;
        rQuery.uiObjectStart = rObjectA.GetSize();
        rQuery.uiBoundsStart = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() : 0;
        rQuery.bVisible = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->ExecuteDynamicObjectQuery(rQuery.pObject, BSDynamicObjectQueryManager_pCamera, apUmbraObject, BSDynamicObjectQueryManager_UpdateFadeNodes, false,
                                                                   &rObjectA, BSDynamicObjectQueryManager_WantDynamicBounds == true ? &rBoundsA : 0);
        rQuery.uiObjectCount = rObjectA.GetSize() - rQuery.uiObjectStart;
        rQuery.uiBoundsCount = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() - rQuery.uiBoundsStart : 0;
    }
}

template void ExecuteQueries<Umbra::OcclusionBuffer>(JobData& arJobData, const Umbra::OcclusionBuffer* apUmbraObject);
}
}   // namespace ns_BSDynamicObjectQueryManager_ExecuteQueries_Umbra_OcclusionBuffer

// @f4 0x14286f520  bsshader/visibility/BSDynamicObjectQueryManager.cpp:293
namespace ns_BSDynamicObjectQueryManager_ExecuteQueries_Umbra_ShadowCullerExt {
extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

class NiCamera;

namespace Umbra
{
class ShadowCullerExt;
class OcclusionBuffer;
class Vector3;
}

namespace BSPreCulledObjects
{
struct ObjectRecord;
}

namespace BSPrecomputedVisibility
{
// src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
class MultiCellVisibilityData
{
public:
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
};
}

// The visibility data singleton (BSPrecomputedVisibility::MultiCellVisibilityData::pInstance).
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 (BSDynamicObjectQueryManager::DeferredTasks, size only)
class DeferredTasks
{
public:
    char m_data[0x70];
};

// src: PC_PDB_2019 (BSDynamicObjectQueryManager::JobData)
class JobData
{
public:
    DeferredTasks Deferred;                                                          // 00
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> DynamicObjectA; // 70
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> DynamicBoundsA;                   // 88
};

// One queued object query and where its results went in the job's arrays.
struct QueryData
{
    NiAVObject* pObject;        // 00
    bool bVisible;              // 08
    JobData* pJobData;          // 10
    uint32_t uiObjectStart;     // 18
    uint32_t uiObjectCount;     // 1c
    uint32_t uiBoundsStart;     // 20
    uint32_t uiBoundsCount;     // 24
};

template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject);
}

// src: PC_PDB_2019 (BSDynamicObjectQueryManager_QueryDataArrayScrap, the members used here)
struct BSDynamicObjectQueryManager_QueryDataArrayScrapBlock
{
    BSDynamicObjectQueryManager::QueryData* pData;   // 00
    uint32_t uiAllocSize;                            // 08
};

struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSDynamicObjectQueryManager_QueryDataArrayScrapBlock, BSTArrayBase
{
};

extern const NiCamera* BSDynamicObjectQueryManager_pCamera;                                     // camera of the current queries
extern bool BSDynamicObjectQueryManager_UpdateFadeNodes;                                                // passed through to each query
extern bool BSDynamicObjectQueryManager_WantDynamicBounds;                                                // collect the dynamic object bounds too
extern volatile long BSDynamicObjectQueryManager_QueryIndex;                                       // next query to run
extern BSDynamicObjectQueryManager_QueryDataArrayScrap BSDynamicObjectQueryManager_QueriesA_pBuffer;     // queued queries

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f520
template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject)
{
    MemoryContextScope memoryContext(30);
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>& rObjectA = arJobData.DynamicObjectA;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>& rBoundsA = arJobData.DynamicBoundsA;
    for (uint32_t uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1); uiIndex < BSDynamicObjectQueryManager_QueriesA_pBuffer.size;
         uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1))
    {
        QueryData& rQuery = BSDynamicObjectQueryManager_QueriesA_pBuffer.pData[uiIndex];
        rQuery.pJobData = &arJobData;
        rQuery.uiObjectStart = rObjectA.GetSize();
        rQuery.uiBoundsStart = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() : 0;
        rQuery.bVisible = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->ExecuteDynamicObjectQuery(rQuery.pObject, BSDynamicObjectQueryManager_pCamera, apUmbraObject, BSDynamicObjectQueryManager_UpdateFadeNodes, false,
                                                                   &rObjectA, BSDynamicObjectQueryManager_WantDynamicBounds == true ? &rBoundsA : 0);
        rQuery.uiObjectCount = rObjectA.GetSize() - rQuery.uiObjectStart;
        rQuery.uiBoundsCount = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() - rQuery.uiBoundsStart : 0;
    }
}

template void ExecuteQueries<Umbra::ShadowCullerExt>(JobData& arJobData, const Umbra::ShadowCullerExt* apUmbraObject);
}
}   // namespace ns_BSDynamicObjectQueryManager_ExecuteQueries_Umbra_ShadowCullerExt
