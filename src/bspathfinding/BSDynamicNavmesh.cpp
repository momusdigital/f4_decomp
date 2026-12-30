// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <type_traits>
#include <stdlib.h>
#include <new>
#include <float.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <stddef.h>
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/QueueNode.h"
#include "shared/RefCountedBlock.h"
#include "shared/SavedContext.h"
#include "shared/TESChildCell.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "fields/DynamicNavmesh.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/BSThread.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmesh.h"
#include "types/NavMesh.h"
#include "types/MemoryManager.h"
#include "enums/BSContainer.h"

// @f4 0x1424d6bb0  bspathfinding/BSDynamicNavmesh.cpp:651
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1424d6bb0 (declaration types; members are read and written at byte offsets)

void BSThread_Close(uint8_t*);
void DynamicNavmesh_BuildThread_Shutdown(uint8_t*);

struct Vol_48_uint8_t
{
    uint8_t pad0[0x48];
    uint8_t volatile f;
};

void DynamicNavmesh_Shutdown(uint8_t* self)
{
    if ((*(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread != (uint64_t)0)) {
        if (((uint8_t)((Vol_48_uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread))->f != (uint8_t)0x0)) {
            DynamicNavmesh_BuildThread_Shutdown((uint8_t*)*(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread);
            BSThread_Close((uint8_t*)*(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread);
        }
        if ((*(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread != (uint64_t)0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread)))(*(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread, 1);
        }
        *(uint64_t *)&((fields::DynamicNavmesh *)self)->pBuildThread = (uint64_t)0;
    }
}

// @f4 0x1424d7c40  bspathfinding/BSDynamicNavmesh.cpp:927
extern __declspec(thread) uint32_t etMemContextS;

extern uint64_t appTimer_uiLastTime;
extern const float real_3a83126f;

struct FoundVisitor
{
    bool* found;
};

struct VisitList
{
    void BSTArray_ConditionalRemove_OperationRecord(const FoundVisitor& visitor, bool recurse);
};

struct TimedOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    VisitList list;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    float time;
    bool timed;

    void DynamicNavmesh_RemoveNavmeshesForCreatedObjects();
};

// Visits the list and, when something was found, records the current time.
void TimedOwner::DynamicNavmesh_RemoveNavmeshesForCreatedObjects()
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x4a;
    bool found = false;
    FoundVisitor visitor = {&found};
    list.BSTArray_ConditionalRemove_OperationRecord(visitor, true);
    if (found)
    {
        float now = static_cast<float>(appTimer_uiLastTime) * real_3a83126f;
        timed = true;
        time = now;
    }
    etMemContextS = saved.value;
}

// @f4 0x1424d7f40  bspathfinding/BSDynamicNavmesh.cpp:746
void DynamicNavmesh_Update(char* object);

// Sets the flag at offset 0x9C, clears the 32-bit value at offset 0x98 and continues in DynamicNavmesh_Update.
void DynamicNavmesh_ForceUpdate(char* object)
{
    object[0x9C] = 1;
    *reinterpret_cast<unsigned int*>(object + 0x98) = 0;
    DynamicNavmesh_Update(object);
}

// @f4 0x1424d8370  bspathfinding/BSDynamicNavmesh.cpp:2408
namespace ns_DynamicNavmesh_OperationRecord_operator_assign {
struct NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct __declspec(align(16)) OrientedBoundingBox {
    NiTransform Transform;
    NiPoint3 MinLocalPos;
    NiPoint3 MaxLocalPos;
};

struct AxisAlignedBoundingBox {
    NiPoint3 Min;
    NiPoint3 Max;
};

struct NavMesh {
    virtual void dtr_BaseFormComponent(__int64 flags) = 0;  // src: PDB 1.10.155
    char pad[0x28];
    volatile long uiRefCount;
};

struct SmartPtr {
    NavMesh* pPtr;
};

struct ObstacleData;
struct ObstacleRef {
    ObstacleData* pPtr;
};
struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct OperationRecord {
    unsigned int uiParentID;
    unsigned char Layer;
    OrientedBoundingBox Bounds;
    SmartPtr spNavmeshToInject;
    AxisAlignedBoundingBox NavmeshBounds;
    ObstacleArray spObstaclesA;
    ObstacleArray spUndercutObstaclesA;
};

extern "C" void BSTArray_CopyTo_BSNavmeshObstacleData(const void* src, void* dst);

// src: PDB 1.10.155 DynamicNavmesh::OperationRecord::operator=
OperationRecord* DynamicNavmesh_OperationRecord_operator_assign(OperationRecord* thisPtr, const OperationRecord* arOther)
{
    thisPtr->uiParentID = arOther->uiParentID;

    const NiTransform& srcT = arOther->Bounds.Transform;
    NiTransform& dstT = thisPtr->Bounds.Transform;
    {
        float w = srcT.m_Rotate.m_pEntry[0].w;
        float z = srcT.m_Rotate.m_pEntry[0].z;
        float y = srcT.m_Rotate.m_pEntry[0].y;
        float x = srcT.m_Rotate.m_pEntry[0].x;
        dstT.m_Rotate.m_pEntry[0].x = x;
        dstT.m_Rotate.m_pEntry[0].y = y;
        dstT.m_Rotate.m_pEntry[0].z = z;
        dstT.m_Rotate.m_pEntry[0].w = w;
    }
    {
        float x = srcT.m_Rotate.m_pEntry[1].x;
        float y = srcT.m_Rotate.m_pEntry[1].y;
        float z = srcT.m_Rotate.m_pEntry[1].z;
        float w = srcT.m_Rotate.m_pEntry[1].w;
        dstT.m_Rotate.m_pEntry[1].x = x;
        dstT.m_Rotate.m_pEntry[1].y = y;
        dstT.m_Rotate.m_pEntry[1].z = z;
        dstT.m_Rotate.m_pEntry[1].w = w;
    }
    {
        float x = srcT.m_Rotate.m_pEntry[2].x;
        float y = srcT.m_Rotate.m_pEntry[2].y;
        float z = srcT.m_Rotate.m_pEntry[2].z;
        float w = srcT.m_Rotate.m_pEntry[2].w;
        dstT.m_Rotate.m_pEntry[2].x = x;
        dstT.m_Rotate.m_pEntry[2].y = y;
        dstT.m_Rotate.m_pEntry[2].z = z;
        dstT.m_Rotate.m_pEntry[2].w = w;
    }
    dstT.m_Translate.x = srcT.m_Translate.x;
    dstT.m_Translate.y = srcT.m_Translate.y;
    dstT.m_Translate.z = srcT.m_Translate.z;
    dstT.m_fScale = srcT.m_fScale;

    thisPtr->Bounds.MinLocalPos.x = arOther->Bounds.MinLocalPos.x;
    thisPtr->Bounds.MinLocalPos.y = arOther->Bounds.MinLocalPos.y;
    thisPtr->Bounds.MinLocalPos.z = arOther->Bounds.MinLocalPos.z;
    thisPtr->Bounds.MaxLocalPos.x = arOther->Bounds.MaxLocalPos.x;
    thisPtr->Bounds.MaxLocalPos.y = arOther->Bounds.MaxLocalPos.y;
    thisPtr->Bounds.MaxLocalPos.z = arOther->Bounds.MaxLocalPos.z;

    NavMesh* pPtr = arOther->spNavmeshToInject.pPtr;
    NavMesh* oldPtr = thisPtr->spNavmeshToInject.pPtr;
    if (pPtr != oldPtr) {
        if (pPtr != nullptr) {
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
        thisPtr->spNavmeshToInject.pPtr = pPtr;
        if (oldPtr != nullptr && _InterlockedDecrement(&oldPtr->uiRefCount) == 0) {
            oldPtr->dtr_BaseFormComponent(1);
        }
    }

    thisPtr->NavmeshBounds.Min.x = arOther->NavmeshBounds.Min.x;
    thisPtr->NavmeshBounds.Min.y = arOther->NavmeshBounds.Min.y;
    thisPtr->NavmeshBounds.Min.z = arOther->NavmeshBounds.Min.z;
    thisPtr->NavmeshBounds.Max.x = arOther->NavmeshBounds.Max.x;
    thisPtr->NavmeshBounds.Max.y = arOther->NavmeshBounds.Max.y;
    thisPtr->NavmeshBounds.Max.z = arOther->NavmeshBounds.Max.z;

    BSTArray_CopyTo_BSNavmeshObstacleData(&arOther->spObstaclesA, &thisPtr->spObstaclesA);
    return thisPtr;
}
}   // namespace ns_DynamicNavmesh_OperationRecord_operator_assign

// @f4 0x1424d9ef0  bspathfinding/BSDynamicNavmesh.cpp:2430
namespace ns_DynamicNavmesh_BuildThread_SetTask {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct TaskSlot
{
    void* task;
};

void BSTSmartPointer_operator_assign_DynamicNavmesh(TaskSlot* slot);

// Worker that runs one task at a time and signals an event when started.
struct BuildThread
{
    uint8_t unk00[0x98];
    void* startEvent;   // 0x98
    uint8_t unka0[8];
    TaskSlot current;   // 0xa8

    void DynamicNavmesh_BuildThread_ResetAllNavmeshReplacements();
    void DynamicNavmesh_BuildThread_CreateRecordsForOverlappedNavmeshes();
    bool DynamicNavmesh_BuildThread_SetTask();
};

// Starts the next task when idle; false while a task is still running.
bool BuildThread::DynamicNavmesh_BuildThread_SetTask()
{
    TaskSlot* slot = &current;
    if (!slot->task)
    {
        BSTSmartPointer_operator_assign_DynamicNavmesh(slot);
        DynamicNavmesh_BuildThread_ResetAllNavmeshReplacements();
        DynamicNavmesh_BuildThread_CreateRecordsForOverlappedNavmeshes();
        SetEvent(startEvent);
        return true;
    }
    return false;
}
}   // namespace ns_DynamicNavmesh_BuildThread_SetTask

// @f4 0x1424d9f40  bspathfinding/BSDynamicNavmesh.cpp:2456
namespace ns_DynamicNavmesh_BuildThread_ClearTask {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// An object holding a reference-counted block at +0xa8.
struct BuildThread
{
    uint64_t unk00[21];
    RefCountedBlock* block;
    void ClearTask();
};

void DynamicNavmesh_BuildTask_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Detaches the held block; the last owner runs its finaliser and hands the
// block to the default allocator.
void BuildThread::ClearTask()
{
    RefCountedBlock* object = block;
    if (object == nullptr)
        return;

    block = nullptr;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    DynamicNavmesh_BuildTask_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_DynamicNavmesh_BuildThread_ClearTask

// @f4 0x1424d9fd0  bspathfinding/BSDynamicNavmesh.cpp:2463
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);

struct Waiter
{
    uint8_t pad[0xA0];
    void* handle;   // 0xA0

    bool DynamicNavmesh_BuildThread_GetTaskCompleted();
};

bool Waiter::DynamicNavmesh_BuildThread_GetTaskCompleted()
{
    return WaitForSingleObject(handle, 0) == 0;
}

// @f4 0x1424da020  bspathfinding/BSDynamicNavmesh.cpp:2494
namespace ns_DynamicNavmesh_BuildThread_Shutdown {
struct BuildThread;

struct BuildThread
{
	char pad00[0x50];
	BSTArrayHeapAllocator k50;
	unsigned int u60;
	char pad64[0x34];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned char ub0;
    void Shutdown(unsigned int auiArg1);
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
void BSTArray_DestructItems_BuildThread(void*, unsigned int, unsigned int);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);

void BuildThread::Shutdown(unsigned int auiArg1)
{
	ub0 = 1;
	if (ua8)
	{
	WaitForSingleObjectEx((void*)ua0, (unsigned int)auiArg1 | 0xffffffff, 0);
	}
	if (k50.data)
	{
	BSTArray_DestructItems_BuildThread(&k50, 0, u60);
	k50.Deallocate();
	u60 = 0;
	}
	SetEvent((void*)u98);
}
}   // namespace ns_DynamicNavmesh_BuildThread_Shutdown

// @f4 0x1424da0a0  bspathfinding/BSDynamicNavmesh.cpp:2476
namespace ns_DynamicNavmesh_BuildThread_ThreadProc {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* h, unsigned long ms, int alertable);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* h);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* h);

class BSEventFlag
{
public:
    void Wait()  { WaitForSingleObjectEx(handle, 0xFFFFFFFF, 0); }
    void Reset() { ResetEvent(handle); }
    void Set()   { SetEvent(handle); }

    void* handle;
};

class BSThread
{
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    char pad08[0x40];
    bool IsRunning() const { return running; }
    volatile bool running;                   // 0x48
    char pad49[0x50 - 0x49];
};

namespace DynamicNavmesh
{
    class BuildTask;

    class BuildThread : public BSThread
    {
    public:
        virtual unsigned int ThreadProc();
        void Build();

        char arrays[0x98 - 0x50];
        BSEventFlag HasWork;        // 0x98
        BSEventFlag WorkComplete;   // 0xa0
        BuildTask* spBuildTask;     // 0xa8
        bool Exiting;               // 0xb0
    };

    // src: PC_PDB_2019 0x1424da0a0
    unsigned int BuildThread::ThreadProc()
    {
        while (running && !Exiting)
        {
            HasWork.Wait();
            HasWork.Reset();
            WorkComplete.Reset();
            if (spBuildTask && !Exiting)
                Build();
            WorkComplete.Set();
        }
        return 0;
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_ThreadProc

// @f4 0x1424da1f0  bspathfinding/BSDynamicNavmesh.cpp:1009
namespace ns_DynamicNavmesh_BuildThread_GetNavmeshReplacementRecord_uint {

class TESFile;

// src: RTTI
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetNavmeshID() const;  // src: reasoned name
};

// src: RTTI
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

class NavMeshInfo {
public:
    unsigned int GetNavmeshID() const { return navmeshID; }  // src: reasoned name

private:
    unsigned int navmeshID;
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }
    T* get() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](unsigned int index) { return GetData()[index]; }
};

namespace DynamicNavmesh {
class BuildThread : public BSThread {
    struct NavmeshReplacementRecord {
        NavMeshInfo* pInfo;
        BSTSmartPointer<NavMesh> spNewNavmesh;
        BSTSmartPointer<NavMesh> spOriginalNavmesh;
        BSTArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
    };

    NavmeshReplacementRecord* GetNavmeshReplacementRecord(unsigned int aNavmeshID);

    BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
};
}

// src: PC_PDB_2019 0x1424da1f0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord*
DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(unsigned int aNavmeshID)
{
    NavmeshReplacementRecord* result = nullptr;
    const unsigned int count = CurrentNavmeshReplacementsA.size;
    unsigned int i = 0;
    for (__int64 index = 0; index < count; ++i, ++index) {
        const NavmeshReplacementRecord& record = CurrentNavmeshReplacementsA.GetData()[index];
        if (record.spOriginalNavmesh->GetNavmeshID() == aNavmeshID ||
            (record.spNewNavmesh.get() && record.spNewNavmesh->GetNavmeshID() == aNavmeshID) ||
            record.pInfo->GetNavmeshID() == aNavmeshID) {
            result = &CurrentNavmeshReplacementsA[i];
            break;
        }
    }
    return result;
}
}   // namespace ns_DynamicNavmesh_BuildThread_GetNavmeshReplacementRecord_uint

