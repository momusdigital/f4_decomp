// Functions of bsshader/visibility/BSDynamicObjectQueryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include <intrin.h>
#include <stddef.h>
#include <utility>
#include "shared/ArrayCount.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "shared/Vector3.h"
#include "types/BSFadeNode.h"
#include "types/BSLight.h"
#include "types/BSShaderPropertyLightData.h"
#include "enums/BSContainer.h"

// @f4 0x14286e550  bsshader/visibility/BSDynamicObjectQueryManager.cpp:215
// mov byte ptr [rip -> BSDynamicObjectQueryManager_Enabled], cl. // src: reasoned name

extern "C" { extern unsigned char BSDynamicObjectQueryManager_Enabled; }

void BSDynamicObjectQueryManager_SetEnabled(char v)
{
    BSDynamicObjectQueryManager_Enabled = v;
}

// @f4 0x14286e560  bsshader/visibility/BSDynamicObjectQueryManager.cpp:224
namespace ns_BSDynamicObjectQueryManager_QEnabled {
extern uint8_t BSDynamicObjectQueryManager_Enabled;

uint32_t BSDynamicObjectQueryManager_QEnabled()
{
    return BSDynamicObjectQueryManager_Enabled;
}
}   // namespace ns_BSDynamicObjectQueryManager_QEnabled

// @f4 0x14286e570  bsshader/visibility/BSDynamicObjectQueryManager.cpp:242
namespace ns_BSDynamicObjectQueryManager_QActive {
extern uint8_t BSDynamicObjectQueryManager_Active;

uint32_t BSDynamicObjectQueryManager_QActive()
{
    return BSDynamicObjectQueryManager_Active;
}
}   // namespace ns_BSDynamicObjectQueryManager_QActive

// @f4 0x14286e780  bsshader/visibility/BSDynamicObjectQueryManager.cpp:361
namespace ns_BSDynamicObjectQueryManager_KillSDM {
extern char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Sets the thread's memory context for a scope; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSJobs {
    class JobList {
    public:
        ~JobList();

        void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }
    };
}

template <class T>
class BSTArray {
public:
    // Frees the block; the items need no destruction.
    void ClearAndFree()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

namespace BSDynamicObjectQueryManager {
    class DeferredTasks {
    public:
        void Kill();

        char pad00[0x70];
    };

    // One query set: its deferred tasks and two work arrays.
    struct QuerySet {
        void Kill()
        {
            kTasks.Kill();
            kArrayA.ClearAndFree();
            kArrayB.ClearAndFree();
        }

        DeferredTasks kTasks;      // 00
        BSTArray<void*> kArrayA;   // 70
        BSTArray<void*> kArrayB;   // 88
    };

    void KillSDM();
}

extern BSJobs::JobList* BSDynamicObjectQueryManager_pJobList;                     // the query job list
extern BSDynamicObjectQueryManager::QuerySet BSDynamicObjectQueryManager_Data;   // the main query set
extern BSDynamicObjectQueryManager::QuerySet BSDynamicObjectQueryManager_JobDataA[3];  // the per-stage query sets

// src: PC_PDB_2019 0x14286e780
void BSDynamicObjectQueryManager::KillSDM()
{
    MemoryContextScope kContext(0x1e);
    delete BSDynamicObjectQueryManager_pJobList;
    BSDynamicObjectQueryManager_pJobList = 0;
    BSDynamicObjectQueryManager_Data.Kill();
    for (unsigned int i = 0; i < 3; ++i)
        BSDynamicObjectQueryManager_JobDataA[i].Kill();
    kContext.Restore();
}
}   // namespace ns_BSDynamicObjectQueryManager_KillSDM

// @f4 0x14286e8c0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:546
namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer {
uint64_t BSDynamicObjectQueryManager_ExecuteQuery_Umbra_OcclusionBuffer(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSDynamicObjectQueryManager_pUmbraOcclusionBuffer;

uint64_t BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer(uint64_t aDynamicObjectsA, uint64_t apCamera, uint64_t apUmbraObject, uint64_t aUpdateFadeNodes, uint64_t apOUTVisibleObjects, uint64_t apOUTDynamicObjectBoundsA)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(aDynamicObjectsA + 0xc);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(aDynamicObjectsA + 0x10);
    if (value1 == value2) {
        return static_cast<uint64_t>(value1);
    }
    BSDynamicObjectQueryManager_pUmbraOcclusionBuffer = apUmbraObject;
    const uint64_t callResult1 = BSDynamicObjectQueryManager_ExecuteQuery_Umbra_OcclusionBuffer(aDynamicObjectsA, apCamera, apUmbraObject, aUpdateFadeNodes, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    BSDynamicObjectQueryManager_pUmbraOcclusionBuffer = 0;
    return callResult1;
}
}   // namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer

// @f4 0x14286e910  bsshader/visibility/BSDynamicObjectQueryManager.cpp:566
namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt {
uint64_t BSDynamicObjectQueryManager_ExecuteQuery_Umbra_ShadowCullerExt(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSDynamicObjectQueryManager_pUmbraShadowCullerExt;

uint64_t BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt(uint64_t aDynamicObjectsA, uint64_t apCamera, uint64_t apUmbraObject, uint64_t aUpdateFadeNodes, uint64_t apOUTVisibleObjects, uint64_t apOUTDynamicObjectBoundsA)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(aDynamicObjectsA + 0xc);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(aDynamicObjectsA + 0x10);
    if (value1 == value2) {
        return static_cast<uint64_t>(value1);
    }
    BSDynamicObjectQueryManager_pUmbraShadowCullerExt = apUmbraObject;
    const uint64_t callResult1 = BSDynamicObjectQueryManager_ExecuteQuery_Umbra_ShadowCullerExt(aDynamicObjectsA, apCamera, apUmbraObject, aUpdateFadeNodes, apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    BSDynamicObjectQueryManager_pUmbraShadowCullerExt = 0;
    return callResult1;
}
}   // namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt

// @f4 0x14286e960  bsshader/visibility/BSDynamicObjectQueryManager.cpp:582
namespace ns_BSDynamicObjectQueryManager_AddFadeNodeToLight {
uint64_t BSTObjectArena_Reserve_AddFadeNodeToLightTask(uint64_t);

extern __declspec(thread) uint64_t BSDynamicObjectQueryManager_pJobDataTLS;

uint64_t BSDynamicObjectQueryManager_AddFadeNodeToLight(uint64_t apLight, uint64_t apFadeNode)
{
    const uint64_t value411 = BSDynamicObjectQueryManager_pJobDataTLS;
    const uint64_t callResult451 = BSTObjectArena_Reserve_AddFadeNodeToLightTask(value411);
    if (!(callResult451 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult451) = apLight;
        *reinterpret_cast<uint64_t*>(callResult451 + 0x8) = apFadeNode;
    }
    return callResult451;
}
}   // namespace ns_BSDynamicObjectQueryManager_AddFadeNodeToLight

// @f4 0x14286e9b0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:591
namespace ns_BSDynamicObjectQueryManager_RemoveFencedLights {
// Inside the thread's memory context 0x1e: asks the thread's current context object (thread-local at +0x1558) for
// a slot in its part at +0x38 (BSTObjectArena_Reserve_RemoveFencedLightsTask) and, if it gets one, records this object there. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct ContextPart
{
    void** BSTObjectArena_Reserve_RemoveFencedLightsTask() throw();
};

struct ThreadContext
{
    char unk00[0x38];
    ContextPart part;   // 38
};

// The thread's current context object (a field of the thread-local block).
extern __declspec(thread) ThreadContext* BSDynamicObjectQueryManager_pJobDataTLS;

struct Owner
{
    void Register();
};

void Owner::Register()
{
    MemoryContextScope scope(0x1e);
    if (void** slot = BSDynamicObjectQueryManager_pJobDataTLS->part.BSTObjectArena_Reserve_RemoveFencedLightsTask())
        *slot = this;
}
}   // namespace ns_BSDynamicObjectQueryManager_RemoveFencedLights

// @f4 0x14286ea80  bsshader/visibility/BSDynamicObjectQueryManager.cpp:273
namespace ns_BSDynamicObjectQueryManager_QueueQueries {
extern BSScrapArrayAllocator BSDynamicObjectQueryManager_QueriesA;
extern int BSDynamicObjectQueryManager_QueryIndex;
extern uint32_t BSDynamicObjectQueryManager_QueriesA_uiAllocSize;
extern BSTArrayBase BSDynamicObjectQueryManager_QueriesA_iSize;

struct Range
{
    char pad00[4];
    uint32_t end;               // 0x04
    uint32_t begin;             // 0x08
};

struct Result
{
    bool found;
};

struct Visitor
{
    Result* result;
};
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
void BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1(Range* range, Visitor* visitor);

struct Owner
{
    void BSDynamicObjectQueryManager_QueueQueries();

    char pad00[8];
    Range range;      // 0x08
};

void Owner::BSDynamicObjectQueryManager_QueueQueries()
{
    Range* r = &range;
    BSDynamicObjectQueryManager_QueryIndex = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&BSDynamicObjectQueryManager_QueriesA);
    BSTArrayBase_SetAllocSize(&BSDynamicObjectQueryManager_QueriesA_iSize, functor, BSDynamicObjectQueryManager_QueriesA_uiAllocSize, r->end - r->begin, 0x28);
    Result result = {};
    Visitor visitor;
    visitor.result = &result;
    BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1(r, &visitor);
}
}   // namespace ns_BSDynamicObjectQueryManager_QueueQueries

// @f4 0x14286eb00  bsshader/visibility/BSDynamicObjectQueryManager.cpp:280
namespace ns_BSDynamicObjectQueryManager_lambda_d6a3a9f1_operator_call {
// The lambda's call operator, written out as the closure the compiler generates (an empty closure), because the lambda's operator() is itself the target.
// src: PDB 1.10.155 (function name; class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
// src: PDB 1.10.155 (enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


namespace BSDynamicObjectQueryManager
{
class JobData;

// src: PDB 1.10.155 (members and the constructor with its parameter)
struct QueryData
{
    QueryData(NiAVObject* ap3dArg)
        : p3d(ap3dArg), AnyVisible(false), pOwner(0), DynamicObjectIndex(0), DynamicObjectCount(0), DynamicBoundsIndex(0),
          DynamicBoundsCount(0)
    {
    }

    NiAVObject* p3d;
    bool AnyVisible;
    const JobData* pOwner;
    unsigned int DynamicObjectIndex;
    unsigned int DynamicObjectCount;
    unsigned int DynamicBoundsIndex;
    unsigned int DynamicBoundsCount;
};
}

// src: PDB 1.10.155 (the array over the shared BSScrapArray.h and BSTArray.h base types: QAllocSize and Add with its
// parameter); the inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(T&& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        ConstructItems<T&&>(index, 1, static_cast<T&&>(aValue));
        return index;
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(static_cast<T&&>(aP0));
            ++item;
        }
    }
};
// src: PDB 1.10.155 (the scrap array)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// the array of queries QueueQueries fills, a global the shared map does not name
extern BSScrapArray<BSDynamicObjectQueryManager::QueryData> BSDynamicObjectQueryManager_QueriesA;

