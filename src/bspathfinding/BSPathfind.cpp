// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <new>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <math.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <climits>
#include <xlocale>
#include "shared/ArrayCount.h"
#include "shared/InitializedOwner.h"
#include "shared/Member18_Object.h"
#include "shared/Member20_Object.h"
#include "shared/RefObj.h"
#include "shared/SmartPtr.h"
#include "Setting.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/MovementMessage.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "types/BSNavmeshTriangle.h"
#include "types/ScrapHeap.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSNavmesh.h"
#include "types/IPathSmootherRayCast.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingNode.h"
#include "types/BSTAlignedScrapArrayAllocatorBase.h"
#include "types/ExpiredNavmeshesReadLock.h"
#include "enums/EDGE_EXTRA_INFO_TYPE.h"

// @f4 0x14248c370  bspathfinding/BSPathfind.cpp:74
namespace ns_BSScrapNavmeshInfoPath_ctor {
struct BSScrapNavmeshInfoPath;
struct Object2;

class ScrapHeap;
struct BSScrapNavmeshInfoPath
{
    ScrapHeap* Infos_pScrapHeap; // +0x0
    void* Infos_pBuffer; // +0x8
    int Infos_uiAllocSize; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_SetAllocSize(void*, void*, int, int, int);

void* BSScrapNavmeshInfoPath_ctor(BSScrapNavmeshInfoPath* apArg1)
{
    StackObj30 tmp;
    apArg1->Infos_pScrapHeap = 0;
    apArg1->Infos_pBuffer = 0;
    apArg1->Infos_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m18);
    Object2* sub = (Object2*)&apArg1->m20;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    BSTArrayBase_ctor(&sub->m18);
    int value2 = apArg1->Infos_uiAllocSize;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_SetAllocSize(&apArg1->m18, &tmp, value2, 0 + 0x20, 8);
    int value3 = sub->m10;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_SetAllocSize(&sub->m18, &tmp, value3, 0 + 0x20, 8);
    return apArg1;
}
}   // namespace ns_BSScrapNavmeshInfoPath_ctor

// @f4 0x14248c5c0  bspathfinding/BSPathfind.cpp:1996
extern unsigned char FindTriangleForLocationTraversableFilter_vftable[];

uint64_t FindTriangleForLocationTraversableFilter_ctor(uint64_t self, uint64_t aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow)
{
    *reinterpret_cast<float*>(self + 0x8) = afMaxDistAbove;
    *reinterpret_cast<float*>(self + 0xc) = afMaxDistBelow;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(FindTriangleForLocationTraversableFilter_vftable);
    *reinterpret_cast<uint8_t*>(self + 0x10) = static_cast<uint8_t>(aucTraversalFlags);
    if ((static_cast<uint8_t>(aucTraversalFlags) & 8) == 0) {
        return self;
    }
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0x7f7fffff;
    return self;
}

// @f4 0x14248c6e0  bspathfinding/BSPathfind.cpp:1962
class FindTriangleForLocationTraversableFilter
{
public:
    FindTriangleForLocationTraversableFilter(float a, uint8_t flags, float b)
        : a(a), flags(flags), b(b)
    {
        if (flags & 8)
            this->a = 3.402823466e+38f;
    }

    virtual void Unk00();

    float a;                // 0x08
    float b;                // 0x0c
    uint8_t flags;          // 0x10
};

class FindTriangleForLocationWaterFilter : public FindTriangleForLocationTraversableFilter
{
public:
    FindTriangleForLocationWaterFilter(float height, uint8_t flags, float a, float b);

    virtual void Unk00();

    float height;           // 0x18
    uint8_t water;          // 0x1c
};

FindTriangleForLocationWaterFilter::FindTriangleForLocationWaterFilter(float height, uint8_t flags, float a, float b)
    : FindTriangleForLocationTraversableFilter(a, flags, b)
{
    this->height = height;
    water = (flags >> 3) & 1;
}

// @f4 0x14248c7a0  bspathfinding/BSPathfind.cpp:85
namespace ns_BSPathing_ctor {
struct BSPathing;
struct Object2;
struct Object3;
struct Array;
struct Lock;

extern uint8_t FindTriangleForLocationFilterCheckDeltaZ_vftable[];
extern unsigned char BSPathing_vftable[];
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
Object3* BSReadWriteLock_ctor(void*) throw();
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

struct BSPathing
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
    __forceinline BSPathing(const BSPathing& rhs_) : m0(rhs_.m0), m8(rhs_.m8), m18(rhs_.m18), m28(rhs_.m28), m30(rhs_.m30) { memcpy(pad9, rhs_.pad9, sizeof(pad9)); memcpy(pad19, rhs_.pad19, sizeof(pad19)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); }
    BSPathing() {}
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    Object2(const Object2& rhs_) { m0 = rhs_.m0; m8 = rhs_.m8; mc = rhs_.mc; }
    Object2() {}
};

struct Object3
{
    volatile uint64_t m0; // +0x0
};

struct Array
{
    void* data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t padC; // +0xc
    uint32_t size; // +0x10
    Array() { BSTArrayHeapAllocator_ctor(this); BSTArrayBase_ctor(&size); }
    ~Array();
};

struct Lock
{
    uint64_t value; // +0x0
    Lock() { *BSReadWriteLock_ctor(this); }
};

BSPathing* BSPathing_ctor(BSPathing* apArg1)
{
    unsigned char* hoist0 = &apArg1->m8;
    if (&apArg1->m8 != 0)
    {
        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS = hoist0 - 8;
    }
    else
    {
        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS = 0;
    }
    apArg1->m0 = BSPathing_vftable;
    {
      Object2* sub;
      sub = (Object2*)hoist0;
      sub->m8 = 0x43340000;
      sub->m0 = FindTriangleForLocationFilterCheckDeltaZ_vftable;
      sub->mc = 0x42800000;
    }
    ((Array*)&apArg1->m18)->Array::Array();
    ((Lock*)&apArg1->m30)->Lock::Lock();
    return apArg1;
}
}   // namespace ns_BSPathing_ctor

// @f4 0x14248c830  bspathfinding/BSPathfind.cpp:91
namespace ns_BSPathing_dtor {
struct BSPathing;

struct BSPathing
{
	void** pVtable;
	void** pVtable8;
	char pad10[0x8];
	Member18_Object k18;
};

extern unsigned __int64 BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSPathing_vftable[];
extern void* FindTriangleForLocationFilter_vftable[];
void BSTArray_dtor_BSTSmartPointer_BSNavmesh(void*);

void BSPathing_dtor(BSPathing* apThis)
{
	apThis->pVtable = BSPathing_vftable;
	BSTArray_dtor_BSTSmartPointer_BSNavmesh(&apThis->k18);
	apThis->pVtable8 = FindTriangleForLocationFilter_vftable;
	BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_BSPathing_dtor

// @f4 0x14248ca40  bspathfinding/BSPathfind.cpp:580
namespace ns_BSPathing_UpdateSolutionMoveToLow {
class BSPathing;
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

// Local helper object of 0x60 bytes: built, asked for one number, torn down.
struct Scratch_BSPathBuilder_ctor {
    Scratch_BSPathBuilder_ctor(void* b, void* c) throw();
    int BSPathBuilder_UpdatePathMoveToLow() throw();
    void BSPathBuilder_dtor() throw();
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
};

int BSPathing_UpdateSolutionMoveToLow(BSPathing* a, void* aspRequest, void* aspSolution)
{
    ContextSave context(0x4a);
    Scratch_BSPathBuilder_ctor builder(aspRequest, aspSolution);
    int result = builder.BSPathBuilder_UpdatePathMoveToLow();
    builder.BSPathBuilder_dtor();
    context.Restore();
    return result;
}
}   // namespace ns_BSPathing_UpdateSolutionMoveToLow

// @f4 0x14248cac0  bspathfinding/BSPathfind.cpp:592
namespace ns_BSPathing_UpdateSolutionMoveToHigh {
class BSPathing;
// Inside the thread's memory context 0x4a: builds a temporary worker from `first` and `second` (BSPathBuilder_ctor),
// runs it with `value` (BSPathBuilder_UpdatePathMoveToHigh), destroys it (BSPathBuilder_dtor) and returns the result; the previous context is
// restored afterwards. The first argument isn't used. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Worker
{
    Worker(void* first, void* second) { BSPathBuilder_ctor(first, second); }
    ~Worker() { BSPathBuilder_dtor(); }

    void BSPathBuilder_ctor(void* first, void* second) throw();
    void BSPathBuilder_dtor() throw();
    uint32_t BSPathBuilder_UpdatePathMoveToHigh(uint32_t value) throw();

    char data[0x60];
};

uint32_t BSPathing_UpdateSolutionMoveToHigh(BSPathing* unused, void* aspRequest, void* aspSolution, uint32_t aiCurrentVirtualNodeIndex)
{
    MemoryContextScope scope(0x4a);
    Worker builder(aspRequest, aspSolution);
    return builder.BSPathBuilder_UpdatePathMoveToHigh(aiCurrentVirtualNodeIndex);
}
}   // namespace ns_BSPathing_UpdateSolutionMoveToHigh

// @f4 0x14248cb50  bspathfinding/BSPathfind.cpp:100
namespace ns_BSPathing_Pathfind {
extern "C" void BSPathBuilder_ctor(void* self);
extern "C" uint8_t BSPathBuilder_BuildPath(void* self);
extern "C" void BSPathBuilder_dtor(void* self);

extern "C" uint8_t BSPathing_Pathfind()
{
    uint8_t builder[0x60];
    BSPathBuilder_ctor(builder);
    uint8_t result = BSPathBuilder_BuildPath(builder);
    BSPathBuilder_dtor(builder);
    return result;
}
}   // namespace ns_BSPathing_Pathfind

// @f4 0x14248ccd0  bspathfinding/BSPathfind.cpp:281
void FindClosestEdgesInternal_BSPathfind(void* a, uint8_t b, uint32_t c, void* d, float e, void* f);

void BSPathing_FindClosestEdges_BSTSmartPointer_BSNavmesh(void* unused, void* a, uint8_t b, uint32_t c, void* d, float e, void* f)
{
    FindClosestEdgesInternal_BSPathfind(a, b, c, d, e, f);
}

// @f4 0x14248cd20  bspathfinding/BSPathfind.cpp:294
namespace ns_BSPathing_FindClosestEdges_BSTObjectArena {
void FindClosestEdgesInternal_BSTObjectArena(void* a, bool b, uint32_t c, void* d, float e, void* f);

struct BSPathing
{
    void BSPathing_FindClosestEdges_BSTObjectArena(void* a, bool b, uint32_t c, void* d, float e, void* f);
};

// Forwards everything but the object.
void BSPathing::BSPathing_FindClosestEdges_BSTObjectArena(void* aLocation, bool aucActorTraversalFlags, uint32_t aiMaxCount, void* arMeshesArray, float afDistance, void* aRetEdges)
{
    FindClosestEdgesInternal_BSTObjectArena(aLocation, aucActorTraversalFlags, aiMaxCount, arMeshesArray, afDistance, aRetEdges);
}
}   // namespace ns_BSPathing_FindClosestEdges_BSTObjectArena

// @f4 0x14248cf80  bspathfinding/BSPathfind.cpp:499
namespace ns_BSPathing_FindIntersectingOpenEdges {
// src: PC_PDB_2019 0x14248cf80
// Find the open navmesh edges intersecting a point and collect them for sorting.

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class A>
class BSTSmartPointer {
public:
    T* pPtr;
};


template <class T>
class BSScrapArray {
public:
    void* heap;
    uint64_t allocSize;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

class BSPathing {
public:
    bool FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspMesh,
                                   const NiPoint3& arLocation, float afMaxRadius, float afMaxHeightBelow,
                                   float afMaxHeightAbove, unsigned char aucActorTraversalFlags,
                                   BSScrapArray<BSFastNavmeshEdgeLocation>& arRetEdges);
};

struct EdgeLocation {
    void* vptr;
    void* heap;
    uint64_t allocSize;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
    uint32_t reserved2;
    BSScrapArray<BSFastNavmeshEdgeLocation>* ret;
    const NiPoint3* location;
    float radiusSquared;
    float heightBelow;
    float heightAbove;
    uint32_t reserved3;
};

typedef bool (*EdgeFilter)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);

extern __declspec(thread) uint32_t etMemContextS;
extern unsigned char SortIntersectingEdgesFunctor_vftable[];

extern "C" void SortIntersectingEdgesFunctor_ctor(void* self, const NiPoint3& location, float radius, float heightBelow,
                               float heightAbove, BSScrapArray<BSFastNavmeshEdgeLocation>* ret);
extern "C" bool ForEachEdgeWithinRadius_BSTSmartPointer(EdgeFilter filter,
                               const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh,
                               const NiPoint3& location, float radius, unsigned char flags, EdgeLocation* edges);
extern "C" bool GatherOpenEdges_BSNavmesh(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);
extern "C" void BSScrapArrayAllocator_Deallocate(void* allocator);
extern "C" void BSTArrayBase_dtor(void* arrayBase);

struct ScrapContextGuard {
    uint32_t old;
    ScrapContextGuard() : old(etMemContextS) { etMemContextS = 0x47; }
    ~ScrapContextGuard() { etMemContextS = old; }
};


bool BSPathing::FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspMesh,
                                          const NiPoint3& arLocation, float afMaxRadius, float afMaxHeightBelow,
                                          float afMaxHeightAbove, unsigned char aucActorTraversalFlags,
                                          BSScrapArray<BSFastNavmeshEdgeLocation>& arRetEdges)
{
    ScrapContextGuard contextGuard;

    EdgeLocation collectEdges;
    SortIntersectingEdgesFunctor_ctor(&collectEdges, arLocation, afMaxRadius, afMaxHeightBelow, afMaxHeightAbove, &arRetEdges);

    ForEachEdgeWithinRadius_BSTSmartPointer(GatherOpenEdges_BSNavmesh, aspMesh, arLocation, afMaxRadius, aucActorTraversalFlags, &collectEdges);

    const bool found = arRetEdges.count != 0;
    collectEdges.vptr = SortIntersectingEdgesFunctor_vftable;
    if (collectEdges.allocSize) {
        BSScrapArrayAllocator_Deallocate(&collectEdges.heap);
        collectEdges.count = 0;
    }
    BSTArrayBase_dtor(&collectEdges.count);
    return found;
}
}   // namespace ns_BSPathing_FindIntersectingOpenEdges

// @f4 0x14248ddb0  bspathfinding/BSPathfind.cpp:896
void BSPathing_ComputeApproximatePathingDistance(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSPathing_CanCreatePath(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSPathing_ComputeApproximatePathingDistance(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0);
}

// @f4 0x14248ddd0  bspathfinding/BSPathfind.cpp:956
namespace ns_BSPathing_CheckLineOfSight_BSPathfind {
extern __declspec(thread) unsigned int etMemContextS;
void BSPathing_CheckLineOfSight_NiPoint3(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSPathing_CheckLineOfSight_BSPathfind(unsigned __int64 auiArg0, unsigned __int64 aStartLocation, unsigned __int64 aGoalLocation, unsigned __int64 apReturnIntersectionLocation, unsigned __int64 apFilter)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x47;
	BSPathing_CheckLineOfSight_NiPoint3(auiArg0, aStartLocation, aGoalLocation, apReturnIntersectionLocation, apFilter);
	etMemContextS = v0;
}
}   // namespace ns_BSPathing_CheckLineOfSight_BSPathfind

// @f4 0x14248e610  bspathfinding/BSPathfind.cpp:1114
void BSPathingLocation_ctor(void*, void*, void*);
void BSPathingLocation_dtor(void*);
unsigned char BSPathing_CheckLineOfSightRadius_BSPathfind(void*, void*, void*, float, void*, void*, void*, unsigned char);

unsigned char BSPathing_CheckLineOfSightRadius_BSPathfind_2(void* apArg1, void* apArg2, void* apArg3, float apArg4, void* apArg5, void* apArg6, unsigned char apArg7)
{
    unsigned char tmp[40];
    BSPathingLocation_ctor(tmp, apArg2, apArg3);
    unsigned char result2 = BSPathing_CheckLineOfSightRadius_BSPathfind(apArg1, apArg2, apArg3, apArg4, tmp, apArg5, apArg6, apArg7);
    BSPathingLocation_dtor(tmp);
    return result2;
}

// @f4 0x14248f360  bspathfinding/BSPathfind.cpp:1471
namespace ns_BSPathing_GetNavmeshNormalForLocation {

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        T* p = pointer;
        if (p && _InterlockedDecrement((long*)((uint8_t*)p + 8)) == 0)
        {
            void** vtable = *(void***)p;
            ((void (__cdecl*)(T*, int))vtable[0])(p, 1);
        }
    }

    T* pointer;
};


class BSPathing
{
public:
    bool GetNavmeshNormalForLocation(BSPathingLocation& aLocation, NiPoint3& aRetNormal);
};

extern "C" bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation* location);
extern "C" bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(BSPathingLocation* location,
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>* spmesh, unsigned short* itriangle);
extern "C" NiPoint3* BSNavmesh_GetNormal(BSNavmesh* mesh, NiPoint3* result, unsigned short itriangle);

