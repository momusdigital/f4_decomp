// Functions of shared/pathfinding/searches/NavMeshSearchSLPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "shared/BSPathingRequest.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x14078d3c0  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:36
namespace ns_NavMeshSearchSLPoint_ctor {
uint64_t BSNavmeshSearch_ctor();

extern unsigned char NavMeshSearchSLPoint_vftable[];

uint64_t NavMeshSearchSLPoint_ctor(uint64_t self, uint64_t arRequest, uint64_t arHighLevelSolution, uint64_t arBadNodeArray)
{
    BSNavmeshSearch_ctor();
    *reinterpret_cast<uint64_t*>(self + 0x1e0) = arRequest;
    *reinterpret_cast<uint64_t*>(self + 0x1e8) = arBadNodeArray;
    *reinterpret_cast<uint64_t*>(self + 0x1f0) = arHighLevelSolution;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NavMeshSearchSLPoint_vftable);
    const float value6 = *reinterpret_cast<const float*>(arRequest + 0x178);
    const float value7 = *reinterpret_cast<const float*>(arRequest + 0x8c);
    *reinterpret_cast<float*>(self + 0x1f8) = (value6 + value7);
    const float value9 = *reinterpret_cast<const float*>(arRequest + 0x17c);
    const float value10 = *reinterpret_cast<const float*>(arRequest + 0x8c);
    *reinterpret_cast<float*>(self + 0x1fc) = (value9 + value10);
    return self;
}
}   // namespace ns_NavMeshSearchSLPoint_ctor

// @f4 0x14078d460  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:42
extern const char NavMeshSearchSLPoint_vftable[];
void BSNavmeshSearch_dtor(DispatchObject* self);

void NavMeshSearchSLPoint_dtor(DispatchObject* self)
{
    self->dispatch = NavMeshSearchSLPoint_vftable;
    BSNavmeshSearch_dtor(self);
}

// @f4 0x14078d860  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:100
namespace ns_NavMeshSearchSLPoint_BuildPathToSafeStraightLine {
// External routines used by this search.
void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void* p);                       // avoid-node array DecRefCount
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);                       // small-array allocator Deallocate
void BSTArrayBase_dtor(void* p);                       // BSTArrayBase destructor
void BSTArray_dtor_BSNavmesh_256(void* p);                       // navmesh smart-pointer array destructor
void BSNavmeshSearchFilters_ctor(void* filters, const void* request, const void* highLevel, const void* badNodes);
bool BSNavmeshSearch_BuildNodePath(void* self, const void* start, const void* goal, void* nodes, void* links, void* filters, const void* navmesh);
void INavmeshSearchFilterSet_dtor(void* p);                       // filter-set base destructor


template <class T> class BSScrapArray { public: char opaque[32]; };

// A released-by-reference-count array of avoid nodes held by the filter set.
struct BSTArrayRefCountedBSPathingAvoidNode { char opaque[8]; };

// An intrusive-reference-counted target released with an argument of one.
struct IntrusiveRefTarget {
    void* vftable;
    volatile long refCount;
};

// The allocator and array bookkeeping of the small avoid-node array.
struct SmallArrayPart {
    uint32_t flags;
    uint32_t reserved0;
    void* data;
    char inlineStorage[0x38];
    uint32_t size;
    char tail[8];
};

// Layout of the filter set built by the constructor.
struct FiltersLayout {
    char base[0x10];
    char navmeshes[0x128];
    IntrusiveRefTarget* navmeshRef;      // +0x138
    char gap[0x18];
    SmallArrayPart small;                // +0x158
    BSTArrayRefCountedBSPathingAvoidNode* avoidNodes; // +0x1b0
    char tail[8];
};

class NavMeshSearchSLPoint {
    char base[0x1e0];
    const BSPathingRequest* currentRequest;                         // +0x1e0
    const BSScrapArray<const BSNavmeshInfo*>* badNodes;             // +0x1e8
    const BSScrapArray<BSFastNavmeshEdgeHandle>* highLevelSolution; // +0x1f0
public:
    // src: PC_PDB_2019 0x14078d860
    bool BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA);
};

bool NavMeshSearchSLPoint::BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA)
{
    FiltersLayout filters;
    BSNavmeshSearchFilters_ctor(&filters, currentRequest, highLevelSolution, badNodes);
    const bool result = BSNavmeshSearch_BuildNodePath(this, &arStartNode, &arGoalNode, &arNodesA, &arLinksA, &filters, 0);

    if (filters.avoidNodes)
        BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(filters.avoidNodes);
    if ((filters.small.flags & 0x80000000u) || filters.small.data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&filters.small);
        filters.small.size = 0;
    }
    BSTArrayBase_dtor(&filters.small.size);
    IntrusiveRefTarget* ref = filters.navmeshRef;
    if (ref) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (__fastcall* ReleaseFn)(IntrusiveRefTarget*, int);
            (reinterpret_cast<ReleaseFn*>(ref->vftable))[0](ref, 1);
        }
    }
    BSTArray_dtor_BSNavmesh_256(filters.navmeshes);
    INavmeshSearchFilterSet_dtor(&filters);
    return result;
}
}   // namespace ns_NavMeshSearchSLPoint_BuildPathToSafeStraightLine

// @f4 0x14078e500
namespace ns_NavMeshSearchSLPoint_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSNavmeshSearch_dtor(void* object);

// src: RTTI (NavMeshSearchSLPoint, vtable slot 0 is its scalar deleting destructor)
class NavMeshSearchSLPoint
{
public:
	virtual ~NavMeshSearchSLPoint() { BSNavmeshSearch_dtor(this); }

	void* NavMeshSearchSLPoint_scalar_deleting_dtor(unsigned int flags);
};

void* NavMeshSearchSLPoint::NavMeshSearchSLPoint_scalar_deleting_dtor(unsigned int flags)
{
	this->NavMeshSearchSLPoint::~NavMeshSearchSLPoint();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NavMeshSearchSLPoint_scalar_deleting_dtor
