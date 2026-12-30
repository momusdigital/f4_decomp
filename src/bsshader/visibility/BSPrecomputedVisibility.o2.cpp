// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1427ad040  bsshader/visibility/BSPrecomputedVisibility.cpp:719
namespace ns_BSPrecomputedVisibility_CellVisibilityData_ClearData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct CellVisibilityData {
    char pad00[8];
    void* pUmbraTome;  // 08
    void ClearData();
};

// Frees the block at +8 on the engine heap and clears it.
void CellVisibilityData::ClearData()
{
    if (pUmbraTome) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(pUmbraTome, true);
        pUmbraTome = 0;
    }
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_ClearData

// @f4 0x1427ad0a0  bsshader/visibility/BSPrecomputedVisibility.cpp:732
namespace ns_BSPrecomputedVisibility_CellVisibilityData_SetUmbraTome {
struct CellVisibilityData;

struct CellVisibilityData
{
	char pad00[0x8];
	unsigned __int64 pUmbraTome;
    unsigned char SetUmbraTome(unsigned __int64 auiArg1);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int Umbra_Tome_getStatus(unsigned __int64);

unsigned char CellVisibilityData::SetUmbraTome(unsigned __int64 apBuffer)
{
	if (pUmbraTome)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)(pUmbraTome), true);
	pUmbraTome = 0;
	}
	if (apBuffer)
	{
	pUmbraTome = apBuffer;
	unsigned int status = Umbra_Tome_getStatus(apBuffer);
	return !(unsigned int)status;
	}
	return 0;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_SetUmbraTome

// @f4 0x1427ad340  bsshader/visibility/BSPrecomputedVisibility.cpp:2114
namespace ns_BSPrecomputedVisibility_TomeCollection_dtor {
class MemoryManager;
void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *self);
class MemoryManager {
    friend void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void BSTArray_DestructItems_CellVisibilityDataRecord(uint8_t *, uint32_t, uint32_t);
void Umbra_TomeCollection_dtor(uint8_t *);

void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;

    w_v1.v = etMemContextS;
    etMemContextS = 0x27;
    Umbra_TomeCollection_dtor(*(uint8_t **)(self + 8));
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(*(uint8_t **)(self + 8)), true);
    etMemContextS = w_v1.v;
    if (*(int64_t *)(self + 0x10) != 0) {
        BSTArray_DestructItems_CellVisibilityDataRecord((uint8_t *)(self + 0x10),0,*(uint32_t *)(self + 0x20));
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x10));
        *(uint32_t *)(self + 0x20) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x20));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x10));
    return;
}
}   // namespace ns_BSPrecomputedVisibility_TomeCollection_dtor

// @f4 0x1427ad490  bsshader/visibility/BSPrecomputedVisibility.cpp:2133
namespace ns_BSPrecomputedVisibility_TomeCollection_UsesCellVisibilityData {
// src: PC_PDB_2019 0x1427ad490
// The engine keeps the marker of the build pass that is running in a
// thread-local word; queries bump it while they touch the tables.
extern __declspec(thread) uint32_t etMemContextS;

// One entry of the precomputed cell visibility table: the cell id sits after
// a pair of bookkeeping words the collection fills in for the Umbra query.
struct CellVisibilityDataRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t cellID;
    uint32_t unk0C;
};

// Holds the build marker for the length of one query and restores it after.
class ScopedBuildMarker
{
public:
    ScopedBuildMarker() : m_saved(etMemContextS) { etMemContextS = 0x27; }
    ~ScopedBuildMarker() { etMemContextS = m_saved; }

    uint32_t m_saved;
};

class BSPrecomputedVisibility
{
public:
    class TomeCollection
    {
    public:
        bool UsesCellVisibilityData(uint32_t aCellID) const;

        uint32_t refCount;                       // 0x00
        void* pUmbraTomeCollection;              // 0x08
        BSTArrayHeapAllocator dataAllocator;     // 0x10
        BSTArrayBase dataSize;                   // 0x20
        uint32_t eBuildResult;                   // 0x28
    };
};