// src: PC_PDB_2019 0x14248f360
bool BSPathing::GetNavmeshNormalForLocation(BSPathingLocation& aLocation, NiPoint3& aRetNormal)
{
    bool result = false;
    if (BSPathingLocation_ResolveNavMeshInfo(&aLocation))
    {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
        unsigned short itriangle = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aLocation, &spmesh, &itriangle))
        {
            NiPoint3 normal;
            NiPoint3* ret = BSNavmesh_GetNormal(spmesh.pointer, &normal, itriangle);
            result = true;
            *(uint32_t*)&aRetNormal.x = *(uint32_t*)&ret->x;
            *(uint32_t*)&aRetNormal.y = *(uint32_t*)&ret->y;
            *(uint32_t*)&aRetNormal.z = *(uint32_t*)&ret->z;
        }
    }
    return result;
}
}   // namespace ns_BSPathing_GetNavmeshNormalForLocation

// @f4 0x14248f400  bspathfinding/BSPathfind.cpp:1496
namespace ns_BSPathing_DoAABBsOverlap {
class BSPathing;

uint8_t BSPathing_DoAABBsOverlap(const BSPathing* unused, const NiPoint3& bound1Min, const NiPoint3& bound1Max, const NiPoint3& bound2Min, const NiPoint3& bound2Max)
{
    if (!(bound1Max.x > bound2Min.x)) return false;
    if (bound1Min.x >= bound2Max.x) return false;
    if (!(bound1Max.y > bound2Min.y)) return false;
    if (bound1Min.y >= bound2Max.y) return false;
    if (!(bound1Max.z > bound2Min.z)) return false;
    return bound2Max.z > bound1Min.z;
}
}   // namespace ns_BSPathing_DoAABBsOverlap

// @f4 0x14248f900  bspathfinding/BSPathfind.cpp:1525
namespace ns_BSPathing_CheckArc_BSTSmartPointer {
class BSPathing;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriLocation;
struct Object;
struct BSNavmesh;

struct Object
{
    BSNavmesh* m0; // +0x0
};

struct BSNavmesh
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


unsigned char BSPathing_CheckArc_BSPathfind(void*, void*, void*, void*, void*, void*, void*, void*, void*);

int BSPathing_CheckArc_BSTSmartPointer(BSPathing* apArg1, Object* aspMesh, void* ausTriangle, void* aiEdgeIndex, void* aSphere, void* aArc, BSFastNavmeshEdgeLocation* apReturnIntersection, BSFastNavmeshTriLocation* apReturnLocation, void* apFilter)
{
    BSNavmesh* value2 = aspMesh->m0;
    if (aspMesh->m0 != 0)
    {
        void* value = aspMesh->m0;
        _InterlockedIncrement((long*)&aspMesh->m0->uiRefCount);
        value2 = (BSNavmesh*)value;
    }
    unsigned char result = BSPathing_CheckArc_BSPathfind(apArg1, value2, ausTriangle, aiEdgeIndex, aSphere, aArc, apReturnIntersection, apReturnLocation, apFilter);
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    return result;
}
}   // namespace ns_BSPathing_CheckArc_BSTSmartPointer

// @f4 0x142491100  bspathfinding/BSPathfind.cpp:2267
namespace ns_BSPathing_CheckSphere {
class BSPathing;
struct BSPathingLocation;

struct BSPathingLocation
{
    float Location_x; // +0x0
    float Location_y; // +0x4
    float Location_z; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    unsigned char m18; // +0x18
};

extern unsigned char CheckSphereVisitor_vftable[];
void ForEachEdgeWithinRadius_BSPathingLocation(void (*)(), float, float, void*, void*);
void GatherOpenEdges_BSNavmesh();

int BSPathing_CheckSphere(const BSPathing* apThis, BSPathingLocation& arLocation, float afRadius, void* aucActorTraversalFlags)
{
    StackObj30 checkSphereVisitor;
    float value = arLocation.Location_x;
    float value2 = arLocation.Location_y;
    checkSphereVisitor.m0 = CheckSphereVisitor_vftable;
    checkSphereVisitor.m8 = value;
    float value3 = arLocation.Location_z;
    checkSphereVisitor.mc = value2;
    checkSphereVisitor.m18 = 1;
    checkSphereVisitor.m10 = value3;
    checkSphereVisitor.m14 = afRadius;
    ForEachEdgeWithinRadius_BSPathingLocation(GatherOpenEdges_BSNavmesh, value2, afRadius, aucActorTraversalFlags, &checkSphereVisitor);
    return checkSphereVisitor.m18;
}
}   // namespace ns_BSPathing_CheckSphere

// @f4 0x142491170  bspathfinding/BSPathfind.cpp:2285
namespace ns_BSPathing_CheckSphereNoWater {
class BSNavmesh;
class BSNavmeshTriangle;

extern void* CheckSphereVisitor_vftable[];

struct CheckSphereVisitor
{
    void** vtable;
    NiPoint3 kCenter;
    float fRadius;
    bool bResult;
};

bool GatherOpenOrWaterEdges(BSNavmesh* apNavmesh, uint16_t ausTriangle, int aiEdge, const BSNavmeshTriangle& arTriangle, uint8_t aucFlags);
void ForEachEdgeWithinRadius_BSPathingLocation(bool (*apfnFilter)(BSNavmesh*, uint16_t, int, const BSNavmeshTriangle&, uint8_t), const NiPoint3& arLocation, float afRadius, uint8_t aucFlags, CheckSphereVisitor& arVisitor);

class BSPathing
{
public:
    bool CheckSphereNoWater(const NiPoint3& arLocation, float afRadius, uint8_t aucActorTraversalFlags) const;
};

// src: PC_PDB_2019 0x142491170
bool BSPathing::CheckSphereNoWater(const NiPoint3& arLocation, float afRadius, uint8_t aucActorTraversalFlags) const
{
    CheckSphereVisitor checkSphereVisitor;
    checkSphereVisitor.vtable = CheckSphereVisitor_vftable;
    checkSphereVisitor.kCenter.x = arLocation.x;
    checkSphereVisitor.kCenter.y = arLocation.y;
    checkSphereVisitor.kCenter.z = arLocation.z;
    checkSphereVisitor.fRadius = afRadius;
    checkSphereVisitor.bResult = true;
    ForEachEdgeWithinRadius_BSPathingLocation(GatherOpenOrWaterEdges, arLocation, afRadius, aucActorTraversalFlags, checkSphereVisitor);
    return checkSphereVisitor.bResult;
}
}   // namespace ns_BSPathing_CheckSphereNoWater

// @f4 0x1424919a0  bspathfinding/BSPathfind.cpp:2025
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSPathing_EdgeFoundVisitor_vftable[];
}

void BSPathing_EdgeFoundVisitor_dtor(void* self)
{
    *(void**)self = BSPathing_EdgeFoundVisitor_vftable;
}

// @f4 0x1424919c0  bspathfinding/BSPathfind.cpp:2245
namespace ns_BSPathing_ForEachOpenEdgeWithinRadius_BSPathingLocation {
void GatherOpenEdges_BSNavmesh();
void ForEachEdgeWithinRadius_BSPathingLocation(void (*function)());

void BSPathing_ForEachOpenEdgeWithinRadius()
{
    ForEachEdgeWithinRadius_BSPathingLocation(GatherOpenEdges_BSNavmesh);
}
}   // namespace ns_BSPathing_ForEachOpenEdgeWithinRadius_BSPathingLocation

// @f4 0x1424919e0  bspathfinding/BSPathfind.cpp:2256
namespace ns_BSPathing_ForEachOpenEdgeWithinRadius_BSTSmartPointer {
class BSNavmesh;
class NiPoint3;
class BSNavmeshTriangle;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer;
class BSPathing
{
public:
    struct EdgeFoundVisitor;
    void ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, EdgeFoundVisitor& visitor) const;
};
extern bool GatherOpenEdges_BSNavmesh(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);
extern void ForEachEdgeWithinRadius_BSTSmartPointer(bool (*callback)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char), const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, BSPathing::EdgeFoundVisitor& visitor);

// src: PC_PDB_2019 0x1424919e0
void BSPathing::ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspMesh, const NiPoint3& arLocation, float afRadius, unsigned char aucActorTraversalFlags, EdgeFoundVisitor& arVisitor) const
{
    ForEachEdgeWithinRadius_BSTSmartPointer(GatherOpenEdges_BSNavmesh, aspMesh, arLocation, afRadius, aucActorTraversalFlags, arVisitor);
}
}   // namespace ns_BSPathing_ForEachOpenEdgeWithinRadius_BSTSmartPointer

// @f4 0x1424928e0  bspathfinding/BSPathfind.cpp:3433
namespace ns_BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind {

// BSScrapArrayAllocator: pScrapHeap(8) + pBuffer(8) + uiAllocSize(4) + pad(4) = 24 bytes
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// BSScrapArray<T> = BSScrapArrayAllocator (24 bytes) + BSTArrayBase (4 bytes)
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};

// Callees
extern "C" {
    void BSTArrayBase_ctor(BSTArrayBase* pArrayBase);
    void BSTArrayBase_dtor(BSTArrayBase* pArrayBase);
    void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* pAlloc);
    bool BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind_2(
        void* pThis,
        BSPathingRequest* arRequest,
        BSPathingSolution* arSolution,
        IPathSmootherRayCast* arPreferredRayCast,
        const NiPoint3* arStartLocation,
        const NiPoint3* arGoalLocation,
        BSScrapArray<BSFastNavmeshEdgeHandle>* ignoreBadNodes,
        const BSScrapArray<BSFastNavmeshTriLocation>* arNodes,
        const BSScrapArray<BSFastNavmeshEdgeHandle>* arLinks);
}

// BSPathing::PiecewiseSmoothPath  // src: PC_PDB_2019 0x1424928e0
bool BSPathing_PiecewiseSmoothPath(
    void* pThis,
    BSPathingRequest* arRequest,
    BSPathingSolution* arSolution,
    IPathSmootherRayCast* arPreferredRayCast,
    const NiPoint3* arStartLocation,
    const NiPoint3* arGoalLocation,
    const BSScrapArray<BSFastNavmeshTriLocation>* arNodes,
    const BSScrapArray<BSFastNavmeshEdgeHandle>* arLinks)
{
    BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
    ignoreBadNodes.pScrapHeap = nullptr;
    ignoreBadNodes.pBuffer = nullptr;
    ignoreBadNodes.uiAllocSize = 0;
    BSTArrayBase* pBase = (BSTArrayBase*)((char*)&ignoreBadNodes + 0x18);
    BSTArrayBase_ctor(pBase);
    bool result = BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind_2(
        pThis,
        arRequest,
        arSolution,
        arPreferredRayCast,
        arStartLocation,
        arGoalLocation,
        &ignoreBadNodes,
        arNodes,
        arLinks);
    if (ignoreBadNodes.pBuffer != nullptr)
    {
        BSScrapArrayAllocator_Deallocate(&ignoreBadNodes);
        ignoreBadNodes.size = 0;
    }
    BSTArrayBase_dtor(pBase);
    return result;
}
}   // namespace ns_BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind

// @f4 0x1424941b0  bspathfinding/BSPathfind.cpp:3797
namespace ns_BSPathing_TryLockExpiredNavMeshesForWrite {
struct BSPathing;

struct BSPathing
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void TryLockExpiredNavMeshesForWrite();
};

unsigned char BSReadWriteLock_TryLockForWrite(void*);

void BSPathing::TryLockExpiredNavMeshesForWrite()
{
    BSReadWriteLock_TryLockForWrite(&m30);
}
}   // namespace ns_BSPathing_TryLockExpiredNavMeshesForWrite

// @f4 0x1424941c0  bspathfinding/BSPathfind.cpp:3803
namespace ns_BSPathing_UnlockExpiredNavMeshesForWrite {
struct BSPathing;

struct BSPathing
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void UnlockExpiredNavMeshesForWrite();
};

void BSReadWriteLock_UnlockWrite(void*);

void BSPathing::UnlockExpiredNavMeshesForWrite()
{
    BSReadWriteLock_UnlockWrite(&m30);
}
}   // namespace ns_BSPathing_UnlockExpiredNavMeshesForWrite

// @f4 0x1424941d0  bspathfinding/BSPathfind.cpp:3809
namespace ns_BSPathing_LockExpiredNavMeshesForRead {
struct BSPathing;

struct BSPathing
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void LockExpiredNavMeshesForRead();
};

void BSReadWriteLock_LockForRead(void*);

void BSPathing::LockExpiredNavMeshesForRead()
{
    BSReadWriteLock_LockForRead(&m30);
}
}   // namespace ns_BSPathing_LockExpiredNavMeshesForRead

// @f4 0x1424941e0  bspathfinding/BSPathfind.cpp:3815
namespace ns_BSPathing_UnlockExpiredNavMeshesForRead {
struct BSPathing;
struct Object2;
struct Object3;
struct BSNavmesh;

struct BSPathing
{
    uint8_t pad0[0x18];
    void* ExpiredNavmeshArray_pBuffer; // +0x18
    uint8_t pad20[0x8];
    int ExpiredNavmeshArray_iSize; // +0x28
    uint8_t pad2c[0x4];
    unsigned char m30; // +0x30
    void UnlockExpiredNavMeshesForRead();
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    BSNavmesh* m0; // +0x0
};

struct BSNavmesh
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


unsigned char BSReadWriteLock_TryLockForWrite(void*);
void BSReadWriteLock_UnlockRead(void*);
void BSReadWriteLock_UnlockWrite(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);

void BSPathing::UnlockExpiredNavMeshesForRead()
{
    BSReadWriteLock_UnlockRead(&m30);
    Object3* value10 = (Object3*)this;
    if (ExpiredNavmeshArray_iSize != 0 && BSReadWriteLock_TryLockForWrite(&m30) != 0)
    {
        Object3* value8 = (Object3*)ExpiredNavmeshArray_pBuffer;
        Object2* value9 = (Object2*)&ExpiredNavmeshArray_pBuffer;
        if (ExpiredNavmeshArray_pBuffer != 0)
        {
            Object2* sub = (Object2*)&ExpiredNavmeshArray_pBuffer;
            Object3* value7 = (Object3*)ExpiredNavmeshArray_pBuffer;
            if (sub->m10 != 0)
            {
                void* value2 = ExpiredNavmeshArray_pBuffer;
                int value3 = sub->m10;
                Object3* cur = (Object3*)value2;
                unsigned __int64 cur2 = (unsigned int)value3;
                do
                {
                    if (cur->m0 != 0)
                    {
                        BSNavmesh* value6 = cur->m0;
                        if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                        {
                            value6->vf0(1);
                        }
                    }
                    cur = (Object3*)((uint8_t*)cur + 0x8);
                    cur2 = cur2 - 1;
                } while ((cur2) != 0);
                value7 = cur;
            }
            BSTArrayHeapAllocator_Deallocate(sub);
            sub->m10 = 0;
            value8 = value7;
            value9 = sub;
        }
        BSReadWriteLock_UnlockWrite(&m30);
        value10 = value8;
    }
}
}   // namespace ns_BSPathing_UnlockExpiredNavMeshesForRead

// @f4 0x142494290  bspathfinding/BSPathfind.cpp:3829
namespace ns_BSPathing_AddExpiredNavmesh {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);

struct GlobalMgr {
    uint8_t unk00[0x30];
    BSReadWriteLock lock30;
};

struct RefObj {
    uint8_t unk00[8];
    int32_t refCount;
};

struct Arr18;
struct AllocProxy {
    void* vtbl;
    Arr18* arr;
};

extern GlobalMgr* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern int32_t BSTArrayBase_AddUninitialized(uint32_t* pCount, AllocProxy* proxy, uint32_t oldCap, uint32_t elemSize);
extern void BSPathing_UnlockExpiredNavMeshesForRead(GlobalMgr* mgr);

struct Arr18 {
    RefObj** data;
    uint32_t cap;
    uint32_t unk0c;
    uint32_t count;

    void Add(RefObj* item) {
        AllocProxy proxy;
        proxy.vtbl = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        proxy.arr = this;
        int32_t idx = BSTArrayBase_AddUninitialized(&count, &proxy, cap, 8);
        if (idx != -1) {
            RefObj** slot = &data[(uint32_t)idx];
            if (slot) {
                *slot = item;
                if (item) {
                    _InterlockedIncrement((long*)&item->refCount);
                }
            }
        }
    }
};

struct Obj2494290 {
    uint8_t unk00[0x18];
    Arr18 arr18;
};

// src: PC_PDB_2019 0x142494290
void LocalFn(Obj2494290* self, RefObj* apNavmesh) {
    BSReadWriteLock_LockForRead(&BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->lock30);
    self->arr18.Add(apNavmesh);
    BSPathing_UnlockExpiredNavMeshesForRead(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS);
}
}   // namespace ns_BSPathing_AddExpiredNavmesh