// src: PDB 1.10.155 (the closure of QueueQueries's lambda: no members; the name is ours)
struct QueueQueriesLambda
{
    BSContainer::ForEachResult operator()(NiAVObject* const ap3d) const;
};

BSContainer::ForEachResult QueueQueriesLambda::operator()(NiAVObject* const ap3d) const
{
    BSDynamicObjectQueryManager_QueriesA.Add(BSDynamicObjectQueryManager::QueryData(ap3d));
    return BSContainer::Continue;
}
}   // namespace ns_BSDynamicObjectQueryManager_lambda_d6a3a9f1_operator_call

// @f4 0x14286ebc0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:316
namespace ns_BSDynamicObjectQueryManager_JobFunc {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern __declspec(thread) void* BSDynamicObjectQueryManager_pJobDataTLS;
extern void* BSDynamicObjectQueryManager_pUmbraOcclusionBuffer;
extern void* BSDynamicObjectQueryManager_pUmbraShadowCullerExt;
void BSDynamicObjectQueryManager_ExecuteQueries_Umbra_OcclusionBuffer(void*, void*);
void BSDynamicObjectQueryManager_ExecuteQueries_Umbra_ShadowCullerExt(void*, void*);

void BSDynamicObjectQueryManager_JobFunc(void* apData)
{
    BSDynamicObjectQueryManager_pJobDataTLS = apData;
    if (BSDynamicObjectQueryManager_pUmbraOcclusionBuffer != 0)
    {
        BSDynamicObjectQueryManager_ExecuteQueries_Umbra_OcclusionBuffer(apData, BSDynamicObjectQueryManager_pUmbraOcclusionBuffer);
        return;
    }
    BSDynamicObjectQueryManager_ExecuteQueries_Umbra_ShadowCullerExt(apData, BSDynamicObjectQueryManager_pUmbraShadowCullerExt);
}
}   // namespace ns_BSDynamicObjectQueryManager_JobFunc

// @f4 0x14286ec00  bsshader/visibility/BSDynamicObjectQueryManager.cpp:380
namespace ns_BSDynamicObjectQueryManager_SubmitJobs {
// Queues the job routine once for each of the three work slots on the job list, then starts the list.

struct WorkSlot
{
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
};

struct JobList
{
	void AddJob(void (*a_job)(void*), void* a_data, uint32_t a_flags);
	void Submit(void* a_unk1, void* a_unk2);
};

void BSDynamicObjectQueryManager_JobFunc(void* a_data);

extern JobList* BSDynamicObjectQueryManager_pJobList;
extern WorkSlot BSDynamicObjectQueryManager_JobDataA[3];

void BSDynamicObjectQueryManager_SubmitJobs()
{
	WorkSlot* slot = BSDynamicObjectQueryManager_JobDataA;
	for (int64_t i = 3; i != 0; --i) {
		BSDynamicObjectQueryManager_pJobList->AddJob(BSDynamicObjectQueryManager_JobFunc, slot, 0);
		++slot;
	}
	BSDynamicObjectQueryManager_pJobList->Submit(0, 0);
}
}   // namespace ns_BSDynamicObjectQueryManager_SubmitJobs

// @f4 0x14286ec70  bsshader/visibility/BSDynamicObjectQueryManager.cpp:393
extern "C" void* BSGraphics_gRenderer;
extern "C" void* BSDynamicObjectQueryManager_FinishedEvent;
extern "C" void* BSDynamicObjectQueryManager_pJobList;
extern "C" bool BSGraphics_Renderer_TryUnlockForDebugGeometry(void* self);
extern "C" void BSGraphics_Renderer_LockForDebugGeometry(void* self);
extern "C" void BSJobs_JobList_Wait(void* self);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

extern "C" void BSDynamicObjectQueryManager_WaitForJobs()
{
    bool locked = BSGraphics_Renderer_TryUnlockForDebugGeometry(&BSGraphics_gRenderer);
    WaitForSingleObjectEx(BSDynamicObjectQueryManager_FinishedEvent, 0xFFFFFFFFU, 0);
    BSJobs_JobList_Wait(BSDynamicObjectQueryManager_pJobList);
    if (locked) {
        BSGraphics_Renderer_LockForDebugGeometry(&BSGraphics_gRenderer);
    }
}

// @f4 0x14286ecd0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:409
namespace ns_BSDynamicObjectQueryManager_ProcessDeferredAddFadeNodeToLightTasks {


struct DeferredTask
{
    BSLight* light;
    BSFadeNode* node;
};

struct TaskBlock
{
    DeferredTask tasks[512];
    TaskBlock* next;
};

class DeferredTasks
{
public:
    void ProcessDeferredAddFadeNodeToLightTasks();

private:
    TaskBlock* m_blocks;
    void* m_objectList;
    void* m_actorList;
    void* m_lightList;
    void* m_nodeList;
    DeferredTask* m_current;
    unsigned int m_count;
};

// src: PDB 1.10.155
void DeferredTasks::ProcessDeferredAddFadeNodeToLightTasks()
{
    TaskBlock* block = m_blocks;
    unsigned int count = m_count;
    DeferredTask* task = m_current;
    DeferredTask* end = block->tasks + 512;

    while (count != 0)
    {
        BSFadeNode* node = task->node;
        BSLight* light = task->light;
        --count;
        light->AddFadeNode(node);
        ++task;

        if (task >= end)
        {
            block = block->next;
            if (block != 0)
            {
                task = block->tasks;
                end = block->tasks + 512;
            }
        }
    }
}
}   // namespace ns_BSDynamicObjectQueryManager_ProcessDeferredAddFadeNodeToLightTasks

// @f4 0x14286ed50  bsshader/visibility/BSDynamicObjectQueryManager.cpp:411
namespace ns_BSDynamicObjectQueryManager_lambda_2672f6ee_operator_call {
struct Pair {
    void* first;   // 00
    void* second;  // 08
};
void BSLight_AddFadeNode(void* first, void* second);

// Calls BSLight_AddFadeNode with the pair and answers 1.
uint32_t BSDynamicObjectQueryManager_lambda_2672f6ee_operator_call(void* unused, Pair* arAddFadeNodeToLightTask)
{
    BSLight_AddFadeNode(arAddFadeNodeToLightTask->first, arAddFadeNodeToLightTask->second);
    return BSContainer::Continue;
}
}   // namespace ns_BSDynamicObjectQueryManager_lambda_2672f6ee_operator_call

// @f4 0x14286ed70  bsshader/visibility/BSDynamicObjectQueryManager.cpp:414
namespace ns_BSDynamicObjectQueryManager_lambda_2672f6ee_helper_func_cdecl {
// BSDynamicObjectQueryManager_lambda_2672f6ee_helper_func_cdecl
struct AddFadeNodeToLightTask {
    void* first;
    void* second;
};

void BSLight_AddFadeNode(void* a, void* b);

int BSDynamicObjectQueryManager_lambda_2672f6ee_helper_func_cdecl(AddFadeNodeToLightTask* arAddFadeNodeToLightTask)
{
    BSLight_AddFadeNode(arAddFadeNodeToLightTask->first, arAddFadeNodeToLightTask->second);
    return BSContainer::Continue;
}
}   // namespace ns_BSDynamicObjectQueryManager_lambda_2672f6ee_helper_func_cdecl