// @f4 0x1424dd190  bspathfinding/BSDynamicNavmesh.cpp:1533
struct Vec3
{
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

class Target;

uint16_t BSNavmesh_AddVertex(Target* target, const Vec3& position);

class Owner
{
public:
    float DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_ushort(Target* target, int a, uint16_t id, void* extra);
    float DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_NiPoint3(Target* target, int a, const Vec3* position, void* extra);
};

float Owner::DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_NiPoint3(Target* target, int a, const Vec3* position, void* extra)
{
    Vec3 pos(*position);
    uint16_t id = BSNavmesh_AddVertex(target, pos);
    return DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_ushort(target, a, id, extra);
}

// @f4 0x1424deee0  bspathfinding/BSDynamicNavmesh.cpp:206
namespace ns_DisableTriangle {
struct NavTriangle
{
    uint16_t vertices[3];
    uint16_t neighbors[3];
    uint32_t edgeData;
    uint32_t flags;
    uint32_t triangleData;

    enum { Disconnected = 0xffff, Removed = 0x20 };

    void UnlinkNeighbor(uint16_t triangle)
    {
        uint32_t edgeFlags = flags;
        uint32_t edge = 0;
        size_t slot = 0;
        uint32_t mask = 1;
        for (; edge < 3; ++edge, ++slot, mask = _rotl(mask, 1))
        {
            if (!(edgeFlags & (1u << edge)) && neighbors[slot] == triangle)
            {
                flags = edgeFlags & ~mask;
                neighbors[slot] = Disconnected;
                neighbors[edge] = Disconnected;
                break;
            }
        }
    }
};

struct NavMeshData
{
    std::aligned_storage<0x50, 8>::type meshState;
    NavTriangle* triangles;
};

struct NavMesh
{
    NavMeshData* mesh;
};

void DisableTriangle(NavMesh* arspNavmesh, uint16_t ausTriIndex)
{
    const uint16_t disconnected = NavTriangle::Disconnected;
    NavTriangle& triangle = arspNavmesh->mesh->triangles[ausTriIndex];
    uint32_t edgeMask = 1;
    uint16_t* neighborIndex = triangle.neighbors;
    size_t edgesRemaining = 3;
    do
    {
        if (!(triangle.flags & edgeMask) && *neighborIndex != disconnected)
        {
            NavTriangle& neighbor = arspNavmesh->mesh->triangles[*neighborIndex];
            neighbor.UnlinkNeighbor(ausTriIndex);
        }
        edgeMask = _rotl(edgeMask, 1);
        ++neighborIndex;
    } while (--edgesRemaining);
    triangle.flags |= NavTriangle::Removed;
}
}   // namespace ns_DisableTriangle

// @f4 0x1424defc0  bspathfinding/BSDynamicNavmesh.cpp:234
namespace ns_GatherOpenEdges_BSTSmartPointer {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    // src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// One triangle of a navmesh.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    bool IsDeleted() const { return (TriangleFlags >> 5) & 1; }

    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray of triangles on the heap allocator.
struct Unknown_TriangleArray {
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray of vertices on the heap allocator.
struct Unknown_VertexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The pathing data of a navmesh.  src: PC_PDB_2019 BSNavmesh
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    uint32_t refCount;
    Unknown_VertexArray Vertices;
    Unknown_TriangleArray Triangles;
};

// src: PC_PDB_2019 NavMesh
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    uint16_t GetTriangleCount() { return static_cast<uint16_t>(Triangles.base.size); }
};

// src: PC_PDB_2019 0x1424defc0 (BSTSmartPointer<NavMesh>)
struct Unknown_NavMeshPtr {
    NavMesh* operator->() const { return pointer; }
    operator NavMesh*() const { return pointer; }

    NavMesh* pointer;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, uint16_t ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavMesh, uint16_t ausTriangle, int aiEdgeIndex) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdgeIndex(aiEdgeIndex) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}

    int iEdgeIndex;
};

// A BSScrapArray of edges.  src: PC_PDB_2019 0x1424defc0 (BSScrapArray<BSFastNavmeshEdgeHandle>)
class Unknown_EdgeArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const BSFastNavmeshEdgeHandle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFastNavmeshEdgeHandle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshEdgeHandle*>(pBuffer) + index) BSFastNavmeshEdgeHandle(item);
        }
    }
};

// Collects the open edges (no neighbour, not a portal) of the navmesh's triangles from aStartTriIndex to aEndTriIndex.
// src: PC_PDB_2019 0x1424defc0 (GatherOpenEdges, file-local)
void GatherOpenEdges_BSTSmartPointer(const Unknown_NavMeshPtr& arspNavmesh, Unknown_EdgeArray& arOpenEdgesA, uint16_t aStartTriIndex, uint16_t aEndTriIndex)
{
    arOpenEdgesA.Clear();
    int count = arspNavmesh->GetTriangleCount();
    for (uint16_t tri = aStartTriIndex; tri < count && tri <= aEndTriIndex; ++tri) {
        BSNavmeshTriangle* pTri = &arspNavmesh->Triangles[tri];
        if (pTri && !pTri->IsDeleted()) {
            for (int edge = 0; edge < 3; ++edge) {
                if (!(pTri->TriangleFlags & (1 << edge)) && pTri->Triangles[edge] == 0xffff) {
                    NavMesh* navmesh = arspNavmesh;
                    arOpenEdgesA.Add(BSFastNavmeshEdgeHandle(navmesh, tri, edge));
                }
            }
        }
    }
}
}   // namespace ns_GatherOpenEdges_BSTSmartPointer

// @f4 0x1424df6b0  bspathfinding/BSDynamicNavmesh.cpp:335
namespace ns_PartitionNavmeshInCells {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char tes_2[];
__int64 TES_GetSkyCell(__int64);
__int64 GridCellArray_Get(__int64, int, int);
__int64 NavMesh_GetParentCell(__int64);
__int64 MemoryManager_GetThreadScrapHeap(__int64);
void MemoryManager_UpdateInitState(__int64, __int64);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
int BSDynamicNavmesh_lambda_0ac9e295_operator_call(__int64, __int64);
void BSTScatterTableBase_dtor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(__int64);

struct AllocFunctor {
    void* vtable;    // +0x0
    void* allocator; // +0x8
    AllocFunctor(void* a) : vtable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(a) {}
};

struct ZeroPair {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    ZeroPair() : a(0), b(0), c(0) {}
};

struct HeapPair {
    void* heap;
    uint64_t z;
    HeapPair(void* h) : heap(h), z(0) {}
};

void PartitionNavmeshInCells(__int64 arspNavmesh, __int64 arOutNewNavmeshesA)
{
    struct { __int64 q[12]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1012;
    unsigned int v1013;
    unsigned int addUninitialized;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 parentCell;
    __int64 pparentCell;
    __int64 v1046;
    __int64 v1048;
    __int64 v1049;
    __int64 v1063;
    __int64 threadScrapHeap;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1095;
    unsigned int v1096;
    unsigned int v1097;
    unsigned int v1098;
    unsigned int v1099;
    unsigned int v1100;
    unsigned int v1101;
    __int64 v1102;
    __int64 get;
    __int64 v1116;
    __int64 v1117;
    unsigned int v1122;
    __int64 v1131;
    __int64 skyCell;
    __int64 v1145;
    __int64 v1146;
    __int64 v1162;
    __int64 t6;
    __int64 t9;
    int t11;
    unsigned char t14;
    v1007 = (unsigned int)(*(int*)((char*)((__int64)(arOutNewNavmeshesA)) + 16));
    v1008 = (__int64)((__int64)(arspNavmesh));
    v1009 = (__int64)((__int64)(arOutNewNavmeshesA));
    v1010 = (__int64)((__int64)(arOutNewNavmeshesA) + (__int64)24);
    new ((AllocFunctor*)&lframe) AllocFunctor((void*)arOutNewNavmeshesA);
    v1012 = (__int64)((__int64)&lframe);
    v1013 = (unsigned int)((int)8);
    addUninitialized = (int)BSTArrayBase_AddUninitialized((__int64)(v1010), (__int64)(v1012), (int)((int)(v1007)), (int)((int)(v1013)));
    if (addUninitialized != (unsigned int)(-1)) {
        v1027 = (unsigned int)(addUninitialized);
        v1028 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        t6 = (__int64)(v1027 << (int)3);
        v1029 = (__int64)(v1028 + t6);
        if (v1029 != (__int64)0) {
            v1030 = (__int64)(*(__int64*)((char*)(v1008)));
            *(__int64*)((char*)(v1029)) = (__int64)(v1030);
            v1031 = (__int64)(*(__int64*)((char*)(v1008)));
            if (v1031 != (__int64)0) {
                t9 = (__int64)((__int64)&*(int*)((char*)(v1031) + 48));
                t11 = (int)_InterlockedIncrement((long*)(t9));
            }
        }
    }
    v1032 = (__int64)(*(__int64*)((char*)(v1008)));
    parentCell = (__int64)NavMesh_GetParentCell((__int64)(v1032));
    pparentCell = (__int64)(parentCell);
    if (parentCell != (__int64)0) {
        t14 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(parentCell) + 64) & (unsigned char)1);
        if (t14 == (unsigned char)0) {
            v1046 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator);
            new ((ZeroPair*)((char*)&lframe + 60)) ZeroPair();
            *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1046);
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                v1048 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                v1049 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                MemoryManager_UpdateInitState((__int64)(v1049), (__int64)(v1048));
            }
            v1063 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            threadScrapHeap = (__int64)MemoryManager_GetThreadScrapHeap((__int64)(v1063));
            v1077 = (__int64)((__int64)(*(__int64*)tes_2));
            new ((HeapPair*)((char*)&lframe + 80)) HeapPair((void*)threadScrapHeap);
            v1078 = (__int64)(*(__int64*)((char*)(v1077) + 88));
            v1079 = (__int64)((__int64)&pparentCell);
            *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1079);
            v1080 = (__int64)((__int64)&lframe + (__int64)48);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1008);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1009);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1080);
            if (v1078 != (__int64)0) {
                v1081 = (__int64)((__int64)&lframe + (__int64)16);
                BSDynamicNavmesh_lambda_0ac9e295_operator_call((__int64)(v1081), (__int64)(v1078));
            } else {
                v1095 = (__int64)(*(__int64*)((char*)(v1077) + 24));
                v1096 = (unsigned int)(*(int*)((char*)(v1095) + 16));
                v1097 = (unsigned int)((int)1);
                v1098 = (unsigned int)((unsigned int)0);
                if (v1096 != (unsigned int)0) {
                    do {
                        if (v1097 != (unsigned int)1) goto LCopy;
                        v1099 = (unsigned int)((unsigned int)0);
                        if (v1096 != (unsigned int)0) {
                            LocalL:;
                            if (v1097 == (unsigned int)1) {
                                v1100 = (unsigned int)(v1099);
                                v1101 = (unsigned int)(v1098);
                                v1102 = (__int64)(v1095);
                                get = (__int64)GridCellArray_Get((__int64)(v1102), (int)((int)(v1101)), (int)((int)(v1100)));
                                v1116 = (__int64)(*(__int64*)((char*)(get)));
                                if (v1116 != (__int64)0) {
                                    if ((unsigned char)*(unsigned char*)((char*)(v1116) + 68) == (unsigned char)8) {
                                        v1117 = (__int64)((__int64)&lframe + (__int64)16);
                                        v1122 = (int)BSDynamicNavmesh_lambda_0ac9e295_operator_call((__int64)(v1117), (__int64)(v1116));
                                        v1097 = (unsigned int)(v1122);
                                    }
                                }
                                v1099 = (unsigned int)(v1099 + (unsigned int)1);
                                if (v1099 < (unsigned int)*(int*)((char*)(v1095) + 16)) goto LocalL;
                            }
                        }
                        v1096 = (unsigned int)(*(int*)((char*)(v1095) + 16));
                        v1098 = (unsigned int)(v1098 + (unsigned int)1);
                    } while (v1098 < v1096);
                    if (v1097 != (unsigned int)1) goto LCopy;
                }
                v1131 = (__int64)(v1077);
                skyCell = (__int64)TES_GetSkyCell((__int64)(v1131));
                if (skyCell != (__int64)0) {
                    if ((unsigned char)*(unsigned char*)((char*)(skyCell) + 68) == (unsigned char)8) {
                        v1145 = (__int64)((__int64)&lframe + (__int64)16);
                        v1146 = (__int64)(skyCell);
                        BSDynamicNavmesh_lambda_0ac9e295_operator_call((__int64)(v1145), (__int64)(v1146));
                    }
                }
                LCopy:;
            }
            v1162 = (__int64)((__int64)&lframe + (__int64)56);
            BSTScatterTableBase_dtor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator((__int64)(v1162));
        }
    }
    return;
}
}   // namespace ns_PartitionNavmeshInCells

// @f4 0x1424e01c0  bspathfinding/BSDynamicNavmesh.cpp:494
namespace ns_SwapNavmesh {
extern "C" void* BSNavmesh_QNavmeshInfo(void* self);
extern "C" void NavMeshObstacleManager_RemoveTasksForNavmesh(void* a, void* b);
extern "C" void* BSNavmesh_QParentCell(void* self);
extern "C" void* PathingCell_GetCell(void* self);
extern "C" void TESObjectCELL_ReplaceNavmesh(void* self, void** a, void** b);
extern "C" void NavMesh_ForceSetFormID(void* self, uint32_t a);
extern "C" void* TESForm_GetFile(void* self, uint32_t a);
extern "C" void TESForm_SetFile(void* self, void* file);
extern "C" void BSNavmeshInfo_SetNavMesh(void* self, void* a);
extern "C" void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

struct Cls {
    uint8_t unk00[0x28];
    uint8_t unk28[0x08];
};

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" void SwapNavmesh(Cls* self, void* arg)
{
    void* navmeshInfo = BSNavmesh_QNavmeshInfo(&self->unk28);
    NavMeshObstacleManager_RemoveTasksForNavmesh(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, navmeshInfo);
    uint32_t ebp = *reinterpret_cast<uint32_t*>(navmeshInfo);
    void* rax = BSNavmesh_QParentCell(&self->unk28);
    void* rcx = *reinterpret_cast<void**>(rax);
    void* r = PathingCell_GetCell(rcx);
    if (r != nullptr) {
        void* slot1 = arg;
        if (arg != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(arg)->refCount);
        }
        void* slot0 = self;
        if (self != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(self)->refCount);
        }
        TESObjectCELL_ReplaceNavmesh(r, &slot0, &slot1);
        void* p0 = slot0;
        if (p0 != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(p0)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p0);
                delete reinterpret_cast<NavMesh*>(p0);
            }
        }
        void* p1 = slot1;
        if (p1 != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(p1)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p1);
                delete reinterpret_cast<NavMesh*>(p1);
            }
        }
    }
    NavMesh_ForceSetFormID(self, 0);
    NavMesh_ForceSetFormID(arg, ebp);
    void* file = TESForm_GetFile(self, 0xFFFFFFFFU);
    TESForm_SetFile(arg, file);
    void* edx;
    if (arg != nullptr) {
        edx = reinterpret_cast<uint8_t*>(arg) + 0x28;
    } else {
        edx = nullptr;
    }
    BSNavmeshInfo_SetNavMesh(navmeshInfo, edx);
}
}   // namespace ns_SwapNavmesh

// @f4 0x1424e0590  bspathfinding/BSDynamicNavmesh.cpp:597
namespace ns_BreakWouldInvertNormal {
struct Shape;
struct Transform;

// Output of the separation query.
struct SeparationResult
{
    uint64_t feature;
    float distance;  // 0x08
    float pad0c;
};

void BSNavmeshMath_CalculateTriangleNormalAndArea(const Shape* from, const Shape* to, const Transform* transform, SeparationResult* result);

// Returns false when the first shape is separated from both others along the query direction.
bool BreakWouldInvertNormal(const Shape* arBreakPos, const Shape* arEdgePos0, const Shape* arEdgePos1, const Transform* arOppVertPos)
{
    bool overlaps = true;
    SeparationResult normal;
    BSNavmeshMath_CalculateTriangleNormalAndArea(arEdgePos0, arBreakPos, arOppVertPos, &normal);
    if (normal.distance > 0.0f)
    {
        BSNavmeshMath_CalculateTriangleNormalAndArea(arBreakPos, arEdgePos1, arOppVertPos, &normal);
        if (normal.distance > 0.0f)
            overlaps = false;
    }
    return overlaps;
}
}   // namespace ns_BreakWouldInvertNormal

// @f4 0x1424e0820  bspathfinding/BSDynamicNavmesh.cpp:1223
namespace ns_DynamicNavmesh_BuildThread_InjectNewNavmeshes_NavmeshInjection_GetMaxHeight {
struct NavmeshInfo
{
    char m_pad0[0xF8];
    float fHeight;
};

struct NavmeshBuild
{
    char m_pad0[0xA8];
    NavmeshInfo** pNavmeshes;
    uint32_t uCapacity;
    char m_pad1[0x4];
    uint32_t uCount;
};

struct Cursor
{
    NavmeshInfo** pCur;
};

float DynamicNavmesh_BuildThread_InjectNewNavmeshes_NavmeshInjection_GetMaxHeight(NavmeshBuild** ppBuild)
{
    NavmeshBuild* pBuild = *ppBuild;
    float fMaxHeight = -FLT_MAX;
    NavmeshInfo** pEnd = 0;
    Cursor cur = { 0 };
    if (pBuild->uCount)
        cur.pCur = pBuild->pNavmeshes;
    if (pBuild->uCount)
        pEnd = pBuild->pNavmeshes + pBuild->uCount;
    for (; cur.pCur != pEnd; ++cur.pCur)
    {
        if ((*cur.pCur)->fHeight > fMaxHeight)
            fMaxHeight = (*cur.pCur)->fHeight;
    }
    return fMaxHeight;
}
}   // namespace ns_DynamicNavmesh_BuildThread_InjectNewNavmeshes_NavmeshInjection_GetMaxHeight

// @f4 0x1424e0d70  bspathfinding/BSDynamicNavmesh.cpp:1666
namespace ns_DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CompareScores {
// a portal between two navmeshes, collected by DynamicNavmesh::BuildThread::ConnectExternalPortals
struct ValidPortalLink
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float sortKey;   // +0x30
    uint32_t unk34;
};

// sorts the links by falling key
int DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CompareScores(const ValidPortalLink& arLink0, const ValidPortalLink& arLink1)
{
    if (arLink0.sortKey > arLink1.sortKey)
        return -1;
    return arLink1.sortKey > arLink0.sortKey ? 1 : 0;
}
}   // namespace ns_DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CompareScores

// @f4 0x1424e0e60  bspathfinding/BSDynamicNavmesh.cpp:1712
struct Request {
    void* object;
    uint16_t first;
    uint16_t unused0A[3];
    uint32_t second;
    uint32_t unused14;
    void* third;
    uint16_t fourth;
    uint16_t unused22[3];
    uint32_t fifth;
};

void BSNavmesh_CreatePortal(void* object, uint16_t first, uint32_t second, void* third, uint16_t fourth, uint32_t fifth);

// Unpacks the request record into the arguments of BSNavmesh_CreatePortal.
void DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CreatePortal(const Request* request)
{
    BSNavmesh_CreatePortal(request->object, request->first, request->second, request->third, request->fourth, request->fifth);
}

// @f4 0x1424e1230  bspathfinding/BSDynamicNavmesh.cpp:2268
namespace ns_BSDynamicNavmesh_lambda_04502ff3_operator_call {
// Stand-ins for the refcounted object and its holders (Q5 flagged until include/ has them).
struct NavMesh {
    virtual void Slot0(int);

    void* SourceFiles;            // +0x08
    void* unk10;            // +0x10
    void* unk18;            // +0x18
    void* unk20;            // +0x20
    void* unk28;            // +0x28
    long uiRefCount;              // +0x30
};

struct Inner {
    void* f00;              // +0x00
    void* f08;              // +0x08
    void* f10;              // +0x10
    void* f18;              // +0x18
    void* f20;              // +0x20
    void* f28;              // +0x28
    void* f30;              // +0x30
    void* f38;              // +0x38
    void* f40;              // +0x40
};

struct Arg2 {
    Inner* f00;   // +0x00
    void* unk08;            // +0x08
    void* f10;              // +0x10
    void* unk18;            // +0x18
    void* unk20;            // +0x20
    uint32_t f28;           // +0x28
};

extern bool SwapNavmesh(NavMesh*, void*);
extern void NavMeshInfo_SetNavMesh(void*, void*);
extern void TESForm_SetDisabled(NavMesh*, bool);

int BSDynamicNavmesh_lambda_04502ff3_operator_call(void* self, Arg2* arReplacementRecord, bool* arbShouldRemove)
{
    *arbShouldRemove = true;
    void* f = arReplacementRecord->f00->f40;
    if (f) {
        NavMesh* o = (NavMesh*)((char*)f - 0x28);
        if (o) {
            _InterlockedIncrement(&o->uiRefCount);
            if (arReplacementRecord->f28 == 0) {
                SwapNavmesh(o, arReplacementRecord->f10);
                NavMeshInfo_SetNavMesh(arReplacementRecord->f00, arReplacementRecord->f10);
                TESForm_SetDisabled(o, true);
            } else {
                *arbShouldRemove = false;
            }
            if (_InterlockedDecrement(&o->uiRefCount) == 0) {
                o->Slot0(true);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDynamicNavmesh_lambda_04502ff3_operator_call

// @f4 0x1424e12f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDynamicNavmesh_lambda_e9cf34b3_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSDynamicNavmesh_lambda_e9cf34b3_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSDynamicNavmesh_lambda_e9cf34b3_operator_call

// @f4 0x1424e1370  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDynamicNavmesh_lambda_f46ba3a2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSDynamicNavmesh_lambda_f46ba3a2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSDynamicNavmesh_lambda_f46ba3a2_operator_call

// @f4 0x1424e13f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDynamicNavmesh_lambda_9f90dfd4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSDynamicNavmesh_lambda_9f90dfd4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSDynamicNavmesh_lambda_9f90dfd4_operator_call

// @f4 0x1424e14c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDynamicNavmesh_lambda_ea62158f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSDynamicNavmesh_lambda_ea62158f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDynamicNavmesh_lambda_ea62158f_operator_call

// @f4 0x1424e14e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDynamicNavmesh_lambda_ea62158f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDynamicNavmesh_lambda_ea62158f_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BSDynamicNavmesh_lambda_ea62158f_helper_func_cdecl

// @f4 0x1424e1530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDynamicNavmesh_lambda_1b4b6d8b_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool BSDynamicNavmesh_lambda_1b4b6d8b_operator_call(const void* visitor, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_BSDynamicNavmesh_lambda_1b4b6d8b_operator_call

// @f4 0x1424e1580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDynamicNavmesh_lambda_1b4b6d8b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDynamicNavmesh_lambda_1b4b6d8b_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSDynamicNavmesh_lambda_1b4b6d8b_helper_func_cdecl

// @f4 0x1424e1600  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDynamicNavmesh_lambda_c2059022_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1424e1650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDynamicNavmesh_lambda_c2059022_helper_func_cdecl {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool BSDynamicNavmesh_lambda_c2059022_helper_func_cdecl(Asset* const& aHandle)
{
    NotifyChangedAsset(aHandle, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_BSDynamicNavmesh_lambda_c2059022_helper_func_cdecl

// @f4 0x1424e16d0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BSDynamicNavmesh_lambda_905bb86d_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1424e1730  bsmain/Setting.h:728
namespace ns_BSDynamicNavmesh_lambda_3b5ab9fd_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BSDynamicNavmesh_lambda_3b5ab9fd_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->result &= state->checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_BSDynamicNavmesh_lambda_3b5ab9fd_operator_call

// @f4 0x1424e1770  bscore/bstarrayalg.h:351
namespace ns_AddUnique_NavMesh {
struct Array
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int BSTArray_Add_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(void** item) throw();   // push back
    int AddUnique_NavMesh(void** item);
};

int Array::AddUnique_NavMesh(void** arValue)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *arValue)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = BSTArray_Add_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(arValue);
    return result;
}
}   // namespace ns_AddUnique_NavMesh

// @f4 0x1424e18e0  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_InjectNewNavmeshes {
// One stored heap element.  src: reasoned name
struct HeapElement {
    void* m_pValue;
};

// A binary heap: the element storage starts at +8.  src: reasoned name
struct HeapStorage {
    uint8_t pad000[8];
    HeapElement* m_pData;       // 0x08
};

// Orders two elements; negative when the first sorts before the second.
// src: reasoned name
typedef int (*HeapCompareFn)(const void* left, const void* right);

// Moves the element at index down the heap until both children sort after it.
// src: reasoned name
void ArrayBuildHeap_InjectNewNavmeshes(HeapStorage* self, uint32_t auiStart, uint32_t auiEnd, HeapCompareFn arFunctor)
{
    HeapElement value = self->m_pData[auiStart];
    uint32_t child = auiStart * 2 + 1;

    if (child < auiEnd) {
        do {
            uint32_t right = child + 1;
            if (right < auiEnd && arFunctor(&self->m_pData[child], &self->m_pData[right]) < 0)
                child = right;
            if (arFunctor(&self->m_pData[child], &value) < 0)
                break;
            HeapElement* hole = self->m_pData + auiStart;
            HeapElement* found = self->m_pData + child;
            *hole = *found;
            auiStart = child;
            child = child * 2 + 1;
        } while (child < auiEnd);
    }

    self->m_pData[auiStart] = value;
}
}   // namespace ns_ArrayBuildHeap_InjectNewNavmeshes

// @f4 0x1424e19a0  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_ConnectExternalPortals {
// src: PC_PDB_2019 0x1424e19a0


struct BSFastNavmeshTriHandle {
	BSFastNavmeshTriHandle() {}
	BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
	BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
	{
		pNavMesh = other.pNavMesh;
		usTriangle = other.usTriangle;
		return *this;
	}

	BSNavmesh* pNavMesh;
	unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
	BSFastNavmeshEdgeHandle() {}
	BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
	BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
	{
		BSFastNavmeshTriHandle::operator=(other);
		iEdgeIndex = other.iEdgeIndex;
		return *this;
	}

	int iEdgeIndex;
};

// The array's element type is local to DynamicNavmesh::BuildThread::ConnectExternalPortals in the game.
struct ValidPortalLink {
	BSFastNavmeshEdgeHandle First;
	BSFastNavmeshEdgeHandle Second;
	float fScore;
};

struct ValidPortalLinkArray {
	void* allocator;
	ValidPortalLink* data;
};

void ArrayBuildHeap_ConnectExternalPortals(ValidPortalLinkArray& arArray, unsigned int auiStart, unsigned int auiEnd, int (&arFunctor)(const ValidPortalLink&, const ValidPortalLink&))
{
	ValidPortalLink start = arArray.data[auiStart];
	unsigned int hole = auiStart;
	unsigned int child = 2 * auiStart + 1;

	while (child < auiEnd) {
		if (child + 1 < auiEnd && arFunctor(arArray.data[child], arArray.data[child + 1]) < 0)
			++child;
		if (arFunctor(arArray.data[child], start) < 0)
			break;
		arArray.data[hole] = arArray.data[child];
		hole = child;
		child = 2 * child + 1;
	}
	arArray.data[hole] = start;
}
}   // namespace ns_ArrayBuildHeap_ConnectExternalPortals

// @f4 0x1424e1b20  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BuildThread {
struct NavmeshReplacementRecord
{
    void* owner;
    uint64_t field08;
    void* navMesh;
    uint64_t field18;
    uint64_t field20;
    uint32_t state;
    uint32_t field2c;
};

struct NavMeshRef
{
    void** vtable;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    volatile long refCount;
};

struct NavMeshPtr
{
    NavMeshRef* pPtr; // +0x0
};

void SwapNavmesh(NavMeshRef*, void*);
void NavMeshInfo_SetNavMesh(void*, void*);
void TESForm_SetDisabled(NavMeshRef*, bool);
void BSTArray_DestructItems_BuildThread(void*, uint32_t, uint32_t);
void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);

struct RemoveFunctor
{
    bool operator()(NavmeshReplacementRecord& rec) const
    {
        bool remove = true;
        void* raw = *(void**)((uint8_t*)rec.owner + 0x40);
        if (raw != 0)
        {
            NavMeshPtr nav = { (NavMeshRef*)((uint8_t*)raw - 0x28) };
            if (nav.pPtr != 0)
            {
                _InterlockedIncrement(&nav.pPtr->refCount);
                if (rec.state == 0)
                {
                    SwapNavmesh(nav.pPtr, rec.navMesh);
                    NavMeshInfo_SetNavMesh(rec.owner, rec.navMesh);
                    TESForm_SetDisabled(nav.pPtr, true);
                }
                else
                {
                    remove = false;
                }
                if ((_InterlockedDecrement(&nav.pPtr->refCount)) == 0)
                    ((void (*)(NavMeshRef*, int))nav.pPtr->vtable[0])(nav.pPtr, 1);
            }
        }
        return remove;
    }
};

class NavmeshReplaceArray : public BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator>
{
public:
    struct It
    {
        NavmeshReplacementRecord* pCurrent; // +0x0

        It(const NavmeshReplaceArray& a, uint32_t i) { pCurrent = !a.size ? 0 : (NavmeshReplacementRecord*)a.data + i; }
        It(const It& o) : pCurrent(o.pCurrent) {}
        ~It() {}
        It& operator=(const It& r) { if (this != &r) pCurrent = r.pCurrent; return *this; }
        bool operator!=(const It& r) const { return pCurrent != r.pCurrent; }
        NavmeshReplacementRecord& operator*() const { return *pCurrent; }
    };