// @f4 0x142494320  bspathfinding/BSPathfind.cpp:3142
namespace ns_TrianglePathWaterAndLedgeSplitter_ctor {
uint64_t GenerateNodeForArcParameters_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char TrianglePathWaterAndLedgeSplitter_vftable[];

uint64_t TrianglePathWaterAndLedgeSplitter_ctor(uint64_t self, uint64_t arRequest)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = arRequest;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TrianglePathWaterAndLedgeSplitter_vftable);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arRequest + 0xc0);
    *reinterpret_cast<uint32_t*>((self + 0x14) - 0x4) = value3;
    GenerateNodeForArcParameters_ctor((self + 0x14));
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x38) = 0;
    BSTArrayBase_ctor(self + 0x40);
    *reinterpret_cast<uint64_t*>(self + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x50) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x58) = 0;
    BSTArrayBase_ctor(self + 0x60);
    return self;
}
}   // namespace ns_TrianglePathWaterAndLedgeSplitter_ctor

// @f4 0x142494ca0  bspathfinding/BSPathfind.cpp:3836
namespace ns_ExpiredNavmeshesAutoReadLock_ctor {
extern unsigned __int64 BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void BSReadWriteLock_LockForRead(unsigned __int64);

unsigned __int64 ExpiredNavmeshesAutoReadLock_ctor(unsigned __int64 auiArg0)
{
	BSReadWriteLock_LockForRead(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 0x30);
	return auiArg0;
}
}   // namespace ns_ExpiredNavmeshesAutoReadLock_ctor

// @f4 0x142494cd0  bspathfinding/BSPathfind.cpp:3842
namespace ns_ExpiredNavmeshesAutoReadLock_dtor {
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void BSPathing_UnlockExpiredNavMeshesForRead(void*);

void ExpiredNavmeshesAutoReadLock_dtor()
{
    BSPathing_UnlockExpiredNavMeshesForRead(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS);
}
}   // namespace ns_ExpiredNavmeshesAutoReadLock_dtor

// @f4 0x142494cf0  bspathfinding/BSPathfind.cpp:3848
namespace ns_ExpiredNavmeshesReadLock_Lock {
uint64_t BSReadWriteLock_LockForRead(uint64_t);

extern uint64_t BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

void ExpiredNavmeshesReadLock_Lock(ExpiredNavmeshesReadLock* self)
{
    const uint8_t value1 = self->bLocked;
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
    BSReadWriteLock_LockForRead((value2 + 0x30));
    self->bLocked = 1;
    return;
}
}   // namespace ns_ExpiredNavmeshesReadLock_Lock

// @f4 0x142494d20  bspathfinding/BSPathfind.cpp:3858
namespace ns_ExpiredNavmeshesReadLock_Unlock {
uint64_t BSPathing_UnlockExpiredNavMeshesForRead(uint64_t);

extern uint64_t BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

void ExpiredNavmeshesReadLock_Unlock(ExpiredNavmeshesReadLock* self)
{
    const uint8_t value1 = self->bLocked;
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
    BSPathing_UnlockExpiredNavMeshesForRead(value2);
    self->bLocked = 0;
    return;
}
}   // namespace ns_ExpiredNavmeshesReadLock_Unlock

// @f4 0x142494df0  bspathfinding/BSPathfind.cpp:2515
namespace ns_TangentScalerEdgeTraversalFunctor {
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshEdgeHandle;

// extra information of a navmesh edge
enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_UNKNOWN_M1 = -1,
    EDGE_EXTRA_INFO_UNKNOWN_0 = 0
};

// tells the ray cast of BSPathing::CheckTangents whether it may cross an edge: only edges of type -1 or 0
bool TangentScalerEdgeTraversalFunctor(BSFastNavmeshEdgeLocation& location, BSFastNavmeshEdgeHandle& handle, EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    return aEdgeType == EDGE_EXTRA_INFO_UNKNOWN_M1 || aEdgeType == EDGE_EXTRA_INFO_UNKNOWN_0;
}
}   // namespace ns_TangentScalerEdgeTraversalFunctor

// @f4 0x142494e10  bspathfinding/BSPathfind.cpp:2649
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_GatherTangentSmoothingData {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 edec9b8, BSPathingSolution and nested types
template<> class BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> {
public:
    MovementMessage* pPtr;
};
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode,BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath, bRequestGoalUnused;

    BSPathingNode& node(unsigned i) { return static_cast<BSPathingNode*>(CurrentPathingNodes.data)[i]; }
};
struct __declspec(align(16)) SegmentData {
    NiPoint3A Position, PrevNodeDir, NextNodeDir;
    float fPrevNodeDist, fNextNodeDist;
};
struct __declspec(align(16)) TangentData {
    NiPoint3A UnitTangent;
    float fTangentLength;
};
// The 16-byte-aligned scrap allocator adds no fields to its base.
typedef BSTArray<SegmentData,BSTAlignedScrapArrayAllocatorBase> SegmentArray;
typedef BSTArray<TangentData,BSTAlignedScrapArrayAllocatorBase> TangentArray;
static_assert(sizeof(BSPathingSolution)==176 && sizeof(BSPathingNode)==72,"path");
static_assert(sizeof(SegmentData)==64 && sizeof(TangentData)==32,"scratch");
// SetSize for the two anonymous namespace arrays
bool BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize(SegmentArray*,unsigned);
bool BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize(TangentArray*,unsigned);

extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMOne;
static __forceinline float length3(__m128 v) {
    __m128 sq = _mm_mul_ps(v,v);
    __m128 zy = _mm_shuffle_ps(sq,sq,0x66);
    sq = _mm_add_ss(sq,zy);
    zy = _mm_shuffle_ps(zy,zy,0x55);
    sq = _mm_add_ss(sq,zy);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq,sq,0));
    const __m128 infinity = DirectX_g_XMInfinity;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(len,infinity),len));
}
static __forceinline __m128 normalized(__m128 v,const float& len) {
    __m128 scale = _mm_set1_ps(len);
    return _mm_mul_ps(_mm_div_ps(DirectX_g_XMOne,_mm_shuffle_ps(scale,scale,0)),v);
}
static __forceinline bool direction(__m128 v, NiPoint3A& unit, float& distance) {
    float len = length3(v);
    if (!(len >= 0.001f)) return false;
    _mm_store_ps(&unit.x,normalized(v,len));
    distance = len;
    return true;
}
static __forceinline NiPoint3 xyz(__m128 v) {
    return NiPoint3(v.m128_f32[0],v.m128_f32[1],v.m128_f32[2]);
}

// src: PC_PDB_2019 0x142494e10 GatherTangentSmoothingData
void GatherTangentSmoothingData(BSPathingSolution& arPath, bool abLockStartTangent, bool abLockGoalTangent,
                   SegmentArray& arOutSegmentsA, TangentArray& arOutTangentsA)
{
    unsigned count = arPath.CurrentPathingNodes.size;
    BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize(&arOutSegmentsA,count);
    BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize(&arOutTangentsA,count);
    unsigned i=0;
    for (__int64 k=0; k<count; ++k, ++i) {
        bool locked = abLockGoalTangent;
        BSPathingNode& node = static_cast<BSPathingNode*>(arPath.CurrentPathingNodes.data)[k];
        SegmentData& segment = static_cast<SegmentData*>(arOutSegmentsA.pBuffer)[k];
        segment.Position = node.Location.Location;
        segment.PrevNodeDir = NiPoint3::ZERO;
        segment.fPrevNodeDist = 0;
        segment.NextNodeDir = NiPoint3::ZERO;
        segment.fNextNodeDist = 0;
        __declspec(align(16)) NiPoint3A tangentDir(NiPoint3::UNIT_Z);
        float scale = 1.0f;

        if (k==0) {
            locked = abLockStartTangent;
            __declspec(align(16)) NiPoint3A nextPosition(arPath.node(i+1).Location.Location);
            if (direction(_mm_sub_ps(_mm_load_ps(&nextPosition.x),_mm_load_ps(&segment.Position.x)),segment.NextNodeDir,segment.fNextNodeDist)) {
                _mm_store_ps(&tangentDir.x,_mm_load_ps(&segment.NextNodeDir.x));
                scale = !(segment.fNextNodeDist >= 1.0f) ? 1.0f : segment.fNextNodeDist;
            }
        } else if (i==count-1) {
            __declspec(align(16)) NiPoint3A prevPosition(arPath.node(i-1).Location.Location);
            if (direction(_mm_sub_ps(segment.Position,prevPosition),segment.PrevNodeDir,segment.fPrevNodeDist)) {
                _mm_store_ps(&tangentDir.x,_mm_load_ps(&segment.PrevNodeDir.x));
                scale = !(segment.fPrevNodeDist >= 1.0f) ? 1.0f : segment.fPrevNodeDist;
            }
        } else {
            locked = false;
            __declspec(align(16)) NiPoint3A prevPosition(arPath.node(i-1).Location.Location);
            direction(_mm_sub_ps(segment.Position,prevPosition),segment.PrevNodeDir,segment.fPrevNodeDist);
            __declspec(align(16)) NiPoint3A nextPosition(arPath.node(i+1).Location.Location);
            direction(_mm_sub_ps(_mm_load_ps(&nextPosition.x),_mm_load_ps(&segment.Position.x)),segment.NextNodeDir,segment.fNextNodeDist);

            const float& prev = segment.fPrevNodeDist;
            const float& next = segment.fNextNodeDist;
            float total = prev + next;
            if (total >= 0.001f) {
                float a = prev > 0.001f ? 1.0f - prev / total : 0.0f;
                float b = 1.0f - a;
                __m128 blend = _mm_add_ps(_mm_mul_ps(_mm_load_ps(&segment.NextNodeDir.x),_mm_set1_ps(b)),
                                          _mm_mul_ps(_mm_load_ps(&segment.PrevNodeDir.x),_mm_set1_ps(a)));
                float len = length3(blend);
                tangentDir = len > 0.001f ? xyz(normalized(blend,len)) : NiPoint3(NiPoint3::UNIT_Z);
                scale = prev * a + next * b;
                if (scale > next) scale = next;
                else if (!(scale >= 1.0f)) scale = 1.0f;
            }
        }
        TangentData& tangent = static_cast<TangentData*>(arOutTangentsA.pBuffer)[k];
        if (!locked) {
            _mm_store_ps(&tangent.UnitTangent.x,_mm_load_ps(&tangentDir.x));
            tangent.fTangentLength = scale;
            const __m128 dir = _mm_load_ps(&tangent.UnitTangent.x);
            __m128 weight = _mm_set1_ps(tangent.fTangentLength);
            const __m128 result = _mm_mul_ps(dir, weight);
            node.Tangent = xyz(result);
        } else {
            __declspec(align(16)) NiPoint3A currentTangent(node.Tangent);
            float size = length3(currentTangent);
            if (size >= 0.001f) {
                __m128 len = _mm_set1_ps(size);
                _mm_store_ps(&tangent.UnitTangent.x,_mm_mul_ps(_mm_div_ps(DirectX_g_XMOne,_mm_shuffle_ps(len,len,0)),_mm_load_ps(&currentTangent.x)));
                tangent.fTangentLength = size;
            } else {
                tangent.UnitTangent = NiPoint3::UNIT_Z;
                tangent.fTangentLength = 1.0f;
            }
        }
    }
}
}   // namespace ns_GatherTangentSmoothingData
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142495430  bspathfinding/BSPathfind.cpp:3314
namespace ns_TripleCheckRayFromEdge {

// src: PDB 1.10.155 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PDB 1.10.155 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

// src: PDB 1.10.155 (BSFastNavmeshEdgeLocation)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

};

// src: PDB 1.10.155 (FindMatchingEdgeFunctorUseHandles and NullEdgeTraversalFunctor are both empty
// policies; one stand-in object serves both parameters).
struct EdgeRaycastPolicy {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& start, const NiPoint3& end)
        : Start(start), End(end)
    {}

private:
    const BSFastNavmeshEdgeLocation& Start;
    const NiPoint3& End;
};

bool BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(const BSNavmeshRaycast& raycast, const EdgeRaycastPolicy& match,
                   const EdgeRaycastPolicy& traverse, BSFastNavmeshEdgeLocation& location);

namespace {

// src: PDB 1.10.155 (TripleCheckRayData)
struct TripleCheckRayData {
    BSFastNavmeshEdgeLocation StartLocation;
    NiPoint3 UnitEdgeVector;
    NiPoint3 UnitPerpVector;
    float fActorRadius;
};

inline void CopyPoint(NiPoint3& point, const NiPoint3& source)
{
    point.x = source.x;
    point.y = source.y;
    point.z = source.z;
}

inline void ScalePoint(NiPoint3& point, float scale)
{
    point.x *= scale;
    point.y *= scale;
    point.z *= scale;
}

inline void AddPoint(NiPoint3& point, const NiPoint3& offset)
{
    point.x += offset.x;
    point.y += offset.y;
    point.z += offset.z;
}

inline void SubtractPoint(NiPoint3& point, const NiPoint3& offset)
{
    point.x -= offset.x;
    point.y -= offset.y;
    point.z -= offset.z;
}

// src: PC_PDB_2019 0x142495430
bool TripleCheckRayFromEdge(const TripleCheckRayData& arInData,
                           BSFastNavmeshEdgeLocation& arOutLocation)
{
    EdgeRaycastPolicy policy;
    BSFastNavmeshEdgeLocation hcenterLocation;
    BSFastNavmeshEdgeLocation hignore;
    BSFastNavmeshEdgeLocation hleftEdgeLocation;
    BSFastNavmeshEdgeLocation hrightEdgeLocation;

    // Q14: the point arithmetic is staged through these helpers in the order the game keeps it.
    NiPoint3 centerPoint = arInData.UnitPerpVector;
    ScalePoint(centerPoint, arInData.fActorRadius);
    AddPoint(centerPoint, arInData.StartLocation.Location);
    bool passed = BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(BSNavmeshRaycast(arInData.StartLocation, centerPoint),
                                  policy, policy, hcenterLocation);
    if (passed) {
        NiPoint3 centerCheckPoint = arInData.UnitPerpVector;
        ScalePoint(centerCheckPoint, arInData.fActorRadius);
        AddPoint(centerCheckPoint, centerPoint);
        passed = BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(BSNavmeshRaycast(hcenterLocation, centerCheckPoint),
                              policy, policy, hignore);
        if (passed) {
            NiPoint3 across = arInData.UnitEdgeVector;
            ScalePoint(across, arInData.fActorRadius);
            NiPoint3 leftEdgePoint;
            CopyPoint(leftEdgePoint, arInData.StartLocation.Location);
            SubtractPoint(leftEdgePoint, across);
            NiPoint3 rightEdgePoint;
            CopyPoint(rightEdgePoint, arInData.StartLocation.Location);
            AddPoint(rightEdgePoint, across);
            {
                BSNavmeshRaycast castToRight(arInData.StartLocation, rightEdgePoint);
                BSNavmeshRaycast castToLeft(arInData.StartLocation, leftEdgePoint);
                passed = BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(castToLeft, policy, policy, hleftEdgeLocation) &&
                         BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(castToRight, policy, policy, hrightEdgeLocation);
            }
            if (passed)

            {
                hleftEdgeLocation.iEdgeIndex = -1;
                hrightEdgeLocation.iEdgeIndex = -1;
                NiPoint3 leftPoint;
                CopyPoint(leftPoint, arInData.UnitPerpVector);
                ScalePoint(leftPoint, arInData.fActorRadius * 1.5f);
                AddPoint(leftPoint, leftEdgePoint);
                NiPoint3 rightPoint;
                CopyPoint(rightPoint, arInData.UnitPerpVector);
                ScalePoint(rightPoint, arInData.fActorRadius * 1.5f);
                AddPoint(rightPoint, rightEdgePoint);
                BSNavmeshRaycast rightCast(hrightEdgeLocation, rightPoint);
                BSNavmeshRaycast leftCast(hleftEdgeLocation, leftPoint);
                passed = BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(leftCast, policy, policy, hignore) &&
                         BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(rightCast, policy, policy, hignore);
                if (passed)
                {
                    arOutLocation.pNavMesh = hcenterLocation.pNavMesh;
                    arOutLocation.usTriangle = hcenterLocation.usTriangle;
                    arOutLocation.iEdgeIndex = hcenterLocation.iEdgeIndex;
                    CopyPoint(arOutLocation.Location, hcenterLocation.Location);
                }
            }
        }
    }
    return passed;
}

}  // namespace
}   // namespace ns_TripleCheckRayFromEdge

// @f4 0x1424957a0  bscore/BSTArray.inl:629
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSPathfind(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}

// @f4 0x142495810  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_BSFastNavmeshEdgeLocation_BSNavmesh {

struct BSFastNavmeshEdgeLocation
{
    void* pNavmesh;                  // 0x00
    uint16_t edgeIndex;              // 0x08
    uint8_t pad0A[6];                // 0x0a
    uint32_t flags;                  // 0x10
    uint8_t pad14[4];                // 0x14
    float positionX;                 // 0x18
    float positionY;                 // 0x1c
    float positionZ;                 // 0x20
    uint8_t pad24[4];                // 0x24
};

class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                      // 0x00
    BSFastNavmeshEdgeLocation* data; // 0x08
    uint32_t capacity;               // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;               // 0x18
};

