// Functions of bsshader/BSMTAManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include <stdlib.h>

// @f4 0x142860570  bsshader/BSMTAManager.cpp:313
namespace ns_BSMTAManager_SetEnabled {
// mov byte ptr [rip -> BSMTAManager_Enabled], cl. // src: reasoned name

extern "C" { extern unsigned char BSMTAManager_Enabled; }

void BSMTAManager_SetEnabled(bool aEnabled)
{
    BSMTAManager_Enabled = aEnabled;
}
}   // namespace ns_BSMTAManager_SetEnabled

// @f4 0x142860580  bsshader/BSMTAManager.cpp:322
namespace ns_BSMTAManager_QEnabled {
extern uint8_t BSMTAManager_Enabled;

uint32_t BSMTAManager_QEnabled()
{
    return BSMTAManager_Enabled;
}
}   // namespace ns_BSMTAManager_QEnabled

// @f4 0x142860590  bsshader/BSMTAManager.cpp:340
namespace ns_BSMTAManager_QIsCollecting {
extern uint32_t BSMTAManager_Mode;

bool BSMTAManager_QIsCollecting()
{
    return BSMTAManager_Mode == 1;
}
}   // namespace ns_BSMTAManager_QIsCollecting

// @f4 0x1428605b0  bsshader/BSMTAManager.cpp:349
extern uint32_t BSMTAManager_Mode;

bool BSMTAManager_QIsExecuting()
{
    return BSMTAManager_Mode == 2;
}

// @f4 0x1428605d0  bsshader/BSMTAManager.cpp:358
namespace ns_BSMTAManager_QIsIdle {
extern int32_t BSMTAManager_Mode;

// True when the global at 0x146723a44 is zero.
bool BSMTAManager_QIsIdle()
{
    return BSMTAManager_Mode == 0;
}
}   // namespace ns_BSMTAManager_QIsIdle

// @f4 0x1428605f0  bsshader/BSMTAManager.cpp:368
namespace ns_BSMTAManager_GetHasAlphaGroup {
// src: PC_PDB_2019 0x1428605f0
// BSMTAManager::GetHasAlphaGroup (BSShader/BSMTAManager.cpp): without deferred registration a geometry group has
// alpha geometry when it holds anything; otherwise look for a queued object registration into that group.

class BSBatchRenderer
{
public:
    // src: PC_PDB_2019 (BSBatchRenderer::GeometryGroup, reduced)
    class GeometryGroup
    {
    public:
        BSBatchRenderer* pBatchRenderer;    // 00
        void* PassList[2];                  // 08
        float fDepth;                       // 18
        unsigned int uiCount;               // 1C
        unsigned char ucFlags;              // 20
        unsigned char ucGroup;              // 21
    };
};

class BSGeometry;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

namespace BSMTAManager
{
    // src: PC_PDB_2019 (BSMTAManager::RegisterObjectTask: BSTArray<...>::Add<BSGeometry*, int, GeometryGroup*, bool>)
    class RegisterObjectTask
    {
    public:
        BSGeometry* pGeometry;                              // 00
        int iGroup;                                         // 08
        BSBatchRenderer::GeometryGroup* pGeometryGroup;     // 10
        bool bAlpha;                                        // 18
        void* pResults[3];                                  // 20
    };

    bool GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup);
}

extern int BSMTAManager_Mode;
extern BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator> BSMTAManager_RegisterObjectTasksA;

bool BSMTAManager::GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup)
{
    bool bFound = false;
    if (!BSMTAManager_Mode)
    {
        bFound = apAlphaGroup->uiCount > 0;
    }
    else
    {
        for (uint32_t i = 0; i < BSMTAManager_RegisterObjectTasksA.GetSize() && !bFound; ++i)
            bFound = BSMTAManager_RegisterObjectTasksA[i].pGeometryGroup == apAlphaGroup;
    }
    return bFound;
}
}   // namespace ns_BSMTAManager_GetHasAlphaGroup

// @f4 0x1428608f0  bsshader/BSMTAManager.cpp:656
namespace ns_BSMTAManager_BeginAccumulation {
extern uint64_t BSMTAManager_pAccumulator;
extern unsigned char BSMTAManager_Data[];
extern __declspec(thread) uint64_t BSMTAManager_pJobDataTLS;
extern uint32_t BSMTAManager_Mode;

void BSMTAManager_BeginAccumulation(uint64_t apAccumulator)
{
    BSMTAManager_pAccumulator = apAccumulator;
    BSMTAManager_pJobDataTLS = reinterpret_cast<uintptr_t>(BSMTAManager_Data);
    BSMTAManager_Mode = 1;
}
}   // namespace ns_BSMTAManager_BeginAccumulation