bool BSPrecomputedVisibility::TomeCollection::UsesCellVisibilityData(uint32_t aCellID) const
{
    ScopedBuildMarker marker;

    // Walk the stored records; the search starts on an empty range so that a
    // collection without records never enters the loop.
    const CellVisibilityDataRecord* pEnd = NULL;
    const CellVisibilityDataRecord* pRecord = pEnd;
    if (dataSize.size)
    {
        pRecord = reinterpret_cast<const CellVisibilityDataRecord*>(dataAllocator.data);
        pEnd = pRecord + dataSize.size;
    }
    bool bFound = false;
    for (; pRecord != pEnd; ++pRecord)
    {
        if (pRecord->cellID == aCellID)
        {
            bFound = true;
            break;
        }
    }
    return bFound;
}
}   // namespace ns_BSPrecomputedVisibility_TomeCollection_UsesCellVisibilityData

// @f4 0x1427adbf0  bsshader/visibility/BSPrecomputedVisibility.cpp:1197
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_dtor {
// src: PC_PDB_2019 0x1427adbf0 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
extern "C" __declspec(dllimport) void __stdcall CloseHandle(uint64_t);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);
void BSJobs_JobList_dtor(uint8_t*);
void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t*);
void BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData(uint8_t*);
void BSTArray_dtor_MultiCellVisibilityData(uint8_t*);
void BSTScatterTableBase_dtor_NiAVObject_BSTSetKeyValuePolicy(uint8_t*);
void BSPrecomputedVisibility_BackgroundQuery_vector_deleting_dtor(uint64_t, uint32_t);
void BSPrecomputedVisibility_BackgroundShadowQuery_vector_deleting_dtor(uint64_t, uint32_t);
void BSTArray_DestructItems_CellVisibilityDataRecord(uint8_t*, uint32_t, uint32_t);

void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(uint64_t self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    int32_t interlockedDecrement;
    uint64_t t7;
    int32_t interlockedDecrement2;
    uint64_t t9;
    int32_t interlockedDecrement3;
    BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData((uint8_t*)self);
    t0 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x48);
    if ((t0 != (uint64_t)0)) {
        BSJobs_JobList_dtor((uint8_t*)t0);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t0, false);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x58);
    if ((t1 != (uint64_t)0)) {
        BSJobs_JobList_dtor((uint8_t*)t1);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t1, false);
        v1 = t1;
    } else {
        v1 = (uint64_t)0;
    }
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xf0);
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t2, false);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xf8);
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t3, false);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x108) != (uint64_t)0)) {
        BSPrecomputedVisibility_BackgroundQuery_vector_deleting_dtor(*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x108), 3);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x110) != (uint64_t)0)) {
        BSPrecomputedVisibility_BackgroundShadowQuery_vector_deleting_dtor(*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x110), 3);
    }
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x118);
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t4, false);
    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xe8);
    if ((t5 != (uint64_t)0)) {
        interlockedDecrement = _InterlockedDecrement((long*)(uint8_t*)t5);
        if ((interlockedDecrement == 0)) {
            BSPrecomputedVisibility_TomeCollection_dtor((uint8_t*)t5);
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t5, false);
        }
        v2 = t5;
    } else {
        v2 = (uint64_t)0;
    }
    t7 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xe0);
    if ((t7 != (uint64_t)0)) {
        interlockedDecrement2 = _InterlockedDecrement((long*)(uint8_t*)t7);
        if ((interlockedDecrement2 == 0)) {
            BSPrecomputedVisibility_TomeCollection_dtor((uint8_t*)t7);
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t7, false);
        }
        v3 = t7;
    } else {
        v3 = (uint64_t)0;
    }
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xd0);
    if ((t9 != (uint64_t)0)) {
        interlockedDecrement3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x30));
        if ((interlockedDecrement3 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t9)))(t9, 1);
        }
    }
    BSTArray_dtor_MultiCellVisibilityData((uint8_t*)(self + (uint64_t)0xb8));
    BSTScatterTableBase_dtor_NiAVObject_BSTSetKeyValuePolicy((uint8_t*)(self + (uint64_t)0x90));
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x70) != (uint64_t)0)) {
        BSTArray_DestructItems_CellVisibilityDataRecord((uint8_t*)(self + (uint64_t)0x70), 0, *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x80));
        BSTArrayHeapAllocator_Deallocate((uint8_t*)(self + (uint64_t)0x70));
        *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x80) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)(self + (uint64_t)0x80));
    BSTArrayHeapAllocator_dtor((uint8_t*)(self + (uint64_t)0x70));
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x60) != (uint64_t)0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x60), true);
    }
    CloseHandle(*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x50));
    CloseHandle(*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x40));
    DeleteCriticalSection((uint8_t*)(self + (uint64_t)8));
    BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = (uint64_t)0;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_dtor