uint32_t BSTArray_Add_BSFastNavmeshEdgeLocation_BSNavmesh(ScrapArray* array, void* aP0, uint16_t aP1, int aP2, NiPoint3 aP3)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(BSFastNavmeshEdgeLocation));
    if (index != 0xffffffffu) {
        float x = aP3.x;
        float y = aP3.y;
        float z = aP3.z;
        BSFastNavmeshEdgeLocation* element = array->data + index;
        if (element) {
            element->pNavmesh = aP0;
            element->edgeIndex = aP1;
            element->flags = aP2;
            float* position = &element->positionX;
            position[0] = x;
            position[1] = y;
            position[2] = z;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSFastNavmeshEdgeLocation_BSNavmesh

// @f4 0x1424958c0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSFastNavmeshEdgeLocation_BSFastNavmeshEdgeHandle {

struct BSFastNavmeshTriHandle
{
    uint64_t cell;              // 0x00
    uint16_t tri;               // 0x08
    char pad0a[6];
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : cell(o.cell), tri(o.tri) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;             // 0x10
    int pad14;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : BSFastNavmeshTriHandle(o), iEdgeIndex(o.iEdgeIndex) {}
};

struct BSFastNavmeshEdgeLocation
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle& h, const NiPoint3& p) : handle(h), position(p) {}
    BSFastNavmeshEdgeHandle handle;     // 0x00
    NiPoint3 position;                  // 0x18
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    BSFastNavmeshEdgeLocation* data;    // 0x08
    uint32_t capacity;          // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class P1, class P2>
    uint32_t Add(P1 aP0, P2 aP1);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x1424958c0
template <class T, class Allocator>
template <class P1, class P2>
uint32_t BSTArray<T, Allocator>::Add(P1 aP0, P2 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xffffffff)
    {
        NiPoint3 pos(aP1);
        T value(aP0, pos);
        new (&this->data[index]) T(value);
    }
    return index;
}

template uint32_t BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle, NiPoint3>(BSFastNavmeshEdgeHandle, NiPoint3);
}   // namespace ns_BSTArray_Add_BSFastNavmeshEdgeLocation_BSFastNavmeshEdgeHandle

// @f4 0x142495970  bspathfinding/BSPathingSolution.h:457
namespace ns_BSPathingSolution_AddPathingNodes_BSScrapArrayAllocator {
struct BSPathingSolution;

struct Member90_Object
{
	char data[0x10];
};

struct BSPathingSolution
{
	char pad00[0x90];
	Member90_Object CurrentPathingNodes;
	unsigned int CurrentPathingNodes_iSize;
    unsigned int AddPathingNodes(unsigned __int64 auiArg1);
};

void BSTArray_AppendTo_BSPathingNode(unsigned __int64, void*);

unsigned int BSPathingSolution::AddPathingNodes(unsigned __int64 arNewNodes)
{
	BSTArray_AppendTo_BSPathingNode(arNewNodes, &CurrentPathingNodes);
	return CurrentPathingNodes_iSize - 1;
}
}   // namespace ns_BSPathingSolution_AddPathingNodes_BSScrapArrayAllocator

// @f4 0x1424959a0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator {
struct BSFastNavmeshEdgeLocation;  // BSFastNavmeshEdgeLocation
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFastNavmeshEdgeLocationArrayScrap& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    }
}
}   // namespace ns_AllocateSufficient_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator

// @f4 0x142495ae0  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_bool {

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}


// Finds the matching edge of the neighbouring triangle, keeping smart pointers to the navmeshes.
// src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorKeepSmartPointers {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return FindMatchingEdgeFunctorKeepSmartPointers_operator_call(edge, matchingEdge);
    }

    // FindMatchingEdgeFunctorKeepSmartPointers::operator()  // src: modding community (Buffout 4 PDB)
    bool FindMatchingEdgeFunctorKeepSmartPointers_operator_call(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorKeepSmartPointers, bool(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE)>(
    FindMatchingEdgeFunctorKeepSmartPointers& matchEdge, bool(&canTraverse)(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE), BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_bool

// @f4 0x142495f60  bspathfinding/BSNavmeshRaycast.h:78
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorKeepSmartPointers_CheckLineOfSightFilterAdapter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, const NiPoint3& location, float& z) const;
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle, keeping smart pointers to the navmeshes.
// src: modding community (Buffout 4 PDB)
template<class T> class BSScrapArray;
template<class T, template<class> class RefCount> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

struct FindMatchingEdgeFunctorKeepSmartPointers {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return FindMatchingEdgeFunctorKeepSmartPointers_operator_call(edge, matchingEdge);
    }

    BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& rKeepMeshes;
    // FindMatchingEdgeFunctorKeepSmartPointers::operator()  // src: modding community (Buffout 4 PDB)
    bool FindMatchingEdgeFunctorKeepSmartPointers_operator_call(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class CheckLineOfSightFilter {
public:
    virtual ~CheckLineOfSightFilter();
    virtual bool CanCross(BSFastNavmeshEdgeLocation& arFrom, BSFastNavmeshEdgeHandle& arTo) = 0;
};

namespace {
class CheckLineOfSightFilterAdapter {
public:
    bool operator()(BSFastNavmeshEdgeLocation& arFrom, BSFastNavmeshEdgeHandle& arTo, EDGE_EXTRA_INFO_TYPE aeType)
    {
        bool bResult = !pFilter || pFilter->CanCross(arFrom, arTo);
        if (bResult) {
            bResult = aeType != 1;
        }
        return bResult;
    }
    CheckLineOfSightFilter* pFilter;
};
}

class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
// src: PC_PDB_2019 0x142495f60
template<class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = rStartLocation.navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = rStartLocation.location;
        NiPoint3 rayEnd = rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = rStartLocation;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            arOutLocation.navmesh->ComputeTriangleZForLocation(arOutLocation.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorKeepSmartPointers, CheckLineOfSightFilterAdapter>(FindMatchingEdgeFunctorKeepSmartPointers&, CheckLineOfSightFilterAdapter&, BSFastNavmeshEdgeLocation&);


}   // namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorKeepSmartPointers_CheckLineOfSightFilterAdapter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142496400  bspathfinding/BSNavmeshRaycast.h:78
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshRaycast_Cast_EdgeTraversal3FunctorWrapper {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Fraction by which a crossing point is pulled towards the next triangle's centre.
static const float fEdgeNudge = 0.01f;

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_NONE = -1,
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE = 1
};

struct BSNavmeshTriangle
{
    unsigned short usVertices[3];
    unsigned short usTriangles[3];
    unsigned char pad0C[8];
    unsigned char ucFlags;
    unsigned char pad15[3];
};

class BSNavmesh;

struct BSFastNavmeshTriangleHandle
{
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriangleHandle() {}
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}
    BSFastNavmeshTriangleHandle& operator=(const BSFastNavmeshTriangleHandle& arOther)
    {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriangleHandle
{
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
};

class BSNavmesh
{
public:
    int FindExitEdge(unsigned short ausTriangle, const NiPoint3& arStart, const NiPoint3& arEnd, NiPoint3& arOut);
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch);
    bool GetEdgeVertices(unsigned short ausTriangle, int aiEdge, NiPoint3* apVert0, NiPoint3* apVert1);
    bool ComputeTriangleZForLocation(unsigned short ausTriangle, const NiPoint3& arLocation, float& arZ) const;

    unsigned char pad00[0x10];
    NiPoint3* pVertices;
    unsigned char pad18[0x10];
    BSNavmeshTriangle* pTriangles;
};

class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arA, const NiPoint3& arB, const NiPoint3& arC, const NiPoint3& arD, float& arT);
};

class PathSmootherAddNodeForLargeZDeltaFunctor
{
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType);
};

struct EdgeFilterFunctor_NoLedgesNoWater
{
    unsigned char ucFlags;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType)
    {
        const BSNavmeshTriangle* pFrom = arEdge.pNavmesh ? &arEdge.pNavmesh->pTriangles[arEdge.usTriangle] : 0;
        const BSNavmeshTriangle* pTo = arMatch.pNavmesh ? &arMatch.pNavmesh->pTriangles[arMatch.usTriangle] : 0;
        if (!pFrom || !pTo)
            return false;

        bool bFromBlocked = ((pFrom->ucFlags >> 2) & 1) != 0;
        bool bToBit0 = (pTo->ucFlags & 1) != 0;
        bool bToBlocked = ((pTo->ucFlags >> 2) & 1) != 0;
        bool bToBit4 = ((pTo->ucFlags >> 4) & 1) != 0;
        bool bAllowBit0 = ((ucFlags >> 4) & 1) == 0;
        bool bAllowBit4 = ((ucFlags >> 3) & 1) != 0;

        if (aeType != EDGE_EXTRA_INFO_NONE && aeType != EDGE_EXTRA_INFO_PORTAL)
            return false;
        if (bFromBlocked || bToBlocked)
            return false;
        if (!bAllowBit0 && bToBit0)
            return false;
        if (!bAllowBit4 && bToBit4)
            return false;
        return true;
    }
};

class CheckLineOfSightFilter
{
public:
    virtual void Unk00();
    virtual bool Validate(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch);
};

struct CheckLineOfSightFilterAdapter
{
    CheckLineOfSightFilter* pValidator;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch)
    {
        return !pValidator || pValidator->Validate(arEdge, arMatch);
    }
};

template <class Filter, class AddNode, class LineOfSight>
struct EdgeTraversal3FunctorWrapper
{
    Filter* pFilter;
    AddNode* pAddNode;
    LineOfSight* pLineOfSight;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType)
    {
        bool bResult = (*pFilter)(arEdge, arMatch, aeType) && (*pAddNode)(arEdge, arMatch, aeType) && (*pLineOfSight)(arEdge, arMatch);
        if (bResult)
            bResult = aeType != EDGE_EXTRA_INFO_LEDGE;
        return bResult;
    }
};

struct FindMatchingEdgeFunctorUseHandles
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch)
    {
        return BSNavmesh::GetMatchingEdge(arEdge, arMatch);
    }
};

class BSNavmeshRaycast
{
public:
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;

};

typedef EdgeTraversal3FunctorWrapper<EdgeFilterFunctor_NoLedgesNoWater, PathSmootherAddNodeForLargeZDeltaFunctor, CheckLineOfSightFilterAdapter> TraverseFunctor;

// src: PC_PDB_2019 0x142496400
bool BSNavmeshRaycast_Cast_EdgeTraversal3FunctorWrapper(BSNavmeshRaycast& arRay, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool bSuccess = arRay.rStartLocation.pNavmesh != 0;
    if (bSuccess)
    {
        NiPoint3 rayStart = arRay.rStartLocation.Location;
        NiPoint3 rayEnd = arRay.rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = arRay.rStartLocation;
        unsigned int uiCount = 0;

        do
        {
            hcurrentEdge.iEdge = hcurrentEdge.pNavmesh->FindExitEdge(hcurrentEdge.usTriangle, rayStart, rayEnd, hcurrentEdge.Location);
            if (hcurrentEdge.iEdge == -1)
                break;
            bSuccess = ++uiCount < 1000;
            if (!bSuccess)
                break;

            EDGE_EXTRA_INFO_TYPE eType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            bSuccess = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, eType);
            if (!bSuccess)
                break;

            if (eType != EDGE_EXTRA_INFO_NONE)
            {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                bSuccess = hmatchingEdge.pNavmesh->GetEdgeVertices(hmatchingEdge.usTriangle, hmatchingEdge.iEdge, &edgeVert0, &edgeVert1);
                if (!bSuccess)
                    break;

                float fsegmentParameter = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f)
                    fsegmentParameter = 1.0f;
                else if (!(fsegmentParameter >= 0.0f))
                    fsegmentParameter = 0.0f;

                NiPoint3 edgeDir = edgeVert1 - edgeVert0;
                rayStart = edgeDir * fsegmentParameter + edgeVert0;

                BSNavmesh* pNavmesh = hmatchingEdge.pNavmesh;
                const BSNavmeshTriangle& rTri = pNavmesh->pTriangles[hmatchingEdge.usTriangle];
                NiPoint3 center = pNavmesh->pVertices[rTri.usVertices[0]];
                center += pNavmesh->pVertices[rTri.usVertices[1]];
                center += pNavmesh->pVertices[rTri.usVertices[2]];
                center *= 0.333333f;
                center -= rayStart;
                center *= fEdgeNudge;
                rayStart += center;

                NiPoint3 toEnd = rayEnd - rayStart;
                if (!(toEnd.y * edgeDir.x - toEnd.x * edgeDir.y > 0.0f))
                    rayEnd = rayStart;
            }

            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.iEdge != -1);

        arOutLocation = hcurrentEdge;
        if (bSuccess)
        {
            arOutLocation.iEdge = -1;
            float ftriZ = rayEnd.z;
            hcurrentEdge.pNavmesh->ComputeTriangleZForLocation(hcurrentEdge.usTriangle, rayEnd, ftriZ);
            arOutLocation.Location = NiPoint3(rayEnd.x, rayEnd.y, ftriZ);
        }
    }
    return bSuccess;
}
}   // namespace ns_BSNavmeshRaycast_Cast_EdgeTraversal3FunctorWrapper
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142496db0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_FastNavMeshEdgeLocationProxy {
// src: PC_PDB_2019 0x142496db0
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::ConstructItems<FastNavMeshEdgeLocationProxy const&>
// (BSPathfinding/BSPathfind.cpp)


class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

struct FastNavMeshEdgeLocationProxy {
    BSFastNavmeshEdgeLocation Edge;
    float fSqrDistToLocation;
    float fzDelta;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::ConstructItems<const FastNavMeshEdgeLocationProxy&>(unsigned int, unsigned int, const FastNavMeshEdgeLocationProxy&);
}   // namespace ns_BSTArray_ConstructItems_FastNavMeshEdgeLocationProxy

// @f4 0x142496fa0  bscore/BSTArray.inl:1394
namespace ns_BSTArray_ConstructItems_BSNavmesh {

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(BSNavmesh* mesh, unsigned short triangle)
        : pNavMesh(mesh), usTriangle(triangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
    BSFastNavmeshEdgeHandle(BSNavmesh* mesh, unsigned short triangle, int edge)
        : BSFastNavmeshTriHandle(mesh, triangle), iEdge(edge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(BSNavmesh* mesh, unsigned short triangle, int edge, const NiPoint3& point)
        : BSFastNavmeshEdgeHandle(mesh, triangle, edge), Location(point) {}
};

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

template<> template<>
// src: PC_PDB_2019 0x142496fa0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSNavmesh*, unsigned short, int, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, BSNavmesh* aP0, unsigned short aP1, int aP2, NiPoint3 aP3)
{
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_BSNavmesh

// @f4 0x1424970f0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSFastNavmeshEdgeLocation_BSFastNavmeshEdgeHandle {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;

};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle& handle, const NiPoint3& point)
        : BSFastNavmeshEdgeHandle(handle), Location(point) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1424970f0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, BSFastNavmeshEdgeHandle aP0, NiPoint3 aP1)
{
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_BSFastNavmeshEdgeLocation_BSFastNavmeshEdgeHandle

// @f4 0x142497260  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathfind {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetSize(Unknown_Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown_Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown_Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<void*>(first);
    }
    Unknown_Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetSize(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSPathfind

// @f4 0x1424973e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathingDoor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))) {
            delete this;
        }
    }

    uint32_t uiRefCount;
};

// Holds a reference to an Unknown_Object.
struct Unknown_Ptr {
    Unknown_Ptr(const Unknown_Ptr& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    Unknown_Ptr& operator=(const Unknown_Ptr& other)
    {
        BSPathingDoor* held = other.object;
        BSPathingDoor* old = object;
        if (held != old) {
            if (held) {
                held->IncRef();
            }
            object = held;
            if (old) {
                old->DecRef();
            }
        }
        return *this;
    }

    BSPathingDoor* object;
};

// A BSScrapArray of references.
struct Unknown_Array {
    Unknown_Ptr* Data() const { return static_cast<Unknown_Ptr*>(allocator.data); }
    Unknown_Ptr* begin() const
    {
        Unknown_Ptr* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return first;
    }
    Unknown_Ptr* end() const
    {
        Unknown_Ptr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    bool BSTArray_CopyTo_BSPathingDoor(Unknown_Array* dest) const;

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_SetSize_BSPathingDoor(Unknown_Array* array, uint32_t count);

// Copies the references into dest: over its items when it has enough of them (then cutting it to length),
// otherwise growing it first and appending the rest. Fails when dest cannot grow.
bool Unknown_Array::BSTArray_CopyTo_BSPathingDoor(Unknown_Array* arDestArray) const
{
    uint32_t count = base.size;
    if (arDestArray->base.size >= count) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray->Data()[i++] = item;
        }
        BSTArray_SetSize_BSPathingDoor(arDestArray, base.size);
        return true;
    }
    if (arDestArray->allocator.capacity < count) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray->allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray->base, functor, arDestArray->allocator.capacity, count, sizeof(Unknown_Ptr))) {
            return false;
        }
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    uint32_t i = 0;
    uint32_t used = arDestArray->base.size;
    for (auto& item : *this) {
        if (i < used) {
            arDestArray->Data()[i++] = item;
        } else {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arDestArray->allocator;
            uint32_t index = arDestArray->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray->allocator.capacity, sizeof(Unknown_Ptr));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                Unknown_Ptr* slot = arDestArray->Data() + index;
                if (slot) {
                    new (slot) Unknown_Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSPathingDoor

// @f4 0x1424975d0  bspathfinding/bsnavmeshinfopath.h:57
namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_CopyTo_BSScrapArrayAllocator {
struct Arg1;
struct Object;

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x20];
	Member20_Arg1 k20;
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

void BSTArray_CopyTo_BSPathfind();
void BSTArray_CopyTo_BSPathingDoor(void*, void*);

void BSNavmeshInfoPathBase_BSScrapArrayAllocator_CopyTo_BSScrapArrayAllocator(Object* apThis, Arg1* arDestPath)
{
	BSTArray_CopyTo_BSPathfind();
	BSTArray_CopyTo_BSPathingDoor(&apThis->k20, &arDestPath->k20);
}
}   // namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_CopyTo_BSScrapArrayAllocator

// @f4 0x142498360  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_ArrayQuickSortFunctor_BSScrapArrayAllocator {
// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when a < b, else 0.
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (a < b) return -1;
        return 0;
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor, bool& arbFoundExact);