// @f4 0x142860930  bsshader/BSMTAManager.cpp:668
namespace ns_BSMTAManager_EndAccumulation {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct HandleSlot {
    void* handle;
    uint8_t pad08[0x30];
};

struct Worker {
    uint8_t pad00[0x30];
    void* handle;
};

extern uint32_t BSMTAManager_Mode;
extern void* BSMTAManager_pJobList;
extern void** BSMTAManager_CalculateBoneMatricesTasksA;
extern uint32_t BSMTAManager_CalculateBoneMatricesTasksA_iSize;
extern Worker BSMTAManager_JobDataA[3];
extern HandleSlot BSMTAManager_JobDataA_0_FinishedEvent_hEvent[3];
extern uint8_t BSMTAManager_Data[];
extern uint8_t BSGraphics_gRenderer[];

void BSGraphics_Utility_CalculateBoneMatrices(void* item);
void BSJobs_JobList_AddJob(void* pool, void (*job)(), Worker* worker, int flag);
void BSJobs_JobList_Submit(void* pool, int a, int b);
void BSJobs_JobList_Wait(void* pool);
void BSMTAManager_JobFunc();
void BSMTAManager_RegisterObjects(void* data);
bool BSGraphics_Renderer_TryUnlockForDebugGeometry(void* data);
void BSGraphics_Renderer_LockForDebugGeometry(void* data);
void BSMTAManager_ExecuteDeferredTasks();
void BSMTAManager_Reset();

void BSMTAManager_EndAccumulation()
{
    BSMTAManager_Mode = 2;
    for (uint32_t i = 0; i < BSMTAManager_CalculateBoneMatricesTasksA_iSize; ++i)
        BSGraphics_Utility_CalculateBoneMatrices(BSMTAManager_CalculateBoneMatricesTasksA[i]);
    Worker* worker = BSMTAManager_JobDataA;
    for (size_t n = 3; n; --n) {
        BSJobs_JobList_AddJob(BSMTAManager_pJobList, BSMTAManager_JobFunc, worker, 0);
        ++worker;
    }
    BSJobs_JobList_Submit(BSMTAManager_pJobList, 0, 0);
    BSMTAManager_RegisterObjects(BSMTAManager_Data);
    bool locked = BSGraphics_Renderer_TryUnlockForDebugGeometry(BSGraphics_gRenderer);
    HandleSlot* slot = BSMTAManager_JobDataA_0_FinishedEvent_hEvent;
    for (size_t n = 3; n; --n) {
        WaitForSingleObjectEx(slot->handle, 0xffffffff, 0);
        ++slot;
    }
    BSJobs_JobList_Wait(BSMTAManager_pJobList);
    if (locked)
        BSGraphics_Renderer_LockForDebugGeometry(BSGraphics_gRenderer);
    BSMTAManager_Mode = 3;
    BSMTAManager_ExecuteDeferredTasks();
    BSMTAManager_Reset();
    BSMTAManager_Mode = 0;
}
}   // namespace ns_BSMTAManager_EndAccumulation

// @f4 0x142860a60  bsshader/BSMTAManager.cpp:508
namespace ns_BSMTAManager_RegisterObject {
class BSGeometry {
public:
    struct RendererData {
        unsigned char rendererState[8];
        unsigned int refCount;
    };

    unsigned char geometryState[0x140];
    RendererData* rendererData;
    unsigned char registrationState[0x11];
    bool registered;
};

class BSBatchRenderer {
public:
    class GeometryGroup;
};

namespace BSMTAManager {
class RegisterObjectTask;
void RegisterObject(BSGeometry* geometry);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }

    void Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1)) {
            T* element = static_cast<T*>(data) + index;
            if (element)
                new (element) T(value);
        }
    }

    template <class A, class B, class C, class D>
    unsigned int Add(A first, B second, C third, D fourth);
};

extern BSTArray<BSGeometry*> BSMTAManager_CalculateBoneMatricesTasksA;
extern BSTArray<BSMTAManager::RegisterObjectTask> BSMTAManager_RegisterObjectTasksA;
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) BSBatchRenderer::GeometryGroup* BSBatchRenderer_pCurrentAlphaGroup;

// src: PC_PDB_2019 0x142860a60
void BSMTAManager::RegisterObject(BSGeometry* apGeometry) {
    if (!apGeometry->registered) {
        BSGeometry::RendererData* rendererData = apGeometry->rendererData;
        if (rendererData && rendererData->refCount > 1) {
            const unsigned int count = BSMTAManager_CalculateBoneMatricesTasksA.GetSize();
            unsigned int index = static_cast<unsigned int>(-1);
            for (unsigned int i = 0; i < count && index == static_cast<unsigned int>(-1); ++i) {
                if (BSMTAManager_CalculateBoneMatricesTasksA.GetData()[i]->rendererData == rendererData)
                    index = i;
            }
            if (index == static_cast<unsigned int>(-1))
                BSMTAManager_CalculateBoneMatricesTasksA.Add(apGeometry);
        }
        BSMTAManager_RegisterObjectTasksA.Add(apGeometry, BSBatchRenderer_iGroupingAlphas, BSBatchRenderer_pCurrentAlphaGroup, BSBatchRenderer_bAlphaGroupZPrePass);
        apGeometry->registered = true;
    }
}
}   // namespace ns_BSMTAManager_RegisterObject

// @f4 0x142860b80  bsshader/BSMTAManager.cpp:536
namespace ns_BSMTAManager_DeferRegisterBatchRendererPass {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern __declspec(thread) uint64_t BSMTAManager_pJobDataTLS;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

uint64_t BSMTAManager_DeferRegisterBatchRendererPass(uint64_t apBatchRenderer, uint64_t apRenderPass)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value461 = BSMTAManager_pJobDataTLS;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(value461 + 0x8);
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    localState1.value2 = value461;
    const uint64_t callResult861 = BSTArrayBase_AddUninitialized(value461 + 0x10, reinterpret_cast<uintptr_t>(&localState1), value621, 16);
    if (static_cast<uint32_t>(callResult861) == 0xffffffffu) {
        return callResult861;
    } else {
        const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(value461);
        if (!(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) == 0)) {
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021)) = apBatchRenderer;
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) + 0x8) = apRenderPass;
        }
        return ((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021);
    }
}
}   // namespace ns_BSMTAManager_DeferRegisterBatchRendererPass

// @f4 0x142860c10  bsshader/BSMTAManager.cpp:549
// Forward declarations of game types (private types not in shared headers; Q5 flagged but accepted)
struct BSBatchRenderer;
struct BSRenderPass;
struct BSBatchRenderer_GeometryGroup;
enum BSBatchRenderer_GEOMETRY_GROUP_ENUM : unsigned int;

// TLS index for BSMTAManager thread-local block
extern unsigned tls_index;

// Thread-local BSMTAManager data at .tls offset 0x1550
// (pointer to the BSTArray; the original adds 0x18 to get the array base)
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;

// BSTArray::Add template specialization (callee)
extern "C" void __fastcall BSTArray_Add_RegisterGeometryGroupPassTask(
    void* arrThis,
    BSBatchRenderer* apBatchRenderer,
    BSRenderPass* apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup* apGeometryGroup,
    bool aAddToFront);

// BSMTAManager_DeferRegisterGeometryGroupPass: 73 bytes
// BSMTAManager::DeferRegisterGeometryGroupPass  // src: PDB 1.10.155
void __fastcall BSMTAManager_DeferRegisterGeometryGroupPass(
    BSBatchRenderer *apBatchRenderer,
    BSRenderPass *apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup *apGeometryGroup,
    bool aAddToFront)
{
    // Access TLS variable; compiler emits: load _tls_index, load gs:[0x58], index TlsSlots, load variable
    void* p = BSMTAManager_pJobDataTLS;
    void* arr = (char*)p + 0x18;

    BSTArray_Add_RegisterGeometryGroupPassTask(arr, apBatchRenderer, apRenderPass, aGroup, apGeometryGroup, aAddToFront);
}

// @f4 0x142860d70  bsshader/BSMTAManager.cpp:417
namespace ns_BSMTAManager_CalculateBoneMatrices {
extern void** BSMTAManager_CalculateBoneMatricesTasksA;
extern uint32_t BSMTAManager_CalculateBoneMatricesTasksA_iSize;
void BSGraphics_Utility_CalculateBoneMatrices(void* entry);

// Runs BSGraphics_Utility_CalculateBoneMatrices on every entry of the array at 0x146723a80.
void BSMTAManager_CalculateBoneMatrices()
{
    for (uint32_t i = 0; i < BSMTAManager_CalculateBoneMatricesTasksA_iSize; ++i) {
        BSGraphics_Utility_CalculateBoneMatrices(BSMTAManager_CalculateBoneMatricesTasksA[i]);
    }
}
}   // namespace ns_BSMTAManager_CalculateBoneMatrices

// @f4 0x142860db0  bsshader/BSMTAManager.cpp:429
namespace ns_BSMTAManager_ExecuteDeferredTasks {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    int32_t saved;
};


class BSRenderPass;
class BSBatchRenderer {
public:
    class GeometryGroup;
    enum GEOMETRY_GROUP_ENUM { GG_DUMMY };
    void RegisterPass(BSRenderPass* pass);
    void RegisterGeometryGroupPass(BSRenderPass* pass, GEOMETRY_GROUP_ENUM group, GeometryGroup* geom, bool flag);
    char pad[0x159];
    bool deferredFlag;
};
struct PassEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; };
struct GroupEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; BSBatchRenderer::GeometryGroup* geom; BSBatchRenderer::GEOMETRY_GROUP_ENUM group; bool flag; };
struct PassArray_x { PassEntry_x* data; };
struct GroupArray_x { char pad[0x18]; GroupEntry_x* data; };
struct Lists_x { PassEntry_x* passes; char pad[0x10]; GroupEntry_x* groups; };
struct Slot_x {
    BSBatchRenderer* batch;
    char pad[0x20 - 8];
    Lists_x* lists;
    unsigned int passStart;
    unsigned int passCount;
    unsigned int groupStart;
    unsigned int groupCount;
};

extern Slot_x* BSMTAManager_RegisterObjectTasksA;
extern unsigned int BSMTAManager_RegisterObjectTasksA_iSize;

void BSMTAManager_ExecuteDeferredTasks()
{
    MemoryContextScope scope(0x1e);
    for (unsigned int i = 0; i < BSMTAManager_RegisterObjectTasksA_iSize; ++i) {
        Slot_x* s = &BSMTAManager_RegisterObjectTasksA[i];
        for (unsigned int j = 0; j < s->passCount; ++j) {
            PassEntry_x* e = &s->lists->passes[s->passStart + j];
            e->renderer->RegisterPass(e->pass);
        }
        for (unsigned int j = 0; j < s->groupCount; ++j) {
            GroupEntry_x* e = &s->lists->groups[s->groupStart + j];
            e->renderer->RegisterGeometryGroupPass(e->pass, e->group, e->geom, e->flag);
        }
        s->batch->deferredFlag = false;
    }
    scope.Restore();
}
}   // namespace ns_BSMTAManager_ExecuteDeferredTasks

// @f4 0x142860ec0  bsshader/BSMTAManager.cpp:478
namespace ns_BSMTAManager_Reset {
struct ResetArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear() {
        if (data) {
            size = 0;
        }
    }
};

struct PassArrays {
    ResetArray first;
    ResetArray second;
    uint64_t unk30;
};

