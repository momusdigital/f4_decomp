// Functions of shared/pathfinding/searches/NavMeshSearchHide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "shared/DispatchObject.h"
#include "shared/RefCounted.h"
#include "shared/BSPathingLockData.h"

// @f4 0x14078a020  shared/pathfinding/searches/NavMeshSearchHide.cpp:139
namespace ns_NavMeshSearchHide_ctor {
// src: RTTI
struct NavMeshSearchHide;

void BSNavmeshSearch_ctor(NavMeshSearchHide* self);

// src: RTTI
struct NavMeshSearchHide
{
    void* vtable;
    uint8_t unk08[0x1b0 - 0x08];
    void* unk1b0;
    void* rCurrentHideRequest;
    uint8_t unk1c0[0x1e0 - 0x1c0];
    void* rBadNodes;
    void* rHighLevelSolution;
};

extern char NavMeshSearchHide_vftable;

NavMeshSearchHide* NavMeshSearchHide_ctor(NavMeshSearchHide* self, void* arRequest, void* arHighLevelSolution, void* arBadNodeArray, void* arg4)
{
    BSNavmeshSearch_ctor(self);
    self->vtable = &NavMeshSearchHide_vftable;
    self->rCurrentHideRequest = arRequest;
    self->rBadNodes = arBadNodeArray;
    self->rHighLevelSolution = arHighLevelSolution;
    return self;
}
}   // namespace ns_NavMeshSearchHide_ctor

// @f4 0x14078a090  shared/pathfinding/searches/NavMeshSearchHide.cpp:145
extern const char NavMeshSearchHide_vftable[];
void BSNavmeshSearch_dtor(DispatchObject* self);

void NavMeshSearchHide_dtor(DispatchObject* self)
{
    self->dispatch = NavMeshSearchHide_vftable;
    BSNavmeshSearch_dtor(self);
}

// @f4 0x14078a520  shared/pathfinding/searches/NavMeshSearchHide.cpp:105
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b8];
	unsigned __int64 u1c0;
};

extern void* BSNavmeshSearchHideFilter_vftable[];
void BSNavmeshSearchFilters_ctor();

Object* BSNavmeshSearchHideFilter_ctor(Object* apThis, void*, void*, void*, unsigned __int64 auiArg4)
{
	BSNavmeshSearchFilters_ctor();
	apThis->pVtable = BSNavmeshSearchHideFilter_vftable;
	apThis->u1c0 = auiArg4;
	return apThis;
}

// @f4 0x14078a560
namespace ns_BSNavmeshSearchFilters_dtor {
extern "C" void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void* self);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArray_dtor_BSNavmesh_256(void* self);
extern "C" void INavmeshSearchFilterSet_dtor(void* self);

class BSPathingAvoidNodeArray;
struct BSNavmeshSearchFilters {
    uint8_t unk00[0x10];
    uint8_t unk10[0x128];
    BSPathingLockData* DoorFilter_spActorLockData;
    uint8_t unk140[0x18];
    uint32_t unk_158;
    uint32_t unk_15c;
    void* unk_160;
    uint8_t unk168[0x48];
    BSPathingAvoidNodeArray* AvoidNodeFilter;
};

extern "C" void BSNavmeshSearchFilters_dtor(BSNavmeshSearchFilters* self)
{
    void* p = self->AvoidNodeFilter;
    if (p != nullptr) {
        BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(p);
    }

    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x158;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x48) = 0;
    }
    BSTArrayBase_dtor(rbx + 0x48);

    void* rc = self->DoorFilter_spActorLockData;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rc)->refCount) == 0) {
            delete reinterpret_cast<BSPathingLockData*>(rc);
        }
    }

    BSTArray_dtor_BSNavmesh_256(reinterpret_cast<uint8_t*>(self) + 0x10);
    INavmeshSearchFilterSet_dtor(self);
}
}   // namespace ns_BSNavmeshSearchFilters_dtor

// @f4 0x14078a610
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSNavmeshSearchFilters_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNavmeshSearchHideFilter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNavmeshSearchFilters_dtor(apArg1, apArg2);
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

// @f4 0x14078a670
namespace ns_NavMeshSearchHide_scalar_deleting_dtor {
// NavMeshSearchHide, virtual slot 0 (scalar deleting destructor): resets the vtable, runs the base search teardown
// and, when bit 0 of the flags is set, returns the object's memory to the pooled heap.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

class NavMeshSearchHide
{
public:
	virtual NavMeshSearchHide* NavMeshSearchHide_scalar_deleting_dtor(uint32_t a_flags);

	~NavMeshSearchHide() { BSNavmeshSearch_dtor(); }

	void BSNavmeshSearch_dtor();

	uint64_t unk08;  // 08
};

// src: RTTI (NavMeshSearchHide, virtual slot 0)
NavMeshSearchHide* NavMeshSearchHide::NavMeshSearchHide_scalar_deleting_dtor(uint32_t a_flags)
{
	this->NavMeshSearchHide::~NavMeshSearchHide();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace ns_NavMeshSearchHide_scalar_deleting_dtor

// @f4 0x14078a6d0  shared/pathfinding/searches/NavMeshSearchHide.cpp:113
// First-stage hide-filter test on the search object.
extern bool BSNavmeshSearchFilters_CanCrossEdge(void* self, void* arg1, void* arg2);

// Second-stage test performed on the nested filter state at offset 0x1c0.
extern bool NavmeshSearchHideFilter_CanCrossEdge(void* state, void* arg1, void* arg2);

bool BSNavmeshSearchHideFilter_CanCrossEdge(void* self, void* arTraversalData, void* arfInOutCost)
{
    if (BSNavmeshSearchFilters_CanCrossEdge(self, arTraversalData, arfInOutCost))
        if (NavmeshSearchHideFilter_CanCrossEdge((char*)self + 0x1c0, arTraversalData, arfInOutCost))
            return true;
    return false;
}

// @f4 0x142a65d10  bscore/bscoremath.h:47
extern float DEG_1_NavMeshSearchHide;
extern float DEG_15_NavMeshSearchHide;

// Derives one global setting from another at startup.
void init_DEG_15_NavMeshSearchHide()
{
    DEG_15_NavMeshSearchHide = DEG_1_NavMeshSearchHide * 15.0f;
}

// @f4 0x142a65d30  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NavMeshSearchHide;
extern float DEG_1_NavMeshSearchHide;

void init_DEG_1_NavMeshSearchHide()
{
    DEG_1_NavMeshSearchHide = DEG_TO_RAD_NavMeshSearchHide;
}

// @f4 0x142a65d50  bspathfinding/MovementDefines.h:247
extern float DEG_15_NavMeshSearchHide;
extern float fMaxAngleToConsiderForwardC_NavMeshSearchHide;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchHide()
{
    fMaxAngleToConsiderForwardC_NavMeshSearchHide = DEG_15_NavMeshSearchHide;
}

// @f4 0x142a65d70  bspathfinding/MovementDefines.h:205
extern float DEG_1_NavMeshSearchHide;
extern float fSmallAngleS_NavMeshSearchHide;

void init_Movement_Constants_fSmallAngleS_NavMeshSearchHide()
{
    fSmallAngleS_NavMeshSearchHide = DEG_1_NavMeshSearchHide;
}

// @f4 0x142a65d90  bspathfinding/MovementDefines.h:208
extern float DEG_1_NavMeshSearchHide;
extern float fSmallAngleSpeedS_NavMeshSearchHide;

void init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchHide()
{
    fSmallAngleSpeedS_NavMeshSearchHide = DEG_1_NavMeshSearchHide;
}