// Binary search of a sorted array: the index of an element equal to arValue (arbFoundExact set), otherwise the index
// of the first element greater than arValue (the array's size when there is none).
// src: PC_PDB_2019 0x142498360
template <>
unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSScrapArrayAllocator, float>(
    const BSTArray<float, BSScrapArrayAllocator>& arArray, const float& arValue, const ArrayQuickSortFunctor<float>& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = (unsigned int)-1;
    int iLow = 0;
    unsigned int uiResult = 0;
    if (arArray.GetSize() != 0) {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiFound == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else if (iCmp == 0) {
                uiFound = uiMid;
                arbFoundExact = true;
            } else {
                iLow = uiMid + 1;
            }
        }
        if (uiFound != (unsigned int)-1) {
            uiResult = uiFound;
        } else {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_ArrayQuickSortFunctor_BSScrapArrayAllocator

// @f4 0x142498400  bscore/bstarrayalg.inl:274
namespace ns_FindFirstGreaterEqualSorted_float_BSScrapArrayAllocator {


// BSTArray<float, BSScrapArrayAllocator>
template <>
class BSTArray<float, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, T& key);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<float, BSScrapArrayAllocator>(BSTArray<float, BSScrapArrayAllocator>& array, float& key)
{
    ArrayQuickSortFunctor<float> compare;
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            float& item = static_cast<float*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_float_BSScrapArrayAllocator

// @f4 0x142498920  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSPathfind {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSPathfind(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathfind

// @f4 0x142498990  bscore/BSTArray.inl:835
namespace ns_BSTArray_Insert_BSFastNavmeshEdgeLocation {
struct Vec3
{
    Vec3(float x, float y, float z) throw() : x(x), y(y), z(z) {}
    float x, y, z;
};

struct Element
{
    Element(void* target, uint16_t kind, uint32_t flags, float x, float y, float z) throw()
        : target(target), kind(kind), flags(flags), position(x, y, z)
    {
    }

    void* target;               // 0x00
    uint16_t kind;              // 0x08
    char pad0a[6];
    uint32_t flags;             // 0x10
    char pad14[4];
    Vec3 position;    // 0x18
    char pad24[4];
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18

    bool BSTArray_Insert_BSFastNavmeshEdgeLocation(uint32_t index, void* target, uint16_t kind, uint32_t flags, const Vec3* vec);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ScrapArray::BSTArray_Insert_BSFastNavmeshEdgeLocation(uint32_t aiIndex, void* aP0, uint16_t aP1, uint32_t aP2, const Vec3* aP3)
{
    uint32_t cap = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InsertUninitialized(&base, functor, oldData, cap, aiIndex, 0x28);
    if (ok)
    {
        float x = aP3->x;
        float y = aP3->y;
        float z = aP3->z;
        new (&((Element*)data)[aiIndex]) Element(aP0, aP1, aP2, x, y, z);
    }
    return ok;
}
}   // namespace ns_BSTArray_Insert_BSFastNavmeshEdgeLocation

// @f4 0x142498a70  bspathfinding/bsnavmeshinfopath.h:51
namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor {
extern "C" void BSTArrayBase_ctor(void* self);

struct BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor_Struct* BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor(BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor_Struct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x38);
    return self;
}
}   // namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor

// @f4 0x142498ac0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_IPathingNodeGenerator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_IPathingNodeGenerator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_IPathingNodeGenerator_ctor

// @f4 0x142498af0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ISmoothingRayValidator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ISmoothingRayValidator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_ISmoothingRayValidator_ctor

// @f4 0x142498b20  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshEdgeLocation>: a BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>.
class BSFastNavmeshEdgeLocationScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeLocationScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeLocationScrapArray* BSFastNavmeshEdgeLocationScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_ctor_uint

// @f4 0x142498b90  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_CrossedTriangle_ctor {
void BSTArray_CrossedTriangle_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_CrossedTriangle_ctor(void* apThis)
{
	BSTArray_CrossedTriangle_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_CrossedTriangle_ctor

// @f4 0x142498bb0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_FastNavMeshEdgeLocationProxy_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_FastNavMeshEdgeLocationProxy_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_FastNavMeshEdgeLocationProxy_ctor

// @f4 0x142498be0  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_TrianglePathSegment_ctor {
struct Sub_BSTArrayBase_ctor {
    Sub_BSTArrayBase_ctor() throw();
    void* pad;
};

struct Obj_BSScrapArray_TrianglePathSegment_ctor {
    void* a;
    void* b;
    uint32_t c;
    Sub_BSTArrayBase_ctor sub;

    Obj_BSScrapArray_TrianglePathSegment_ctor(uint32_t x, uint32_t y) throw();
};

void BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialSetup(Obj_BSScrapArray_TrianglePathSegment_ctor* self, uint32_t x, uint32_t y) throw();

Obj_BSScrapArray_TrianglePathSegment_ctor::Obj_BSScrapArray_TrianglePathSegment_ctor(uint32_t auiReserveSize, uint32_t auiInitialSize) throw()
    : a(0), b(0), c(0)
{
    BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialSetup(this, auiReserveSize, auiInitialSize);
}
}   // namespace ns_BSScrapArray_TrianglePathSegment_ctor

// @f4 0x142498c30  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ctor_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>>: a BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>.
class BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray* BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x142498ca0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSPathingNode_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSPathingNode>: a BSTArray<BSPathingNode, BSScrapArrayAllocator>.
class BSPathingNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathingNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathingNodeScrapArray* BSPathingNodeScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 72  /* sizeof(BSPathingNode) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSPathingNode_ctor_uint

// @f4 0x142498d10  bscore/BSTArray.inl:43
namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_ctor

// @f4 0x142498d40  bscore/BSTArray.inl:43
namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_ctor

// @f4 0x142498d70  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
class BSFastNavmeshEdgeLocationScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeLocationScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeLocationScrapBSTArray* BSFastNavmeshEdgeLocationScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor_uint

// @f4 0x142498de0  bscore/BSTArray.inl:72
namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_CrossedTriangle_BSScrapArrayAllocator_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_CrossedTriangle_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 8) && aiInitialSize != 0) {
        base.size = aiInitialSize;
    }
    return this;
}
}   // namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_ctor

// @f4 0x142498e70  bscore/BSTArray.inl:43
namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_ctor

// @f4 0x142498ea0  bscore/BSTArray.inl:56
namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);
extern void BSTAlignedScrapArrayAllocatorBase_ctor(void*);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedScrapArrayFor40ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTAlignedScrapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0x40);
    return fields;
}
}   // namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_ctor

// @f4 0x142498f00  bscore/BSTArray.inl:56
namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_ctor {
template <int Alignment>
class BSTAlignedScrapArrayAllocator
{
public:
    void* scrapHeap;
    void* entries;
    uint32_t capacity;

    BSTAlignedScrapArrayAllocator();

    struct AllocatorFunctor
    {
        virtual bool Reserve(uint32_t capacity, uint32_t elementSize);
        BSTAlignedScrapArrayAllocator* allocator;

        explicit AllocatorFunctor(BSTAlignedScrapArrayAllocator* source) : allocator(source) {}
    };
};

typedef BSTAlignedScrapArrayAllocator<16> AlignedAllocator;

struct ArrayCount
{
    uint32_t size;

    ArrayCount();
};

AlignedAllocator* BSTAlignedScrapArrayAllocatorBase_ctor(AlignedAllocator* allocator);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);
bool BSTArrayBase_InitialReserve(ArrayCount* count, AlignedAllocator::AllocatorFunctor* allocator,
    uint32_t capacity, uint32_t elementSize);

template <int Alignment>
inline BSTAlignedScrapArrayAllocator<Alignment>::BSTAlignedScrapArrayAllocator()
{
    BSTAlignedScrapArrayAllocatorBase_ctor(this);
}

inline ArrayCount::ArrayCount()
{
    BSTArrayBase_ctor(this);
}

struct AlignedScrapArray : AlignedAllocator
{
    ArrayCount count;

    AlignedScrapArray(uint32_t capacity)
    {
        AllocatorFunctor reserve(this);
        BSTArrayBase_InitialReserve(&count, &reserve, capacity, 32);
    }

    AlignedScrapArray* BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_ctor(uint32_t capacity);
};

AlignedScrapArray* AlignedScrapArray::BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_ctor(uint32_t aiReserveSize)
{
    this->AlignedScrapArray::AlignedScrapArray(aiReserveSize);
    return this;
}
}   // namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_ctor

// @f4 0x142498f60  bscore/BSTArray.inl:72
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ctor(Object* object, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialSetup(object, aiReserveSize, aiInitialSize);
    return object;
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ctor

// @f4 0x142498fb0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_uint

// @f4 0x142499020  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_ctor_uint {
void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, void* functor, uint32_t count, uint32_t itemSize);

class BSScrapArrayAllocator;

struct ScrapArray {
    void* field0;
    void* field8;
    uint32_t field10;
    uint32_t reserved;
    BSTArrayBase array;
};

// src: modding community - BSTArray of 0x48-byte records with a BSScrapArrayAllocator,
// initialised with room for `count` elements.
ScrapArray* InitRecordScrapArray(ScrapArray* self, uint32_t aiReserveSize)
{
    self->field0 = nullptr;
    self->field8 = nullptr;
    self->field10 = 0;
    BSTArrayBase_ctor(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    BSTArrayBase_InitialReserve(&self->array, &functor, aiReserveSize, 0x48);
    return self;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_ctor_uint

// @f4 0x142499130  bscore/bstalignedscraparrayallocator.h:123
namespace ns_BSTAlignedScrapArrayAllocator_Allocator_ctor {
void BSTAlignedScrapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedScrapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedScrapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTAlignedScrapArrayAllocator_Allocator_ctor

// @f4 0x142499180  bspathfinding/AngleSinCos.h:71
struct Vector2 {
    Vector2* AngleSinCos_ctor(float angle);

    float x;
    float y;
};

// Sets the vector to the unit vector at the given angle (in radians) and returns it.
Vector2* Vector2::AngleSinCos_ctor(float angle)
{
    x = cosf(angle);
    y = sinf(angle);
    return this;
}

// @f4 0x1424993d0  bspathfinding/BSPathfind.cpp:3022
namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_ctor {
struct PathSmootherRayCastBuildNodesForLargeZDelta;
struct BSPathSmootherRayCastParams;

struct PathSmootherRayCastBuildNodesForLargeZDelta
{
    void* m0; // +0x0
    uint8_t pad8[0x1];
    unsigned char m9; // +0x9
    uint8_t pada[0x6];
    unsigned char m10; // +0x10
    uint8_t pad11[0x4f];
    void* m60; // +0x60
};

struct BSPathSmootherRayCastParams
{
    uint8_t pad0[0x10];
    unsigned char ucTraversalFlags; // +0x10
};

extern unsigned char PathSmootherRayCastBuildNodesForLargeZDelta_vftable[];
void PathSmootherAddNodeForLargeZDeltaFunctor_ctor(void*, void*, void*, void*, void*, float, float, unsigned char);

PathSmootherRayCastBuildNodesForLargeZDelta* PathSmootherRayCastBuildNodesForLargeZDelta_ctor(PathSmootherRayCastBuildNodesForLargeZDelta* apArg1, const BSPathSmootherRayCastParams& arParams, void* arFilter, void* arOutNodes, void* arStartEdge, void* arEndEdge, void* arUnitDelta, float afRadius, float afHeight, bool abCanFloat)
{
    apArg1->m0 = PathSmootherRayCastBuildNodesForLargeZDelta_vftable;
    apArg1->m9 = arParams.ucTraversalFlags;
    PathSmootherAddNodeForLargeZDeltaFunctor_ctor(&apArg1->m10, arOutNodes, arStartEdge, arEndEdge, arUnitDelta, afRadius, afHeight, abCanFloat);
    apArg1->m60 = arFilter;
    return apArg1;
}
}   // namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_ctor

// @f4 0x142499470  bspathfinding/BSPathfind.cpp:391
namespace ns_SortIntersectingEdgesFunctor_ctor {
struct SortIntersectingEdgesFunctor;
struct Object2;
struct Object3;
struct Object4;

struct SortIntersectingEdgesFunctor
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x1f];
    Object4* rOutEdges;
    void* rCenter;
    float fRadiusSqr;
    float fHeightBelow;
    float fHeightAbove;
    SortIntersectingEdgesFunctor* SortIntersectingEdgesFunctor_ctor(void* apArg2, float apArg3, float apArg4, float apArg5, Object3* apArg6);
};

struct Object2
{
    void* __restrict m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned int m10;
    uint8_t pad14[0x4];
    int m18;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char SortIntersectingEdgesFunctor_vftable[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayBase_SetAllocSize(void*, void*, int, int, int);

SortIntersectingEdgesFunctor* SortIntersectingEdgesFunctor::SortIntersectingEdgesFunctor_ctor(void* arCenter, float afRadius, float afHeightBelow, float afHeightAbove, Object3* arOutEdges)
{
    StackObj30 tmp;
    void* allocatorVtable;
    allocatorVtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    auto t1 = (uint8_t*)this;
    Object2* sub = (Object2*)(t1 + 8);
    this->m0 = (SortIntersectingEdgesFunctor_vftable);
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    auto t2 = (uint8_t*)sub;
    BSTArrayBase_ctor(t2 + 0x18);
    tmp.m0 = allocatorVtable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve((uint8_t*)sub + 0x18, &tmp, 0xa, 4);
    this->fRadiusSqr = afRadius * afRadius;
    this->fHeightBelow = afHeightBelow;
    this->fHeightAbove = afHeightAbove;
    this->rOutEdges = (Object4*)arOutEdges;
    this->rCenter = arCenter;
    if (0 != arOutEdges->m8)
    {
        arOutEdges->m18 = 0;
    }
    Object4* edges = this->rOutEdges;
    unsigned int hoist0 = edges->m18;
    unsigned int hoist1 = edges->m10;
    if ((hoist0 + 0xa) > hoist1)
    {
        tmp.m0 = allocatorVtable;
        tmp.m8 = edges;
        BSTArrayBase_SetAllocSize((uint8_t*)edges + 0x18, &tmp, hoist1, hoist0 + 0xa, 0x28);
    }
    return this;
}
}   // namespace ns_SortIntersectingEdgesFunctor_ctor

// @f4 0x142499590
namespace ns_TrianglePathSegment_ctor {
// The shared BSTArray header does not declare this constructor; call it by its
// placeholder as a free function taking the object pointer.
extern "C" void* BSTArrayBase_ctor(void* array);

// Stand-in for the owning object, laid out from the fields this routine touches.
// src: reasoned name from the field layout (two array headers at +0x68 and +0x88)
class TrianglePathSegment {
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t StartLocAndAction_spAction;
    uint64_t unk28, unk30, unk38, unk40;
    uint64_t field48, field50, field58;
    uint32_t Nodes_uiAllocSize;
    uint32_t unk64;
    uint32_t Nodes_iSize;
    uint32_t unk6c;
    uint64_t field70, field78;
    uint32_t Links_uiAllocSize;
    uint32_t unk84;
    uint32_t Links_iSize;
    uint32_t unk8c;

    TrianglePathSegment* TrianglePathSegment_ctor();
};

TrianglePathSegment* TrianglePathSegment::TrianglePathSegment_ctor()
{
    StartLocAndAction_spAction = 0;
    field48 = 0;
    field50 = 0;
    field58 = 0;
    Nodes_uiAllocSize = 0;
    BSTArrayBase_ctor(&Nodes_iSize);
    field70 = 0;
    field78 = 0;
    Links_uiAllocSize = 0;
    BSTArrayBase_ctor(&Links_iSize);
    return this;
}
}   // namespace ns_TrianglePathSegment_ctor

// @f4 0x142499620
namespace ns_BSScrapArray_IPathingNodeGenerator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_IPathingNodeGenerator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_IPathingNodeGenerator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_IPathingNodeGenerator_dtor

// @f4 0x142499650
namespace ns_BSScrapArray_ISmoothingRayValidator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_ISmoothingRayValidator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_ISmoothingRayValidator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_ISmoothingRayValidator_dtor

// @f4 0x142499680
namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSFastNavmeshEdgeLocation_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSFastNavmeshEdgeLocation_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_dtor

// @f4 0x1424996b0
namespace ns_BSScrapArray_CrossedTriangle_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_CrossedTriangle_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_CrossedTriangle_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_CrossedTriangle_dtor

// @f4 0x1424996e0
namespace ns_BSScrapArray_FastNavMeshEdgeLocationProxy_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_FastNavMeshEdgeLocationProxy_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_FastNavMeshEdgeLocationProxy_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_FastNavMeshEdgeLocationProxy_dtor

// @f4 0x142499710
namespace ns_BSScrapArray_TrianglePathSegment_dtor {
extern void TrianglePathSegment_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_TrianglePathSegment_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                TrianglePathSegment_dtor(data);
                data += 0x90;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSScrapArray_TrianglePathSegment_dtor

// @f4 0x142499770  bscore/BSTArray.inl:155
namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_dtor

// @f4 0x1424997a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_dtor

// @f4 0x1424997d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_dtor

// @f4 0x142499800  bscore/BSTArray.inl:155
namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_CrossedTriangle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_CrossedTriangle_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_dtor

// @f4 0x142499830  bscore/BSTArray.inl:155
namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_dtor {
// BSScrapArrayAllocator  // src: PDB 1.10.155
struct ScrapArrayAllocator
{
    void* pScrapHeap;      // +0x00
    void* pBuffer;         // +0x08
    uint32_t uiAllocSize;  // +0x10
};

// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* apAllocator);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct __declspec(align(8)) FastNavMeshEdgeLocationArray
{
    ScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;              // +0x18
};

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::~BSTArray  // src: PDB 1.10.155
void BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_dtor(FastNavMeshEdgeLocationArray* this_)
{
    if (this_->allocator.pBuffer != nullptr)
    {
        BSScrapArrayAllocator_Deallocate(&this_->allocator);
        this_->base.size = 0;
    }
    BSTArrayBase_dtor(&this_->base);
}
}   // namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_dtor

// @f4 0x142499860  bscore/BSTArray.inl:155
namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_dtor {
extern "C" void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTAlignedScrapArrayAllocatorBase_dtor(void* self);

extern "C" void BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint64_t*>(p + 8) != 0) {
        BSTAlignedScrapArrayAllocatorBase_Deallocate(self);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    BSTArrayBase_dtor(p + 0x18);
    BSTAlignedScrapArrayAllocatorBase_dtor(self);
}
}   // namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_dtor

// @f4 0x1424998a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_dtor {
extern "C" void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTAlignedScrapArrayAllocatorBase_dtor(void* self);

extern "C" void BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint64_t*>(p + 8) != 0) {
        BSTAlignedScrapArrayAllocatorBase_Deallocate(self);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    BSTArrayBase_dtor(p + 0x18);
    BSTAlignedScrapArrayAllocatorBase_dtor(self);
}
}   // namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_dtor

// @f4 0x1424998e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_dtor {
struct Entry
{
    char data[0x90];
};

void TrianglePathSegment_dtor(Entry* entry) throw();

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct Owner
{
    void* unknown00;                // 0x00
    Entry* data;          // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_dtor_ base;    // 0x18
};

void BSScrapArrayAllocator_Deallocate(Owner* owner) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

void BSTArray_TrianglePathSegment_BSScrapArrayAllocator_dtor(Owner* owner)
{
    Entry* entry = owner->data;
    if (entry)
    {
        uint32_t count = owner->base.size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                TrianglePathSegment_dtor(entry);
                ++entry;
            } while (--n);
        }
        BSScrapArrayAllocator_Deallocate(owner);
        owner->base.size = 0;
    }
    BSTArrayBase_dtor(&owner->base);
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_dtor

// @f4 0x1424999d0
namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_dtor {
class ScrapHeap;
struct PathSmootherAddNodeForLargeZDeltaFunctor {
    ScrapHeap* Intersections_pScrapHeap;
    void* Intersections_pBuffer;
    uint32_t Intersections_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void PathSmootherAddNodeForLargeZDeltaFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(PathSmootherAddNodeForLargeZDeltaFunctor* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void PathSmootherAddNodeForLargeZDeltaFunctor::PathSmootherAddNodeForLargeZDeltaFunctor_dtor()
{
    if (Intersections_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_dtor

// @f4 0x142499a00  bspathfinding/BSPathfind.cpp:3027
namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_dtor {
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern "C" void BSScrapArrayAllocator_Deallocate(void* allocator) throw();

extern const void* const PathSmootherRayCastBuildNodesForLargeZDelta_vftable[];

struct BSScrapArrayAllocatorData {
    void* allocator;
    void* data;
    uint64_t pad10;
};

struct PathSmootherRayCastBuildNodesForLargeZDeltaData {
    BSScrapArrayAllocatorData allocator;
    BSTArrayBase base;
};

class IPathSmootherRayCast {
public:
    virtual ~IPathSmootherRayCast() throw();
};

namespace {

class PathSmootherRayCastBuildNodesForLargeZDelta : public IPathSmootherRayCast {
public:
    virtual ~PathSmootherRayCastBuildNodesForLargeZDelta() throw();

    uint64_t pad08;
    PathSmootherRayCastBuildNodesForLargeZDeltaData nodes;
};

// src: PC_PDB_2019 0x142499a00
PathSmootherRayCastBuildNodesForLargeZDelta::~PathSmootherRayCastBuildNodesForLargeZDelta() throw()
{
    PathSmootherRayCastBuildNodesForLargeZDeltaData* nodesPtr = &nodes;
    *reinterpret_cast<const void* const**>(this) = PathSmootherRayCastBuildNodesForLargeZDelta_vftable;
    if (nodesPtr->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&nodesPtr->allocator);
        nodesPtr->base.size = 0;
    }
    BSTArrayBase_dtor(&nodesPtr->base);
}

}
}   // namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_dtor

// @f4 0x142499aa0
namespace ns_TrianglePathSegment_dtor {
void BSScrapArrayAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);

struct MovementMessage {
    void** vtbl;
    uint32_t uiRefCount;
};

struct Arr {
    uint64_t header;
    void* data;
    uint64_t capacity;
    uint32_t size;
};

struct TrianglePathSegment {
    uint8_t pad0[0x20];
    MovementMessage* StartLocAndAction_spAction;
    uint8_t pad28[0x20];
    MovementMessage* EndLocAndAction_spAction;
    Arr Nodes;
    Arr Links;
};

static inline void Release(MovementMessage* obj)
{
    if (obj)
    {
        if (_InterlockedDecrement((long*)((uint8_t*)obj + 8)) == 0)
        {
            ((void(*)(MovementMessage*, int))obj->vtbl[0])(obj, 1);
        }
    }
}

static inline void ClearArr(Arr* a)
{
    if (a->data != 0)
    {
        BSScrapArrayAllocator_Deallocate(a);
        a->size = 0;
    }
    BSTArrayBase_dtor(&a->size);
}

void TrianglePathSegment_dtor(TrianglePathSegment* t)
{
    ClearArr(&t->Links);
    ClearArr(&t->Nodes);
    Release(t->EndLocAndAction_spAction);
    Release(t->StartLocAndAction_spAction);
}
}   // namespace ns_TrianglePathSegment_dtor

// @f4 0x142499b30
namespace ns_TrianglePathSplitData_dtor {
// Reference-counted object released here.  src: reasoned name
struct MovementMessage;

struct RefVtbl {
    void (*release)(MovementMessage* self, int mode);    // +0
};

struct MovementMessage {
    RefVtbl* vtable;            // +0
    volatile long refCount;     // +8
};

// Owner of the two references.  src: reasoned name
struct TrianglePathSplitData {
    char pad000[0x20];
    MovementMessage* Start_spAction;          // +0x20
    char pad028[0x20];
    MovementMessage* End_spAction;           // +0x48
};

// Releases both references held by the object.  src: reasoned name
void TrianglePathSplitData_dtor(TrianglePathSplitData* self)
{
    MovementMessage* first = self->End_spAction;
    if (first && _InterlockedDecrement(&first->refCount) == 0)
        first->vtable->release(first, 1);

    MovementMessage* second = self->Start_spAction;
    if (second && _InterlockedDecrement(&second->refCount) == 0)
        second->vtable->release(second, 1);
}
}   // namespace ns_TrianglePathSplitData_dtor

// @f4 0x142499bd0
class SharedResource {
public:
    virtual ~SharedResource();

    volatile long refCount;
};

struct ResourcePointer {
    ResourcePointer& operator=(const ResourcePointer& other) {
        SharedResource* incoming = other.object;
        SharedResource* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    SharedResource* object;
};

struct ShaderBinding {
    ShaderBinding& TrianglePathSplitLocationAndAction_operator_assign(const ShaderBinding& other);

    uint64_t key;
    uint16_t slot;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t unk1c;
    ResourcePointer resource;
};

// Copy-assigns the binding.
ShaderBinding& ShaderBinding::TrianglePathSplitLocationAndAction_operator_assign(const ShaderBinding& other) {
    key = other.key;
    slot = other.slot;
    a = other.a;
    b = other.b;
    c = other.c;
    resource = other.resource;
    return *this;
}

// @f4 0x142499e40  bspathfinding/BSPathfind.cpp:2921
namespace ns_EdgeTraversal3FunctorWrapper_operator_call {
// src: PC_PDB_2019 0x142499e40
// src: PC_PDB_2019 0x142499e40
struct BSFastNavmeshEdgeHandle;
// src: PC_PDB_2019 0x142499e40
enum EDGE_EXTRA_INFO_TYPE : int;

// src: symbol map 0x142557d20
class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    // src: symbol map 0x142557d20
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);
};

struct EdgeFilter;

bool EdgeFilterFunctor_NoLedgesNoWater_operator_call(EdgeFilter*, const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE);

struct CheckLineOfSightFilter {
    virtual void unk00();
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest);
};

struct LineOfSightAdapter {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType) {
        bool bResult = false;
        if (!pCheck || pCheck->CanCrossEdge(arSource, arDest)) {
            bResult = aEdgeType != 1;
        }
        return bResult;
    }

    CheckLineOfSightFilter* pCheck;
};

struct Wrapper {
    EdgeFilter* pFilter;
    PathSmootherAddNodeForLargeZDeltaFunctor* pAddNode;
    LineOfSightAdapter* pLineOfSight;
};

// src: PC_PDB_2019 0x142499e40
bool EdgeTraversal3FunctorWrapper_operator_call(Wrapper* apThis, const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType) {
    if (EdgeFilterFunctor_NoLedgesNoWater_operator_call(apThis->pFilter, arSource, arDest, aEdgeType)
        && (*apThis->pAddNode)(arSource, arDest, aEdgeType)
        && (*apThis->pLineOfSight)(arSource, arDest, aEdgeType)) {
        return true;
    }
    return false;
}
}   // namespace ns_EdgeTraversal3FunctorWrapper_operator_call

// @f4 0x142499ed0  bspathfinding/BSPathfind.cpp:922
namespace ns_CheckLineOfSightFilterAdapter_operator_call {
class CheckLineOfSightFilter {
public:
    virtual void Slot0();
    virtual bool Check();
};

class Holder {
public:
    bool Test(void* a, void* b, int mode);

    CheckLineOfSightFilter* obj;
};

bool Holder::Test(void* arSourceEdge, void* arDestEdge, int aEdgeType)
{
    CheckLineOfSightFilter* o = obj;
    bool result = true;
    if (o) {
        result = o->Check();
    }
    if (result) {
        result = (aEdgeType != EIT_LEDGE_UP);
    }
    return result;
}
}   // namespace ns_CheckLineOfSightFilterAdapter_operator_call

// @f4 0x142499f00  bspathfinding/BSPathfind.cpp:2209
struct Vector16 {
    float x;
    float y;
    float z;
    float w;
};

bool BSNavmesh_GetEdgeVertices_NiPoint3(void* source, uint16_t index, uint32_t flags, Vector16* first, Vector16* second);
bool BSNavmeshMath_DoCircleAndSegmentIntersect(void* shape, float radius, Vector16* first, Vector16* second);

struct ClearanceVisitor {
    uint32_t CheckSphereVisitor_operator_call(void* source, uint16_t index, uint32_t flags);

    uint64_t unk00;
    uint8_t shape[0xc];
    float radius;
    bool blocked;
};

// Records whether the segment is clear of the shape.
uint32_t ClearanceVisitor::CheckSphereVisitor_operator_call(void* source, uint16_t index, uint32_t flags) {
    Vector16 second;
    Vector16 first;
    blocked = BSNavmesh_GetEdgeVertices_NiPoint3(source, index, flags, &first, &second) && !BSNavmeshMath_DoCircleAndSegmentIntersect(shape, radius, &first, &second);
    return blocked != false;
}

// @f4 0x142499f80  bspathfinding/BSPathfind.cpp:2958
namespace ns_EdgeFilterFunctor_NoLedgesNoWater_operator_call {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlag0 : 1;            // 0x14 bit 0
    unsigned char ucFlag1 : 1;            //      bit 1
    unsigned char bLedge : 1;             //      bit 2
    unsigned char ucFlag3 : 1;            //      bit 3
    unsigned char bWater : 1;             //      bit 4
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];                 // 0x00
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    const BSNavmeshTriangle* GetTriangle() const { return pNavmesh ? &pNavmesh->pTriangles[usTriangle] : 0; }

    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                    // 0x18
};

enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1,            // reasoned names
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE_UP = 1
};

namespace {

// Lets a path cross only flat, dry edges.  src: PC_PDB_2019 (name); flag names reasoned
class EdgeFilterFunctor_NoLedgesNoWater {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    unsigned char ucOption0 : 1;          // bit 0
    unsigned char ucOption1 : 1;          // bit 1
    unsigned char ucOption2 : 1;          // bit 2
    unsigned char bAllowWater : 1;        // bit 3
    unsigned char bAvoidFlag0 : 1;        // bit 4
};

// src: PC_PDB_2019 0x142499f80
bool EdgeFilterFunctor_NoLedgesNoWater::operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest,
                                                     EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    const BSNavmeshTriangle* pSourceTri = arSource.GetTriangle();
    const BSNavmeshTriangle* pDestTri = arDest.GetTriangle();
    if (!pSourceTri || !pDestTri)
        return false;

    // Q14: the order of these flag reads is the one that reproduces the game's instruction order
    const bool bSourceLedge = pSourceTri->bLedge;
    const bool bDestFlag0 = pDestTri->ucFlag0;
    const bool bDestLedge = pDestTri->bLedge;
    const bool bIgnoreFlag0 = !bAvoidFlag0;
    const bool bDestWater = pDestTri->bWater;
    const bool bAllowsWater = bAllowWater;

    if (aEdgeType != EDGE_EXTRA_INFO_NONE && aEdgeType != EDGE_EXTRA_INFO_PORTAL)
        return false;
    if (bSourceLedge || bDestLedge)
        return false;
    if (!bIgnoreFlag0 && bDestFlag0)
        return false;
    if (!bAllowsWater && bDestWater)
        return false;
    return true;
}

} // namespace
}   // namespace ns_EdgeFilterFunctor_NoLedgesNoWater_operator_call

// @f4 0x14249a160  bspathfinding/BSNavmeshRaycast.h:225
namespace ns_FindMatchingEdgeFunctorKeepSmartPointers_operator_call {
struct BSTSmartPointerIntrusiveRefCount;

class BSNavmesh;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) throw() : pPtr(rhs.pPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer() throw() { if (pPtr) pPtr->DecRef(); }
    bool operator!=(const BSTSmartPointer& rhs) const throw() { return pPtr != rhs.pPtr; }
    T* get() const throw() { return pPtr; }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual void ScalarDeletingDestructor(unsigned int auiFlags) throw() = 0;
    bool GetMatchingEdge(unsigned short ausTriangle, int aiEdge, BSTSmartPointer<BSNavmesh>& arspMesh, unsigned short& arusTriangle, int& ariEdge) throw();

    void IncRef() throw() { _InterlockedIncrement(&iRefCount); }
    void DecRef() throw() { if (_InterlockedDecrement(&iRefCount) == 0) ScalarDeletingDestructor(1); }

    volatile long iRefCount;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const throw() { return size == 0; }
    T& back() throw() { return static_cast<T*>(data)[size - 1]; }
    unsigned int push_back(const T& item) throw()
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[index]) T(item);
        return index;
    }
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

class FindMatchingEdgeFunctorKeepSmartPointers {
public:
    bool operator()(const BSFastNavmeshEdgeHandle& arSource, BSFastNavmeshEdgeHandle& arDest) throw();

    BSScrapArray<BSTSmartPointer<BSNavmesh> >& rKeepMeshes;
};

// src: PC_PDB_2019 0x14249a160
bool FindMatchingEdgeFunctorKeepSmartPointers::operator()(const BSFastNavmeshEdgeHandle& arSource, BSFastNavmeshEdgeHandle& arDest) throw()
{
    unsigned short ustri = 0xFFFF;
    BSTSmartPointer<BSNavmesh> spmesh;
    int iedge = -1;
    bool bResult = arSource.pNavmesh->GetMatchingEdge(arSource.usTriangle, arSource.iEdgeIndex, spmesh, ustri, iedge);
    if (bResult) {
        if (rKeepMeshes.empty() || rKeepMeshes.back() != spmesh)
            rKeepMeshes.push_back(spmesh);
        arDest.pNavmesh = spmesh.get();
        arDest.usTriangle = ustri;
        arDest.iEdgeIndex = iedge;
    }
    return bResult;
}
}   // namespace ns_FindMatchingEdgeFunctorKeepSmartPointers_operator_call

// @f4 0x14249a4f0
namespace ns_BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor(uint32_t flags)
{
    vftable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor

// @f4 0x14249a540
namespace ns_BSPathing_scalar_deleting_dtor {
struct BSPathing;

struct BSPathing
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char FindTriangleForLocationFilter_vftable[];
extern unsigned char BSPathing_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void* BSTArray_dtor_BSTSmartPointer_BSNavmesh(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSPathing_scalar_deleting_dtor(BSPathing* apArg1, int apArg2)
{
    apArg1->m0 = BSPathing_vftable;
    BSTArray_dtor_BSTSmartPointer_BSNavmesh(&apArg1->m18, apArg2);
    apArg1->m8 = FindTriangleForLocationFilter_vftable;
    BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS = 0;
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
}   // namespace ns_BSPathing_scalar_deleting_dtor

// @f4 0x14249a5c0
namespace ns_CheckSphereVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUEdgeFoundVisitor@BSPathing@@)
class BSPathing {
public:
    struct EdgeFoundVisitor {
    public:
        virtual ~EdgeFoundVisitor() {}
    };
};

// src: RTTI (.?AUCheckSphereVisitor@?A0xd30d6719@@; in an anonymous namespace in the original)
struct CheckSphereVisitor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~CheckSphereVisitor() {}
};

// src: RTTI (slot 0 of CheckSphereVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CheckSphereVisitor* object, unsigned int flags)
{
    object->CheckSphereVisitor::~CheckSphereVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CheckSphereVisitor_scalar_deleting_dtor

// @f4 0x14249a610
namespace ns_BSPathing_EdgeFoundVisitor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSPathing_EdgeFoundVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSPathing_EdgeFoundVisitor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSPathing_EdgeFoundVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSPathing_EdgeFoundVisitor_scalar_deleting_dtor

// @f4 0x14249a660
namespace ns_FindClosestOpenEdgeFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSPathing_EdgeFoundVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* FindClosestOpenEdgeFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSPathing_EdgeFoundVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_FindClosestOpenEdgeFunctor_scalar_deleting_dtor

// @f4 0x14249a6b0
namespace ns_FindTriangleForLocationTraversableFilter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (FindTriangleForLocationFilter, vtable slot 0 is its scalar deleting destructor)
class FindTriangleForLocationFilter
{
public:
	virtual ~FindTriangleForLocationFilter() {}

	void* FindTriangleForLocationTraversableFilter_scalar_deleting_dtor(unsigned int flags);
};

void* FindTriangleForLocationFilter::FindTriangleForLocationTraversableFilter_scalar_deleting_dtor(unsigned int flags)
{
	this->FindTriangleForLocationFilter::~FindTriangleForLocationFilter();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_FindTriangleForLocationTraversableFilter_scalar_deleting_dtor

// @f4 0x14249a700
namespace ns_FindTriangleForLocationWaterFilter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (FindTriangleForLocationFilter, vtable slot 0 is its scalar deleting destructor)
class FindTriangleForLocationFilter
{
public:
	virtual ~FindTriangleForLocationFilter() {}

	void* FindTriangleForLocationWaterFilter_scalar_deleting_dtor(unsigned int flags);
};

void* FindTriangleForLocationFilter::FindTriangleForLocationWaterFilter_scalar_deleting_dtor(unsigned int flags)
{
	this->FindTriangleForLocationFilter::~FindTriangleForLocationFilter();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_FindTriangleForLocationWaterFilter_scalar_deleting_dtor

// @f4 0x14249a750
namespace ns_IPathSmootherRayCast_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPathSmootherRayCast_dtor(void*, int);

void* IPathSmootherRayCast_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IPathSmootherRayCast_dtor(apArg1, apArg2);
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
}   // namespace ns_IPathSmootherRayCast_scalar_deleting_dtor

// @f4 0x14249a7b0
namespace ns_ITrianglePathSplitter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITrianglePathSplitter, vtable slot 0 is its scalar deleting destructor)
class ITrianglePathSplitter
{
public:
	virtual ~ITrianglePathSplitter() {}

	void* ITrianglePathSplitter_scalar_deleting_dtor(unsigned int flags);
};

void* ITrianglePathSplitter::ITrianglePathSplitter_scalar_deleting_dtor(unsigned int flags)
{
	this->ITrianglePathSplitter::~ITrianglePathSplitter();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ITrianglePathSplitter_scalar_deleting_dtor

// @f4 0x14249a800
namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14249a800
// `anonymous namespace'::PathSmootherRayCastBuildNodesForLargeZDelta::`scalar deleting destructor'
// Virtual function slot 0, 141 bytes, BSPathfinding/BSPathfind.cpp.
//
// A compiler-generated scalar deleting destructor: reset the vptr to this
// class's vftable, release the BSScrapArray's heap block when it is non-empty,
// chain through the BSTArrayBase and IPathSmootherRayCast destructors, then —
// when the low flag bit is set — hand the object back to MemoryManager's
// Deallocate (reinitialising the allocation fence first if needed).

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];        // cbuffer
    extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(char*, void*, bool);     // MemoryManager::Deallocate
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
    void BSScrapArrayAllocator_Deallocate(void*);                  // BSScrapArrayAllocator::Deallocate
    void IPathSmootherRayCast_dtor(void*);                  // IPathSmootherRayCast::~IPathSmootherRayCast
    extern char PathSmootherRayCastBuildNodesForLargeZDelta_vftable[];                // ??_7PathSmootherRayCastBuildNodesForLargeZDelta@?A0xd30d6719@@6B@
}

// BSScrapArrayAllocator: heap at +0, data at +8, capacity at +0x10 (+4 pad).
typedef struct {
    void* scrapHeap;       // +0x00
    void* data;            // +0x08
    unsigned int capacity; // +0x10
    char pad[4];           // +0x14
} Alloc;

// Target object: vptr at +0, an 8-byte field at +8,
// BSScrapArray allocator at +0x10, BSTArrayBase size at +0x28.
typedef struct {
    void* vptr;            // +0x00
    void* field8;          // +0x08
    Alloc alloc;           // +0x10 .. +0x28
    unsigned int size;     // +0x28
} Obj;

// src: PC_PDB_2019 0x14249a800
void* PathSmootherRayCastBuildNodesForLargeZDelta_scalar_deleting_destructor(Obj* obj, unsigned int flags)
{
    // Taking the address of the vptr slot (rather than assigning the member
    // directly) keeps the vftable LEA ahead of the allocator null test, as in
    // the original compiler-generated scalar deleting destructor.
    void** pv = &obj->vptr;
    unsigned int* pSize = &obj->size;
    *pv = PathSmootherRayCastBuildNodesForLargeZDelta_vftable;
    if (obj->alloc.data != 0) {
        BSScrapArrayAllocator_Deallocate(&obj->alloc);
        *pSize = 0;
    }
    BSTArrayBase_dtor(pSize);
    IPathSmootherRayCast_dtor(obj);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}
}   // namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_scalar_deleting_dtor

// @f4 0x14249a920
namespace ns_TrianglePathSegment_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TrianglePathSegment_dtor(void*, int);

void* TrianglePathSegment_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TrianglePathSegment_dtor(apArg1, apArg2);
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
}   // namespace ns_TrianglePathSegment_scalar_deleting_dtor

// @f4 0x14249a980
namespace ns_TrianglePathWaterAndLedgeSplitter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TrianglePathWaterAndLedgeSplitter_dtor(void*, int);

void* TrianglePathWaterAndLedgeSplitter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TrianglePathWaterAndLedgeSplitter_dtor(apArg1, apArg2);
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
}   // namespace ns_TrianglePathWaterAndLedgeSplitter_scalar_deleting_dtor

// @f4 0x14249a9e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_Add

// @f4 0x14249aa40  bscore/BSTArray.inl:584
namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_Add

// @f4 0x14249aaa0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSNavmeshEdgeLocation_BSScrapArrayAllocator_Add {
struct BSNavmeshEdgeHandle
{
    BSNavmeshEdgeHandle(BSNavmeshEdgeHandle&& other) : first(other.first), second(other.second), third(other.third) {}

    uint64_t first;             // 0x00
    uint16_t second;            // 0x08
    char pad0a[6];
    uint32_t third;             // 0x10
    char pad14[4];
};


struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle
{
    BSNavmeshEdgeLocation(BSNavmeshEdgeLocation&& other) : BSNavmeshEdgeHandle((BSNavmeshEdgeHandle&&)other), Location(other.Location) {}

    NiPoint3 Location;          // 0x18
};

// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    BSNavmeshEdgeLocation* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_BSNavmeshEdgeLocation_BSScrapArrayAllocator_Add(BSNavmeshEdgeLocation&& amValue);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray::BSTArray_BSNavmeshEdgeLocation_BSScrapArrayAllocator_Add(BSNavmeshEdgeLocation&& amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(BSNavmeshEdgeLocation));
    new (data + index) BSNavmeshEdgeLocation((BSNavmeshEdgeLocation&&)amValue);
    return index;
}
}   // namespace ns_BSTArray_BSNavmeshEdgeLocation_BSScrapArrayAllocator_Add

// @f4 0x14249ab30  bscore/BSTArray.inl:602
namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_CrossedTriangle_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + index) void*(amValue);
    return index;
}
}   // namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_Add

// @f4 0x14249ab90  bscore/BSTArray.inl:584
namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_Add {
extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

inline uint32_t acc_0x10_0(uint8_t *r) { return *(uint32_t *)(r + 0x10); }

uint32_t BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_Add(uint8_t *self, uint8_t *aValue)
{
    uint32_t addUninitialized;
    uint64_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    m_s18.f1 = self;
    addUninitialized = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x18),(uint8_t *)&m_s18.f0, acc_0x10_0((uint8_t *)(self)),0x30);
    if ((addUninitialized != 0xffffffff) && (v2 = (uint64_t *)((uint64_t)addUninitialized * 0x30 + *(int64_t *)(self + 8)), v2 != (uint64_t *)0x0)) {
        *v2 = *(uint64_t *)aValue;
        *(uint16_t *)(v2 + 1) = *(uint16_t *)(aValue + 8);
        *(uint32_t *)(v2 + 2) = *(uint32_t *)(aValue + 0x10);
        *(uint32_t *)(v2 + 3) = *(uint32_t *)(aValue + 0x18);
        *(uint32_t *)((int64_t)v2 + 0x1c) = *(uint32_t *)(aValue + 0x1c);
        *(uint32_t *)(v2 + 4) = *(uint32_t *)(aValue + 0x20);
        *(uint32_t *)(v2 + 5) = *(uint32_t *)(aValue + 0x28);
        *(uint32_t *)((int64_t)v2 + 0x2c) = *(uint32_t *)(aValue + 0x2c);
    }
    return addUninitialized;
}
}   // namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_Add

// @f4 0x14249ac20  bscore/BSTArray.inl:616
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
void BSTArrayBase_ctor(void* a1);

struct S_Elem {
    char m_o0[0x20];
    uint64_t m_o20;
    char m_o28[0x20];
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint32_t m_o60;
    char m_o64[0x4];
    char m_o68[0x8];
    uint64_t m_o70;
    uint64_t m_o78;
    uint32_t m_o80;
    char m_o84[0x4];
    char m_o88[0x8];
};

struct S_Arr {
    char m_o0[0x8];
    S_Elem* m_o8;
    uint32_t m_o10;
    char m_o14[0x4];
    char m_o18[0x1];
};

struct S_Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_TrianglePathSegment_BSScrapArrayAllocator_Add(S_Arr* self) {
    S_Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_o8 = self;

    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o18, &functor, self->m_o10, 0x90);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xffffffff) {
        S_Elem* elem = self->m_o8 + idx;
        if (elem) {
            elem->m_o20 = 0;
            elem->m_o48 = 0;
            elem->m_o50 = 0;
            elem->m_o58 = 0;
            elem->m_o60 = 0;
            BSTArrayBase_ctor(elem->m_o68);
            elem->m_o70 = 0;
            elem->m_o78 = 0;
            elem->m_o80 = 0;
            BSTArrayBase_ctor(elem->m_o88);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_Add

// @f4 0x14249ace0  bscore/BSTArray.inl:731
namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_AddUninitialized {
struct IPathingNodeGenerator;  // IPathingNodeGenerator
class ScrapHeap;

// BSTArray<IPathingNodeGenerator*, BSScrapArrayAllocator>
struct IPathingNodeGeneratorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IPathingNodeGeneratorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IPathingNodeGenerator*));
}
}   // namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14249ad20  bscore/BSTArray.inl:731
namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_AddUninitialized {
struct ISmoothingRayValidator;  // ISmoothingRayValidator
class ScrapHeap;

// BSTArray<ISmoothingRayValidator*, BSScrapArrayAllocator>
struct ISmoothingRayValidatorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ISmoothingRayValidatorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ISmoothingRayValidator*));
}
}   // namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14249ad60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSFastNavmeshEdgeLocation {
struct BSFastNavmeshEdgeLocation;  // BSFastNavmeshEdgeLocation
class ScrapHeap;

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshEdgeLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSFastNavmeshEdgeLocation

// @f4 0x14249ada0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshEdgeLocation_BSScrapArrayAllocator_AddUninitialized {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
class ScrapHeap;

// BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace ns_BSTArray_BSNavmeshEdgeLocation_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14249ade0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_AddUninitialized {
struct CrossedTriangle;  // CrossedTriangle
class ScrapHeap;

// BSTArray<CrossedTriangle, BSScrapArrayAllocator>
struct CrossedTriangleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CrossedTriangleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(CrossedTriangle) */);
}
}   // namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14249ae20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FastNavMeshEdgeLocationProxy {
struct FastNavMeshEdgeLocationProxy;  // FastNavMeshEdgeLocationProxy
class ScrapHeap;

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>
struct FastNavMeshEdgeLocationProxyArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FastNavMeshEdgeLocationProxyArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(FastNavMeshEdgeLocationProxy) */);
}
}   // namespace ns_BSTArray_AddUninitialized_FastNavMeshEdgeLocationProxy

// @f4 0x14249ae60  bscore/BSTArray.inl:731
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_AddUninitialized {
struct TrianglePathSegment;  // TrianglePathSegment
class ScrapHeap;

// BSTArray<TrianglePathSegment, BSScrapArrayAllocator>
struct TrianglePathSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TrianglePathSegmentArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 144  /* sizeof(TrianglePathSegment) */);
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14249aeb0  bscore/bstalignedscraparrayallocator.h:91
void BSTAlignedScrapArrayAllocatorBase_Allocate(void* target, uint8_t type, uint32_t a, uint32_t b);

// Reasoned: forwards to the target at 0x08 as type 16.
struct BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate_Owner
{
    void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate(uint32_t a, uint32_t b);

    uint64_t unk00;
    void*    target; // 0x08
};

void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate_Owner::BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate(uint32_t a, uint32_t b)
{
    BSTAlignedScrapArrayAllocatorBase_Allocate(target, 0x10, a, b);
}

// @f4 0x14249aed0  bspathfinding/BSPathfind.cpp:3041
namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_CheckSegmentAgainstNavMesh {
struct Pair2 {
    void* a;
    void* b;
};

struct Triple {
    uint8_t* a;
    uint8_t* b;
    uint8_t* c;
};

struct PathSmootherRayCastBuildNodesForLargeZDelta {
    uint8_t unk00[0x08];
    uint8_t FindMatchingEdgeFunctor;
    uint8_t EdgeFunctor;
    uint8_t unk0A[0x06];
    uint8_t b10;
    uint8_t unk11[0x4F];
    uint8_t b60;
    bool CheckSegmentAgainstNavMesh(void* arStartLocation, void* arEndLocation, void* arReturnLocation, uint32_t* arfRetCost);
};

extern bool BSNavmeshRaycast_Cast_EdgeTraversal3FunctorWrapper(Pair2* p, uint8_t* b08, Triple* t);
extern void PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents(uint8_t* b10);

// src: reasoned from disassembly
bool PathSmootherRayCastBuildNodesForLargeZDelta::CheckSegmentAgainstNavMesh(void* arStartLocation, void* arEndLocation, void* arReturnLocation, uint32_t* arfRetCost) {
    *arfRetCost = 0;
    Pair2 rayCast;
    rayCast.a = arStartLocation;
    rayCast.b = arEndLocation;
    Triple LedgesAndLargeZDeltaFunctor;
    LedgesAndLargeZDeltaFunctor.a = &EdgeFunctor;
    LedgesAndLargeZDeltaFunctor.b = &b10;
    LedgesAndLargeZDeltaFunctor.c = &b60;
    bool ok = BSNavmeshRaycast_Cast_EdgeTraversal3FunctorWrapper(&rayCast, &FindMatchingEdgeFunctor, &LedgesAndLargeZDeltaFunctor);
    if (ok) {
        PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents(&b10);
    }
    return ok;
}
}   // namespace ns_PathSmootherRayCastBuildNodesForLargeZDelta_CheckSegmentAgainstNavMesh

// @f4 0x14249af40  bspathfinding/bsnavmeshinfopath.h:65
namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_Clear {

struct BSPathingDoor {
    virtual void* Delete(uint32_t flags);
    volatile long refCount;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();

struct PtrArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct Holder {
    BSScrapArrayAllocator first;    // 0x00
    uint32_t firstSize;             // 0x18
    PtrArray second;                // 0x20
    void Clear(bool freeMemory);
};

void BSNavmeshInfoPathBase_BSScrapArrayAllocator_Clear(Holder* self, bool abFreeMemory)
{
    if (self->first.data) {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(&self->first);
        self->firstSize = 0;
    }
    PtrArray* arr = &self->second;
    BSPathingDoor** e = (BSPathingDoor**)arr->data;
    if (e) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t i = n;
            do {
                BSPathingDoor* p = *e;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                    p->Delete(1);
                ++e;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(arr);
        arr->size = 0;
    }
}
}   // namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_Clear

// @f4 0x14249afe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_Clear

// @f4 0x14249b010  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_Clear

// @f4 0x14249b040  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Clear

// @f4 0x14249b070  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_CrossedTriangle_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_CrossedTriangle_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_Clear

// @f4 0x14249b0a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_FastNavMeshEdgeLocationProxy_BSScrapArrayAllocator_Clear

// @f4 0x14249b0d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSTAlignedScrapArrayAllocatorBase_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear(bool enable);
};