// @f4 0x14286eda0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:422
struct Element;

struct ElementPart
{
	void BSShaderPropertyLightData_RemoveFencedLights(Element* a_owner);
};

struct Element
{
	uint8_t     unk000[0x140];
	ElementPart part;  // 140
};

struct ElementBlock
{
	Element*      items[0x200];  // 0000
	ElementBlock* next;          // 1000
};

class ElementList
{
public:
	void BSDynamicObjectQueryManager_ProcessRemoveFencedLightsTasks();

	uint8_t       unk00[0x38];
	ElementBlock* firstBlock;  // 38
	uint8_t       unk40[0x20];
	Element**     first;       // 60
	uint32_t      count;       // 68
};

void ElementList::BSDynamicObjectQueryManager_ProcessRemoveFencedLightsTasks()
{
	ElementBlock* block = firstBlock;
	uint32_t remaining = count;
	Element** it = first;
	Element** end = block->items + 0x200;
	while (remaining) {
		Element* element = *it;
		--remaining;
		element->part.BSShaderPropertyLightData_RemoveFencedLights(element);
		++it;
		if (it >= end) {
			block = block->next;
			if (block) {
				it = block->items;
				end = block->items + 0x200;
			}
		}
	}
}

// @f4 0x14286ee20  bsshader/visibility/BSDynamicObjectQueryManager.cpp:424
namespace ns_BSDynamicObjectQueryManager_lambda_3f31a65d_operator_call {
struct Inner {
    char pad00[0x140];
    char member[1];  // 140
};
void BSShaderPropertyLightData_RemoveFencedLights(void* member, Inner* inner);

// Calls BSShaderPropertyLightData_RemoveFencedLights for the object the second argument points to; answers 1.
uint32_t BSDynamicObjectQueryManager_lambda_3f31a65d_operator_call(void* unused, Inner** arRemoveFencedLightsTask)
{
    Inner* inner = *arRemoveFencedLightsTask;
    BSShaderPropertyLightData_RemoveFencedLights(inner->member, inner);
    return BSContainer::Continue;
}
}   // namespace ns_BSDynamicObjectQueryManager_lambda_3f31a65d_operator_call

// @f4 0x14286ee50  bsshader/visibility/BSDynamicObjectQueryManager.cpp:427
namespace ns_BSDynamicObjectQueryManager_lambda_3f31a65d_helper_func_cdecl {
struct RemoveFencedLightsTask;

struct RemoveFencedLightsTask
{
	BSFadeNode* p0;
};



void BSShaderPropertyLightData_RemoveFencedLights(void*, BSFadeNode*);

unsigned int BSDynamicObjectQueryManager_lambda_3f31a65d_helper_func_cdecl(RemoveFencedLightsTask* arRemoveFencedLightsTask)
{
	BSShaderPropertyLightData_RemoveFencedLights(&arRemoveFencedLightsTask->p0->kLightData, arRemoveFencedLightsTask->p0);
	return BSContainer::Continue;
}
}   // namespace ns_BSDynamicObjectQueryManager_lambda_3f31a65d_helper_func_cdecl

// @f4 0x14286ee90  bsshader/visibility/BSDynamicObjectQueryManager.cpp:434
namespace ns_BSDynamicObjectQueryManager_ProcessDeferredTasks {
class BSFadeNode;

class BSLight {
public:
    void AddFadeNode(BSFadeNode* fadeNode);
};

class BSShaderPropertyLightData {
public:
    void RemoveFencedLights(BSFadeNode* fadeNode);
};

class BSFadeNode {
public:
    char m_pad[0x140];
    BSShaderPropertyLightData m_lightData;
};

struct AddFadeNodeEntry {
    BSLight* m_light;
    BSFadeNode* m_fadeNode;
};

template <class T, int PageBytes>
struct DeferredPageQueue {
    struct Page {
        T m_items[PageBytes / sizeof(T)];
        Page* m_next;
    };
    Page* m_head;
    char m_pad[0x20];
    T* m_cursor;
    int m_count;
};

struct DeferredQueues {
    DeferredPageQueue<AddFadeNodeEntry, 0x2000> m_add;
    DeferredPageQueue<BSFadeNode*, 0x1000> m_remove;
    char m_pad1[0x30];
};

extern DeferredQueues BSDynamicObjectQueryManager_JobDataA[3];
extern DeferredPageQueue<AddFadeNodeEntry, 0x2000> BSDynamicObjectQueryManager_Data;
extern DeferredPageQueue<BSFadeNode*, 0x1000> BSDynamicObjectQueryManager_Data_at_38;

static __forceinline void ProcessAdds(DeferredPageQueue<AddFadeNodeEntry, 0x2000>& q)
{
    DeferredPageQueue<AddFadeNodeEntry, 0x2000>::Page* page = q.m_head;
    AddFadeNodeEntry* entry = q.m_cursor;
    AddFadeNodeEntry* end = page->m_items + 0x2000 / sizeof(AddFadeNodeEntry);
    int remaining = q.m_count;
    while (remaining) {
        remaining--;
        entry->m_light->AddFadeNode(entry->m_fadeNode);
        entry++;
        if (entry >= end) {
            page = page->m_next;
            if (page) {
                entry = page->m_items;
                end = page->m_items + 0x2000 / sizeof(AddFadeNodeEntry);
            }
        }
    }
}

static __forceinline void ProcessRemoves(DeferredPageQueue<BSFadeNode*, 0x1000>& q)
{
    DeferredPageQueue<BSFadeNode*, 0x1000>::Page* page = q.m_head;
    BSFadeNode** entry = q.m_cursor;
    BSFadeNode** end = page->m_items + 0x1000 / sizeof(BSFadeNode*);
    int remaining = q.m_count;
    while (remaining) {
        BSFadeNode* node = *entry;
        remaining--;
        node->m_lightData.RemoveFencedLights(node);
        entry++;
        if (entry >= end) {
            page = page->m_next;
            if (page) {
                entry = page->m_items;
                end = page->m_items + 0x1000 / sizeof(BSFadeNode*);
            }
        }
    }
}

class BSDynamicObjectQueryManager {
public:
    static void ProcessDeferredTasks();
};

// src: PC_PDB_2019 0x14286ee90
void BSDynamicObjectQueryManager::ProcessDeferredTasks()
{
    DeferredQueues* queues = BSDynamicObjectQueryManager_JobDataA;
    for (size_t remaining = 3; remaining; remaining--, queues++)
        ProcessAdds(queues->m_add);
    ProcessAdds(BSDynamicObjectQueryManager_Data);
    queues = BSDynamicObjectQueryManager_JobDataA;
    for (size_t remaining = 3; remaining; remaining--, queues++)
        ProcessRemoves(queues->m_remove);
    ProcessRemoves(BSDynamicObjectQueryManager_Data_at_38);
}
}   // namespace ns_BSDynamicObjectQueryManager_ProcessDeferredTasks

// @f4 0x14286f060  bsshader/visibility/BSDynamicObjectQueryManager.cpp:459
namespace ns_BSDynamicObjectQueryManager_UpdateTrackVisibility {
struct Entry
{
    void* object;       // 0x00
    uint8_t active;     // 0x08
    char pad09[0x1f];
};

extern Entry* BSDynamicObjectQueryManager_QueriesA_pBuffer;
extern uint32_t BSDynamicObjectQueryManager_QueriesA_iSize;

void BSPreCulledObjects_TrackVisibility_NiAVObject(void* object);

void BSDynamicObjectQueryManager_UpdateTrackVisibility()
{
    for (uint32_t i = 0; i < BSDynamicObjectQueryManager_QueriesA_iSize; ++i) {
        Entry* e = &BSDynamicObjectQueryManager_QueriesA_pBuffer[i];
        if (e->active)
            BSPreCulledObjects_TrackVisibility_NiAVObject(e->object);
    }
}
}   // namespace ns_BSDynamicObjectQueryManager_UpdateTrackVisibility

// @f4 0x14286f0c0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:477
namespace ns_BSDynamicObjectQueryManager_ApplyQueryOutput {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A 16-byte entry gathered into the block list.
struct Unknown_Pair {
    uint64_t unk00;
    uint64_t unk08;
};

// A 12-byte entry gathered into the scrap array.
struct Unknown_Triple {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

static const uint32_t kUnknown_BlockCount = 512;

// One block of the block list.
struct Unknown_Block {
    Unknown_Pair items[kUnknown_BlockCount];
    Unknown_Block* next;
};

// A list of entries kept in fixed-size blocks.
struct Unknown_List {
    Unknown_Block* BSTObjectArenaScrapAlloc_Allocate(uint64_t size);