    void BSTArray_ConditionalRemove_BuildThread(const RemoveFunctor& aFunctor, bool abRemoveFast);
};

void NavmeshReplaceArray::BSTArray_ConditionalRemove_BuildThread(const RemoveFunctor& aFunctor, bool abRemoveFast)
{
    It curr(*this, 0);

    while (curr != It(*this, size) && true)
    {
        if (aFunctor(*curr))
        {
            if (abRemoveFast)
            {
                uint32_t moveCount = 1;
                uint32_t index = (uint32_t)(curr.pCurrent - (NavmeshReplacementRecord*)data);
                uint32_t tail = size - index - 1;
                if (tail < moveCount)
                    moveCount = tail;

                BSTArray_DestructItems_BuildThread(this, index, 1);
                BSTArrayBase_MoveItems((uint8_t*)this + 0x10, data, (int)index, (int)(size - moveCount), (int)moveCount, 0x30);
                --size;
                curr = It(*this, index);
            }
            else
            {
                uint32_t index = (uint32_t)(curr.pCurrent - (NavmeshReplacementRecord*)data);
                if (size == 1)
                {
                    if (data != 0)
                    {
                        BSTArray_DestructItems_BuildThread(this, 0, 1);
                        size = 0;
                    }
                }
                else
                {
                    BSTArray_DestructItems_BuildThread(this, index, 1);
                    BSTArrayBase_MoveItems((uint8_t*)this + 0x10, data, (int)index, (int)(index + 1), (int)(size - index - 1), 0x30);
                    --size;
                }

                curr = It(*this, index);
            }
        }
        else
        {
            ++curr.pCurrent;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BuildThread

// @f4 0x1424e1ff0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_NavmeshReplacementRecord {
class NavMesh {
    unsigned char formAndMeshBases[0x30];
    long refCount;
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            other.ptr->IncRefCount();
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> class BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(const BSTArray&) throw();
public:
    BSTArray(const BSTArray& other) { BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(other); }
};

class DynamicNavmesh {
public:
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            void* owner;
            NiPointer<NavMesh> original;
            NiPointer<NavMesh> replacement;
            BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator> related;
        };
    };
};
typedef DynamicNavmesh::BuildThread::NavmeshReplacementRecord Record;

template<> template<>
// src: PC_PDB_2019 0x1424e1ff0
void BSTArray<Record, BSTArrayHeapAllocator>::ConstructItems<const Record&>(
    unsigned aiStartIndex, unsigned aiCount, const Record& aP0)
{
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Record(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_NavmeshReplacementRecord

// @f4 0x1424e4000  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSDynamicNavmesh_2 {
// A reference-counted engine object; the shared count is its first word.
// src: reasoned name
struct RefCountedObject
{
    volatile long refCount;  // 0x00
};

// A strong pointer that owns one reference to a RefCountedObject.  src: reasoned name
struct RefPtr
{
    RefCountedObject* ptr;  // 0x00

    RefPtr& operator=(RefCountedObject* object);
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, int32_t mode);
extern "C" void DynamicNavmesh_BuildTask_dtor(RefCountedObject* object);

// Takes a reference to the new object, drops the old one and frees the old object
// through the engine heap when its last reference goes away.
// src: reasoned name
RefPtr& RefPtr::operator=(RefCountedObject* object)
{
    RefCountedObject* old = this->ptr;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        this->ptr = object;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                DynamicNavmesh_BuildTask_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, 0);
            }
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSDynamicNavmesh_2

// @f4 0x1424e40b0
namespace ns_BSNavmeshMath_OrientedBoundingBox_operator_assign {
struct NiPoint4 {
    float x, y, z, w;
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) { Set(pt.x, pt.y, pt.z, pt.w); return *this; }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

namespace BSNavmeshMath {
class OrientedBoundingBox {
public:
    OrientedBoundingBox& operator=(const OrientedBoundingBox& __that);
    NiTransform Transform;
    NiPoint3 MinLocalPos;
    NiPoint3 MaxLocalPos;
    float pad;
};

// src: PC_PDB_2019 0x1424e40b0
OrientedBoundingBox& OrientedBoundingBox::operator=(const OrientedBoundingBox& __that)
{
    Transform = __that.Transform;
    MinLocalPos = __that.MinLocalPos;
    MaxLocalPos = __that.MaxLocalPos;
    return *this;
}
}
}   // namespace ns_BSNavmeshMath_OrientedBoundingBox_operator_assign

// @f4 0x1424e4160  bssystem/BSTSmartPointer.h:258
namespace ns_BSTSmartPointer_operator_not {
struct Object
{
    bool BSTSmartPointer_operator_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::BSTSmartPointer_operator_not() const
{
    return value == NULL;
}
}   // namespace ns_BSTSmartPointer_operator_not

// @f4 0x1424e4170  bscore/BSTObjectArena.h:485
namespace ns_BSTObjectArena_Iterator_operator_eq_BSTSmartPointer {
class NiObject {
public:
    bool BSTObjectArena_Iterator_operator_eq_BSTSmartPointer(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_operator_eq_BSTSmartPointer(const NiObject* aRhs)
{
    return vtable == aRhs->vtable;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_eq_BSTSmartPointer

// @f4 0x1424e4180  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_NavMeshInfo_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_NavMeshInfo_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_NavMeshInfo_operator_ne(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_NavMeshInfo_operator_ne

// @f4 0x1424e4190  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_operator_ne_InjectedNavmeshRecord {
class NiObject {
public:
    bool BSTArrayConstIterator_operator_ne_InjectedNavmeshRecord(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_operator_ne_InjectedNavmeshRecord(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_operator_ne_InjectedNavmeshRecord

// @f4 0x1424e41a0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_operator_ne_InjectNewNavmeshes {
class NiObject {
public:
    bool BSTArrayConstIterator_operator_ne_InjectNewNavmeshes(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_operator_ne_InjectNewNavmeshes(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_operator_ne_InjectNewNavmeshes

// @f4 0x1424e41b0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_DynamicNavmesh_NavmeshPartition_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_DynamicNavmesh_NavmeshPartition_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_DynamicNavmesh_NavmeshPartition_operator_ne(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_DynamicNavmesh_NavmeshPartition_operator_ne

// @f4 0x1424e41c0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_operator_ne_NavmeshReplacementRecord {
class NiObject {
public:
    bool BSTArrayConstIterator_operator_ne_NavmeshReplacementRecord(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_operator_ne_NavmeshReplacementRecord(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_operator_ne_NavmeshReplacementRecord

// @f4 0x1424e41d0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_ne(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_ne

// @f4 0x1424e41e0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_DynamicNavmesh_PrecutActivationRecord_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_DynamicNavmesh_PrecutActivationRecord_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_DynamicNavmesh_PrecutActivationRecord_operator_ne(const NiObject* aCIt)
{
    return vtable != aCIt->vtable;
}
}   // namespace ns_BSTArrayConstIterator_DynamicNavmesh_PrecutActivationRecord_operator_ne

// @f4 0x1424e41f0  bscore/BSTObjectArena.h:488
namespace ns_BSTObjectArena_Iterator_operator_ne_BSTSmartPointer {
class NiObject {
public:
    bool BSTObjectArena_Iterator_operator_ne_BSTSmartPointer(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_operator_ne_BSTSmartPointer(const NiObject* aRhs)
{
    return vtable != aRhs->vtable;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_ne_BSTSmartPointer

// @f4 0x1424e4200  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_InjectNewNavmeshes {
struct Object
{
    uint64_t* BSTArray_operator_index_InjectNewNavmeshes(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object::BSTArray_operator_index_InjectNewNavmeshes(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_InjectNewNavmeshes

// @f4 0x1424e4210  bscore/BSTArray.inl:462
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt8Stride24(const uint32_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 9;
}

// @f4 0x1424e4220  bscore/BSTArray.inl:462
// src: reasoned - returns *self + idx*48
void* BSTArray_operator_index_NavmeshReplacementRecord(void* self, int idx)
{
    return (char*)*(void**)self + (unsigned long long)(unsigned int)idx * 48ULL;
}

// @f4 0x1424e4230  bscore/BSTArray.inl:462
// src: reasoned - returns *self + idx*192
void* BSTArray_operator_index_OperationRecord(void* self, int idx)
{
    return (char*)*(void**)self + (unsigned long long)(unsigned int)idx * 192ULL;
}

// @f4 0x1424e4240  bscore/BSTArray.inl:462
struct Entry128 {
    char bytes[0x80];
};

// Returns the address of entry `index` in the array of 0x80-byte entries the object points to.
Entry128* BSTArray_operator_index_PrecutActivationRecord(Entry128** entries, unsigned int index)
{
    return *entries + index;
}

// @f4 0x1424e4250  bscore/BSTArray.inl:462
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8Stride38(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0x38;
}

// @f4 0x1424e4260  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_BSDynamicNavmesh {
struct Object
{
    uint64_t* BSTArray_operator_index_BSDynamicNavmesh(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object::BSTArray_operator_index_BSDynamicNavmesh(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BSDynamicNavmesh

// @f4 0x1424e4270  bscore/BSTArray.inl:471
namespace ns_BSTArray_operator_index_BSDynamicNavmesh_2 {
struct Object
{
    uint64_t* BSTArray_operator_index_BSDynamicNavmesh_2(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object::BSTArray_operator_index_BSDynamicNavmesh_2(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BSDynamicNavmesh_2

// @f4 0x1424e4280  bssystem/BSTSmartPointer.h:264
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*TestFunction)();

// The "safe bool" conversion of a handle: BSTSmartPointerPrivate_IfHelperDummy when the handle's pointer is set, otherwise null.
TestFunction BSTSmartPointer_operator_cast_void_cdecl_void_DynamicNavmesh(void** handle)
{
    if (*handle == 0) {
        return 0;
    }
    return &BSTSmartPointerPrivate_IfHelperDummy;
}

// @f4 0x1424e42a0  bssystem/BSTSmartPointer.h:255
__int64 BSTSmartPointer_operator_arrow_DynamicNavmesh(const __int64* value)
{
    return *value;
}

// @f4 0x1424e42b0  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x1424e42c0  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_NiPointer_BSNavmeshObstacleData_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x1424e42d0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_NavMeshInfo_operator_mul {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTArrayIterator_NavMeshInfo_operator_mul(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTArrayIterator_NavMeshInfo_operator_mul

// @f4 0x1424e42e0  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_BSFastNavmeshEdgeHandle_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x1424e42f0  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_operator_mul_InjectedNavmeshRecord(const __int64* value)
{
    return *value;
}

// @f4 0x1424e4300  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_operator_mul_InjectNewNavmeshes(const __int64* value)
{
    return *value;
}

// @f4 0x1424e4310  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_DynamicNavmesh_NavmeshPartition_operator_mul {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTArrayIterator_DynamicNavmesh_NavmeshPartition_operator_mul(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTArrayIterator_DynamicNavmesh_NavmeshPartition_operator_mul

// @f4 0x1424e4320  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_operator_mul_NavmeshReplacementRecord(const __int64* value)
{
    return *value;
}

// @f4 0x1424e4330  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_DynamicNavmesh_OperationRecord_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x1424e4340  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_DynamicNavmesh_PrecutActivationRecord_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x1424e4350  bscore/BSTObjectArena.h:517
namespace ns_BSTObjectArena_Iterator_operator_mul_BSTSmartPointer {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTObjectArena_Iterator_operator_mul_BSTSmartPointer(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BSTSmartPointer

// @f4 0x1424e4360  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_inc {
struct Object
{
    Object& BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_inc();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object& Object::BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_inc()
{
    value += 0xc0;
    return *this;
}
}   // namespace ns_BSTArrayConstIterator_DynamicNavmesh_OperationRecord_operator_inc

// @f4 0x1424e4370  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_NiPointer_BSNavmeshObstacleData_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_NiPointer_BSNavmeshObstacleData_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_BSNavmeshObstacleData_operator_inc

// @f4 0x1424e4380  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_NavMeshInfo_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_NavMeshInfo_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NavMeshInfo_operator_inc

// @f4 0x1424e4390  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSFastNavmeshEdgeHandle_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_BSFastNavmeshEdgeHandle_operator_inc(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace ns_BSTArrayIterator_BSFastNavmeshEdgeHandle_operator_inc

// @f4 0x1424e43a0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_InjectedNavmeshRecord {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_operator_inc_InjectedNavmeshRecord(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace ns_BSTArrayIterator_operator_inc_InjectedNavmeshRecord

// @f4 0x1424e43b0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_InjectNewNavmeshes {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_operator_inc_InjectNewNavmeshes(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_operator_inc_InjectNewNavmeshes

// @f4 0x1424e43c0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_DynamicNavmesh_NavmeshPartition_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_DynamicNavmesh_NavmeshPartition_operator_inc(Obj* self) { self->m_value += 0x24; return self; }
}   // namespace ns_BSTArrayIterator_DynamicNavmesh_NavmeshPartition_operator_inc

// @f4 0x1424e43d0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_NavmeshReplacementRecord {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_operator_inc_NavmeshReplacementRecord(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace ns_BSTArrayIterator_operator_inc_NavmeshReplacementRecord

// @f4 0x1424e43e0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_DynamicNavmesh_OperationRecord_operator_inc {
struct Object
{
    Object& BSTArrayIterator_DynamicNavmesh_OperationRecord_operator_inc();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object& Object::BSTArrayIterator_DynamicNavmesh_OperationRecord_operator_inc()
{
    value += 0xc0;
    return *this;
}
}   // namespace ns_BSTArrayIterator_DynamicNavmesh_OperationRecord_operator_inc

// @f4 0x1424e43f0  bscore/BSTArray.inl:1729
// BSTArrayIterator_DynamicNavmesh_PrecutActivationRecord_operator_inc: adds 0x80 to the qword it points to, returns the pointer.
__int64 *BSTArrayIterator_DynamicNavmesh_PrecutActivationRecord_operator_inc(__int64 *x)
{
    *x += 0x80;
    return x;
}

// @f4 0x1424e4400  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary100(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x100;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x1424e4430
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_BuildTask_dtor(void*, int);

void* DynamicNavmesh_BuildTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DynamicNavmesh_BuildTask_dtor(apArg1, apArg2);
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

// @f4 0x1424e4490
namespace ns_DynamicNavmesh_BuildThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_BuildThread_dtor(void*, int);

void* DynamicNavmesh_BuildThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DynamicNavmesh_BuildThread_dtor(apArg1, apArg2);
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
}   // namespace ns_DynamicNavmesh_BuildThread_scalar_deleting_dtor

// @f4 0x1424e44f0
namespace ns_DynamicNavmesh_BuildThread_InjectedNavmeshRecord_scalar_deleting_dtor {
struct BSPathingCell
{
    virtual ~BSPathingCell();
    long uiRefCount;
};

struct NavMesh
{
    virtual ~NavMesh();
    uint64_t bufferState[5];
    long uiRefCount;
};

struct InjectedNavmeshRecord
{
    const void* dispatch;
    BSPathingCell* resource;
    uint64_t bindingState;
    NavMesh* buffer;
};

template <class Resource>
inline void ReleaseResource(Resource* resource)
{
    if (resource && !_InterlockedDecrement(&resource->uiRefCount))
        delete resource;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

InjectedNavmeshRecord* DynamicNavmesh_BuildThread_InjectedNavmeshRecord_scalar_deleting_dtor(InjectedNavmeshRecord* binding, uint32_t deletionFlags)
{
    ReleaseResource(binding->buffer);
    ReleaseResource(binding->resource);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, binding, false);
    }
    return binding;
}
}   // namespace ns_DynamicNavmesh_BuildThread_InjectedNavmeshRecord_scalar_deleting_dtor

// @f4 0x1424e4580
namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;
struct NavMesh{virtual void DeleteThis(unsigned);void* field08;void* field10;void* field18;void* field20;void* field28;long count;};struct Part{void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor();};struct NavmeshReplacementRecord{void* field0;NavMesh* first;NavMesh* second;Part part;NavmeshReplacementRecord* DynamicNavmesh_BuildThread_NavmeshReplacementRecord_scalar_deleting_dtor(unsigned);};NavmeshReplacementRecord* NavmeshReplacementRecord::DynamicNavmesh_BuildThread_NavmeshReplacementRecord_scalar_deleting_dtor(unsigned flags){part.BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor();NavMesh* p=second;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis(1);p=first;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis(1);if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_scalar_deleting_dtor

// @f4 0x1424e4620
namespace ns_DynamicNavmesh_OperationRecord_scalar_deleting_dtor {
struct OperationRecord;
struct NavMesh;

struct OperationRecord
{
    uint8_t pad0[0x70];
    NavMesh* m70; // +0x70
    uint8_t pad78[0x18];
    unsigned char m90; // +0x90
    uint8_t pad91[0x17];
    unsigned char ma8; // +0xa8
};

struct NavMesh
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int uiRefCount; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* DynamicNavmesh_OperationRecord_scalar_deleting_dtor(OperationRecord* apArg1, int apArg2)
{
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(&apArg1->ma8);
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(&apArg1->m90);
    if (apArg1->m70 != 0)
    {
        NavMesh* value3 = apArg1->m70;
        if (_InterlockedDecrement((long*)&apArg1->m70->uiRefCount) == 0)
        {
            value3->vf0(1);
        }
    }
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
}   // namespace ns_DynamicNavmesh_OperationRecord_scalar_deleting_dtor

// @f4 0x1424e46c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_Add {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NavMeshInfo* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NavMeshInfoPtrArray::Add(NavMeshInfo* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NavMeshInfo*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NavMeshInfo**>(data)[index]) NavMeshInfo*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_Add

// @f4 0x1424e4720  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_InjectedNavmeshRecord {
struct Object;
struct InjectedNavmeshRecord;
struct Elem2_0;
struct BSPathingCell;
struct NavMesh;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct InjectedNavmeshRecord
{
	unsigned int u0;
	char pad04[0x4];
	BSPathingCell* p8;
	unsigned __int64 u10;
	NavMesh* p18;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	BSPathingCell* p8;
	unsigned __int64 u10;
	NavMesh* p18;
};

struct BSPathingCell
{
	char pad00[0x8];
	volatile long u8;
};

struct NavMesh
{
	char pad00[0x30];
	volatile long u30;
};

unsigned int BSTArray_Add_InjectedNavmeshRecord(Object* apThis, InjectedNavmeshRecord* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x20);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aValue->u0;
	v2->p8 = aValue->p8;
	BSPathingCell* v3 = aValue->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->u10 = aValue->u10;
	v2->p18 = aValue->p18;
	NavMesh* p182 = aValue->p18;
	if (p182)
	{
	_InterlockedIncrement(&p182->u30);
	}
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_InjectedNavmeshRecord

// @f4 0x1424e47c0  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_InjectNewNavmeshes {

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_Add_InjectNewNavmeshes(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_Add_InjectNewNavmeshes

// @f4 0x1424e4800  bscore/BSTArray.inl:616
namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Add {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 36);
}
}   // namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Add

// @f4 0x1424e4840  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_NavmeshReplacementRecord {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable

// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::BSTArray(copy)  // src: PDB 1.10.155
extern void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(void* aDst, const void* aSrc);

// NavMesh  // src: PDB 1.10.155
struct NavMesh
{
    char pad[0x30];
    volatile long refCount;  // 0x30
};

// The dynamic list of obstacles carried by a replacement record.  // src: PDB 1.10.155
struct ObstacleArray
{
    char data[0x18];
};

// DynamicNavmesh::BuildThread::NavmeshReplacementRecord  // src: PDB 1.10.155
struct NavmeshReplacementRecord
{
    void* pInfo;                 // 0x00
    NavMesh* spNewNavmesh;       // 0x08
    NavMesh* spOriginalNavmesh;  // 0x10
    ObstacleArray spObstaclesA;  // 0x18
};

// BSTArray<NavmeshReplacementRecord,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ReplacementArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const unsigned char* vftable;
    ReplacementArray* allocator;
};

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_NavmeshReplacementRecord(ReplacementArray* array, const NavmeshReplacementRecord* aValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    arFunctor.allocator = array;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
        array->allocator.capacity, sizeof(NavmeshReplacementRecord));
    arFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFFu)
    {
        NavmeshReplacementRecord* element =
            reinterpret_cast<NavmeshReplacementRecord*>(array->allocator.data) + index;
        if (element != nullptr)
        {
            element->pInfo = aValue->pInfo;
            element->spNewNavmesh = aValue->spNewNavmesh;
            if (aValue->spNewNavmesh != nullptr)
                _InterlockedIncrement(&aValue->spNewNavmesh->refCount);
            element->spOriginalNavmesh = aValue->spOriginalNavmesh;
            if (aValue->spOriginalNavmesh != nullptr)
                _InterlockedIncrement(&aValue->spOriginalNavmesh->refCount);
            BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(&element->spObstaclesA, &aValue->spObstaclesA);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_NavmeshReplacementRecord

// @f4 0x1424e48f0  bscore/BSTArray.inl:584
extern void BSTArray_ConstructItems_DynamicNavmesh(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeC0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xc0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_DynamicNavmesh(fields, index, 1, value);
    }
    return index;
}

// @f4 0x1424e4a20  bscore/BSTArray.inl:616
namespace ns_BSTArray_DynamicNavmesh_PrecutActivationRecord_BSTArrayHeapAllocator_Add {
// DynamicNavmesh::PrecutActivationRecord  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct PrecutActivationRecord {
    PrecutActivationRecord() : weight(1.0f) {}

    uint8_t unset00[0x4C];  // src: reasoned (not set by the constructor)
    float weight;  // src: reasoned (1 by default)
    uint8_t unset50[0x30];
};

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t PrecutActivationRecordArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PrecutActivationRecord));
    if (index != (uint32_t)-1) {
        new (&static_cast<PrecutActivationRecord*>(data)[index]) PrecutActivationRecord;
    }
    return index;
}
}   // namespace ns_BSTArray_DynamicNavmesh_PrecutActivationRecord_BSTArrayHeapAllocator_Add

// @f4 0x1424e4a70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ConnectExternalPortals {
struct Object;
struct ValidPortalLink;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct ValidPortalLink
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x6];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x6];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
	char pad34[0x4];
};

unsigned int BSTArray_Add_ConnectExternalPortals(Object* apThis, ValidPortalLink* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x38);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aValue->u0;
	v2->u8 = (unsigned short)aValue->u8;
	v2->u10 = aValue->u10;
	v2->u18 = aValue->u18;
	v2->u20 = (unsigned short)aValue->u20;
	v2->u28 = aValue->u28;
	v2->u30 = aValue->u30;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_ConnectExternalPortals

// @f4 0x1424e4b00  bspathfinding/BSNavmeshInfo.h:204
void AddUnique_unsigned_int_BSTArrayHeapAllocator(void* member, const uint32_t* key);

// Hands the key it is given, by address, to AddUnique_unsigned_int_BSTArrayHeapAllocator for the object's member at +0x20.
void BSNavmeshInfo_AddAdjacentDynamicMesh(char* object, uint32_t key)
{
    AddUnique_unsigned_int_BSTArrayHeapAllocator(object + 0x20, &key);
}

// @f4 0x1424e4b20  bscore/BSTArray.inl:731
namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_AddUninitialized {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshInfo*));
}
}   // namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424e4b60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InjectedNavmeshRecord {
struct DynamicNavmesh_BuildThread_InjectedNavmeshRecord;  // DynamicNavmesh::BuildThread::InjectedNavmeshRecord

// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_InjectedNavmeshRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_InjectedNavmeshRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(DynamicNavmesh::BuildThread::InjectedNavmeshRecord) */);
}
}   // namespace ns_BSTArray_AddUninitialized_InjectedNavmeshRecord

// @f4 0x1424e4ba0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InjectNewNavmeshes {
struct DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjection;  // `DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection
class ScrapHeap;

// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection, BSScrapArrayAllocator>
struct DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjectionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection) */);
}
}   // namespace ns_BSTArray_AddUninitialized_InjectNewNavmeshes

// @f4 0x1424e4be0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NavmeshPartition {
struct DynamicNavmesh_NavmeshPartition;  // DynamicNavmesh::NavmeshPartition
class ScrapHeap;

// BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>
struct DynamicNavmesh_NavmeshPartitionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_NavmeshPartitionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(DynamicNavmesh::NavmeshPartition) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NavmeshPartition

// @f4 0x1424e4c20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NavmeshReplacementRecord {
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecord;  // DynamicNavmesh::BuildThread::NavmeshReplacementRecord

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(DynamicNavmesh::BuildThread::NavmeshReplacementRecord) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NavmeshReplacementRecord

// @f4 0x1424e4c60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_OperationRecord {
struct DynamicNavmesh_OperationRecord;  // DynamicNavmesh::OperationRecord

// BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_OperationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_OperationRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 192  /* sizeof(DynamicNavmesh::OperationRecord) */);
}
}   // namespace ns_BSTArray_AddUninitialized_OperationRecord

// @f4 0x1424e4ca0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PrecutActivationRecord {
struct DynamicNavmesh_PrecutActivationRecord;  // DynamicNavmesh::PrecutActivationRecord

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_PrecutActivationRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 128  /* sizeof(DynamicNavmesh::PrecutActivationRecord) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PrecutActivationRecord

// @f4 0x1424e4ce0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ConnectExternalPortals {
struct DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLink;  // `DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink
class ScrapHeap;

// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink, BSScrapArrayAllocator>
struct DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLinkArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(`DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ConnectExternalPortals

// @f4 0x1424e4d40  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_NavMesh {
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
Cursor* BSTObjectArena_Begin_NavMesh(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_NavMesh

// @f4 0x1424e4ee0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_Clear {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NavMeshInfoPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1424e4f10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InjectedNavmeshRecord {
struct Object;
struct Object2;
struct Object3;
struct NavMesh;
struct BSPathingCell;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    BSPathingCell* m0; // +0x0
    uint8_t pad8[0x8];
    NavMesh* m10; // +0x10
};

struct NavMesh
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int uiRefCount; // +0x30
};

struct BSPathingCell
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear_InjectedNavmeshRecord(Object* apArg1, unsigned char abFreeMemory)
{
    Object3* value8 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m10 != 0)
                {
                    NavMesh* value5 = cur->m10;
                    if (_InterlockedDecrement((long*)&cur->m10->uiRefCount) == 0)
                    {
                        value5->vf0(1);
                    }
                }
                if (cur->m0 != 0)
                {
                    BSPathingCell* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x20);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace ns_BSTArray_Clear_InjectedNavmeshRecord

// @f4 0x1424e4fb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InjectNewNavmeshes {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_InjectNewNavmeshes(bool enable);
};

void NiCamera::BSTArray_Clear_InjectNewNavmeshes(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InjectNewNavmeshes

// @f4 0x1424e4fe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Clear {
struct ScrapHeap;

struct ScrapArrayStorage
{
    ScrapHeap* heap;
    void* entries;
    uint32_t capacity;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayStorage* storage);

struct ScrapArray
{
    ScrapArrayStorage storage;
    uint32_t count;

    void BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Clear(bool freeStorage);
};

void ScrapArray::BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (storage.entries)
    {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(&storage);
        count = 0;
    }
}
}   // namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_Clear

// @f4 0x1424e5010  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_NavmeshReplacementRecord {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArray_DestructItems_BuildThread(Array* array, uint32_t start, uint32_t count);  // destroys items

// Clears the array: destroys every item (BSTArray_DestructItems_BuildThread), frees the block when asked and sets the size to 0.
void BSTArray_Clear_NavmeshReplacementRecord(Array* array, bool abFreeMemory)
{
    if (array->data) {
        BSTArray_DestructItems_BuildThread(array, 0, array->size);
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NavmeshReplacementRecord

// @f4 0x1424e5050  bscore/BSTArray.inl:1188
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Clear {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArray_DestructItems_OperationRecord(Array* array, uint32_t start, uint32_t count);  // destroys items

// Empties the array: destroys its items (BSTArray_DestructItems_OperationRecord), frees its block when asked and resets the size.
void BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Clear(Array* array, bool abFreeMemory)
{
    if (array->data) {
        BSTArray_DestructItems_OperationRecord(array, 0, array->size);
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Clear

// @f4 0x1424e5090  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PrecutActivationRecord {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear_PrecutActivationRecord(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PrecutActivationRecord

// @f4 0x1424e50c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ConnectExternalPortals {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_ConnectExternalPortals(bool enable);
};

void NiCamera::BSTArray_Clear_ConnectExternalPortals(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ConnectExternalPortals

// @f4 0x1424e5100  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_NavMesh {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
struct NavMesh {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long uiRefCount;
};
struct SmartPtr {
    NavMesh* ptr;
    ~SmartPtr() {
        NavMesh* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) p->ReleaseThis(1);
    }
};
struct Page { SmartPtr items[32]; Page* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(abFreeMemory); --count; }
    while (head != NULL) { PopFront(abFreeMemory); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_NavMesh

// @f4 0x1424e5260  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NavMesh {
extern "C" void BSTObjectArena_RemoveHeadPage_NavMesh(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

struct RefCounted {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void BSTObjectArena_ClearFront_NavMesh(Cls* self, uint8_t abFreeMemory)
{
    RefCounted* p = *reinterpret_cast<RefCounted**>(self->unk30);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            delete reinterpret_cast<NavMesh*>(p);
        }
    }
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 8;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_NavMesh(self, abFreeMemory);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_NavMesh

// @f4 0x1424e52c0  bscore/BSTScatterTable.h:1176
namespace ns_BSTScatterTableBase_ClearImpl_ushort {
extern "C" void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort(void* self, void* a);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Node {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" uint32_t BSTScatterTableBase_ClearImpl_ushort(Cls* self, uint8_t abFreeMemory)
{
    Node* node = static_cast<Node*>(self->unk20);
    if (node != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort(node, reinterpret_cast<uint8_t*>(node) + 2);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace ns_BSTScatterTableBase_ClearImpl_ushort

// @f4 0x1424e5380  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_DynamicNavmesh {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator&) throw();
extern void BSTArrayBase_ctor(uint32_t*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(*this);
        BSTArrayBase_ctor(&size);
    }
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        NiPointer<NavMesh> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};
typedef BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> OperationArray;

template<>
// src: PC_PDB_2019 0x1424e5380
void OperationArray::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    DynamicNavmesh::OperationRecord* next = static_cast<DynamicNavmesh::OperationRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) DynamicNavmesh::OperationRecord;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_DynamicNavmesh

// @f4 0x1424e5510  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_InjectedNavmeshRecord {
class BSPathingCell {
public:
    virtual ~BSPathingCell() throw();
    long uiRefCount;
};

class NavMesh {
public:
    virtual ~NavMesh() throw();
    unsigned char navmeshState[0x28];
    long uiRefCount;
};

template<class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
private:
    T* ptr;
};

struct DynamicNavmesh {
    struct BuildThread {
        struct InjectedNavmeshRecord {
            unsigned char recordState[8];
            BSTSmartPointer<BSPathingCell> firstReference;
            unsigned char injectionState[8];
            BSTSmartPointer<NavMesh> secondReference;
        };
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1424e5510
void BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    DynamicNavmesh::BuildThread::InjectedNavmeshRecord* next = static_cast<DynamicNavmesh::BuildThread::InjectedNavmeshRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InjectedNavmeshRecord();
}
}   // namespace ns_BSTArray_DestructItems_InjectedNavmeshRecord

// @f4 0x1424e5880  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ushort_BSTScatterTableScrapAllocator_8 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_ushort_BSTScatterTableScrapAllocator_8(HashTable* table, uint16_t* aKey, uint16_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *aKey) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ushort_BSTScatterTableScrapAllocator_8

// @f4 0x1424e59d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_ushort {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_ushort(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_ushort

// @f4 0x1424e5a20  bssystem/BSTSmartPointer.h:76
__int64 BSTSmartPointer_GetPtr_DynamicNavmesh(const __int64* value)
{
    return *value;
}

// @f4 0x1424e5a30  bssystem/BSTSmartPointer.h:76
__int64 BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_GetPtr(const __int64* value)
{
    return *value;
}

// @f4 0x1424e5a40  bspathfinding/BSNavmesh.h:454
namespace ns_BSNavmesh_GetVertexArray {
struct BSNavmesh {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* GetVertexArray();
};

void* BSNavmesh::GetVertexArray() {
    return &unk10;
}
}   // namespace ns_BSNavmesh_GetVertexArray

// @f4 0x1424e5a50  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSDynamicNavmesh(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x1424e5a70  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSDynamicNavmesh_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x1424e5a90  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSDynamicNavmesh(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1424e5aa0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSNavmeshObstacleData {
// src: modding community (BSTArray allocator functor / IAllocatorFunctor helper)
bool BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: modding community (BSTArray stores its heap allocator ahead of the array base)
struct BSTArrayWithHeapAllocator : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

void BSTArray_InitialReserve_BSNavmeshObstacleData(BSTArrayWithHeapAllocator* array, uint32_t aiReserveSize) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InitialReserve(&array->base, allocator, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BSNavmeshObstacleData

// @f4 0x1424e5b40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_NavmeshReplacementRecord {
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecord;  // DynamicNavmesh::BuildThread::NavmeshReplacementRecord

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 48  /* sizeof(DynamicNavmesh::BuildThread::NavmeshReplacementRecord) */);
}
}   // namespace ns_BSTArray_MoveItems_NavmeshReplacementRecord

// @f4 0x1424e5b70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_MoveItems {
struct DynamicNavmesh_OperationRecord;  // DynamicNavmesh::OperationRecord

// BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_OperationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void DynamicNavmesh_OperationRecordArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 192  /* sizeof(DynamicNavmesh::OperationRecord) */);
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_MoveItems

// @f4 0x1424e5ba0  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize38(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x38);
}

// @f4 0x1424e5bd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort

// @f4 0x1424e5be0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_NavMesh(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1424e5bf0  bspathfinding/BSDynamicNavmesh.h:64
namespace ns_DynamicNavmesh_QActivePrecuts {
struct DynamicNavmesh {
    uint64_t unk00;
    uint64_t PrecutTogglesA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t NewNavmeshesToPrecutA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    void* QActivePrecuts();
};

void* DynamicNavmesh::QActivePrecuts() {
    return &unk38;
}
}   // namespace ns_DynamicNavmesh_QActivePrecuts

// @f4 0x1424e5c00  bscore/BSTArray.inl:367
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_QAllocSize {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_QAllocSize(const Record* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1424e5c10  bscore/BSTArray.inl:367
namespace ns_BSTArray_QAllocSize_BSNavmeshObstacleData {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_QAllocSize_BSNavmeshObstacleData(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTArray_QAllocSize_BSNavmeshObstacleData

// @f4 0x1424e5c20  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_NavMesh {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_NavMesh();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_NavMesh()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_NavMesh

// @f4 0x1424e5c30  shared/pathfinding/obstacle/NavMeshObstacleManager.h:119
bool NavMeshObstacleManager_QIsPaused(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x2a8) == 0x3u;
}

// @f4 0x1424e5c40  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ushort_BSTScatterTableScrapAllocator {
extern char BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_ushort_BSTScatterTableScrapAllocator() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_ushort_BSTScatterTableScrapAllocator() const
{
    return &BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ushort_BSTScatterTableScrapAllocator

// @f4 0x1424e5c50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
class ScrapHeap;

struct ShortKeyScatterBucket {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket* next;
};

struct ShortKeyScrapScatterTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket* buckets;
};

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* storage);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSDynamicNavmesh_2(ShortKeyScrapScatterTable* table, ShortKeyScatterBucket* buckets,
                   uint32_t hash, const ShortKeyScatterBucket* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable(ShortKeyScrapScatterTable* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket* buckets = static_cast<ShortKeyScatterBucket*>(
        ScrapHeap_Allocate(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSDynamicNavmesh_2(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->heap, oldBuckets);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x1424e5d20  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_DynamicNavmesh_BuildTask_Release {
class MemoryManager;

struct BuildTask {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void DynamicNavmesh_BuildTask_dtor(BuildTask* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(BuildTask* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        DynamicNavmesh_BuildTask_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_DynamicNavmesh_BuildTask_Release

// @f4 0x1424e5d70  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_NavmeshReplacementRecord {
extern void BSTArray_DestructItems_BuildThread(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSize30(uint8_t* fields, uint32_t aiIndex, uint32_t aiHowMany) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (aiHowMany == entries->size) {
        if (heap->data) {
            BSTArray_DestructItems_BuildThread(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_DestructItems_BuildThread(fields, aiIndex, aiHowMany);
    uint32_t remaining = entries->size - aiIndex - aiHowMany;
    entries->MoveItems(heap->data, aiIndex, aiIndex + aiHowMany, remaining, 0x30);
    entries->size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_NavmeshReplacementRecord

// @f4 0x1424e5e00  bscore/BSTArray.inl:1040
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Remove {
extern void BSTArray_DestructItems_OperationRecord(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSizeC0(uint8_t* fields, uint32_t aiIndex, uint32_t aiHowMany) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (aiHowMany == entries->size) {
        if (heap->data) {
            BSTArray_DestructItems_OperationRecord(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_DestructItems_OperationRecord(fields, aiIndex, aiHowMany);
    uint32_t remaining = entries->size - aiIndex - aiHowMany;
    entries->MoveItems(heap->data, aiIndex, aiIndex + aiHowMany, remaining, 0xc0);
    entries->size -= aiHowMany;
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Remove

// @f4 0x1424e5e90  bscore/BSTArray.inl:1040
void BSTArray_Remove_ConnectExternalPortals(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x38);
        base->size -= count;
    }
}

// @f4 0x1424e5f00  bspathfinding/BSNavmeshInfo.h:209
struct DWordList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSNavmeshInfo_RemoveAdjacentDynamicMesh(DWordList* list, uint32_t value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (((uint32_t*)list->allocator.data)[i] == value)
            index = i;
    }

    if (index != ~0u) {
        if (count == 1) {
            if ((list->allocator.data) != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems((list->allocator.data), index, index + 1,
                                 count - index - 1, sizeof(uint32_t));
            --list->base.size;
        }
    }
}

// @f4 0x1424e5f90  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_DynamicNavmesh {
extern "C" void BSTArray_Remove_NavmeshReplacementRecord(void* self, uint32_t index, uint32_t count);

struct Container {
    void* begin;
    void* end;
    uint32_t size;
};

extern "C" void** BSTArray_RemoveAt_DynamicNavmesh(Container* self, void** result, void** aWhere)
{
    intptr_t diff = reinterpret_cast<intptr_t>(*aWhere)
                  - reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(self));
    int64_t quotient = diff / 48;
    uint32_t index = static_cast<uint32_t>(quotient);
    BSTArray_Remove_NavmeshReplacementRecord(self, index, 1);
    if (self->size == 0) {
        *result = nullptr;
        return result;
    }
    uint64_t offset = static_cast<uint64_t>(index) * 48;
    *result = reinterpret_cast<uint8_t*>(self->begin) + offset;
    return result;
}
}   // namespace ns_BSTArray_RemoveAt_DynamicNavmesh

// @f4 0x1424e6020  bscore/BSTArray.inl:1076
// One element of the table; 0xc0 bytes each.  src: reasoned name
struct TableElement {
    char pad00[0xc0];
};

// The table the element belongs to.  src: reasoned name
struct ElementTable {
    TableElement* data;  // +0x00
    char pad08[8];
    uint32_t count;  // +0x10
};

extern "C" void BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Remove(ElementTable* self, uint32_t index, uint32_t mode);

// Locates the element's slot in the table and hands it back through the out
// pointer (NULL when the table is empty).  src: reasoned name
TableElement** FindElement(ElementTable* self, TableElement** out, TableElement* const* element)
{
    uint32_t index = (uint32_t)(*element - self->data);

    BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Remove(self, index, 1);

    if (self->count == 0)
        *out = NULL;
    else
        *out = self->data + index;

    return out;
}

// @f4 0x1424e60b0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_BSTArrayIterator {
extern "C" void BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_uint(void* self, uint32_t index, uint32_t count);

struct Container {
    void* begin;
    void* end;
    uint32_t size;
};

extern "C" void** BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_BSTArrayIterator(Container* self, void** result, void** aWhere)
{
    intptr_t diff = reinterpret_cast<intptr_t>(*aWhere)
                  - reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(self));
    int64_t quotient = diff / 48;
    uint32_t index = static_cast<uint32_t>(quotient);
    BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_uint(self, index, 1);
    if (self->size == 0) {
        *result = nullptr;
        return result;
    }
    uint64_t offset = static_cast<uint64_t>(index) * 48;
    *result = reinterpret_cast<uint8_t*>(self->begin) + offset;
    return result;
}
}   // namespace ns_BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_BSTArrayIterator

// @f4 0x1424e6140  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_uint {
extern void BSTArray_DestructItems_BuildThread(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_uint(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    BSTArray_DestructItems_BuildThread(self, aiIndex, aiHowMany);
    base->MoveItems(*reinterpret_cast<void**>(raw), aiIndex, base->size - moveCount, moveCount, 0x30);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_uint

// @f4 0x1424e61c0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_RemoveFast(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class NavMesh;
class BSNavmeshObstacleData;
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        NavMesh* spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};
typedef BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> OperationArray;
typedef BSTArrayIterator<DynamicNavmesh::OperationRecord> OperationIterator;

template<>
// src: PC_PDB_2019 0x1424e61c0
OperationIterator OperationArray::RemoveFast(OperationIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_RemoveFast(index, 1);
    return OperationIterator(*this, index);
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1424e6250  bscore/BSTArray.inl:1146
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_RemoveFast_uint {
extern void BSTArray_DestructItems_OperationRecord(void* self, uint32_t index, uint32_t count);

void BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_RemoveFast(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    BSTArray_DestructItems_OperationRecord(self, aiIndex, aiHowMany);
    base->MoveItems(*reinterpret_cast<void**>(raw), aiIndex, base->size - moveCount, moveCount, 0xc0);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1424e62d0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NavMesh {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_NavMesh(NodeQueue* queue, bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NavMesh

// @f4 0x1424e6350  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_DynamicNavmesh {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_DynamicNavmesh(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_DynamicNavmesh(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 192);
}
}   // namespace ns_BSTArray_SetAllocSize_DynamicNavmesh

// @f4 0x1424e6390  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSNavmeshObstacleData {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSNavmeshObstacleData(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSNavmeshObstacleData(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSNavmeshObstacleData

// @f4 0x1424e63e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSDynamicNavmesh_2 {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSDynamicNavmesh_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDynamicNavmesh_2

// @f4 0x1424e6580  bscore/BSTScatterTable.h:1077
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned int auiData, unsigned int auiSeed);
} // namespace BSCRC32


template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};


template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void* pScrapHeap;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hasher;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    unsigned int CalculateHash(const key_type& aKey) const { return typename Traits::hasher()(aKey); }

    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue,
               Functor& arFunctor);

    uint32_t uiUnknown00;
    uint32_t uiUnknown04;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t uiUnknown14;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::key_type key_type;
    typedef typename Kernel::mapped_type mapped_type;
    typedef typename Kernel::entry_type entry_type;

protected:
    bool SetAtImpl(const key_type& aKey, const mapped_type& aValue);

private:
    void Rehash();

public:
    entry_type* pTable;
};

template <class Traits>
bool BSTScatterTableBase<Traits>::SetAtImpl(const key_type& aKey, const mapped_type& aValue) {
    typename Kernel::NoOpPreviousValueFunctor functor;
    const unsigned int uiHash = this->CalculateHash(aKey);
    bool bResult;
    while (!(bResult = this->SetAt(pTable, uiHash, aKey, aValue, functor))) {
        Rehash();
    }
    return bResult;
}

typedef BSTScatterTableTraits<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short,
                                                                                 BSTScatterTableDefaultKVStorage> >,
                              8>
    ShortScrapTraits;

// src: PC_PDB_2019 0x1424e6580
template bool BSTScatterTableBase<ShortScrapTraits>::SetAtImpl(const unsigned short& aKey, const unsigned short& aValue);

// @f4 0x1424e6610  bscore/BSTArray.inl:380
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_SetSize {
extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

namespace bst_ss {

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

} // namespace bst_ss

extern "C" void BSTArray_ConstructDefaultItems_DynamicNavmesh(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_DestructItems_OperationRecord(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_SetSize(bst_ss::Arr* self, uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (self->alloc.data) {
            BSTArray_DestructItems_OperationRecord(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (aiNewSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (aiNewSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = BSTArrayHeapAllocator_Allocate(&self->alloc, aiNewSize, 0xc0);
            } else {
                ok = BSTArrayHeapAllocator_Reallocate(&self->alloc, aiNewSize, oldSize, 0, 0, 0xc0);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems_DynamicNavmesh(self, self->base.size, aiNewSize - self->base.size);
            }
        } else if (aiNewSize < oldSize) {
            BSTArray_DestructItems_OperationRecord(self, aiNewSize, oldSize - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_DynamicNavmesh(self, oldSize, aiNewSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_SetSize

// @f4 0x1424e66d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);


// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1424e66d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSNavmeshObstacleData> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_SetSize

// @f4 0x1424e68a0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_Swap_DynamicNavmesh {
struct Item {
    char bytes[0x38];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x38-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_Swap_DynamicNavmesh(char* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Item* items = *reinterpret_cast<Item**>(array + 8);
    char scratch[0x38];
    BSTArrayInternal_SwapElements(&items[aiIndex1], &items[aiIndex2], scratch, 0x38);
}
}   // namespace ns_BSTArray_Swap_DynamicNavmesh

// @f4 0x1424e68f0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_Swap_DynamicNavmesh {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x38-byte items with a one-item scratch buffer on the stack.
void BSTArrayInternal_SwapItems_Swap_DynamicNavmesh(void* apItem1, void* apItem2)
{
    char tempBuffer[0x38];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x38);
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_DynamicNavmesh

// @f4 0x1424e6a50  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_NavMesh {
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
Cursor* BSTObjectArena_begin_NavMesh(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_NavMesh

// @f4 0x142b39410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh;

int atexit_atonexit(void* entry);

// Static initialiser: passes one static entry to its handler.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh()
{
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh

// @f4 0x142b39420  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh

// @f4 0x142b39430  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDynamicNavmesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDynamicNavmesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDynamicNavmesh);
}

// @f4 0x142b39440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh

// @f4 0x142b39450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDynamicNavmesh {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDynamicNavmesh();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDynamicNavmesh()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDynamicNavmesh);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDynamicNavmesh

// @f4 0x142b39460  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSDynamicNavmesh {
extern float DEG_1_BSDynamicNavmesh;
extern float real_41700000;
extern float DEG_15_BSDynamicNavmesh;

void init_DEG_15_BSDynamicNavmesh()
{
	DEG_15_BSDynamicNavmesh = real_41700000 * DEG_1_BSDynamicNavmesh;
}
}   // namespace ns_init_DEG_15_BSDynamicNavmesh

// @f4 0x142b39480  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSDynamicNavmesh {
extern float DEG_TO_RAD_BSDynamicNavmesh;
extern float DEG_1_BSDynamicNavmesh;

void init_DEG_1_BSDynamicNavmesh()
{
    DEG_1_BSDynamicNavmesh = DEG_TO_RAD_BSDynamicNavmesh;
}
}   // namespace ns_init_DEG_1_BSDynamicNavmesh

// @f4 0x142b394a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSDynamicNavmesh[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDynamicNavmesh()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSDynamicNavmesh, 0);
}

// @f4 0x142b394b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDynamicNavmesh {
extern float real_3f800000;
extern float fHk2BSScaleSC_BSDynamicNavmesh;
extern float fBS2HkScaleSC_BSDynamicNavmesh;

void init_bhkConvert_fBS2HkScaleSC_BSDynamicNavmesh()
{
	fBS2HkScaleSC_BSDynamicNavmesh = real_3f800000 / fHk2BSScaleSC_BSDynamicNavmesh;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDynamicNavmesh

// @f4 0x142b394d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDynamicNavmesh {
extern float DEG_15_BSDynamicNavmesh;
extern float fMaxAngleToConsiderForwardC_BSDynamicNavmesh;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDynamicNavmesh()
{
    fMaxAngleToConsiderForwardC_BSDynamicNavmesh = DEG_15_BSDynamicNavmesh;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDynamicNavmesh

// @f4 0x142b394f0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSDynamicNavmesh;
extern float fSmallAngleS_BSDynamicNavmesh;

void init_Movement_Constants_fSmallAngleS_BSDynamicNavmesh()
{
    fSmallAngleS_BSDynamicNavmesh = DEG_1_BSDynamicNavmesh;
}

// @f4 0x142b39510  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDynamicNavmesh {
extern float DEG_1_BSDynamicNavmesh;
extern float fSmallAngleSpeedS_BSDynamicNavmesh;

void init_Movement_Constants_fSmallAngleSpeedS_BSDynamicNavmesh()
{
    fSmallAngleSpeedS_BSDynamicNavmesh = DEG_1_BSDynamicNavmesh;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDynamicNavmesh

// @f4 0x142b39530  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDynamicNavmesh {
extern float fBS2HkScaleSC_BSDynamicNavmesh;
extern float vBS2HkScaleSC_BSDynamicNavmesh;
extern float vBS2HkScaleSC_m128_f32_1_BSDynamicNavmesh;
extern float vBS2HkScaleSC_m128_f32_2_BSDynamicNavmesh;

void init_bhkConvert_vBS2HkScaleSC_BSDynamicNavmesh()
{
	vBS2HkScaleSC_BSDynamicNavmesh = fBS2HkScaleSC_BSDynamicNavmesh;
	vBS2HkScaleSC_m128_f32_1_BSDynamicNavmesh = fBS2HkScaleSC_BSDynamicNavmesh;
	vBS2HkScaleSC_m128_f32_2_BSDynamicNavmesh = fBS2HkScaleSC_BSDynamicNavmesh;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDynamicNavmesh

// @f4 0x142b39560  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDynamicNavmesh {
extern float fHk2BSScaleSC_BSDynamicNavmesh;
extern float vHk2BSScaleSC_BSDynamicNavmesh;
extern float vHk2BSScaleSC_m128_f32_1_BSDynamicNavmesh;
extern float vHk2BSScaleSC_m128_f32_2_BSDynamicNavmesh;

void init_bhkConvert_vHk2BSScaleSC_BSDynamicNavmesh()
{
	vHk2BSScaleSC_BSDynamicNavmesh = fHk2BSScaleSC_BSDynamicNavmesh;
	vHk2BSScaleSC_m128_f32_1_BSDynamicNavmesh = fHk2BSScaleSC_BSDynamicNavmesh;
	vHk2BSScaleSC_m128_f32_2_BSDynamicNavmesh = fHk2BSScaleSC_BSDynamicNavmesh;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDynamicNavmesh

// @f4 0x142c02220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDynamicNavmesh

// @f4 0x142c02230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDynamicNavmesh

// @f4 0x142c02240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDynamicNavmesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDynamicNavmesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDynamicNavmesh

// @f4 0x142c02250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDynamicNavmesh

// @f4 0x142c02260
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDynamicNavmesh()
{
}