void NiCamera::BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear

// @f4 0x14249b100  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSTAlignedScrapArrayAllocatorBase_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear(bool enable);
};

void NiCamera::BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_Clear

// @f4 0x14249b130  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_Clear {
// One 0x90-byte element of the array.  src: reasoned name
struct Element {
    char bytes[0x90];
};

// The array whose elements are destroyed here.  src: reasoned name
struct ElementArray {
    void* allocator;     // +0x00
    Element* base;       // +0x08
    uint32_t capacity;   // +0x10
    char pad14[0x04];
    uint32_t count;      // +0x18
};

void TrianglePathSegment_dtor(Element* element);
void BSScrapArrayAllocator_Deallocate(ElementArray* array);

// Destroys every element and optionally releases the storage.  src: reasoned name
void BSTArray_TrianglePathSegment_BSScrapArrayAllocator_Clear(ElementArray* self, bool abFreeMemory)
{
    Element* element = self->base;
    if (element != NULL) {
        uint32_t count = self->count;
        for (uint32_t i = 0; i < count; ++i) {
            TrianglePathSegment_dtor(element);
            ++element;
        }

        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(self);

        self->count = 0;
    }
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_Clear

// @f4 0x14249b2d0  bscore/bstalignedscraparrayallocator.h:100
namespace ns_BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate {
class PinnedArrayAllocator;
void BSTAlignedScrapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedScrapArrayAllocatorBase_Deallocate(allocator);
}
}   // namespace ns_BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate

// @f4 0x14249b2e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_IPathingNodeGenerator_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14249b2f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_ISmoothingRayValidator_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14249b300  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14249b310  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CrossedTriangle_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14249b320  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_FastNavMeshEdgeLocationProxy()
{
}

// @f4 0x14249b330  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_SegmentData()
{
}

// @f4 0x14249b340  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TangentData()
{
}

// @f4 0x14249b350  bscore/BSTArray.inl:1452
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_DestructItems {
void TrianglePathSegment_dtor(void* element);

struct Element144
{
    uint8_t unk00[0x90];
};

struct ElementOwner
{
    void* unk00;
    Element144* elements;
};

void BSTArray_TrianglePathSegment_BSScrapArrayAllocator_DestructItems(ElementOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element144* element = &owner->elements[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        TrianglePathSegment_dtor(element);
        ++element;
    }
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_DestructItems

// @f4 0x14249b390  bspathfinding/BSNavmeshMath.h:351
// A 2D point of floats.
struct Point2 {
    Point2(const Point2& other) : x(other.x), y(other.y) {}
    float x;
    float y;
};

void BSNavmeshMath_Find2DIntersection_NiPoint2_2(Point2 a, Point2 b, Point2 c, Point2 d);

// Forwards four points to BSNavmeshMath_Find2DIntersection_NiPoint2_2 by value.
void BSNavmeshMath_Find2DIntersection_BSPathfind(const Point2& a, const Point2& b, const Point2& c, const Point2& d) {
    BSNavmeshMath_Find2DIntersection_NiPoint2_2(a, b, c, d);
}

// @f4 0x14249b4c0  bspathfinding/BSPathfind.cpp:2067
namespace ns_GatherOpenOrWaterEdges {
// src: PC_PDB_2019 0x14249b4c0


class BSIntrusiveRefCounted
{
public:
    volatile long RefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class P>
class BSTSmartPointer
{
public:
    T* ptr;

    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->RefCount) == 0)
        {
            delete p;
        }
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return ((T*)data)[i]; }
    const T& operator[](unsigned int i) const { return ((const T*)data)[i]; }
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    bool GetMatchingTri(
        unsigned short ausTri,
        int aiEdge,
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspOtherMesh,
        unsigned short& ausOtherTri) throw();

    BSTArray<unsigned char, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

__declspec(noalias) bool TraversalFlagsAreCompatible(unsigned char aucFlags1, unsigned char aucFlags2) throw();

namespace
{
    bool GatherOpenOrWaterEdges(
        BSNavmesh* apNavmesh,
        unsigned short ausTri,
        int aiEdge,
        BSNavmeshTriangle const& arTriangle,
        unsigned char aucActorTraversalFlags)
    {
        bool bResult = (arTriangle.Triangles[aiEdge] == 0xffff);
        if (!bResult)
        {
            bResult = true;
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
            unsigned short usotherTri;
            if (apNavmesh->GetMatchingTri(ausTri, aiEdge, spotherMesh, usotherTri))
            {
                const BSNavmeshTriangle* pOtherTri = &spotherMesh.ptr->Triangles[usotherTri];
                if (pOtherTri)
                {
                    unsigned char ucOtherFlags = pOtherTri->ucTraversalFlags;
                    if (TraversalFlagsAreCompatible(aucActorTraversalFlags, ucOtherFlags) &&
                        ((arTriangle.ucTraversalFlags ^ ucOtherFlags) & 4) == 0)
                    {
                        bResult = false;
                    }
                    else
                    {
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }
}
}   // namespace ns_GatherOpenOrWaterEdges

// @f4 0x14249b5c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPathfind_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSPathfind_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSPathfind_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathfind_2

// @f4 0x14249b630  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IPathBuilderFactoryBase {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_IPathBuilderFactoryBase(const void* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IPathBuilderFactoryBase

// @f4 0x14249b720  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IPathBuilderFactoryBase {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_IPathBuilderFactoryBase

// @f4 0x14249b8e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 40);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_InitialReserve

// @f4 0x14249b920  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_CrossedTriangle_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_CrossedTriangle_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_InitialReserve

// @f4 0x14249b960  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_SegmentData {
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor40ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, aiReserveSize, 0x40);
}
}   // namespace ns_BSTArray_InitialReserve_SegmentData

// @f4 0x14249b9a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_TangentData {
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor20ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, aiReserveSize, 0x20);
}
}   // namespace ns_BSTArray_InitialReserve_TangentData

// @f4 0x14249b9e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 144);
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialReserve

// @f4 0x14249ba20  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSNavmesh {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSNavmesh(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSNavmesh(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSNavmesh

// @f4 0x14249ba60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSPathingNode_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSPathingNode_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 72);
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_InitialReserve

// @f4 0x14249baa0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_CrossedTriangle_BSScrapArrayAllocator_InitialSetup

// @f4 0x14249bb00  bscore/BSTArray.inl:1495
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialSetup {
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ConstructDefaultItems(void* self, uint32_t index, uint32_t count);

struct LocalBSTArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    void* allocator;
};

extern "C" bool BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialSetup(LocalBSTArray* self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    uint32_t cap = (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize;
    self->pad18 = 0;
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    bool ok = reinterpret_cast<bool(*)(void*, void*, uint32_t, uint32_t)>(BSTArrayBase_InitialReserve)(&self->pad18, &functor, cap, 0x90);
    if (ok && aiInitialSize != 0) {
        BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ConstructDefaultItems(self, 0, aiInitialSize);
        self->pad18 = aiInitialSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_InitialSetup

// @f4 0x14249bb90  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BSFastNavmeshEdgeLocation {
class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Makes room for one 0x28-byte element at the index without constructing it.
bool BSTArray_InsertUninitialized_BSFastNavmeshEdgeLocation(ScrapArray* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, aiIndex, 0x28);
}
}   // namespace ns_BSTArray_InsertUninitialized_BSFastNavmeshEdgeLocation

// @f4 0x14249bbf0  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize18(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x18);
}

// @f4 0x14249bc20  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rdx_dest = *(void**)((uint8_t*)self + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)self + 0x18);

    BSTArrayBase_MoveItems(param_rcx_adj, param_rdx_dest, aiDestIndex, aiSrcIndex, aiCount, 0x20);
}

// @f4 0x14249bd10  bscore/bstalignedscraparrayallocator.h:134
namespace ns_BSTAlignedScrapArrayAllocator_Allocator_Reallocate {
bool BSTAlignedScrapArrayAllocatorBase_Reallocate(void* a1, unsigned char a2, uint32_t a3, uint32_t a4,
                   uint32_t a5, uint32_t a6, uint32_t a7);

bool BSTAlignedScrapArrayAllocator_Allocator_Reallocate(void* self, uint32_t aiMinNewSizeInItems, uint32_t aiFrontCopyCount, uint32_t aiShiftCount,
                   uint32_t aiBackCopyCount, uint32_t auiElemSize)
{
    return BSTAlignedScrapArrayAllocatorBase_Reallocate(self, 0x10, aiMinNewSizeInItems, aiFrontCopyCount, aiShiftCount, aiBackCopyCount, auiElemSize);
}
}   // namespace ns_BSTAlignedScrapArrayAllocator_Allocator_Reallocate

// @f4 0x14249bd40  bscore/bstalignedscraparrayallocator.h:97
namespace ns_BSTAlignedScrapArrayAllocator_AllocatorFunctor_Reallocate {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void BSTAlignedScrapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Reallocate(Object* object, uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTAlignedScrapArrayAllocatorBase_Reallocate(object->target, 0x10, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize);
}
}   // namespace ns_BSTAlignedScrapArrayAllocator_AllocatorFunctor_Reallocate

// @f4 0x14249bd70  bscore/BSTArray.inl:1040
void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x18);
        base->size -= count;
    }
}

// @f4 0x14249bde0  bscore/BSTArray.inl:1040
void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x20);
        base->size -= count;
    }
}

// @f4 0x14249be50  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 40);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_SetAllocSize

// @f4 0x14249be90  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSPathingDoor {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSPathingDoor(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSPathingDoor(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSPathingDoor

// @f4 0x14249bf10  bscore/BSTArray.inl:380
namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize {
class BSTAlignedScrapArrayAllocatorBase {
public:
    bool Allocate(uint8_t alignment, uint32_t count, uint32_t itemSize);
    bool Reallocate(uint8_t alignment, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

struct AlignedScrapArray16 : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase {
    void Clear() {
        if (this->data != 0) {
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 0x14249bf10
extern "C" bool BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize(AlignedScrapArray16* self, unsigned int aiNewSize) {
    bool result = true;
    if (aiNewSize == 0) {
        self->Clear();
    } else if (aiNewSize == self->size) {
        result = true;
    } else {
        if (aiNewSize > self->capacity) {
            if (self->capacity == 0) {
                result = self->Allocate(16, aiNewSize, 0x40);
            } else {
                result = self->Reallocate(16, aiNewSize, self->size, 0, 0, 0x40);
            }
        }
    }
    if (result) {
        self->size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SegmentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize

// @f4 0x14249bfb0  bscore/BSTArray.inl:380
namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize {

class BSTAlignedScrapArrayAllocatorBase
{
public:
    bool Allocate(unsigned char alignment, unsigned int count, unsigned int elementSize);
    bool Reallocate(unsigned char alignment, unsigned int count, unsigned int frontCount,
                    unsigned int shiftCount, unsigned int backCount, unsigned int elementSize);

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

class TangentDataArray : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase
{
public:
    bool BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize(unsigned int aiNewSize);

private:
    void Clear()
    {
        size = 0;
    }
};

// src: PC_PDB_2019 0x14249bfb0
bool TangentDataArray::BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize(unsigned int aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            Clear();
    }
    else
    {
        const unsigned int oldSize = size;
        if (aiNewSize == oldSize)
        {
            success = true;
            goto commitSize;
        }

        const unsigned int oldCapacity = capacity;
        if (aiNewSize > oldCapacity)
        {
            if (oldCapacity == 0)
                success = Allocate(16, aiNewSize, oldCapacity + 32);
            else
                success = Reallocate(16, aiNewSize, oldSize, 0, 0, 32);
        }
    }
    if (success)
    {
    commitSize:
        size = aiNewSize;
    }
    return success;
}
}   // namespace ns_BSTArray_TangentData_BSTAlignedScrapArrayAllocator_16_Allocator_SetSize

// @f4 0x14249c050  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSPathingDoor {
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_BSPathingDoor(void*, uint32_t, uint32_t);
}


struct SmartPtrScrapAlloc {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrScrapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x14249c050
    bool BSTArray_SetSize_BSPathingDoor(uint32_t newSize);
};

bool SmartPtrArray::BSTArray_SetSize_BSPathingDoor(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        Clear();
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(SmartPtr));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_BSPathingDoor(this, aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSPathingDoor

// @f4 0x142b388b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPathfind {
extern float DEG_1_BSPathfind;
extern float real_41700000;
extern float DEG_15_BSPathfind;

void init_DEG_15_BSPathfind()
{
	DEG_15_BSPathfind = real_41700000 * DEG_1_BSPathfind;
}
}   // namespace ns_init_DEG_15_BSPathfind

// @f4 0x142b388d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSPathfind {
extern float DEG_TO_RAD_BSPathfind;
extern float DEG_1_BSPathfind;

void init_DEG_1_BSPathfind()
{
    DEG_1_BSPathfind = DEG_TO_RAD_BSPathfind;
}
}   // namespace ns_init_DEG_1_BSPathfind

// @f4 0x142b389d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathfind {
extern float DEG_15_BSPathfind;
extern float fMaxAngleToConsiderForwardC_BSPathfind;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathfind()
{
    fMaxAngleToConsiderForwardC_BSPathfind = DEG_15_BSPathfind;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathfind

// @f4 0x142b38a60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathfind {
extern float DEG_1_BSPathfind;
extern float fSmallAngleS_BSPathfind;

void init_Movement_Constants_fSmallAngleS_BSPathfind()
{
    fSmallAngleS_BSPathfind = DEG_1_BSPathfind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathfind

// @f4 0x142b38a80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathfind {
extern float DEG_1_BSPathfind;
extern float fSmallAngleSpeedS_BSPathfind;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathfind()
{
    fSmallAngleSpeedS_BSPathfind = DEG_1_BSPathfind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathfind

// @f4 0x142c01ed0
namespace ns_atexit_fFindClosestEdgesRadius {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fFindClosestEdgesRadius;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fFindClosestEdgesRadius:BSPathing" (the key of the setting at fFindClosestEdgesRadius)
void DestroyINISetting_fFindClosestEdgesRadius_BSPathing()
{
	fFindClosestEdgesRadius = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fFindClosestEdgesRadius));
	Setting_dtor(&fFindClosestEdgesRadius);
}
}   // namespace ns_atexit_fFindClosestEdgesRadius

// @f4 0x142c01f10
namespace ns_atexit_fLedgeJumpHeightBufferSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fLedgeJumpHeightBufferSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLedgeJumpHeightBuffer:Pathfinding" (the key of the setting at fLedgeJumpHeightBufferSC)
void DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding()
{
	fLedgeJumpHeightBufferSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fLedgeJumpHeightBufferSC));
	Setting_dtor(&fLedgeJumpHeightBufferSC);
}
}   // namespace ns_atexit_fLedgeJumpHeightBufferSC

// @f4 0x142c01f50
namespace ns_atexit_fPseudoSweptSegmentMinObstacleWidth {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPseudoSweptSegmentMinObstacleWidth;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPseudoSweptSegmentMinObstacleWidth:BSPathing" (the key of the setting at fPseudoSweptSegmentMinObstacleWidth)
void DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing()
{
	fPseudoSweptSegmentMinObstacleWidth = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPseudoSweptSegmentMinObstacleWidth));
	Setting_dtor(&fPseudoSweptSegmentMinObstacleWidth);
}
}   // namespace ns_atexit_fPseudoSweptSegmentMinObstacleWidth

// @f4 0x142c01f90
namespace ns_atexit_fStaticPathTangentSmoothingFactorC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fStaticPathTangentSmoothingFactorC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fStaticPathTangentSmoothingFactor:Pathfinding" (the key of the setting at fStaticPathTangentSmoothingFactorC)
void DestroyINISetting_fStaticPathTangentSmoothingFactor_Pathfinding()
{
	fStaticPathTangentSmoothingFactorC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fStaticPathTangentSmoothingFactorC));
	Setting_dtor(&fStaticPathTangentSmoothingFactorC);
}
}   // namespace ns_atexit_fStaticPathTangentSmoothingFactorC