extern ResetArray BSMTAManager_pAccumulator;
extern ResetArray BSMTAManager_RegisterObjectTasksA;
extern ResetArray BSMTAManager_CalculateBoneMatricesTasksA;
extern PassArrays BSMTAManager_JobDataA[3];
extern ResetArray BSMTAManager_Data;
extern ResetArray BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer;
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;

namespace BSMTAManager {
// src: PC_PDB_2019 0x142860ec0
void Reset() {
    for (uint32_t i = 0; i < 3; ++i) {
        PassArrays& pass = BSMTAManager_JobDataA[i];
        pass.first.Clear();
        pass.second.Clear();
    }
    BSMTAManager_Data.Clear();
    BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer.Clear();
    BSMTAManager_pAccumulator.size = 0;
    BSMTAManager_pAccumulator.data = 0;
    BSMTAManager_RegisterObjectTasksA.Clear();
    BSMTAManager_CalculateBoneMatricesTasksA.Clear();
    BSMTAManager_pJobDataTLS = 0;
}
}
}   // namespace ns_BSMTAManager_Reset

// @f4 0x142860f80  bsshader/BSMTAManager.cpp:498
namespace ns_BSMTAManager_HasSharedSkinInstance {
struct Instance {
    char pad00[8];
    uint32_t m_uiRefCount;  // 08
};
struct BSGeometry {
    char pad00[0x140];
    Instance* spSkinInstance;  // 140
};

// True when the inner object (+0x140) has more than one entry.
bool BSMTAManager_HasSharedSkinInstance(const BSGeometry& arGeometry)
{
    Instance* inner = arGeometry.spSkinInstance;
    if (inner && inner->m_uiRefCount > 1) {
        return true;
    }
    return false;
}
}   // namespace ns_BSMTAManager_HasSharedSkinInstance

// @f4 0x142860fa0  bsshader/BSMTAManager.cpp:558
namespace ns_BSMTAManager_JobFunc {
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;
struct Object {
    char pad00[0x30];
    HANDLE done;  // 30
};
void BSMTAManager_RegisterObjects(Object* object);

// Runs BSMTAManager_RegisterObjects with the object published as this thread's current one, then signals its event.
void BSMTAManager_JobFunc(Object* apData)
{
    BSMTAManager_pJobDataTLS = apData;
    BSMTAManager_RegisterObjects(apData);
    BSMTAManager_pJobDataTLS = 0;
    SetEvent(apData->done);
}
}   // namespace ns_BSMTAManager_JobFunc

// @f4 0x142861000  bsshader/BSMTAManager.cpp:622
namespace ns_BSMTAManager_SubmitJobs {
struct Job {
    char data[0x38];
};
extern void* BSMTAManager_pJobList;
extern Job BSMTAManager_JobDataA[3];
void BSMTAManager_JobFunc(void* job);
void BSJobs_JobList_AddJob(void* pool, void (*run)(void* job), Job* job, void* extra);
void BSJobs_JobList_Submit(void* pool, void* a, void* b);

// Queues the three jobs at 0x146723aa0 on the pool at 0x146723a48, then runs it (BSJobs_JobList_Submit).
void BSMTAManager_SubmitJobs()
{
    Job* job = BSMTAManager_JobDataA;
    for (size_t n = 3; n; --n) {
        BSJobs_JobList_AddJob(BSMTAManager_pJobList, BSMTAManager_JobFunc, job, 0);
        ++job;
    }
    BSJobs_JobList_Submit(BSMTAManager_pJobList, 0, 0);
}
}   // namespace ns_BSMTAManager_SubmitJobs

// @f4 0x142861070  bsshader/BSMTAManager.cpp:635
namespace ns_BSMTAManager_WaitForJobs {
extern "C" bool BSGraphics_Renderer_TryUnlockForDebugGeometry(char* self);
extern "C" void BSGraphics_Renderer_LockForDebugGeometry(char* self);
extern "C" void BSJobs_JobList_Wait(void* handle);
extern "C" void* imp_WaitForSingleObjectEx;
extern "C" void* BSMTAManager_JobDataA_0_FinishedEvent_hEvent;
extern "C" void* BSMTAManager_pJobList;

extern "C" char BSGraphics_gRenderer;

extern "C" void BSMTAManager_WaitForJobs()
{
    bool flag = BSGraphics_Renderer_TryUnlockForDebugGeometry(&BSGraphics_gRenderer);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(&BSMTAManager_JobDataA_0_FinishedEvent_hEvent);
    uint64_t count = 3;
    do {
        void* handle = *reinterpret_cast<void**>(rbx);
        reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(handle, 0xFFFFFFFFU, 0);
        rbx += 0x38;
        --count;
    } while (count != 0);
    BSJobs_JobList_Wait(BSMTAManager_pJobList);
    if (flag) {
        BSGraphics_Renderer_LockForDebugGeometry(&BSGraphics_gRenderer);
    }
}
}   // namespace ns_BSMTAManager_WaitForJobs

// @f4 0x1428610f0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_RegisterBatchRendererPassTask {
// A pair of pointers, the item type of the array below.
struct PointerPair {
    void* first;
    void* second;
};

// A BSTArray of pointer pairs on the heap allocator.
struct PointerPairArray : BSTArrayHeapAllocator {
    BSTArrayBase base;

    uint32_t Add(const PointerPair& a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(PointerPair));
        if (index != 0xFFFFFFFF)
            new (&static_cast<PointerPair*>(data)[index]) PointerPair(a_item);
        return index;
    }

    uint32_t BSTArray_Add_RegisterBatchRendererPassTask(void* a_first, void* a_second);
};

// Appends the pair (a_first, a_second); returns its index, or -1 when the array could not grow.
uint32_t PointerPairArray::BSTArray_Add_RegisterBatchRendererPassTask(void* aP0, void* aP1)
{
    PointerPair item;
    item.second = aP1;
    item.first = aP0;
    return Add(item);
}
}   // namespace ns_BSTArray_Add_RegisterBatchRendererPassTask

// @f4 0x142861160  bscore/BSTArray.inl:677
namespace ns_BSTArray_Add_RegisterGeometryGroupPassTask {
struct Entry {
    void* a;
    void* b;
    void* c;
    uint32_t d;
    uint8_t e;

    Entry(void* a_, void* b_, void* c_, uint32_t d_, uint8_t e_)
        : a(a_), b(b_), c(c_), d(d_), e(e_) {}
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(void* a, void* b, uint32_t d, void* c, uint8_t e);
};

uint32_t EntryArray::Add(void* aP0, void* aP1, uint32_t aP2, void* aP3, uint8_t aP4)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x20);
    if (index != 0xFFFFFFFF) {
        void* slot = (uint8_t*)data + (uint64_t)index * 0x20;
        new (slot) Entry(aP0, aP1, aP3, aP2, aP4);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_RegisterGeometryGroupPassTask

// @f4 0x1428611f0  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_RegisterObjectTask {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x7];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

unsigned int BSTArray_Add_RegisterObjectTask(Object* apThis, unsigned __int64 aP0, unsigned int aP1, unsigned __int64 aP2, unsigned char aP3)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x38);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = aP0;
	v1->u8 = (unsigned int)aP1;
	v1->u18 = (unsigned char)((unsigned char)aP3);
	v1->u10 = aP2;
	v1->u20 = 0;
	v1->u28 = 0;
	v1->u30 = 0;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_RegisterObjectTask

// @f4 0x142861280  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSMTAManager_CalculateBoneMatricesTask_BSTArrayHeapAllocator {
// Record identified by the 64-bit key at +0x140.
struct Record
{
    uint64_t GetKey() const { return *reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(this) + 0x140); }
};

struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(Record* const& record) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<Record**>(data)[i]->GetKey() == record->GetKey())
                index = i;
        }
        return index;
    }

    uint32_t Append(Record* const& record)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Record*));
        if (index != 0xFFFFFFFF)
            new (static_cast<Record**>(data) + index) Record*(record);
        return index;
    }

    uint32_t AddUnique_BSMTAManager_CalculateBoneMatricesTask_BSTArrayHeapAllocator(Record* const& record);
};

// Returns the index of the record with the same key, appending the record when there is none.
uint32_t RecordArray::AddUnique_BSMTAManager_CalculateBoneMatricesTask_BSTArrayHeapAllocator(Record* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF)
        index = Append(arValue);
    return index;
}
}   // namespace ns_AddUnique_BSMTAManager_CalculateBoneMatricesTask_BSTArrayHeapAllocator

// @f4 0x142861440  bscore/bstarrayalg.h:197
namespace ns_Find_BSMTAManager_CalculateBoneMatricesTask_ArrayEqualFunctor {
struct Object
{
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    Object* unk140;
};

struct Array
{
    Object** items;
    uint64_t unk08;
    uint32_t size;
};

uint32_t Find_BSMTAManager_CalculateBoneMatricesTask_ArrayEqualFunctor(Array* arArray, Object** arValue, uint32_t aiStartIndex)
{
    uint32_t found = UINT32_MAX;
    uint32_t index = aiStartIndex;
    while (index < arArray->size && found == UINT32_MAX)
    {
        Object* item = arArray->items[index];
        if (item->unk140 == (*arValue)->unk140)
            found = index;
        ++index;
    }
    return found;
}
}   // namespace ns_Find_BSMTAManager_CalculateBoneMatricesTask_ArrayEqualFunctor

// @f4 0x1428614a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSMTAManager_CalculateBoneMatricesTask_BSTArray {
struct Object
{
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    void* unk140;
};

struct Array
{
    Object** items;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

uint32_t Find_BSMTAManager_CalculateBoneMatricesTask_BSTArray(Array* arArray, Object** arValue)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < arArray->size && found == UINT32_MAX; ++i)
    {
        Object* item = arArray->items[i];
        if (item->unk140 == (*arValue)->unk140)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_BSMTAManager_CalculateBoneMatricesTask_BSTArray

// @f4 0x142861500  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CalculateBoneMatricesTask {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_CalculateBoneMatricesTask: construct the array allocator and base, then return it.
void* BSTArray_ctor_CalculateBoneMatricesTask(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_CalculateBoneMatricesTask

// @f4 0x142861520  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_RegisterBatchRendererPassTask {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_RegisterBatchRendererPassTask: construct the array allocator and base, then return it.
void* BSTArray_ctor_RegisterBatchRendererPassTask(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_RegisterBatchRendererPassTask

// @f4 0x142861540  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_RegisterGeometryGroupPassTask {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_RegisterGeometryGroupPassTask: construct the array allocator and base, then return it.
void* BSTArray_ctor_RegisterGeometryGroupPassTask(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_RegisterGeometryGroupPassTask

// @f4 0x142861560  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_ctor

// @f4 0x142861590  bsshader/BSMTAManager.cpp:242
namespace ns_BSMTAManager_JobData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

namespace BSMTAManager {
// The jobs of one render thread.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class JobData {
public:
    JobData();

    BSTArray jobs;
    BSTArray done;
    void* event;
};

// src: modding community (Buffout 4 PDB)
JobData::JobData() : event(CreateEventA(0, 0, 0, 0))
{
}
}
}   // namespace ns_BSMTAManager_JobData_ctor

// @f4 0x142861640  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CalculateBoneMatricesTask {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_CalculateBoneMatricesTask();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_CalculateBoneMatricesTaskArray::BSTArray_dtor_CalculateBoneMatricesTask()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_CalculateBoneMatricesTask

// @f4 0x142861680  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_RegisterBatchRendererPassTask {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RegisterBatchRendererPassTask();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterBatchRendererPassTaskArray::BSTArray_dtor_RegisterBatchRendererPassTask()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RegisterBatchRendererPassTask

// @f4 0x1428616c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_RegisterGeometryGroupPassTask {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RegisterGeometryGroupPassTask();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterGeometryGroupPassTaskArray::BSTArray_dtor_RegisterGeometryGroupPassTask()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RegisterGeometryGroupPassTask

// @f4 0x142861700  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_dtor {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterObjectTaskArray::BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_dtor

// @f4 0x142861740
namespace ns_BSMTAManager_JobData_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void BSMTAManager_JobData_dtor(int64_t *self)
{
  CloseHandle((void *)(self[6]));
  if (self[3] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 3));
    *(uint32_t *)(self + 5) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 5));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 3));
  if (*self != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSMTAManager_JobData_dtor

// @f4 0x142861840  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_CalculateBoneMatricesTask {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_CalculateBoneMatricesTask(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_CalculateBoneMatricesTask(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CalculateBoneMatricesTask

// @f4 0x1428618a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CalculateBoneMatricesTask {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_CalculateBoneMatricesTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSMTAManager::CalculateBoneMatricesTask) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CalculateBoneMatricesTask

// @f4 0x1428618e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RegisterBatchRendererPassTask {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterBatchRendererPassTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSMTAManager::RegisterBatchRendererPassTask) */);
}
}   // namespace ns_BSTArray_AddUninitialized_RegisterBatchRendererPassTask

// @f4 0x142861920  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RegisterGeometryGroupPassTask {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterGeometryGroupPassTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSMTAManager::RegisterGeometryGroupPassTask) */);
}
}   // namespace ns_BSTArray_AddUninitialized_RegisterGeometryGroupPassTask

// @f4 0x142861960  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RegisterObjectTask {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterObjectTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSMTAManager::RegisterObjectTask) */);
}
}   // namespace ns_BSTArray_AddUninitialized_RegisterObjectTask

// @f4 0x1428619a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CalculateBoneMatricesTask {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_CalculateBoneMatricesTaskArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CalculateBoneMatricesTask

// @f4 0x1428619d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_RegisterBatchRendererPassTask {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterBatchRendererPassTaskArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RegisterBatchRendererPassTask

// @f4 0x142861a00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_RegisterGeometryGroupPassTask {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterGeometryGroupPassTaskArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RegisterGeometryGroupPassTask

// @f4 0x142861a30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_Clear {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterObjectTaskArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSMTAManager_RegisterObjectTask_BSTArrayHeapAllocator_Clear

// @f4 0x142861a60  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CalculateBoneMatricesTask()
{
}

// @f4 0x142861a70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_RegisterBatchRendererPassTask {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_RegisterBatchRendererPassTask()
{
}
}   // namespace ns_BSTArray_DestructItems_RegisterBatchRendererPassTask

// @f4 0x142861a80  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_RegisterGeometryGroupPassTask {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_RegisterGeometryGroupPassTask()
{
}
}   // namespace ns_BSTArray_DestructItems_RegisterGeometryGroupPassTask

// @f4 0x142861a90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_RegisterObjectTask {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_RegisterObjectTask()
{
}
}   // namespace ns_BSTArray_DestructItems_RegisterObjectTask

// @f4 0x142861aa0  bsshader/BSMTAManager.cpp:143
void BSGraphics_Utility_CalculateBoneMatrices(void*);

void BSMTAManager_CalculateBoneMatricesTask_Execute(void* apArg1)
{
    BSGraphics_Utility_CalculateBoneMatrices(*(void**)apArg1);
}

// @f4 0x142861ab0  bsshader/BSMTAManager.cpp:173
void BSBatchRenderer_RegisterPass(void* first, void* second);

struct Pair {
    void BSMTAManager_RegisterBatchRendererPassTask_Execute();

    void* first;
    void* second;
};

// Forwards the pair's two values to the shared routine.
void Pair::BSMTAManager_RegisterBatchRendererPassTask_Execute()
{
    BSBatchRenderer_RegisterPass(first, second);
}

// @f4 0x142861ac0  bsshader/BSMTAManager.cpp:221
struct RegisterGeometryGroupPassTask;

struct RegisterGeometryGroupPassTask
{
	unsigned __int64 pBatchRenderer;
	unsigned __int64 pRenderPass;
	unsigned __int64 pGeometryGroup;
	unsigned int Group;
	unsigned char AddToFront;
    void Execute();
};

void BSBatchRenderer_RegisterGeometryGroupPass(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned char);

void RegisterGeometryGroupPassTask::Execute()
{
	unsigned char u1c2 = AddToFront;
	BSBatchRenderer_RegisterGeometryGroupPass(pBatchRenderer, pRenderPass, Group, pGeometryGroup, (unsigned char)u1c2);
}

// @f4 0x142861af0  bsshader/BSMTAManager.cpp:80
namespace ns_BSMTAManager_RegisterObjectTask_Execute {
extern __declspec(thread) uint8_t BSBatchRenderer_bAlphaGroupZPrePass;
extern __declspec(thread) uint32_t BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) void* BSBatchRenderer_pCurrentAlphaGroup;

struct BSShaderAccumulator
{
    virtual ~BSShaderAccumulator();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
    virtual void Run(void* task);
};

extern BSShaderAccumulator* BSMTAManager_pAccumulator;

struct RegisterObjectTask
{
    void* pGeometry;
    uint32_t GroupingAlphas;
    void* pCurrentAlphaGroup;
    uint8_t AlphaGroupZPrePass;

    void BSMTAManager_RegisterObjectTask_Execute();
};

// Runs the task with this thread's context values swapped in, then restores them.
void RegisterObjectTask::BSMTAManager_RegisterObjectTask_Execute()
{
    uint32_t* idSlot = &BSBatchRenderer_iGroupingAlphas;
    uint32_t savedId = *idSlot;
    *idSlot = GroupingAlphas;
    void** contextSlot = &BSBatchRenderer_pCurrentAlphaGroup;
    void* savedContext = *contextSlot;
    *contextSlot = pCurrentAlphaGroup;
    uint8_t* flagSlot = &BSBatchRenderer_bAlphaGroupZPrePass;
    uint8_t savedFlag = *flagSlot;
    *flagSlot = AlphaGroupZPrePass;
    BSMTAManager_pAccumulator->Run(pGeometry);
    *idSlot = savedId;
    *contextSlot = savedContext;
    *flagSlot = savedFlag;
}
}   // namespace ns_BSMTAManager_RegisterObjectTask_Execute

// @f4 0x142861ba0  bsshader/BSMTAManager.cpp:255
namespace ns_BSMTAManager_JobData_Kill {
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair { HeapArray first; HeapArray second; void Clear(); };
void ArrayPair::Clear() { first.Clear(); second.Clear(); }
}   // namespace ns_BSMTAManager_JobData_Kill

// @f4 0x142861c70  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_CalculateBoneMatricesTask {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_CalculateBoneMatricesTask(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_CalculateBoneMatricesTask(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_CalculateBoneMatricesTask

// @f4 0x142861cb0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_RegisterObjectTask {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_RegisterObjectTask(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_RegisterObjectTask(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 56);
}
}   // namespace ns_BSTArray_SetAllocSize_RegisterObjectTask

// @f4 0x142b4cb10  bsshader/BSMTAManager.cpp:301
namespace ns_init_BSMTAManager_CalculateBoneMatricesTasksA {
extern unsigned char BSMTAManager_CalculateBoneMatricesTasksA[];
extern unsigned char BSMTAManager_CalculateBoneMatricesTasksA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMTAManager_CalculateBoneMatricesTasksA();

void init_BSMTAManager_CalculateBoneMatricesTasksA()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_CalculateBoneMatricesTasksA);
    BSTArrayBase_ctor(BSMTAManager_CalculateBoneMatricesTasksA_iSize);
    atexit_atonexit(atexit_BSMTAManager_CalculateBoneMatricesTasksA);
}
}   // namespace ns_init_BSMTAManager_CalculateBoneMatricesTasksA

// @f4 0x142b4cb40  bsshader/BSMTAManager.cpp:305
namespace ns_init_BSMTAManager_Data {
extern unsigned char BSMTAManager_Data[];
extern unsigned char BSMTAManager_Data_RegisterBatchRendererPassA_iSize[];
extern unsigned char BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer[];
extern unsigned char BSMTAManager_Data_RegisterGeometryGroupPassA_iSize[];
extern void* BSMTAManager_Data_FinishedEvent_hEvent;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMTAManager_Data();

void init_BSMTAManager_Data()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_Data);
    BSTArrayBase_ctor(BSMTAManager_Data_RegisterBatchRendererPassA_iSize);
    BSTArrayHeapAllocator_ctor(BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer);
    BSTArrayBase_ctor(BSMTAManager_Data_RegisterGeometryGroupPassA_iSize);
    BSMTAManager_Data_FinishedEvent_hEvent = CreateEventA(0, 0, 0, 0);
    atexit_atonexit(atexit_BSMTAManager_Data);
}
}   // namespace ns_init_BSMTAManager_Data

// @f4 0x142b4cba0  bsshader/BSMTAManager.cpp:304
namespace ns_init_BSMTAManager_JobDataA {
extern char BSMTAManager_JobDataA_0_RegisterBatchRendererPassA_iSize[];
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void atexit_BSMTAManager_JobDataA(void);

// src: PC_PDB_2019 0x142b4cba0
namespace BSMTAManager {

// One JobData record's tail: the event handle that follows the two arrays.
typedef struct {
    char prefix[0x58];
    HANDLE event;       // +0x58 within the record
} JobEventSlot;

void dynamic_initializer_for_JobDataA() {
    int i = 2;
    char* job = BSMTAManager_JobDataA_0_RegisterBatchRendererPassA_iSize - 0x38;
    do {
        BSTArrayHeapAllocator_ctor(job + 0x28);
        BSTArrayBase_ctor(job + 0x38);
        BSTArrayHeapAllocator_ctor(job + 0x40);
        BSTArrayBase_ctor(job + 0x50);
        ((JobEventSlot*)job)->event = CreateEventA(NULL, 0, 0, NULL);
        job += 0x38;
    } while (--i >= 0);
    atexit(atexit_BSMTAManager_JobDataA);
}
}
}   // namespace ns_init_BSMTAManager_JobDataA

// @f4 0x142b4cc10  bsshader/BSMTAManager.cpp:20
namespace ns_init_BSMTAManager_JobListNameC {
class BSFixedString;

extern BSFixedString JobListNameC_BSMTAManager;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSMTAManager_JobListNameC();

// src: The initializer's string literal supplies the name.
void InitializeMTAFixedString()
{
    BSFixedString_ctor_char(&JobListNameC_BSMTAManager, "MTA");
    atexit_atonexit(atexit_BSMTAManager_JobListNameC);
}
}   // namespace ns_init_BSMTAManager_JobListNameC

// @f4 0x142b4cc40  bsshader/BSMTAManager.cpp:300
extern unsigned char BSMTAManager_RegisterObjectTasksA[];
extern unsigned char BSMTAManager_RegisterObjectTasksA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMTAManager_RegisterObjectTasksA();

void init_BSMTAManager_RegisterObjectTasksA()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_RegisterObjectTasksA);
    BSTArrayBase_ctor(BSMTAManager_RegisterObjectTasksA_iSize);
    atexit_atonexit(atexit_BSMTAManager_RegisterObjectTasksA);
}

// @f4 0x142c09e10
namespace ns_atexit_BSMTAManager_CalculateBoneMatricesTasksA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSMTAManager_CalculateBoneMatricesTasksA;
void BSTArray_DestructItems_CalculateBoneMatricesTask(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSMTAManager_CalculateBoneMatricesTasksA()
{
    if (BSMTAManager_CalculateBoneMatricesTasksA.heap.data) {
        BSTArray_DestructItems_CalculateBoneMatricesTask(&BSMTAManager_CalculateBoneMatricesTasksA, 0, BSMTAManager_CalculateBoneMatricesTasksA.base.size);
        BSMTAManager_CalculateBoneMatricesTasksA.heap.Deallocate();
        BSMTAManager_CalculateBoneMatricesTasksA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSMTAManager_CalculateBoneMatricesTasksA.base);
    BSTArrayHeapAllocator_dtor(&BSMTAManager_CalculateBoneMatricesTasksA.heap);
}
}   // namespace ns_atexit_BSMTAManager_CalculateBoneMatricesTasksA

// @f4 0x142c09e70
namespace ns_atexit_BSMTAManager_Data {
extern int BSMTAManager_Data_RegisterBatchRendererPassA_iSize;
extern int BSMTAManager_Data_RegisterGeometryGroupPassA_iSize;
extern void* BSMTAManager_Data;
extern void* BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer;
extern void* BSMTAManager_Data_FinishedEvent_hEvent;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSTArray_DestructItems_RegisterBatchRendererPassTask(void*, int, int);
void* BSTArray_DestructItems_RegisterGeometryGroupPassTask(void*, int, int);

void atexit_BSMTAManager_Data()
{
    CloseHandle(BSMTAManager_Data_FinishedEvent_hEvent);
    if (BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer != 0)
    {
        BSTArray_DestructItems_RegisterGeometryGroupPassTask(&BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer, 0, BSMTAManager_Data_RegisterGeometryGroupPassA_iSize);
        BSTArrayHeapAllocator_Deallocate(&BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer);
        BSMTAManager_Data_RegisterGeometryGroupPassA_iSize = 0;
    }
    BSTArrayBase_dtor(&BSMTAManager_Data_RegisterGeometryGroupPassA_iSize);
    BSTArrayHeapAllocator_dtor(&BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer);
    if (BSMTAManager_Data != 0)
    {
        BSTArray_DestructItems_RegisterBatchRendererPassTask(&BSMTAManager_Data, 0, BSMTAManager_Data_RegisterBatchRendererPassA_iSize);
        BSTArrayHeapAllocator_Deallocate(&BSMTAManager_Data);
        BSMTAManager_Data_RegisterBatchRendererPassA_iSize = 0;
    }
    BSTArrayBase_dtor(&BSMTAManager_Data_RegisterBatchRendererPassA_iSize);
    BSTArrayHeapAllocator_dtor(&BSMTAManager_Data);
}
}   // namespace ns_atexit_BSMTAManager_Data

// @f4 0x142c09fd0
namespace ns_atexit_BSMTAManager_JobListNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JobListNameC_BSMTAManager;
void BSFixedString_dtor(void *object);

void atexit_BSMTAManager_JobListNameC() { BSFixedString_dtor(&JobListNameC_BSMTAManager); }
}   // namespace ns_atexit_BSMTAManager_JobListNameC

// @f4 0x142c09fe0
namespace ns_atexit_BSMTAManager_RegisterObjectTasksA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSMTAManager_RegisterObjectTasksA;
void BSTArray_DestructItems_RegisterObjectTask(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSMTAManager_RegisterObjectTasksA()
{
    if (BSMTAManager_RegisterObjectTasksA.heap.data) {
        BSTArray_DestructItems_RegisterObjectTask(&BSMTAManager_RegisterObjectTasksA, 0, BSMTAManager_RegisterObjectTasksA.base.size);
        BSMTAManager_RegisterObjectTasksA.heap.Deallocate();
        BSMTAManager_RegisterObjectTasksA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSMTAManager_RegisterObjectTasksA.base);
    BSTArrayHeapAllocator_dtor(&BSMTAManager_RegisterObjectTasksA.heap);
}
}   // namespace ns_atexit_BSMTAManager_RegisterObjectTasksA