    Unknown_Pair* Allocate()
    {
        if (!current || cursor == current->items + kUnknown_BlockCount) {
            Unknown_Block* block = freeBlocks;
            if (block) {
                freeBlocks = block->next;
            } else {
                block = BSTObjectArenaScrapAlloc_Allocate(sizeof(Unknown_Block));
            }
            if (block) {
                block->next = nullptr;
                *tail = block;
                tail = &block->next;
            }
            current = block;
            cursor = block->items;
            if (!first) {
                first = block;
            }
        }
        Unknown_Pair* slot = cursor;
        ++count;
        cursor = slot + 1;
        return slot;
    }

    void Push(const Unknown_Pair& item)
    {
        Unknown_Pair* slot = Allocate();
        if (slot) {
            *slot = item;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    Unknown_Block** tail;
    Unknown_Block* current;
    Unknown_Block* freeBlocks;
    Unknown_Pair* cursor;
    Unknown_Block* first;
    uint32_t count;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A BSScrapArray of triples.
struct Unknown_Array {
    Unknown_Triple* Data() const { return static_cast<Unknown_Triple*>(allocator.data); }

    void Push(const Unknown_Triple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Triple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Triple(item);
        }
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

// The owner of the pair and triple tables.
struct Unknown_Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Unknown_Pair* pairs;
    uint64_t unk78;
    uint64_t unk80;
    Unknown_Triple* triples;
};

// A range of pairs and a range of triples of one source.
struct Unknown_Record {
    uint64_t unk00;
    uint64_t unk08;
    Unknown_Source* source;
    uint32_t pairStart;
    uint32_t pairCount;
    uint32_t tripleStart;
    uint32_t tripleCount;
};

extern Unknown_Record* BSDynamicObjectQueryManager_QueriesA_pBuffer;
extern uint32_t BSDynamicObjectQueryManager_QueriesA_iSize;

// Gathers the pairs of every record into the list and, when an array is given, their triples into the array.
void BSDynamicObjectQueryManager_ApplyQueryOutput(Unknown_List* arDynamicObjectSet, Unknown_Array* apDynamicBoundsA)
{
    for (uint32_t i = 0; i < BSDynamicObjectQueryManager_QueriesA_iSize; ++i) {
        Unknown_Record* record = &BSDynamicObjectQueryManager_QueriesA_pBuffer[i];
        Unknown_Source* source = record->source;
        for (uint32_t j = 0; j < record->pairCount; ++j) {
            arDynamicObjectSet->Push(source->pairs[record->pairStart + j]);
        }
        if (apDynamicBoundsA) {
            for (uint32_t j = 0; j < record->tripleCount; ++j) {
                apDynamicBoundsA->Push(source->triples[record->tripleStart + j]);
            }
        }
    }
}
}   // namespace ns_BSDynamicObjectQueryManager_ApplyQueryOutput

// @f4 0x14286f2c0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:501
namespace ns_BSDynamicObjectQueryManager_Reset {
class ScrapHeap;

// src: reasoned layout from the allocator and element count.
struct QueryScratchArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

namespace BSDynamicObjectQueryManager
{
class DeferredTasks
{
public:
    void Reset();

private:
    // The members of the deferred task state are not accessed by the manager's reset.
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
};

// src: PC_PDB_2019 JobData, with array fields inferred from the reset.
struct JobArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    void Clear()
    {
        if (allocator.data)
            elements.size = 0;
    }
};

class JobData
{
public:
    void Reset()
    {
        deferredTasks.Reset();
        for (size_t index = 0; index < 2; ++index)
            arrays[index].Clear();
    }

    DeferredTasks deferredTasks;
    JobArray arrays[2];
};

void Reset();
}

extern QueryScratchArray BSDynamicObjectQueryManager_QueriesA;
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_Data;
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_JobDataA[3];

// src: PC_PDB_2019 0x14286f2c0
void BSDynamicObjectQueryManager::Reset()
{
    if (BSDynamicObjectQueryManager_QueriesA.allocator.data) {
        BSDynamicObjectQueryManager_QueriesA.allocator.Deallocate();
        BSDynamicObjectQueryManager_QueriesA.elements.size = 0;
    }

    BSDynamicObjectQueryManager_Data.Reset();

    for (size_t index = 0; index < 3; ++index)
        BSDynamicObjectQueryManager_JobDataA[index].Reset();
}
}   // namespace ns_BSDynamicObjectQueryManager_Reset

// @f4 0x14286f370  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_RemoveFencedLightsTask {
struct Object {
    char pad00[0x30];
    int32_t count;  // 30
};
void** BSTObjectArena_Reserve_RemoveFencedLightsTask(Object* object);

// Adds a slot (BSTObjectArena_Reserve_RemoveFencedLightsTask), stores the value in it and returns its index.
int32_t BSTObjectArena_Add_RemoveFencedLightsTask(Object* object, void* aP0)
{
    void** slot = BSTObjectArena_Reserve_RemoveFencedLightsTask(object);
    if (slot) {
        *slot = aP0;
    }
    return object->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_RemoveFencedLightsTask

// @f4 0x14286f3a0  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_AddFadeNodeToLightTask {
extern "C" void* BSTObjectArena_Reserve_AddFadeNodeToLightTask(void* self);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_AddFadeNodeToLightTask(Cls* self, void* aP0, void* aP1)
{
    void* p = BSTObjectArena_Reserve_AddFadeNodeToLightTask(self);
    if (p != nullptr) {
        *reinterpret_cast<void**>(p) = aP0;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(p) + 8) = aP1;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_AddFadeNodeToLightTask

// @f4 0x14286f660  bsshader/visibility/BSDynamicObjectQueryManager.cpp:522
namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_Umbra_OcclusionBuffer {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


class NiAVObject;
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
void TrackVisibility(NiAVObject* apObject);
}

struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Policy> class BSTSet;
template <class T, class Alloc, unsigned int N> class BSTObjectArena;
template <class T> class BSScrapArray;

namespace BSJobs
{
// src: PC_PDB_2019 (BSJobs::JobList)
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitFor, bool abFlag);
    void Wait();   // Reset
};
}

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    bool TryUnlockForDebugGeometry();
    void LockForDebugGeometry();   // LockForDebugGeometry
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer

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
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibleObjectArena;

void QueueQueries(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA);
void ApplyQueryOutput(VisibleObjectArena& arVisibleObjects, BSScrapArray<Umbra::Vector3>* apDynamicObjectBoundsA);
void ProcessDeferredTasks();
void Reset();
}

void BSDynamicObjectQueryManager_JobFunc(void* apData);                                         // the worker job: runs queued queries
extern bool BSDynamicObjectQueryManager_Active;                                                // a query is in progress
extern BSJobs::JobList* BSDynamicObjectQueryManager_pJobList;                                    // the job list for the workers
extern void* BSDynamicObjectQueryManager_FinishedEvent;                                               // signalled when the workers are done
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_JobDataA[3];             // per-worker job data
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_Data;                // this thread's job data

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f660
template <class T>
void ExecuteQuery(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA, const NiCamera* apCamera,
                  const T* apUmbraObject, bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA)
{
    BSDynamicObjectQueryManager_Active = true;
    BSDynamicObjectQueryManager_pCamera = apCamera;
    BSDynamicObjectQueryManager_UpdateFadeNodes = aUpdateFadeNodes;
    BSDynamicObjectQueryManager_WantDynamicBounds = apOUTDynamicObjectBoundsA != 0;
    QueueQueries(aDynamicObjectsA);

    for (uint32_t i = 0; i < 3; ++i)
    {
        BSDynamicObjectQueryManager_pJobList->AddJob(BSDynamicObjectQueryManager_JobFunc, &BSDynamicObjectQueryManager_JobDataA[i], 0);
    }
    BSDynamicObjectQueryManager_pJobList->Submit(0, false);

    ExecuteQueries(BSDynamicObjectQueryManager_Data, apUmbraObject);

    bool bWasLocked = BSGraphics_gRenderer.TryUnlockForDebugGeometry();
    WaitForSingleObjectEx(BSDynamicObjectQueryManager_FinishedEvent, 0xFFFFFFFF, 0);
    BSDynamicObjectQueryManager_pJobList->Wait();
    if (bWasLocked)
    {
        BSGraphics_gRenderer.LockForDebugGeometry();
    }

    ApplyQueryOutput(*apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    ProcessDeferredTasks();

    for (uint32_t i = 0; i < BSDynamicObjectQueryManager_QueriesA_pBuffer.size; ++i)
    {
        if (BSDynamicObjectQueryManager_QueriesA_pBuffer.pData[i].bVisible)
        {
            BSPreCulledObjects::TrackVisibility(BSDynamicObjectQueryManager_QueriesA_pBuffer.pData[i].pObject);
        }
    }

    Reset();
    BSDynamicObjectQueryManager_Active = false;
}

template void ExecuteQuery<Umbra::OcclusionBuffer>(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                                   const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                                   bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                                                   BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}
}   // namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_Umbra_OcclusionBuffer

// @f4 0x14286f7b0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:522
namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_Umbra_ShadowCullerExt {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


class NiAVObject;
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
void TrackVisibility(NiAVObject* apObject);
}

struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Policy> class BSTSet;
template <class T, class Alloc, unsigned int N> class BSTObjectArena;
template <class T> class BSScrapArray;

namespace BSJobs
{
// src: PC_PDB_2019 (BSJobs::JobList)
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitFor, bool abFlag);
    void Wait();   // Reset
};
}

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    bool TryUnlockForDebugGeometry();
    void LockForDebugGeometry();   // LockForDebugGeometry
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer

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
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibleObjectArena;

void QueueQueries(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA);
void ApplyQueryOutput(VisibleObjectArena& arVisibleObjects, BSScrapArray<Umbra::Vector3>* apDynamicObjectBoundsA);
void ProcessDeferredTasks();
void Reset();
}

void BSDynamicObjectQueryManager_JobFunc(void* apData);                                         // the worker job: runs queued queries
extern bool BSDynamicObjectQueryManager_Active;                                                // a query is in progress
extern BSJobs::JobList* BSDynamicObjectQueryManager_pJobList;                                    // the job list for the workers
extern void* BSDynamicObjectQueryManager_FinishedEvent;                                               // signalled when the workers are done
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_JobDataA[3];             // per-worker job data
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_Data;                // this thread's job data

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f7b0
template <class T>
void ExecuteQuery(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA, const NiCamera* apCamera,
                  const T* apUmbraObject, bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA)
{
    BSDynamicObjectQueryManager_Active = true;
    BSDynamicObjectQueryManager_pCamera = apCamera;
    BSDynamicObjectQueryManager_UpdateFadeNodes = aUpdateFadeNodes;
    BSDynamicObjectQueryManager_WantDynamicBounds = apOUTDynamicObjectBoundsA != 0;
    QueueQueries(aDynamicObjectsA);

    for (uint32_t i = 0; i < 3; ++i)
    {
        BSDynamicObjectQueryManager_pJobList->AddJob(BSDynamicObjectQueryManager_JobFunc, &BSDynamicObjectQueryManager_JobDataA[i], 0);
    }
    BSDynamicObjectQueryManager_pJobList->Submit(0, false);

    ExecuteQueries(BSDynamicObjectQueryManager_Data, apUmbraObject);

    bool bWasLocked = BSGraphics_gRenderer.TryUnlockForDebugGeometry();
    WaitForSingleObjectEx(BSDynamicObjectQueryManager_FinishedEvent, 0xFFFFFFFF, 0);
    BSDynamicObjectQueryManager_pJobList->Wait();
    if (bWasLocked)
    {
        BSGraphics_gRenderer.LockForDebugGeometry();
    }

    ApplyQueryOutput(*apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    ProcessDeferredTasks();

    for (uint32_t i = 0; i < BSDynamicObjectQueryManager_QueriesA_pBuffer.size; ++i)
    {
        if (BSDynamicObjectQueryManager_QueriesA_pBuffer.pData[i].bVisible)
        {
            BSPreCulledObjects::TrackVisibility(BSDynamicObjectQueryManager_QueriesA_pBuffer.pData[i].pObject);
        }
    }

    Reset();
    BSDynamicObjectQueryManager_Active = false;
}

template void ExecuteQuery<Umbra::ShadowCullerExt>(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                                   const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                                   bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                                                   BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}
}   // namespace ns_BSDynamicObjectQueryManager_ExecuteQuery_Umbra_ShadowCullerExt

// @f4 0x14286f900  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_AddFadeNodeToLightTask {
struct ChunkedQueueEntry
{
    void* item;
    uint64_t arg;
};

struct ChunkedQueue
{
    uint8_t* chunk;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ChunkedQueueEntry* cursor;
    uint32_t remaining;
};

void BSLight_AddFadeNode(void* item, uint64_t arg);

int BSTObjectArena_ForEach_AddFadeNodeToLightTask(ChunkedQueue* queue)
{
    uint8_t* chunk = queue->chunk;
    ChunkedQueueEntry* cursor = queue->cursor;
    uint32_t remaining = queue->remaining;
    uint8_t* chunkEnd = chunk + 0x2000;

    while (remaining != 0)
    {
        --remaining;
        BSLight_AddFadeNode(cursor->item, cursor->arg);
        ++cursor;
        if ((uint8_t*)cursor >= chunkEnd)
        {
            chunk = *(uint8_t**)(chunk + 0x2000);
            if (chunk != 0)
            {
                cursor = (ChunkedQueueEntry*)chunk;
                chunkEnd = chunk + 0x2000;
            }
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_AddFadeNodeToLightTask

// @f4 0x14286fa00  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_d6a3a9f1 {
void BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1(void* self, void** value);

void BSTSetBase_ForEach_NiAVObject(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_d6a3a9f1

// @f4 0x14286fa20  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1 {
class NiAVObject;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

struct Unknown_JobData;

// One object to query.  src: PC_PDB_2019 (BSDynamicObjectQueryManager::QueryData)
struct Unknown_QueryData {
    explicit Unknown_QueryData(NiAVObject* ap3d)
        : p3d(ap3d), AnyVisible(false), pOwner(nullptr), DynamicObjectIndex(0), DynamicObjectCount(0), DynamicBoundsIndex(0), DynamicBoundsCount(0)
    {
    }

    NiAVObject* p3d;
    bool AnyVisible;
    const Unknown_JobData* pOwner;
    uint32_t DynamicObjectIndex;
    uint32_t DynamicObjectCount;
    uint32_t DynamicBoundsIndex;
    uint32_t DynamicBoundsCount;
};

// A BSScrapArray<BSDynamicObjectQueryManager::QueryData>.
class Unknown_QueryArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_QueryData& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_QueryData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_QueryData*>(data) + index) Unknown_QueryData(item);
    }
};

// The objects of the frame's queries.
extern Unknown_QueryArray BSDynamicObjectQueryManager_QueriesA;

// One entry of a BSTSet<NiAVObject*>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown_Entry {
    NiAVObject* key;
    Unknown_Entry* next;
};

// A position in the set: the entry and the end of the table.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Entry* entry, Unknown_Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown_Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown_Entry* other) const { return entry != other; }

    Unknown_Entry* entry;
    Unknown_Entry* last;
};

// The lambda: queues a query for the object.
struct Unknown_Func {
};

// A BSTSet<NiAVObject*>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown {
public:
    Unknown_Iterator begin()
    {
        Unknown_Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown_Entry* end()
    {
        Unknown_Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1(Unknown_Func& aFunctor);

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown_Entry* sentinel;
    uint64_t allocator;
    Unknown_Entry* table;
};

// Calls the functor on every object of the set: each one gets a query.  src: PC_PDB_2019 0x14286fa20
void Unknown::BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1(Unknown_Func& aFunctor)
{
    Unknown_Iterator it = begin();
    Unknown_Entry* last = end();
    for (; it != last; ++it) {
        BSDynamicObjectQueryManager_QueriesA.Add(Unknown_QueryData(it.entry->key));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6a3a9f1

// @f4 0x14286fb70  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSDynamicObjectQueryManager_QueryData_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_BSDynamicObjectQueryManager_QueryData_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_BSDynamicObjectQueryManager_QueryData_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_BSDynamicObjectQueryManager_QueryData_ctor

// @f4 0x14286fba0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14286fbc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSDynamicObjectQueryManager {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_BSDynamicObjectQueryManager(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSDynamicObjectQueryManager

// @f4 0x14286fbf0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14286fcb0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:115
namespace ns_BSDynamicObjectQueryManager_JobData_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);

// BSTObjectArena<AddFadeNodeToLightTask> / <RemoveFencedLightsTask>. src: PDB 1.10.155
struct ObjectArena
{
    void Init()
    {
        pHead = nullptr;
        pAvail = nullptr;
        pCurrAddPos = nullptr;
        pCurrHeadPos = nullptr;
        pCurr = nullptr;
        Size = 0;
        ppTail = &pHead;
    }

    void* pHead;
    void** ppTail;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    void* pCurr;
    unsigned int Size;
};

// Deferred task storage of JobData. src: PDB 1.10.155
struct DeferredTasks
{
    DeferredTasks()
    {
        addFadeNodeArena.Init();
        removeFencedLightsArena.Init();
    }

    ObjectArena addFadeNodeArena;
    ObjectArena removeFencedLightsArena;
};

// A BSTArray with the heap allocator. src: PDB 1.10.155
struct DynamicArray
{
    DynamicArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~DynamicArray();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSDynamicObjectQueryManager::JobData. src: PDB 1.10.155
struct JobData
{
    DeferredTasks Deferred;
    DynamicArray DynamicObjectA;
    DynamicArray DynamicBoundsA;

    JobData* BSDynamicObjectQueryManager_JobData_ctor();
};

// BSDynamicObjectQueryManager::JobData::JobData  // src: PDB 1.10.155
JobData* JobData::BSDynamicObjectQueryManager_JobData_ctor()
{
    Deferred.DeferredTasks::DeferredTasks();
    DynamicObjectA.DynamicArray::DynamicArray();
    DynamicBoundsA.DynamicArray::DynamicArray();
    return this;
}
}   // namespace ns_BSDynamicObjectQueryManager_JobData_ctor

// @f4 0x14286fdb0
namespace ns_BSScrapArray_BSDynamicObjectQueryManager_QueryData_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSDynamicObjectQueryManager_QueryData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSDynamicObjectQueryManager_QueryData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSDynamicObjectQueryManager_QueryData_dtor

// @f4 0x14286fde0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_dtor {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPreCulledObjects_ObjectRecordArray::BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_dtor

// @f4 0x14286fe20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSDynamicObjectQueryManager {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSDynamicObjectQueryManager();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSDynamicObjectQueryManager()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSDynamicObjectQueryManager

// @f4 0x14286fe50  bscore/BSTArray.inl:155
namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_dtor {
struct Umbra_Vector3;  // Umbra::Vector3
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Umbra_Vector3Array::BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_dtor

// @f4 0x14286fe90  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_AddFadeNodeToLightTask {
struct Slot {
    uint64_t f0, f1;
};

struct Block {
    Slot slots[512];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_dtor_AddFadeNodeToLightTask();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_dtor_AddFadeNodeToLightTask() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_AddFadeNodeToLightTask

// @f4 0x14286ff90  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_RemoveFencedLightsTask {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[512];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_dtor_RemoveFencedLightsTask();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_dtor_RemoveFencedLightsTask() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_RemoveFencedLightsTask

// @f4 0x142870090
namespace ns_BSDynamicObjectQueryManager_DeferredTasks_dtor {
// BSDynamicObjectQueryManager_DeferredTasks_dtor: runs BSTObjectArena_dtor_RemoveFencedLightsTask on its part at +0x38, then BSTObjectArena_dtor_AddFadeNodeToLightTask on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_RemoveFencedLightsTask();
};

struct DeferredTasks {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner part;  // 38

    void BSTObjectArena_dtor_AddFadeNodeToLightTask();
    void BSDynamicObjectQueryManager_DeferredTasks_dtor();
};

void DeferredTasks::BSDynamicObjectQueryManager_DeferredTasks_dtor()
{
    part.BSTObjectArena_dtor_RemoveFencedLightsTask();
    BSTObjectArena_dtor_AddFadeNodeToLightTask();
}
}   // namespace ns_BSDynamicObjectQueryManager_DeferredTasks_dtor

// @f4 0x1428700b0
namespace ns_BSDynamicObjectQueryManager_JobData_dtor {
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void BSTObjectArena_dtor_RemoveFencedLightsTask(void* member);
void BSTObjectArena_dtor_AddFadeNodeToLightTask(void* self);

static inline void ReleaseArray(PtrArray* array)
{
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(array));
    BSTArrayHeapAllocator_dtor(array);
}

// Teardown of an object holding two pointer arrays and a sub-object, then its base part.
void BSDynamicObjectQueryManager_JobData_dtor(uint8_t* self)
{
    ReleaseArray((PtrArray*)(self + 0x88));
    ReleaseArray((PtrArray*)(self + 0x70));
    BSTObjectArena_dtor_RemoveFencedLightsTask(self + 0x38);
    BSTObjectArena_dtor_AddFadeNodeToLightTask(self);
}
}   // namespace ns_BSDynamicObjectQueryManager_JobData_dtor

// @f4 0x142870180  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSDynamicObjectQueryManager_QueryData_BSScrapArrayAllocator_Add {
struct QueryData
{
    uint64_t p3d;
    uint64_t unk08;
    uint64_t pOwner;
    uint64_t unk18;
    uint64_t unk20;
};

struct ScrapEntryArray : BSScrapArrayAllocator, BSTArrayBase
{
    uint32_t BSTArray_BSDynamicObjectQueryManager_QueryData_BSScrapArrayAllocator_Add(const QueryData& item);
};

uint32_t ScrapEntryArray::BSTArray_BSDynamicObjectQueryManager_QueryData_BSScrapArrayAllocator_Add(const QueryData& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(QueryData));
    new (static_cast<QueryData*>(data) + index) QueryData(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSDynamicObjectQueryManager_QueryData_BSScrapArrayAllocator_Add

// @f4 0x142870210  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSDynamicObjectQueryManager {
struct BSDynamicObjectQueryManager_QueryData;  // BSDynamicObjectQueryManager::QueryData
class ScrapHeap;

// BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>
struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDynamicObjectQueryManager_QueryDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSDynamicObjectQueryManager::QueryData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSDynamicObjectQueryManager

// @f4 0x142870250  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_Clear {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPreCulledObjects_ObjectRecordArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPreCulledObjects_ObjectRecord_BSTArrayHeapAllocator_Clear

// @f4 0x142870280  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSDynamicObjectQueryManager {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void SetCurrentCamera(bool enable);
};

void NiCamera::SetCurrentCamera(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSDynamicObjectQueryManager

// @f4 0x1428702b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_Clear {
struct Umbra_Vector3;  // Umbra::Vector3

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Umbra_Vector3Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_Clear

// @f4 0x1428702e0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_AddFadeNodeToLightTask {
struct Item {
    uint8_t data[0x10];
};

struct Page {
    Item items[512];
    Page* next;
};


struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(ChunkQueue* q, Page* page);

// Drains remaining items and releases or recycles queued pages.
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (Item*)nxt;
            }
            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (Item*)nxt;
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList) {
            Page* nxt = freeList->next;
            BSTObjectArenaHeapAlloc_Deallocate(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_AddFadeNodeToLightTask

// @f4 0x142870410  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_RemoveFencedLightsTask {
struct Item {
    uint8_t data[0x8];
};

struct Page {
    Item items[512];
    Page* next;
};


struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(ChunkQueue* q, Page* page);

// Drains remaining items and releases or recycles queued pages.
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (Item*)nxt;
            }
            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (Item*)nxt;
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList) {
            Page* nxt = freeList->next;
            BSTObjectArenaHeapAlloc_Deallocate(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_RemoveFencedLightsTask

// @f4 0x142870540  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_AddFadeNodeToLightTask {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item {
    char data[16];
};

struct Page {
    Item items[512];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    Item* pageEnd = cur->items + 512;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_ClearFront_AddFadeNodeToLightTask

// @f4 0x1428705d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_RemoveFencedLightsTask {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[512];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 512;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_ClearFront_RemoveFencedLightsTask

// @f4 0x142870660  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSPreCulledObjects {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSPreCulledObjects()
{
}
}   // namespace ns_BSTArray_DestructItems_BSPreCulledObjects

// @f4 0x142870670  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSDynamicObjectQueryManager {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSDynamicObjectQueryManager()
{
}
}   // namespace ns_BSTArray_DestructItems_BSDynamicObjectQueryManager

// @f4 0x142870680  bscore/BSTArray.inl:1452
namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_DestructItems

// @f4 0x142870690  bsshader/visibility/BSDynamicObjectQueryManager.cpp:46
namespace ns_BSDynamicObjectQueryManager_AddFadeNodeToLightTask_Execute {
struct AddFadeNodeToLightTask {
    void* first;   // 00
    void* second;  // 08
    void Execute();
};
void BSLight_AddFadeNode(void* first, void* second);

// Calls BSLight_AddFadeNode with the object's two pointers.
void AddFadeNodeToLightTask::Execute()
{
    BSLight_AddFadeNode(first, second);
}
}   // namespace ns_BSDynamicObjectQueryManager_AddFadeNodeToLightTask_Execute

// @f4 0x1428706a0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:70
namespace ns_BSDynamicObjectQueryManager_RemoveFencedLightsTask_Execute {
struct Inner {
    char pad00[0x140];
    char member[1];  // 140
};
void BSShaderPropertyLightData_RemoveFencedLights(void* member, Inner* inner);

// Calls BSShaderPropertyLightData_RemoveFencedLights with the member at +0x140 of the inner object and the inner object.
void BSDynamicObjectQueryManager_RemoveFencedLightsTask_Execute(Inner** holder)
{
    Inner* inner = *holder;
    BSShaderPropertyLightData_RemoveFencedLights(inner->member, inner);
}
}   // namespace ns_BSDynamicObjectQueryManager_RemoveFencedLightsTask_Execute

// @f4 0x1428706b0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:121
namespace ns_BSDynamicObjectQueryManager_JobData_Init {
struct ObjectRecord { char pad[0x10]; };

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

template <class T>
struct HeapArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;

    void SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, newCapacity, sizeof(T));
    }
};


struct JobData
{
    char Deferred[0x70];
    HeapArray<ObjectRecord> DynamicObjectA;     // 0x70
    HeapArray<Vector3> DynamicBoundsA;          // 0x88

    void Init();
};

// src: PC_PDB_2019 0x1428706b0
void JobData::Init()
{
    DynamicObjectA.SetAllocSize(0x1000);
    DynamicBoundsA.SetAllocSize(0x1000);
}
}   // namespace ns_BSDynamicObjectQueryManager_JobData_Init

// @f4 0x142870730  bsshader/visibility/BSDynamicObjectQueryManager.cpp:88
namespace ns_BSDynamicObjectQueryManager_DeferredTasks_Kill {

template <class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * N];
    Page *pNext;
    char *begin() { return buffer; }
    char *end() { return buffer + sizeof(buffer); }
  };

  __forceinline void FreeHeadPage() {
    Page *pNextPage = pHead->pNext;
    if (pHead == pTail) {
      pEnd = 0;
      pBegin = 0;
      ppNext = &pHead;
      pTail = 0;
    } else {
      pBegin = pNextPage->begin();
    }
    this->Deallocate(pHead);
    pHead = pNextPage;
  }

  __forceinline void Kill() {
    for (; uiSize; --uiSize) {
      pBegin += sizeof(T);
      if (pBegin >= pHead->end())
        FreeHeadPage();
    }
    while (pHead)
      FreeHeadPage();
    ppNext = &pHead;
    pTail = 0;
    pEnd = 0;
    pBegin = 0;
    while (pFree) {
      Page *pNextPage = pFree->pNext;
      this->Deallocate(pFree);
      pFree = pNextPage;
    }
  }

  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  char *pEnd;
  char *pBegin;
  unsigned int uiSize;
};

class BSDynamicObjectQueryManager {
public:
  struct AddFadeNodeToLightTask {
    void *pFadeNode;
    void *pLight;
  };
  struct RemoveFencedLightsTask {
    void *pLight;
  };
  class DeferredTasks {
  public:
    void Kill();
    BSTObjectArena<AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512> AddFadeNodeToLightTaskArena;
    BSTObjectArena<RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512> RemoveFencedLightsTaskArena;
  };
};

// src: PC_PDB_2019 0x142870730
void BSDynamicObjectQueryManager::DeferredTasks::Kill() {
  AddFadeNodeToLightTaskArena.Kill();
  RemoveFencedLightsTaskArena.Kill();
}
}   // namespace ns_BSDynamicObjectQueryManager_DeferredTasks_Kill

// @f4 0x1428708f0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:130
namespace ns_BSDynamicObjectQueryManager_JobData_Kill {
// A heap-backed array of the owner's records.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

// The object that owns two record arrays.  src: reasoned name
struct JobData {
    char pad00[0x70];
    HeapArray DynamicObjectA;    // +0x70
    HeapArray DynamicBoundsA;  // +0x88
    void Kill();
};

extern "C" void BSDynamicObjectQueryManager_DeferredTasks_Kill(void* self);

// Frees the owner's record arrays.  src: reasoned name
void JobData::Kill()
{
    HeapArray* primary = &DynamicObjectA;
    BSDynamicObjectQueryManager_DeferredTasks_Kill(this);

    if (primary->allocator.data != NULL) {
        primary->allocator.Deallocate();
        primary->base.size = 0;
    }

    HeapArray* secondary = &DynamicBoundsA;
    if (secondary->allocator.data != NULL) {
        secondary->allocator.Deallocate();
        secondary->base.size = 0;
    }
}
}   // namespace ns_BSDynamicObjectQueryManager_JobData_Kill

// @f4 0x1428709d0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_AddFadeNodeToLightTask {
struct PageNode
{
    uint8_t payload[0x2000];
    PageNode* next;
};

struct PagePool;

struct PageList
{
    PageNode* current;
    PageList* sentinel;
    PageNode* first;
    PageNode* recycled;
    uint64_t unk20;
    PageNode* readPage;

    void BSTObjectArena_RemoveHeadPage_AddFadeNodeToLightTask(bool releasePage);
};

void BSTObjectArenaHeapAlloc_Deallocate(PageList* list, PageNode* page);

// Advances past the current page; the page is freed or kept on the recycled list.
void PageList::BSTObjectArena_RemoveHeadPage_AddFadeNodeToLightTask(bool abFreeMemory)
{
    PageNode* page = current;
    PageNode* next = page->next;

    if (page == first)
    {
        sentinel = this;
        unk20 = 0;
        readPage = 0;
        first = 0;
    }
    else
    {
        readPage = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(this, page);
        current = next;
    }
    else
    {
        page->next = recycled;
        PageNode* removed = next;
        std::swap(current, removed);
        recycled = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_AddFadeNodeToLightTask

// @f4 0x142870a50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_RemoveFencedLightsTask {
struct Page
{
    char data[0x1000];
    Page* next;       // 0x1000
};

struct PageList
{
    void BSTObjectArena_RemoveHeadPage_RemoveFencedLightsTask(bool release);

    Page* head;       // 0x00
    PageList* self;   // 0x08
    Page* tail;       // 0x10
    Page* freeList;   // 0x18
    void* field20;              // 0x20
    Page* cursor;     // 0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(PageList* list, Page* page);

void PageList::BSTObjectArena_RemoveHeadPage_RemoveFencedLightsTask(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == tail)
    {
        self = this;
        field20 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(this, page);
        head = next;
    }
    else
    {
        page->next = freeList;
        freeList = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_RemoveFencedLightsTask

// @f4 0x142870ad0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_AddFadeNodeToLightTask {
struct Pool;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x2000];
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
    if (block == 0 || pool->cursor == block->data + 0x2000)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x2008);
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
    pool->cursor = result + 0x10;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_AddFadeNodeToLightTask

// @f4 0x142870b60  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_RemoveFencedLightsTask {
struct Pool;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x1000];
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
    if (block == 0 || pool->cursor == block->data + 0x1000)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x1008);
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
}   // namespace ns_BSTObjectArena_Reserve_RemoveFencedLightsTask

// @f4 0x142870bf0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:97
namespace ns_BSDynamicObjectQueryManager_DeferredTasks_Reset {
template <class T, class Alloc, unsigned N> struct BSTObjectArena : private Alloc {
    struct Page {
        char cBuffer[sizeof(T) * N];
        Page *pNext;
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    char *pCurrAddPos;
    char *pCurrHeadPos;
    unsigned Size;

    __forceinline void ReleaseHeadPage() {
        Page *pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else
            pCurrHeadPos = pNext->cBuffer;
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }
    __forceinline void removeFront() {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= pHead->cBuffer + sizeof(pHead->cBuffer))
            ReleaseHeadPage();
        --Size;
    }
    __forceinline void Reset() {
        while (Size)
            removeFront();
        while (pHead)
            ReleaseHeadPage();
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }
};

class BSDynamicObjectQueryManager {
public:
    struct AddFadeNodeToLightTask {
        void *pFadeNode;
        void *pLight;
    };
    struct RemoveFencedLightsTask {
        void *pFence;
    };
    class DeferredTasks {
    public:
        BSTObjectArena<AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512> AddFadeNodeToLightTaskArena;
        BSTObjectArena<RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512> RemoveFencedLightsTaskArena;
        void Reset();
    };
};

// src: PC_PDB_2019 0x142870bf0
void BSDynamicObjectQueryManager::DeferredTasks::Reset()
{
    AddFadeNodeToLightTaskArena.Reset();
    RemoveFencedLightsTaskArena.Reset();
}
}   // namespace ns_BSDynamicObjectQueryManager_DeferredTasks_Reset

// @f4 0x142870d60  bsshader/visibility/BSDynamicObjectQueryManager.cpp:140
namespace ns_BSDynamicObjectQueryManager_JobData_Reset {
struct JobData {
    char pad00[0x70];
    void* DynamicObjectA_pBuffer;          // 70
    char pad78[8];
    uint32_t DynamicObjectA_iSize;  // 80
    char pad84[4];
    void* DynamicBoundsA_pBuffer;         // 88
    char pad90[8];
    uint32_t DynamicBoundsA_iSize; // 98
    void Reset();
};
void BSDynamicObjectQueryManager_DeferredTasks_Reset(JobData* object);

// Runs BSDynamicObjectQueryManager_DeferredTasks_Reset, then zeroes the counts of the arrays that exist.
void JobData::Reset()
{
    BSDynamicObjectQueryManager_DeferredTasks_Reset(this);
    if (DynamicObjectA_pBuffer) {
        DynamicObjectA_iSize = 0;
    }
    if (DynamicBoundsA_pBuffer) {
        DynamicBoundsA_iSize = 0;
    }
}
}   // namespace ns_BSDynamicObjectQueryManager_JobData_Reset

// @f4 0x142870da0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSPreCulledObjects {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPreCulledObjects_ObjectRecordArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 16  /* sizeof(BSPreCulledObjects::ObjectRecord) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BSPreCulledObjects

// @f4 0x142870de0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSDynamicObjectQueryManager {
struct BSDynamicObjectQueryManager_QueryData;  // BSDynamicObjectQueryManager::QueryData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>
struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSDynamicObjectQueryManager_QueryDataArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 40  /* sizeof(BSDynamicObjectQueryManager::QueryData) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BSDynamicObjectQueryManager

// @f4 0x142870e20  bscore/BSTArray.inl:451
namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_SetAllocSize {
struct Umbra_Vector3;  // Umbra::Vector3
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void Umbra_Vector3Array::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace ns_BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142b4d250  bsshader/visibility/BSDynamicObjectQueryManager.cpp:204
namespace ns_init_BSDynamicObjectQueryManager_Data {
// init_BSDynamicObjectQueryManager_Data: static initialiser for a global pair of arrays: sets up both arrays' allocator
// and count parts and schedules the pair's destruction at exit.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);
void atexit_BSDynamicObjectQueryManager_Data();
int atexit_atonexit(void (*a_function)());

struct GlobalArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct GlobalArrayPair
{
    GlobalArray first;
    GlobalArray second;
};

extern GlobalArrayPair BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer;

int init_BSDynamicObjectQueryManager_Data()
{
    BSTArrayHeapAllocator_ctor(&BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer.first.allocator);
    BSTArrayBase_ctor(&BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer.first.base);
    BSTArrayHeapAllocator_ctor(&BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer.second.allocator);
    BSTArrayBase_ctor(&BSDynamicObjectQueryManager_Data_DynamicObjectA_pBuffer.second.base);
    return atexit_atonexit(atexit_BSDynamicObjectQueryManager_Data);
}
}   // namespace ns_init_BSDynamicObjectQueryManager_Data

// @f4 0x142b4d2a0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:187
namespace ns_init_BSDynamicObjectQueryManager_FinishedEvent {
extern "C" __declspec(dllimport) void* CreateEventA(void* security, int manualReset,
                                                   int initialState, const char* name);

extern void* BSDynamicObjectQueryManager_FinishedEvent;
void atexit_BSDynamicObjectQueryManager_FinishedEvent();
int atexit_atonexit(void (*cleanup)());

int init_BSDynamicObjectQueryManager_FinishedEvent()
{
    BSDynamicObjectQueryManager_FinishedEvent = CreateEventA(0, 0, 0, 0);
    return atexit_atonexit(atexit_BSDynamicObjectQueryManager_FinishedEvent);
}
}   // namespace ns_init_BSDynamicObjectQueryManager_FinishedEvent

// @f4 0x142b4d2d0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:205
namespace ns_init_BSDynamicObjectQueryManager_JobDataA {
// src: PC_PDB_2019 0x142b4d2d0

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAlloc);
extern void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern void atexit_BSDynamicObjectQueryManager_JobDataA();
extern int atexit_atonexit(void (*apFunc)());

struct JobArena
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t uiSize;

    void Init()
    {
        pHead = 0;
        ppTail = &pHead;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        uiSize = 0;
    }
};

struct JobArray
{
    BSTArrayHeapAllocator Allocator;
    BSTArrayBase Base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&Allocator);
        BSTArrayBase_ctor(&Base);
    }
};

struct JobData
{
    JobArena RecordArena;
    JobArena ObjectArena;
    JobArray RecordA;
    JobArray PointA;

    void Init()
    {
        RecordArena.Init();
        ObjectArena.Init();
        RecordA.Init();
        PointA.Init();
    }
};

extern JobData BSDynamicObjectQueryManager_JobDataA[3];

int init_BSDynamicObjectQueryManager_JobDataA()
{
    JobData* pJob = BSDynamicObjectQueryManager_JobDataA;
    for (int i = 2; i >= 0; --i)
    {
        pJob->Init();
        ++pJob;
    }
    return atexit_atonexit(&atexit_BSDynamicObjectQueryManager_JobDataA);
}
}   // namespace ns_init_BSDynamicObjectQueryManager_JobDataA

// @f4 0x142b4d380  bsshader/visibility/BSDynamicObjectQueryManager.cpp:22
class BSFixedString;

extern BSFixedString JobListNameC_BSDynamicObjectQueryManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSDynamicObjectQueryManager_JobListNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSDynamicObjectQueryManagerFixedString()
{
    BSFixedString_ctor_char(&JobListNameC_BSDynamicObjectQueryManager, "BSDynamicObjectQueryManager");
    atexit_atonexit(atexit_BSDynamicObjectQueryManager_JobListNameC);
}

// @f4 0x142b4d3b0  bsshader/visibility/BSDynamicObjectQueryManager.cpp:201
namespace ns_init_BSDynamicObjectQueryManager_QueriesA {
struct GlobalObject;
extern GlobalObject BSDynamicObjectQueryManager_QueriesA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_BSDynamicObjectQueryManager_QueriesA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSDynamicObjectQueryManager_QueriesA()
{
    BSTArrayBase_ctor(&BSDynamicObjectQueryManager_QueriesA_iSize);
    return atexit_atonexit(atexit_BSDynamicObjectQueryManager_QueriesA);
}
}   // namespace ns_init_BSDynamicObjectQueryManager_QueriesA

// @f4 0x142c0a460
namespace ns_atexit_BSDynamicObjectQueryManager_Data {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDynamicObjectQueryManager_Data;
void BSDynamicObjectQueryManager_JobData_dtor(void *object);

void atexit_BSDynamicObjectQueryManager_Data() { BSDynamicObjectQueryManager_JobData_dtor(&BSDynamicObjectQueryManager_Data); }
}   // namespace ns_atexit_BSDynamicObjectQueryManager_Data

// @f4 0x142c0a470
namespace ns_atexit_BSDynamicObjectQueryManager_FinishedEvent {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* BSDynamicObjectQueryManager_FinishedEvent;

void atexit_BSDynamicObjectQueryManager_FinishedEvent()
{
    CloseHandle(BSDynamicObjectQueryManager_FinishedEvent);
}
}   // namespace ns_atexit_BSDynamicObjectQueryManager_FinishedEvent

// @f4 0x142c0a480
namespace ns_atexit_BSDynamicObjectQueryManager_JobDataA {
struct QueuePage;
struct QueuePagePool;

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** nextLink;
    QueuePage* lastPage;
    QueuePagePool* pagePool;
    void* writeCursor;
    void* readCursor;
    uint32_t count;
};

struct ArrayStorage
{
    void* entries;
    size_t capacity;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

struct Array
{
    ArrayStorage storage;
    uint32_t count;

    template<void (*Erase)(Array*, uint32_t, uint32_t)>
    void Dispose()
    {
        if (storage.entries)
        {
            Erase(this, 0, count);
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

void BSTArray_DestructItems_BSPreCulledObjects(Array* array, uint32_t first, uint32_t count);
void BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_DestructItems(Array* array, uint32_t first, uint32_t count);
void BSTObjectArena_dtor_AddFadeNodeToLightTask(PagedQueue* queue);
void BSTObjectArena_dtor_RemoveFencedLightsTask(PagedQueue* queue);

struct QueueGroup
{
    PagedQueue wideRecords;
    PagedQueue narrowRecords;
    Array pending;
    Array completed;
};

static const int32_t queueGroupCount = 3;
extern QueueGroup BSDynamicObjectQueryManager_JobDataA[queueGroupCount];

void atexit_BSDynamicObjectQueryManager_JobDataA()
{
    int32_t remaining = queueGroupCount - 1;
    QueueGroup* group = BSDynamicObjectQueryManager_JobDataA + queueGroupCount;
    do
    {
        --group;
        group->completed.Dispose<BSTArray_Umbra_Vector3_BSTArrayHeapAllocator_DestructItems>();
        group->pending.Dispose<BSTArray_DestructItems_BSPreCulledObjects>();
        BSTObjectArena_dtor_RemoveFencedLightsTask(&group->narrowRecords);
        BSTObjectArena_dtor_AddFadeNodeToLightTask(&group->wideRecords);
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSDynamicObjectQueryManager_JobDataA

// @f4 0x142c0a540
namespace ns_atexit_BSDynamicObjectQueryManager_JobListNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JobListNameC_BSDynamicObjectQueryManager;
void BSFixedString_dtor(void *object);

void atexit_BSDynamicObjectQueryManager_JobListNameC() { BSFixedString_dtor(&JobListNameC_BSDynamicObjectQueryManager); }
}   // namespace ns_atexit_BSDynamicObjectQueryManager_JobListNameC

// @f4 0x142c0a550
namespace ns_atexit_BSDynamicObjectQueryManager_QueriesA {
extern int BSDynamicObjectQueryManager_QueriesA_iSize;
extern unsigned char BSDynamicObjectQueryManager_QueriesA[];
extern void* BSDynamicObjectQueryManager_QueriesA_pBuffer;
void BSTArrayBase_dtor(void*);
void BSScrapArrayAllocator_Deallocate(void*);
void BSTArray_DestructItems_BSDynamicObjectQueryManager(void*, int, int);

void atexit_BSDynamicObjectQueryManager_QueriesA()
{
    if (BSDynamicObjectQueryManager_QueriesA_pBuffer != 0)
    {
        BSTArray_DestructItems_BSDynamicObjectQueryManager(BSDynamicObjectQueryManager_QueriesA, 0, BSDynamicObjectQueryManager_QueriesA_iSize);
        BSScrapArrayAllocator_Deallocate(BSDynamicObjectQueryManager_QueriesA);
        BSDynamicObjectQueryManager_QueriesA_iSize = 0;
    }
    BSTArrayBase_dtor(&BSDynamicObjectQueryManager_QueriesA_iSize);
}
}   // namespace ns_atexit_BSDynamicObjectQueryManager_QueriesA