// @f4 0x1427adec0  bsshader/visibility/BSPrecomputedVisibility.cpp:1210
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData {
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSJobs {
    class JobList {
    public:
        bool IsSubmitted() const;
        void Wait();   // Reset
    };
}

// A manual-reset event the worker threads signal.
class BSEventFlag {
public:
    void Wait() { WaitForSingleObjectEx(hEvent, INFINITE, FALSE); }

    HANDLE hEvent;
};

namespace BSPrecomputedVisibility {
    class TomeCollection {
    public:
        ~TomeCollection();

        volatile long uiRefCount;
    };

    class VisDB;

    // The functor the entry queue runs on each processed entry.
    struct ProcessEntryFunctor {
        VisDB* pDB;
    };

    class EntryQueue {
    public:
        void BSResource_EntryBucketQueue_Process_lambda_6ffcadb8(ProcessEntryFunctor& aFunctor);   // Process
    };

    class VisDB {
    public:
        void ProcessQueue()
        {
            ProcessEntryFunctor functor = { this };
            for (uint64_t i = 0; i < 32; ++i)
                kQueue.BSResource_EntryBucketQueue_Process_lambda_6ffcadb8(functor);
        }

        char pad0[0x2600];
        EntryQueue kQueue;
    };

    struct VisDBOwner {
        char pad0[0x100];
        VisDB kDB;
    };
}

extern BSPrecomputedVisibility::VisDBOwner* BSTSingletonSDMBase_pinstanceS_BSVisDB;

template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* p = ptr;
        if (p)
        {
            ptr = 0;
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
            {
                p->~T();
                MemoryManager::GetSingleton().Deallocate(p, false);
            }
        }
    }

    T* ptr;
};

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        enum QueryMode { QM_NONE = 0 };

        void ClearCurrentVisibilityData();

        char pad0[0x40];
        BSEventFlag QueryDoneEvent;                           // 40
        BSJobs::JobList* pQueryJobList;                       // 48
        char pad50[0xe0 - 0x50];
        BSTSmartPointer<TomeCollection> spUmbraTomeCollection; // e0
        char pade8[0x100 - 0xe8];
        QueryMode CurrentQueryMode;                           // 100
        char pad104[0x120 - 0x104];
    };
}

// src: PC_PDB_2019 0x1427adec0
void BSPrecomputedVisibility::MultiCellVisibilityData::ClearCurrentVisibilityData()
{
    CurrentQueryMode = QM_NONE;
    spUmbraTomeCollection.reset();
    BSTSingletonSDMBase_pinstanceS_BSVisDB->kDB.ProcessQueue();
    if (pQueryJobList && pQueryJobList->IsSubmitted())
    {
        QueryDoneEvent.Wait();
        pQueryJobList->Wait();
    }
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData

// @f4 0x1427adfb0  bsshader/visibility/BSPrecomputedVisibility.cpp:1223
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData {
struct MultiCellVisibilityData;
struct Object2;
struct Object3;
struct NiRefObject;
struct IOTask;
struct TomeCollection;
struct Object7;

struct MultiCellVisibilityData
{
    uint8_t pad0[0x70];
    void* ActiveCellVisibilityDataA_pBuffer;
    uint8_t pad78[0x8];
    int ActiveCellVisibilityDataA_iSize;
    uint8_t pad84[0x10];
    int DynamicObjectsA_uiSize;
    void* m98;
    uint8_t pada0[0x10];
    void* DynamicObjectsA_pTable;
    void* PendingDynamicObjectUpdatesA_pBuffer;
    uint8_t padc0[0x8];
    unsigned int PendingDynamicObjectUpdatesA_iSize;
    uint8_t padcc[0x4];
    IOTask* spTomeCollectionBuildTask;
    uint8_t padd8[0x8];
    TomeCollection* spUmbraTomeCollection;
    Object7* spPendingUmbraTomeCollection;
    void ClearAllData();
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object3
{
    NiRefObject* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount;
};

struct TomeCollection
{
    int uiRefCount;
};

struct Object7
{
    int m0;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void* MemoryManager_Deallocate(void*, void*, int);
extern "C" void* MemoryManager_UpdateInitState(void*, void*);
extern "C" void* BSTArrayHeapAllocator_Deallocate(void*);
extern "C" void* BSPrecomputedVisibility_TomeCollection_dtor(void*);
extern "C" void* BSTArray_DestructItems_CellVisibilityDataRecord(void*, int, int);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy(void*, void*);

void MultiCellVisibilityData::ClearAllData()
{
    if (ActiveCellVisibilityDataA_pBuffer != 0)
    {
        BSTArray_DestructItems_CellVisibilityDataRecord(&ActiveCellVisibilityDataA_pBuffer, 0, ActiveCellVisibilityDataA_iSize);
        BSTArrayHeapAllocator_Deallocate(&ActiveCellVisibilityDataA_pBuffer);
        (&ActiveCellVisibilityDataA_iSize)[0] = 0;
    }
    void* value12 = DynamicObjectsA_pTable;
    if (value12 != 0)
    {
        int value3 = DynamicObjectsA_uiSize;
        Object2* cur = (Object2*)value12;
        int count = value3;
        while (count != 0)
        {
            count = count - 1;
            if (cur->m8 != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy(cur, cur);
                (&cur->m8)[0] = 0;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        }
        void* value10 = DynamicObjectsA_pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value10, 0);
        (&DynamicObjectsA_pTable)[0] = 0;
    }
    (&DynamicObjectsA_uiSize)[0] = 0;
    (&m98)[0] = 0;
    Object3* value21 = (Object3*)PendingDynamicObjectUpdatesA_pBuffer;
    if (value21 != 0)
    {
        if (PendingDynamicObjectUpdatesA_iSize != 0)
        {
            void* value13 = value21;
            uint64_t value14 = (uint64_t)PendingDynamicObjectUpdatesA_iSize;
            uint64_t cur3 = value14;
            Object3* cur4 = (Object3*)value13;
            while (cur3 != 0)
            {
                if (cur4->m0 != 0)
                {
                    NiRefObject* value17 = cur4->m0;
                    if (_InterlockedDecrement((long*)&cur4->m0->m_uiRefCount) == 0)
                    {
                        value17->DeleteThis();
                    }
                }
                cur4 = (Object3*)((uint8_t*)cur4 + 0x10);
                cur3--;
            }
        }
        BSTArrayHeapAllocator_Deallocate(&PendingDynamicObjectUpdatesA_pBuffer);
        (&PendingDynamicObjectUpdatesA_iSize)[0] = 0;
    }
    if (spTomeCollectionBuildTask != 0)
    {
        IOTask* value22 = spTomeCollectionBuildTask;
        (&spTomeCollectionBuildTask)[0] = 0;
        if (_InterlockedDecrement((long*)&value22->iRefCount) == 0)
        {
            value22->vf0(1);
        }
    }
    void* value28 = spUmbraTomeCollection;
    if (value28 != 0)
    {
        TomeCollection* value24 = (TomeCollection*)value28;
        (&spUmbraTomeCollection)[0] = 0;
        if (_InterlockedDecrement((long*)&value24->uiRefCount) == 0)
        {
            BSPrecomputedVisibility_TomeCollection_dtor(value24);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value24, 0);
        }
    }
    void* value33 = spPendingUmbraTomeCollection;
    if (value33 != 0)
    {
        Object7* value29 = (Object7*)value33;
        (&spPendingUmbraTomeCollection)[0] = 0;
        long count3 = _InterlockedDecrement((long*)&value29->m0);
        if (count3 == 0)
        {
            BSPrecomputedVisibility_TomeCollection_dtor(value29);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value29, 0);
        }
    }
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData
