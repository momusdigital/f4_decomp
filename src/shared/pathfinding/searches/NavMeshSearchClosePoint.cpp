// Functions of shared/pathfinding/searches/NavMeshSearchClosePoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>
#include <cstdint>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/Member8_Object.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "shared/ArrayEqualFunctor.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/AStarSearchBase.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/ScrapHeap.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriangle.h"
#include "shared/BSPathingLockData.h"
#include "types/PathingRequestClosePoint.h"

// @f4 0x140780b80  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:87
namespace ns_NavMeshSearchClosePoint_ctor {
extern const void* const NavMeshSearchClosePoint_vftable[];
extern uint8_t* AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeNavMeshSearchClosePoint(uint8_t* fields) {
    AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = NavMeshSearchClosePoint_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0x168) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x1c0) = 0;
    return fields;
}
}   // namespace ns_NavMeshSearchClosePoint_ctor

// @f4 0x140780bc0  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:92
namespace ns_NavMeshSearchClosePoint_dtor {
uint64_t AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(uint64_t);
class PathingRequestClosePoint {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char NavMeshSearchClosePoint_vftable[];

uint64_t NavMeshSearchClosePoint_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NavMeshSearchClosePoint_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x168);
    if (value2 == 0) {
        return AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(self);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(self);
    }
    reinterpret_cast<PathingRequestClosePoint*>(value2)->Invoke(1);
    return AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(self);
}
}   // namespace ns_NavMeshSearchClosePoint_dtor

// @f4 0x140781a10  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_NavMeshSearchClosePoint {
// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    const BSNavmesh* pNavMesh;
    unsigned __int16 usTriangle;
    unsigned __int16 pad0A;
    unsigned int pad0C;
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};


// AStarNode  // src: PDB 1.10.155
struct AStarNode
{
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

void* BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(void* arena);

// src: PC_PDB_2019 0x140781a10
AStarNode* BSTObjectArena_Allocate_NavMeshSearchClosePoint(void* arena, const BSFastNavmeshTriLocation* arU0)
{
    AStarNode* result = (AStarNode*)BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(arena);
    if (result)
    {
        result->fCost = 0.0f;
        result->fHeuristic = 0.0f;
        result->NodeData.pNavMesh = arU0->pNavMesh;
        result->NodeData.usTriangle = arU0->usTriangle;
        (&result->NodeData.Location)[0] = arU0->Location;
        result->iKey = 0;
        result->pParentAStarNode = nullptr;
        result->ppPrevNode = nullptr;
        result->pNextNode = nullptr;
    }
    else
    {
        result = nullptr;
    }
    return result;
}
}   // namespace ns_BSTObjectArena_Allocate_NavMeshSearchClosePoint

// @f4 0x140781a80  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFastNavmeshEdgeHandleArrayScrap& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
    }
}
}   // namespace ns_AllocateSufficient_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator

// @f4 0x140781ac0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFastNavmeshTriLocation_BSScrapArrayAllocator {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFastNavmeshTriLocationArrayScrap& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 32  /* sizeof(BSFastNavmeshTriLocation) */);
    }
}
}   // namespace ns_AllocateSufficient_BSFastNavmeshTriLocation_BSScrapArrayAllocator

// @f4 0x140781b00  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator {
// Swap helper: exchanges two 24-byte records through a scratch buffer.
void BSTArrayInternal_SwapElements(void* a, void* b, void* scratch, uint32_t size);

// 24-byte element stored in the owner's array.
struct ReverseItem {
    char bytes[0x18];
};

// Owner whose element array pointer sits at offset 8.
struct ReverseOwner {
    void* unk00;
    ReverseItem* items;
};

// Reverses the half-open range [first, last) of the owner's element array.
// src: reasoned name - two-pointer swap loop over 24-byte BSTArray elements
void ReverseItems(ReverseOwner* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart < auiEnd) {
        uint32_t lo = auiStart;
        uint32_t hi = auiEnd;
        while (lo < hi) {
            char scratch[0x18];
            BSTArrayInternal_SwapElements(&arArray->items[lo], &arArray->items[hi], scratch, 0x18);
            ++lo;
            --hi;
        }
    }
}
}   // namespace ns_ArrayReverse_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator

// @f4 0x140781b70  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator {
extern "C" void BSTArrayInternal_SwapElements(void* dst, void* src, void* tmp, uint32_t size);

struct Cls {
    uint8_t unk00[8];
    void* data;
};

extern "C" void ArrayReverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator(Cls* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd) {
        return;
    }
    uint32_t i = auiStart;
    uint32_t j = auiEnd;
    do {
        uint8_t tmp[0x20];
        uint8_t* base = static_cast<uint8_t*>(arArray->data);
        BSTArrayInternal_SwapElements(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(j) << 5), tmp, 0x20);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace ns_ArrayReverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator

// @f4 0x140781bd0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct TraversalNode
{
    uint8_t nodeData[0x540];
    TraversalNode* next;
};

struct TraversalState
{
    uint32_t status;
    TraversalNode* root;
    TraversalNode* allocatedNodes;
};

struct TraversalVisitor;

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(TraversalState* state, TraversalNode** root, TraversalVisitor* visitor, bool releaseNodes);
void BSTObjectArenaHeapAlloc_Deallocate(TraversalState* state, TraversalNode* node);

void BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(TraversalState* state, TraversalVisitor* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(state, &state->root, arFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        TraversalNode* pending = state->allocatedNodes;
        while (pending)
        {
            TraversalNode* node = pending;
            pending = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(state, node);
        }
    }
    state->status = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140781c30  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void BSTObjectArenaHeapAlloc_Deallocate(TreePool* pool, TreeNode* node);

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(TreePool* pool, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
	TreeNode* node = *appNode;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(pool, child, arFunctor, abFreeMemory);
				++child;
			} while (--count);
			BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(pool, child, arFunctor, abFreeMemory);
		}
		if (abFreeMemory)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140781da0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFastNavmeshTriLocation_BSScrapArrayAllocator {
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
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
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
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140781da0
void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::ConstructItems<const BSFastNavmeshTriLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshTriLocation& aP0)
{
    BSFastNavmeshTriLocation* next = static_cast<BSFastNavmeshTriLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshTriLocation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSFastNavmeshTriLocation_BSScrapArrayAllocator

// @f4 0x140781ee0  bscore/bstarrayalg.h:197
int32_t Find_NavMeshSearchClosePoint(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140781f30  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_CopyConstructNodeHelper {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x4c];
    Object4* m50;
    Object5* m58;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x50];
    void* m50;
};

struct Object6
{
    uint8_t pad0[0x40];
    void* m40;
};

extern "C" Object6* CopyConstructNodeHelper_Create_BSFastNavmeshTriLocation(void*);
extern "C" unsigned char BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(void*, void*, void*);
extern "C" void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(void*, void*, void*);

int AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_CopyConstructNodeHelper(Object* aiKey, void* afCost, float arHelper, void* arpRetNode, Object2* apArg5)
{
    int value7;
    if ((BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(&aiKey->m50, &afCost, apArg5)) != 0)
    {
        if (arHelper >= apArg5->m0->m0)
        {
            value7 = 2;
        }
        else
        {
            Object3* value3 = apArg5->m0;
            if (value3->m50 != 0)
            {
                value3->m50->m0 = value3->m58;
            }
            if (value3->m58 != 0)
            {
                value3->m58->m50 = value3->m50;
            }
            value3->m50 = 0;
            value3->m58 = 0;
            apArg5->m0->m0 = arHelper;
            value7 = 1;
        }
    }
    else
    {
        Object6* value = CopyConstructNodeHelper_Create_BSFastNavmeshTriLocation(arpRetNode);
        apArg5->m0 = (Object3*)value;
        value->m40 = afCost;
        apArg5->m0->m0 = arHelper;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(&aiKey->m50, &afCost, apArg5);
        value7 = 0;
    }
    return value7;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_CopyConstructNodeHelper

// @f4 0x1407820f0  bspathfinding/astarsearch.h:450
namespace ns_AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator {
// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, void* functor, uint32_t capacity, uint32_t minCount, uint32_t itemSize);

// Reverse<BSFastNavmeshTriLocation,BSScrapArrayAllocator>  // src: PDB 1.10.155
void Reverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator(void* array);
// Reverse<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>  // src: PDB 1.10.155
void Reverse_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(void* array);
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(void* array, const void* value);

// `vftable' of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
// `vftable' of BSTArrayBase::IAllocatorFunctor  // src: PDB 1.10.155
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];


// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct TriLocationArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct EdgeHandleArray : BSScrapArrayAllocator, BSTArrayBase
{
};


// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

// BSFastNavmeshEdgeHandle  // src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex;
};

// AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>  // src: PDB 1.10.155
struct AStarNode
{
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::GetPathToNode<BSScrapArrayAllocator>  // src: PDB 1.10.155
void AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(void*, const AStarNode* apFinalNode, TriLocationArray* arReturnArray, EdgeHandleArray* arReturnLinkArray)
{
    if (apFinalNode != nullptr)
    {
        const AStarNode* pNode = apFinalNode;

        if (arReturnArray->data != nullptr)
            arReturnArray->size = 0;
        if (arReturnLinkArray->data != nullptr)
            arReturnLinkArray->size = 0;

        uint32_t needed = arReturnArray->size + 0x20;
        if (needed > arReturnArray->capacity)
        {
            ScrapArrayFunctor functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = arReturnArray;
            BSTArrayBase_SetAllocSize(arReturnArray, &functor, arReturnArray->capacity, needed, 0x20);
        }

        needed = arReturnLinkArray->size + 0x20;
        if (needed > arReturnLinkArray->capacity)
        {
            ScrapArrayFunctor functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = arReturnLinkArray;
            BSTArrayBase_SetAllocSize(arReturnLinkArray, &functor, arReturnLinkArray->capacity, needed, 0x18);
        }

        if (pNode->pParentAStarNode != nullptr)
        {
            do
            {
                ScrapArrayFunctor locationFunctor;
                ScrapArrayFunctor linkFunctor;

                locationFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                locationFunctor.allocator = arReturnArray;
                uint32_t locationIndex = arReturnArray->AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&locationFunctor),
                    arReturnArray->capacity, sizeof(BSFastNavmeshTriLocation));
                locationFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (locationIndex != 0xFFFFFFFF)
                {
                    BSFastNavmeshTriLocation* pLocation =
                        (BSFastNavmeshTriLocation*)arReturnArray->data + locationIndex;
                    if (pLocation != nullptr)
                    {
                        pLocation->pNavMesh = pNode->NodeData.pNavMesh;
                        pLocation->usTriangle = pNode->NodeData.usTriangle;
                        pLocation->Location.x = pNode->NodeData.Location.x;
                        pLocation->Location.y = pNode->NodeData.Location.y;
                        pLocation->Location.z = pNode->NodeData.Location.z;
                    }
                }

                linkFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                linkFunctor.allocator = arReturnLinkArray;
                uint32_t linkIndex = arReturnLinkArray->AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&linkFunctor),
                    arReturnLinkArray->capacity, sizeof(BSFastNavmeshEdgeHandle));
                linkFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (linkIndex != 0xFFFFFFFF)
                {
                    BSFastNavmeshEdgeHandle* pLink =
                        (BSFastNavmeshEdgeHandle*)arReturnLinkArray->data + linkIndex;
                    if (pLink != nullptr)
                    {
                        pLink->pNavMesh = pNode->ParentLink.pNavMesh;
                        pLink->usTriangle = pNode->ParentLink.usTriangle;
                        pLink->iEdgeIndex = pNode->ParentLink.iEdgeIndex;
                    }
                }

                pNode = pNode->pParentAStarNode;
            } while (pNode->pParentAStarNode != nullptr);
        }

        BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(arReturnArray, &pNode->NodeData);
        Reverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator(arReturnArray);
        Reverse_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(arReturnLinkArray);
    }
}
}   // namespace ns_AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator

// @f4 0x1407822d0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
                   Promotion &arAccum, const Key &arKey, const Value &arValue,
                   InsertResult &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned count = apNode->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (arKey <= apNode->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && apNode->records[last].key == arKey) {
      arPreviousValue.added = 0;
      if (!abRequireUnique) {
        apNode->records[last].value = arValue;
        return true;
      }
      return false;
    }
  }
  Promotion accum;
  if (apNode->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint(tree, apNode->children[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.entry.key = arKey;
    accum.entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(apNode, last, count);
    apNode->putEntry(last, accum);
    apNode->count = count + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(&arAccum, apNode, 41);
      BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(apNode, last, 41);
      apNode->putEntry(last, accum);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), apNode->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               apNode->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(&arAccum, apNode, 42);
        BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(right, 0, apNode, 43, distance - 1);
        right->putEntry(distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 42)
        BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(right, index, apNode, 42 + index, 42 - index);
    }
    apNode->count = 42;
    right->count = 42;
    right->children[0] = arAccum.right;
    arAccum.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint

// @f4 0x140782600  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(Pool* pool, Block** arpNode, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    Block* base = *arpNode;
    Result accum;
    accum.third = 0;
    int count = 0;
    Item pvhid;
    pvhid.value = arPreviousValue;
    pvhid.count = 1;
    bool found = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint(pool, base, &count, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = BSTObjectArenaHeapAlloc_Allocate(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = accum.first;
        block->word8 = accum.second;
        block->word548 = accum.third;
        *arpNode = block;
    }
    pool->total += pvhid.count;
    return found;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2

// @f4 0x1407826f0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Block {
    uint8_t data[0x540];
    BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Block* next;
    uint8_t reserved[0x2a0];
    uint32_t count;
};

struct BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Pool {
    uint32_t reserved;
    uint32_t total;
    BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Block* current;
    BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Block* freeList;
};

BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Block* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Pool* pool, uint32_t size);
void BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Pool* pool, BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Block** current, void* first, void* second, void* third, bool flag);

// Makes sure the pool has a current block (reusing a free one or allocating a new one), then forwards the request.
void BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->current) {
        BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = BSTObjectArenaHeapAlloc_Allocate(pool, 0x800);
            pool->total += 0x54;
        }
        block->count = 0;
        pool->current = block;
        block->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(pool, &pool->current, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x1407827a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSNavmeshInfo {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_BSNavmeshInfo(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_BSNavmeshInfo(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSNavmeshInfo

// @f4 0x140782800  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo

// @f4 0x140782860  bscore/bstarrayalg.inl:415
namespace ns_Reverse_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* elements;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(Object* arArray)
{
    uint32_t count = arArray->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
        BSTArrayInternal_SwapElements(&arArray->elements[low], &arArray->elements[high], &result, sizeof(Element));
}
}   // namespace ns_Reverse_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator

// @f4 0x1407828c0  bscore/bstarrayalg.inl:415
namespace ns_Reverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

struct Cls {
    uint8_t unk00[8];
    uint8_t* data;
    uint8_t unk10[8];
    uint32_t count;
};

extern "C" void Reverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator(Cls* arArray)
{
    uint32_t n = arArray->count;
    if (n <= 1) {
        return;
    }
    uint32_t i = 0;
    uint32_t remaining = n - 1;
    if (remaining == 0) {
        return;
    }
    uint8_t tmp[0x20];
    do {
        uint8_t* dest = arArray->data + (static_cast<uint64_t>(i) << 5);
        uint8_t* src = arArray->data + (static_cast<uint64_t>(remaining) << 5);
        BSTArrayInternal_SwapElements(dest, src, tmp, 0x20);
        ++i;
        --remaining;
    } while (i < remaining);
}
}   // namespace ns_Reverse_BSFastNavmeshTriLocation_BSScrapArrayAllocator

// @f4 0x140782920  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode
{
    BTreeEntry Entries[84];
    BTreeNode* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x140782920
bool BTreeNode::Search(const unsigned __int64& arKey, unsigned __int64** arFunctor)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **arFunctor = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x1407829c0  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_Search_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_BSScrapArrayAllocator {
struct TargetObj {
    unsigned char pad000[0x110];
    void*        field_110;
    int64_t      field_118;
    unsigned char pad120[0x8];
    int64_t      field_128;
    int64_t      field_130;
    unsigned char pad138[0x28];
    bool         field_160;
};

bool   BSPathManagerUtils_QIsTaskletThread(TargetObj*, void*, void*, bool);
void   AStarSearch_BuildPathStart_BSFastNavmeshTriLocation(TargetObj*);
bool   AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(TargetObj*);
int64_t BSPrecisionTimer_GetTimer();
void   AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(TargetObj*, void*, void*, void*);

bool AStarSearch_Search_BSFastNavmeshTriLocation_BSScrapArrayAllocator(TargetObj* self, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    bool flag = abReturnBestPathIfFailed;
    self->field_160 = BSPathManagerUtils_QIsTaskletThread(self, aReturnArray, aReturnLinkArray, abReturnBestPathIfFailed);
    AStarSearch_BuildPathStart_BSFastNavmeshTriLocation(self);

    bool ok = false;
    void* p = nullptr;
    for (;;)
    {
        if (self->field_118 == 0) break;
        if (self->field_130 != 0 && BSPrecisionTimer_GetTimer() - self->field_128 > self->field_130) break;
        if (!AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(self)) continue;
        p = self->field_110;
        if (p == 0) break;
        flag = true;
        ok = true;
        break;
    }

    if (ok)
    {
        // the successful path has already set the return flag
    }
    else if (flag)
    {
        p = self->field_110;
        flag = false;
    }
    else
    {
        return false;
    }

    if (p != 0 && self->field_118 == 0)
        AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(self, p, aReturnArray, aReturnLinkArray);
    return flag;
}
}   // namespace ns_AStarSearch_Search_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_BSScrapArrayAllocator

// @f4 0x140782aa0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint

// @f4 0x140782b40  bspathfinding/astarqueue.h:77
extern "C" {
    void memset_2(void* dest, void* src, size_t count);
}

void* AStarQueue_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_ctor(void* self) {
    struct Target {
        float first_float;
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
    };

    Target* target = (Target*)self;
    target->first_float = -1.0f;

    memset_2((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}

// @f4 0x140782b70  bspathfinding/astarsearch.h:281
namespace ns_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor {
struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };


// AStarNodeHeap<..., 512>
struct NodeHeapType
{
    NodeHeapType() : pHead(0), pSelf(this), p2(0), p3(0), p4(0), p5(0), n(0) {}
    void* pHead;
    void* pSelf;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    uint32_t n;
    char pad[12];
};

struct ArenaBlock
{
    char pad[0x540];
    void* head;
    char pad2[0x7e8 - 0x548];
    uint32_t count;
};

// BSTBTree<unsigned __int64, AStarNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>
struct NodeMapType : public BSTObjectArenaHeapAlloc
{
    NodeMapType() : size(0), cap(0x54), pRoot(0), pFree(0)
    {
        ArenaBlock* block = (ArenaBlock*)Allocate(0x800);
        block->count = 0;
        block->head = 0;
        pRoot = block;
    }
    uint32_t size;
    uint32_t cap;
    void* pRoot;
    void* pFree;
};

struct SearchQueueType
{
    SearchQueueType() : best(-1.0f) { memset(data, 0, sizeof(data)); }
    float best;
    char pad[4];
    char data[0xa0];
};

class AStarSearchBase
{
public:
    AStarSearchBase() : state(0) {}
    uint32_t state;
};

struct SmallArrayType
{
    SmallArrayType() throw() : smallCap(0x80000000) {}
    uint32_t smallCap;
    char pad13c[0x1c];
    BSTArrayBase_ctor_ arr;
    uint32_t pad15c;
};

template <class L, class E, int N>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    NodeHeapType NodeHeap;                  // 0x10
    NodeMapType AStarNodeMap;               // 0x50
    SearchQueueType SearchQueue;            // 0x68
    void* pBestNodeSoFar;                   // 0x110
    void* pLastSearchedNode;                // 0x118
    void* pStartAStarNode;                  // 0x120
    void* timer0;                           // 0x128
    void* timer1;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x160
};

// src: PC_PDB_2019 0x140782b70
template <>
AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor

// @f4 0x140782c50  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140782c80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSNavmeshFlagFilters {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSNavmeshFlagFilters(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSNavmeshFlagFilters

// @f4 0x140782cd0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTBTree_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTBTree_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140782d30  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct PooledBlockHeader {
    char data[0x540];
    void* next;
    char reserved[0x7e8 - 0x548];
    uint32_t count;
};

struct PooledBlockList {
    uint32_t used;
    uint32_t tag;
    PooledBlockHeader* head;
    void* tail;
};

PooledBlockHeader* BSTObjectArenaHeapAlloc_Allocate(PooledBlockList* list, uint32_t size);

// Initializes an empty block list and allocates its first block.  src: reasoned name
PooledBlockList* BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(PooledBlockList* list)
{
    list->used = 0;
    list->head = 0;
    list->tail = 0;
    list->tag = 0x54;
    PooledBlockHeader* block = BSTObjectArenaHeapAlloc_Allocate(list, 0x800);
    block->count = 0;
    block->next = 0;
    list->head = block;
    return list;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140782d80  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTHashMapBase_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140782e00  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSFastNavmeshTriLocation {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSFastNavmeshTriLocation(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BSFastNavmeshTriLocation

// @f4 0x140782e30  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_ctor

// @f4 0x140782f30  bspathfinding/BSNavmeshFlagFilters.h:34
namespace ns_BSNavmeshFlagFilters_ctor {
// Constructs the array base.  src: reasoned name
extern "C" void* BSTArrayBase_ctor(void* aBase);

// The object being constructed.  src: reasoned name
struct BSNavmeshFlagFilters
{
    unsigned int m_uFlags;          // 0x00
    char pad004[0x44];
    BSTArrayBase m_base;            // 0x48
    void* m_p50;                    // 0x50
};

// Constructs the object.  src: reasoned name
BSNavmeshFlagFilters* BSNavmeshFlagFilters_ctor(BSNavmeshFlagFilters* self)
{
    self->m_uFlags = 0x80000000;
    BSTArrayBase_ctor(&self->m_base);
    memset(&self->m_p50, 0, sizeof(self->m_p50));
    return self;
}
}   // namespace ns_BSNavmeshFlagFilters_ctor

// @f4 0x140782fb0  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:54
namespace ns_NavmeshSearchClosePointFilters_ctor {
// src: PC_PDB_2019 0x140782fb0
template <class T> class BSScrapArray { public: char data[0x20]; };

class BSNavmeshArrayLock
{
public:
    BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
    char data[0x110];
};

class NavmeshSearchTriangleFlagFilter
{
public:
    NavmeshSearchTriangleFlagFilter(float afA, float afB, bool ab0, bool ab1, bool ab2, bool ab3, float afC, float afD, bool abLarge);
    char data[0x60];
};

struct Setting
{
    float GetFloat() const { return fValue; }
    float fValue;
};
extern Setting fWaterTriangleCostMultiplierSC_uValue_str;
extern Setting fWaterTriangleCrossingCostMultiplierSC_uValue_str;

class BSPathingObject
{
public:
    virtual ~BSPathingObject();
    volatile long iRefCount;   // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->iRefCount); }
    void CopyFrom(const BSTSmartPointer& rhs) { pPtr = rhs.pPtr; if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->iRefCount); }
    T* pPtr;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    bool GetLargeCreature() const;
    bool GetFlag0() const { return bFlag0; }
    bool GetFlag1() const { return bFlag1; }
    bool GetFlag2() const { return bFlag2; }
    bool GetFlag3() const { return bFlag3; }
    char pad08[0xc8];
    BSTSmartPointer<BSPathingObject> spObject;   // +0xd0
    unsigned int uiPad0 : 2;                     // +0xd8
    unsigned int eMode : 2;
    unsigned int uiRest : 28;
    bool bFlag0 : 1;                             // +0xdc
    bool bFlag1 : 1;
    bool bFlag2 : 1;
    bool bFlag3 : 1;
};

struct NavmeshSearchClosePointFilters
{
    NavmeshSearchClosePointFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
    const BSScrapArray<const BSNavmeshInfo*>* pNavmeshes;    // +0x00
    BSNavmeshArrayLock kLock;                                // +0x08
    NavmeshSearchTriangleFlagFilter kTriangleFilter;         // +0x118
    struct { BSPathingObject* pPtr; } spObjectRaw;            // +0x178
    bool bModeFlag;                                          // +0x180
    bool bField181;                                          // +0x181
};

NavmeshSearchClosePointFilters::NavmeshSearchClosePointFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arHighLevelSolution)
    : pNavmeshes(&arHighLevelSolution),
      kLock(arHighLevelSolution),
      kTriangleFilter(1.0f, 1.0f, arRequest.GetFlag0(), arRequest.GetFlag1(), arRequest.GetFlag3(), arRequest.GetFlag2(), fWaterTriangleCostMultiplierSC_uValue_str.GetFloat(), fWaterTriangleCrossingCostMultiplierSC_uValue_str.GetFloat(), arRequest.GetLargeCreature())
{
    bool bMode = arRequest.eMode != 2;
    ((BSTSmartPointer<BSPathingObject>*)&spObjectRaw)->CopyFrom(arRequest.spObject);
    bModeFlag = bMode;
    bField181 = false;
}
}   // namespace ns_NavmeshSearchClosePointFilters_ctor

// @f4 0x1407830f0  bspathfinding/BSNavmeshSearchFilters.h:83
namespace ns_NavmeshSearchHighLevelSolutionFilter_ctor {
struct NavmeshSearchHighLevelSolutionFilter;

struct NavmeshSearchHighLevelSolutionFilter
{
	unsigned __int64 rHighLevelSolution;
	Member8_Object k8;
};

void BSNavmeshArrayLock_ctor(void*);

NavmeshSearchHighLevelSolutionFilter* NavmeshSearchHighLevelSolutionFilter_ctor(NavmeshSearchHighLevelSolutionFilter* apThis, unsigned __int64 arHighLevelSolution)
{
	apThis->rHighLevelSolution = arHighLevelSolution;
	BSNavmeshArrayLock_ctor(&apThis->k8);
	return apThis;
}
}   // namespace ns_NavmeshSearchHighLevelSolutionFilter_ctor

// @f4 0x140783260  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor {
// Vtable of the A* search class instantiated over the BSFastNavmesh tri-location and edge-handle types.
extern char AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_vftable[];

void BSTSmallArrayHeapAllocatorCore_Deallocate(unsigned char* list);
void BSTArrayBase_dtor(unsigned char* array);
void BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(unsigned char* member);
void BSTObjectArena_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(unsigned char* base);

// Destructor body of the A* search object.
void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(unsigned char* self)
{
    *(void**)self = AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_vftable;

    unsigned char* list = self + 0x138;
    void* heap = (*(uint32_t*)list & 0x80000000u) ? (void*)(list + 8) : *(void**)(list + 8);
    if (heap != NULL) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(list);
        *(uint32_t*)(list + 0x20) = 0;
    }
    BSTArrayBase_dtor(list + 0x20);
    BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(self + 0x50);
    return BSTObjectArena_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(self + 0x10);
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor

// @f4 0x1407832d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
// BSTArray_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140783310  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSNavmeshFlagFilters {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x38];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_BSNavmeshFlagFilters(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_dtor_BSNavmeshFlagFilters

// @f4 0x140783350  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSNavmesh_256 {
// src: PC_PDB_2019 0x140783350
// BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >
// ::~BSTArray() (Shared/Pathfinding/Searches/NavMeshSearchClosePoint.cpp): releases the navmeshes, frees the storage
// and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSNavmesh, reduced: intrusive count at +8)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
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

template class BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >;
}   // namespace ns_BSTArray_dtor_BSNavmesh_256

// @f4 0x140783400  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block
{
    Item items[84];
    Block* links[85];
    uint32_t count;
};

struct Pool
{
    uint32_t used;
    uint32_t capacity;
    Block* current;
    Block* freeBlocks;
};

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Pool* pool, Block** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(Pool* pool, Block* block);

void BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Pool* pool)
{
    Block* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block** link = block->links;
            uint32_t i = count;
            do
            {
                BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(pool, link, &out, true);
                ++link;
            } while (--i);
            BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(pool, link, &out, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block** head = &pool->freeBlocks;
    Block* next = *head;
    while (next)
    {
        Block* doomed = next;
        next = next->links[0];
        BSTObjectArenaHeapAlloc_Deallocate(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x1407834c0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct PoolChunk {
    char items[0xc000];
    PoolChunk* next;
};

struct PoolHeader {
    PoolChunk* head;
    PoolHeader* self;
    PoolChunk* tail;
    PoolChunk* spare;
    uint64_t reserved;
    char* cursor;
    uint32_t count;
};

extern "C" void BSTObjectArenaHeapAlloc_Deallocate(PoolHeader* pool, PoolChunk* chunk);

void BSTObjectArena_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(PoolHeader* pool)
{
    if (pool->count != 0) {
        do {
            PoolChunk* chunk = pool->head;
            pool->cursor += 0x60;
            if ((uintptr_t)pool->cursor >= (uintptr_t)chunk + 0xc000) {
                PoolChunk* next = chunk->next;
                if (chunk == pool->tail) {
                    pool->reserved = 0;
                    pool->cursor = 0;
                    pool->self = pool;
                    pool->tail = 0;
                } else {
                    pool->cursor = (char*)next;
                }
                BSTObjectArenaHeapAlloc_Deallocate(pool, chunk);
                pool->head = next;
            }
        } while (--pool->count != 0);
    }

    while (pool->head != 0) {
        PoolChunk* chunk = pool->head;
        PoolChunk* next = chunk->next;
        if (pool->head == pool->tail) {
            pool->reserved = 0;
            pool->cursor = 0;
            pool->self = pool;
            pool->tail = 0;
        } else {
            pool->cursor = (char*)next;
        }
        BSTObjectArenaHeapAlloc_Deallocate(pool, pool->head);
        pool->head = next;
    }

    pool->tail = 0;
    pool->reserved = 0;
    pool->cursor = 0;
    pool->self = pool;

    while (pool->spare != 0) {
        PoolChunk* chunk = pool->spare;
        PoolChunk* next = chunk->next;
        BSTObjectArenaHeapAlloc_Deallocate(pool, pool->spare);
        pool->spare = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x1407835c0
namespace ns_BSTSmallArray_dtor_BSFastNavmeshTriLocation {
// BSTSmallArray_dtor_BSFastNavmeshTriLocation: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_dtor_BSFastNavmeshTriLocation();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTSmallArray_dtor_BSFastNavmeshTriLocation()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_dtor_BSFastNavmeshTriLocation

// @f4 0x140783600
namespace ns_BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_dtor {
// BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray::BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSNavmeshFlagFilters_FlagCosts_4_dtor

// @f4 0x140783660
namespace ns_BSNavmeshFlagFilters_dtor {
// BSNavmeshFlagFilters_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSNavmeshFlagFilters {
    void BSNavmeshFlagFilters_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void BSNavmeshFlagFilters::BSNavmeshFlagFilters_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSNavmeshFlagFilters_dtor

// @f4 0x1407836b0
namespace ns_NavmeshSearchClosePointFilters_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArray_dtor_BSNavmesh_256(void* self);

struct NavmeshSearchClosePointFilters {
    uint8_t unk00[8];
    uint8_t unk08[0x110];
    uint32_t flags118;
    uint32_t unk11c;
    void* data120;
    uint8_t unk128[0x38];
    uint32_t TriangleFlagsFilter_FlagFilters_FlagCostsA_iSize;
    uint8_t unk164[0x14];
    BSPathingLockData* DoorFilter_spActorLockData;
};

extern "C" void NavmeshSearchClosePointFilters_dtor(NavmeshSearchClosePointFilters* self)
{
    void* rc = self->DoorFilter_spActorLockData;
    if (rc != nullptr) {
        RefCounted* obj = static_cast<RefCounted*>(rc);
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            delete reinterpret_cast<BSPathingLockData*>(obj);
        }
    }
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x118;
    void* rax;
    if ((*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) != 0) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x48) = 0;
    }
    BSTArrayBase_dtor(rbx + 0x48);
    BSTArray_dtor_BSNavmesh_256(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_NavmeshSearchClosePointFilters_dtor

// @f4 0x140783750
namespace ns_NavmeshSearchTriangleFlagFilter_dtor {
// NavmeshSearchTriangleFlagFilter_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct BSNavmeshFlagFilters {
    void* Data() { return (flags & 0x80000000) ? &FlagCostsA_ExtendedBuffer_Core_Buffer : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t FlagCostsA_ExtendedBuffer_Core_Buffer;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct NavmeshSearchTriangleFlagFilter {
    void NavmeshSearchTriangleFlagFilter_dtor();

    BSNavmeshFlagFilters allocator;  // 00
    BSTArrayBase              base;       // 48
};

void NavmeshSearchTriangleFlagFilter::NavmeshSearchTriangleFlagFilter_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_NavmeshSearchTriangleFlagFilter_dtor

// @f4 0x140783790  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_NavMeshSearchClosePoint {
// A reference-counted object; slot 0 is its deleting destructor.
struct PathingRequestClosePoint {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    PathingRequestClosePoint* object;

    SmartPointer* BSTSmartPointer_operator_assign_NavMeshSearchClosePoint(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_NavMeshSearchClosePoint(const SmartPointer& aRhs)
{
    PathingRequestClosePoint* newObject = aRhs.object;
    PathingRequestClosePoint* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_NavMeshSearchClosePoint

// @f4 0x140783980
namespace ns_AStarNode_scalar_deleting_dtor_BSFastNavmeshTriLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_scalar_deleting_dtor_BSFastNavmeshTriLocation(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_AStarNode_scalar_deleting_dtor_BSFastNavmeshTriLocation

// @f4 0x1407839d0
namespace ns_AStarSearch_scalar_deleting_dtor_BSFastNavmeshTriLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarSearch_scalar_deleting_dtor_BSFastNavmeshTriLocation(void* apArg1, int apArg2)
{
    AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(apArg1, apArg2);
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
}   // namespace ns_AStarSearch_scalar_deleting_dtor_BSFastNavmeshTriLocation

// @f4 0x140783a30
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_64 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_64(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_64

// @f4 0x140783a80
namespace ns_NavMeshSearchClosePoint_scalar_deleting_dtor {
extern "C" void* NavMeshSearchClosePoint_vftable;
extern "C" void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct NavMeshSearchClosePoint {
    void* vtable;
    uint8_t unk08[0x160];
    PathingRequestClosePoint* spCurrentRequest_pPtr;
};

extern "C" NavMeshSearchClosePoint* NavMeshSearchClosePoint_scalar_deleting_dtor(NavMeshSearchClosePoint* self, uint32_t flags)
{
    self->vtable = &NavMeshSearchClosePoint_vftable;
    uint32_t f = flags;
    void* ref = self->spCurrentRequest_pPtr;
    if (ref != nullptr) {
        long* count = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(count) == 0) {
            delete reinterpret_cast<PathingRequestClosePoint*>(ref);
        }
    }
    AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(self);
    if (f & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NavMeshSearchClosePoint_scalar_deleting_dtor

// @f4 0x140783b10  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<24> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 3 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x20
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140783b90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint {
struct Object;
struct BSFastNavmeshEdgeHandle;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct BSFastNavmeshEdgeHandle
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
};

unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(Object* apThis, BSFastNavmeshEdgeHandle* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aValue->u0;
	v2->u8 = (unsigned short)aValue->u8;
	v2->u10 = aValue->u10;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint

// @f4 0x140783c10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint {
struct Object;
struct BSFastNavmeshTriLocation;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct BSFastNavmeshTriLocation
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
};

unsigned int BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(Object* apThis, BSFastNavmeshTriLocation* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x20);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aValue->u0;
	v2->u8 = (unsigned short)aValue->u8;
	v2->u10 = aValue->u10;
	v2->u14 = aValue->u14;
	v2->u18 = aValue->u18;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint

// @f4 0x140783c90  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_BSNavmeshFlagFilters {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_BSNavmeshFlagFilters();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add_BSNavmeshFlagFilters()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_Add_BSNavmeshFlagFilters

// @f4 0x140783ce0  bspathfinding/BSNavmeshFlagFilters.h:57
namespace ns_BSNavmeshFlagFilters_AddFlag_NavMeshSearchClosePoint {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000) ? &storage : storage.heap;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7fffffff;
    }

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[N];
    } storage;
};

struct Sample {
    uint32_t id;
    float a;
    float b;
    float c;
};

struct BSNavmeshFlagFilters : BSTSmallArrayHeapAllocator<0x40>, BSTArrayBase {
    void BSNavmeshFlagFilters_AddFlag_NavMeshSearchClosePoint(uint32_t id, float a, float b, float c);
};

// Appends a sample.
void BSNavmeshFlagFilters::BSNavmeshFlagFilters_AddFlag_NavMeshSearchClosePoint(uint32_t auiFlag, float afHasCost, float afDoesntHaveCost, float afChangeCost) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    uint32_t index = AddUninitialized(functor, Capacity(), sizeof(Sample));
    Sample& sample = static_cast<Sample*>(Data())[index];
    sample.id = auiFlag;
    sample.a = afHasCost;
    sample.b = afDoesntHaveCost;
    sample.c = afChangeCost;
}
}   // namespace ns_BSNavmeshFlagFilters_AddFlag_NavMeshSearchClosePoint

// @f4 0x140783d80  bspathfinding/BSNavmeshFlagFilters.h:101
namespace ns_BSNavmeshFlagFilters_AddFlag_bool {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element
{
    uint32_t id;                // 0x00
    float x;                    // 0x04
    float y;                    // 0x08
    float z;                    // 0x0c
};

struct BSNavmeshFlagFilters : public BSTSmallArrayHeapAllocator<0x40>
{
    BSTArrayBase base;          // 0x48
    char pad4c[4];
    uint32_t uiMustHaveFlags;             // 0x50
    uint32_t uiCantHaveFlags;             // 0x54

    void BSNavmeshFlagFilters_AddFlag_bool(uint32_t id, bool setA, bool setB, float x, float y, float z);
};

void BSNavmeshFlagFilters::BSNavmeshFlagFilters_AddFlag_bool(uint32_t auiFlag, bool abMustHave, bool abCantHave, float afHasCost, float afDoesntHaveCost, float afChangeCost)
{
    if (abMustHave)
        uiMustHaveFlags |= auiFlag;
    if (abCantHave)
        uiCantHaveFlags |= auiFlag;
    if (!abMustHave && !abCantHave)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(Element));
        Element* element = &((Element*)GetData())[index];
        element->id = auiFlag;
        element->x = afHasCost;
        element->y = afDoesntHaveCost;
        element->z = afChangeCost;
    }
}
}   // namespace ns_BSNavmeshFlagFilters_AddFlag_bool

// @f4 0x140783e20  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_AddNode {


template <class T_LOCATION, class T_EDGE>
class AStarNode
{
public:
    float fCost;                     // 00
    float fHeuristic;                // 04
    T_LOCATION NodeData;             // 08
    T_EDGE ParentLink;               // 28
    unsigned __int64 iKey;           // 40
    AStarNode* pParentAStarNode;     // 48
    AStarNode** ppPrevNode;          // 50
    AStarNode* pNextNode;            // 58

    float GetFitness() const { return fHeuristic + fCost; }
};

template <class T_LOCATION, class T_EDGE>
class AStarQueue
{
public:
    enum { NUM_BUCKETS = 20 };

    float fMaxFitness;                                      // 00
    AStarNode<T_LOCATION, T_EDGE>* Buckets[NUM_BUCKETS];    // 08

    void AddNode(AStarNode<T_LOCATION, T_EDGE>* apNode);
};

// src: PC_PDB_2019 0x140783e20
template <class T_LOCATION, class T_EDGE>
void AStarQueue<T_LOCATION, T_EDGE>::AddNode(AStarNode<T_LOCATION, T_EDGE>* apNode)
{
    float fFitness = apNode->GetFitness();
    unsigned int uiBucket;
    if (fFitness >= fMaxFitness)
        uiBucket = NUM_BUCKETS - 1;
    else
        uiBucket = (unsigned int)(fFitness * (NUM_BUCKETS - 1) / fMaxFitness);

    AStarNode<T_LOCATION, T_EDGE>** ppNode = &Buckets[uiBucket];
    while (*ppNode)
    {
        if ((*ppNode)->GetFitness() >= fFitness)
            break;
        ppNode = &(*ppNode)->pNextNode;
    }

    if (*ppNode)
        (*ppNode)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppNode;
    apNode->ppPrevNode = ppNode;
    *ppNode = apNode;
}

template class AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>;
}   // namespace ns_AStarQueue_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_AddNode

// @f4 0x140783ea0  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode {
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : BSFastNavmeshTriHandle(other), Location(other.Location) {}
};

template<class T, class E>
class AStarNode {
public:
    float fCost, fHeuristic;
    T NodeData;
    E ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    AStarNode(const T& data) : fCost(0), fHeuristic(0), NodeData(data),
        iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}
};

template<class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
public:
    template<class U> T* Allocate(const U& data) {
        return new (Reserve()) T(data);
    }
};

template<class T, class E, int N>
class AStarNodeHeap {
public:
    BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena;
    AStarNode<T,E>* AllocateNode(const T& data) { return Arena.Allocate(data); }
};

template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
        Node* QLeftEntryNode(unsigned index) const { return pNodes[index]; }
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor {
        V& rValueStore;
        explicit ExtractValueFunctor(V& store) : rValueStore(store) {}
        void operator()(const V& value) { rValueStore = value; }
    };

    template<class F>
    static bool Search(const Node* root, const K& aiKey, F& functor) {
        do {
            const unsigned count = root->uiUsedEntries;
            unsigned first = 0;
            unsigned last = count;
            while (first < last) {
                unsigned middle = (last + first) >> 1;
                if (aiKey <= root->Entries[middle].QKey())
                    last = middle;
                else
                    first = middle + 1;
            }
            if (last < count && root->Entries[last].QKey() == aiKey) {
                functor(root->Entries[last].QValue());
                return true;
            }
            root = root->QLeftEntryNode(last);
        } while (root);
        return false;
    }
    template<class F>
    bool SearchAtRoot(const K& key, F& functor) const {
        return pRoot && Search(pRoot, key, functor);
    }
    bool GetAtImpl(const K& key, V& value) const {
        ExtractValueFunctor extract(value);
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const K& key, const V& value);
};

template<class K, class V, class P> class BSTHashMapTraits {
public:
    typedef K Key;
    typedef V Value;
    typedef P Policy;
};
template<class Traits> class BSTHashMapBase : public Traits, public Traits::Policy {
public:
    bool GetAt(const typename Traits::Key& key, typename Traits::Value& value) const {
        return this->GetAtImpl(key, value);
    }
    bool SetAt(const typename Traits::Key& key, const typename Traits::Value& value) {
        return this->SetAtImpl(key, value);
    }
};
template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<K,V,BSTBTreePolicy<K,V,Entry,Alloc,PageSize,Mode> > > {};

template<class T, class E> class AStarQueue {
public:
    void RemoveNode(AStarNode<T,E>* apNode) {
        if (apNode->ppPrevNode)
            *apNode->ppPrevNode = apNode->pNextNode;
        if (apNode->pNextNode)
            apNode->pNextNode->ppPrevNode = apNode->ppPrevNode;
        apNode->ppPrevNode = nullptr;
        apNode->pNextNode = nullptr;
    }
    void AddNode(AStarNode<T,E>* node);
};

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class T, class E> struct CopyConstructNodeHelper {
    AStarNodeHeap<T,E,512>& rHeap;
    const T& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<T,E,512>& heap, const T& data) : rHeap(heap), rNodeData(data) {}
    AStarNode<T,E>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

template<class FirstType, class SecondType> struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template<class T, class E, int N> class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<T,E> SearchNode;
    struct MapEntry : BSTTuple<unsigned __int64, SearchNode*> {
        unsigned __int64 QKey() const { return First; }
        SearchNode* QValue() const { return Second; }
    };
    typedef BSTBTree<unsigned __int64, SearchNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMap;
    virtual ~AStarSearch();
    AStarNodeHeap<T,E,512> NodeHeap;
    NodeMap AStarNodeMap;
    AStarQueue<T,E> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const Helper& arHelper, SearchNode*& pastarNode) {
        if (AStarNodeMap.GetAt(aiKey, pastarNode)) {
            if (afCost >= pastarNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(pastarNode);
            pastarNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }
        pastarNode = arHelper.Create();
        pastarNode->iKey = aiKey;
        pastarNode->fCost = afCost;
        AStarNodeMap.SetAt(aiKey, pastarNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const T& arNodeData, SearchNode*& arpRetNode) {
        CopyConstructNodeHelper<T,E> helper(NodeHeap, arNodeData);
        return GetOrCreateAStarNode(aiKey, afCost, helper, arpRetNode);
    }
    SearchNode* AddNode(unsigned __int64 aiKey, const T& aNodeData, float afCost, float afHeuristic);
};

// src: PC_PDB_2019 0x140783ea0
template<> AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>*
AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::AddNode(
    unsigned __int64 aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    SearchNode* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost, aNodeData, pastarNode)) {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode

// @f4 0x140784060  bspathfinding/astarsearch.h:312
namespace ns_AStarSearch_AddStartNode_NavMeshSearchClosePoint {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(Object* object, void* second, void* third, float fourth, float value);

void AStarSearch_AddStartNode_NavMeshSearchClosePoint(Object* object, void* aiKey, void* aNodeData, float afHeuristic)
{
    void* result = AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(object, aiKey, aNodeData, 0.0f, afHeuristic);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace ns_AStarSearch_AddStartNode_NavMeshSearchClosePoint

// @f4 0x140784090  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_AddStartNode_NavMeshSearchClosePoint_2 {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(Object* object, void* second, void* third, void* fourth, float value);

void AStarSearch_AddStartNode_NavMeshSearchClosePoint_2(Object* object, void* aiKey, void* aNodeData, void* afCost, float afHeuristic)
{
    void* result = AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(object, aiKey, aNodeData, afCost, afHeuristic);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace ns_AStarSearch_AddStartNode_NavMeshSearchClosePoint_2

// @f4 0x1407840d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140784110  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_AddUninitialized {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshEdgeHandleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140784150  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_AddUninitialized {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshTriLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSFastNavmeshTriLocation) */);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140784190  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSNavmeshFlagFilters {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSNavmeshFlagFilters();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSNavmeshFlagFilters()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_AddUninitialized_BSNavmeshFlagFilters

// @f4 0x1407841d0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Dest* object, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(object, 16, &apNode->unknown000[auiIndex], 16);
    object->unknown010 = apNode->unknown540[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140784220  bscore/BSTArray.h:838
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 64); }

// @f4 0x140784230  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_NavMeshSearchClosePoint_2 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriEdgeNode {
    TriEdgeNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x38];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();
};

// AStarNodeHeap<...,512>: hands out search nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeHeap : public TriEdgeNodeArena {
public:
    TriEdgeNode* BSTObjectArena_Allocate_NavMeshSearchClosePoint_2();
};

// A new, cleared node (the same code as AStarNodeHeap::AllocateNode for another search).  src: reasoned
TriEdgeNode* TriEdgeNodeHeap::BSTObjectArena_Allocate_NavMeshSearchClosePoint_2()
{
    void* memory = BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();
    return memory ? new (memory) TriEdgeNode : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_NavMeshSearchClosePoint_2

// @f4 0x140784280  bspathfinding/astarnodeheap.h:110
namespace ns_AStarNodeHeap_AllocateNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_NavMeshSearchClosePoint {
// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    const BSNavmesh* pNavMesh;
    unsigned __int16 usTriangle;
    unsigned __int16 pad0A;
    unsigned int pad0C;
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};


// AStarNode  // src: PDB 1.10.155
struct AStarNode
{
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

void* BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(void* arena);

// src: PC_PDB_2019 0x140781a10
AStarNode* AStarNodeHeap_AllocateNode_BSFastNavmeshTriLocation(void* arena, const BSFastNavmeshTriLocation* arNodeData)
{
    AStarNode* result = (AStarNode*)BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(arena);
    if (result)
    {
        result->fCost = 0.0f;
        result->fHeuristic = 0.0f;
        result->NodeData.pNavMesh = arNodeData->pNavMesh;
        result->NodeData.usTriangle = arNodeData->usTriangle;
        (&result->NodeData.Location)[0] = arNodeData->Location;
        result->iKey = 0;
        result->pParentAStarNode = nullptr;
        result->ppPrevNode = nullptr;
        result->pNextNode = nullptr;
    }
    else
    {
        result = nullptr;
    }
    return result;
}
}   // namespace ns_AStarNodeHeap_AllocateNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_NavMeshSearchClosePoint

// @f4 0x1407842f0  bspathfinding/astarnodeheap.h:93
namespace ns_AStarNodeHeap_AllocateNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_NavMeshSearchClosePoint_2 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriEdgeNode {
    TriEdgeNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x38];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();
};

// AStarNodeHeap<...,512>: hands out search nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeHeap : public TriEdgeNodeArena {
public:
    TriEdgeNode* AllocateNode();
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriEdgeNode* TriEdgeNodeHeap::AllocateNode()
{
    void* memory = BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();
    return memory ? new (memory) TriEdgeNode : 0;
}
}   // namespace ns_AStarNodeHeap_AllocateNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_NavMeshSearchClosePoint_2

// @f4 0x140784330  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_BuildNodePath_BSFastNavmeshTriLocation {
extern "C" void AStarSearch_BuildPathStart_BSFastNavmeshTriLocation(void* self);
extern "C" bool AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(void* self);
extern "C" int64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath_Struct
{
    uint8_t unk000[0x110];
    void* unk110;
    void* unk118;
    uint8_t unk120[0x8];
    void* unk128;
    void* unk130;
};

extern "C" void* AStarSearch_BuildNodePath_BSFastNavmeshTriLocation(AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath_Struct* self)
{
    AStarSearch_BuildPathStart_BSFastNavmeshTriLocation(self);
    for (;;)
    {
        if (self->unk118 == nullptr)
            break;
        if (self->unk130 != nullptr)
        {
            int64_t diff = BSPrecisionTimer_GetTimer() - (int64_t)self->unk128;
            if (diff > (int64_t)self->unk130)
                break;
        }
        if (!AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(self))
            continue;
        return self->unk110;
    }
    return nullptr;
}
}   // namespace ns_AStarSearch_BuildNodePath_BSFastNavmeshTriLocation

// @f4 0x140784390  bspathfinding/astarsearch.h:502
namespace ns_AStarSearch_BuildPathStart_BSFastNavmeshTriLocation {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode {
    char pad00[0x50];
    void* prev;
    AStarNode* next;
};

struct LocalAStarSearch {
    char pad00[0x70];
    AStarNode* buckets[20];
    AStarNode* current;
    AStarNode* start;
};

void AStarSearch_BuildPathStart_BSFastNavmeshTriLocation(LocalAStarSearch* self) {
    if (self->start) return;
    AStarNode* e = 0;
    AStarNode** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace ns_AStarSearch_BuildPathStart_BSFastNavmeshTriLocation

// @f4 0x1407845d0  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:63
namespace ns_NavmeshSearchClosePointFilters_CanCrossEdge {
class BSNavmesh;

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle, 24 bytes: the navmesh first)
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavmesh;
    char cEdgeData[0x10];
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes: the navmesh first)
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    char cTriData[0x08];
};


// src: PC_PDB_2019 (NavmeshSearchTraversalData, 88 bytes)
struct NavmeshSearchTraversalData
{
    NiPoint3 FromNodeCenter;                   // 0x00
    NiPoint3 ToNodeCenter;                     // 0x0c
    BSFastNavmeshEdgeHandle hFromTriAndEdge;   // 0x18
    BSFastNavmeshTriHandle hToTri;             // 0x30
    BSNavmeshTriangle* pFromTriangle;          // 0x40
    BSNavmeshTriangle* pToTriangle;            // 0x48
    float fCostUpToFromNode;                   // 0x50
};

BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* apNavmesh);   // the navmesh's info

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_TYPE_NONE = -1,
    EDGE_EXTRA_INFO_TYPE_PORTAL = 0,
    EDGE_EXTRA_INFO_TYPE_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN = 2,
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
};

class BSNavmeshFlagFilters
{
public:
    bool CanTraverse(unsigned int auiFromFlags, unsigned int auiToFlags, float& arfInOutCost) const;
};

// The navmesh infos of a high-level path.
class BSNavmeshInfoList
{
public:
    void* pVTable;
    BSNavmeshInfo** pInfos;     // 0x08
    uint64_t uiCapacity;        // 0x10
    uint32_t uiSize;            // 0x18

    bool Contains(const BSNavmeshInfo* apInfo) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiCount = uiSize;
        for (uint32_t i = 0; i < uiCount && uiIndex == (uint32_t)-1; ++i)
        {
            if (pInfos[i] == apInfo)
                uiIndex = i;
        }
        return uiIndex != (uint32_t)-1;
    }
};

// src: PC_PDB_2019 (NavmeshSearchHighLevelSolutionFilter, 280 bytes)
class NavmeshSearchHighLevelSolutionFilter
{
public:
    // Leaving a navmesh is allowed only into one on the high-level path.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
    {
        bool bAllowed = true;
        if (arTraversalData.hFromTriAndEdge.pNavmesh != arTraversalData.hToTri.pNavmesh)
            bAllowed = pSolution->Contains(BSNavmesh_QNavmeshInfo(arTraversalData.hToTri.pNavmesh));
        return bAllowed;
    }

    const BSNavmeshInfoList* pSolution;   // 0x00
    char cFilterData[0x110];
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter)
class NavmeshSearchTriangleFlagFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        return FlagFilters.CanTraverse(arTraversalData.pFromTriangle->ucTraversalFlags, arTraversalData.pToTriangle->ucTraversalFlags, arfInOutCost);
    }

    BSNavmeshFlagFilters FlagFilters;
    char cFilterData[0x58 - sizeof(BSNavmeshFlagFilters)];
};

// src: PC_PDB_2019 (NavmeshSearchLedgeFilter)
class NavmeshSearchLedgeFilter
{
public:
    // Ledges can only be dropped down, never climbed.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        switch (BSNavmesh::GetEdgeType(arTraversalData.hFromTriAndEdge))
        {
        case EDGE_EXTRA_INFO_TYPE_NONE:
        case EDGE_EXTRA_INFO_TYPE_PORTAL:
        case EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN:
            return true;
        default:
            return false;
        }
    }

    char cFilterData[0x08];
};

class NavmeshSearchDoorFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const;
};

// src: PC_PDB_2019 (NavmeshSearchClosePointFilters, 392 bytes)
class NavmeshSearchClosePointFilters
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x000
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;            // 0x118
    NavmeshSearchLedgeFilter LedgeFilter;                           // 0x170
    NavmeshSearchDoorFilter DoorFilter;                             // 0x178
};

// src: PC_PDB_2019 0x1407845d0
bool NavmeshSearchClosePointFilters::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    return HighLevelSolutionFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && TriangleFlagsFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && LedgeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DoorFilter.CanCrossEdge(arTraversalData, arfInOutCost);
}
}   // namespace ns_NavmeshSearchClosePointFilters_CanCrossEdge

// @f4 0x1407846b0  bspathfinding/BSNavmeshSearchFilters.h:189
namespace ns_NavmeshSearchDoorFilter_CanCrossEdge {
bool BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle(void* owner, uint16_t id, void* self, void* arg);


struct RecordData {
    char unk00[0x30];
    void* owner;
};

struct NavmeshSearchTraversalData {
    char unk00[0x38];
    uint16_t hToTri_usTriangle;
    char unk3A[0xE];
    BSNavmeshTriangle* pToTriangle;
};

struct NavmeshSearchDoorFilter {
    char unk00[0x8];
    uint8_t bCanOpenDoors;
    uint8_t IgnoreLocks;
    bool CanCrossEdge(const NavmeshSearchTraversalData& record, void* arg);
};

bool NavmeshSearchDoorFilter::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, void* arfInOutCost)
{
    if (arTraversalData.pToTriangle->ucTraversalFlags & 8) {
        if (bCanOpenDoors) {
            if (BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle(((RecordData*)&arTraversalData)->owner, arTraversalData.hToTri_usTriangle, this, arfInOutCost)) {
                return true;
            }
        }
        if (!IgnoreLocks) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NavmeshSearchDoorFilter_CanCrossEdge

// @f4 0x140784700  bspathfinding/BSNavmeshSearchFilters.h:91
namespace ns_NavmeshSearchHighLevelSolutionFilter_CanCrossEdge {
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};
struct NavmeshSearchTraversalData {
    NiPoint3 fromPoint, toPoint;
    BSFastNavmeshEdgeHandle fromEdge;
    BSFastNavmeshTriHandle toTriangle;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T, class Predicate, class Allocator, class Key>
unsigned Find(const BSTArray<T, Allocator>& array, const Key& key, unsigned start, const Predicate& equals) {
    unsigned found = UINT32_MAX;
    for (unsigned index = start; index < array.size && found == UINT32_MAX; ++index) {
        if (equals(array[index], key))
            found = index;
    }
    return found;
}
class NavmeshSearchHighLevelSolutionFilter {
    const BSScrapArray<const BSNavmeshInfo*>& path;
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& traversal, float& cost);
};
extern "C" const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* mesh);

// src: PC_PDB_2019 0x140784700
bool NavmeshSearchHighLevelSolutionFilter::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float&) {
    bool canCross = true;
    if (arTraversalData.fromEdge.mesh != arTraversalData.toTriangle.mesh) {
        const BSNavmeshInfo* destination = BSNavmesh_QNavmeshInfo(arTraversalData.toTriangle.mesh);
        canCross = Find(path, destination, 0,
            ArrayEqualFunctor<const BSNavmeshInfo*, const BSNavmeshInfo*>()) != UINT32_MAX;
    }
    return canCross;
}
}   // namespace ns_NavmeshSearchHighLevelSolutionFilter_CanCrossEdge

// @f4 0x140784760  bspathfinding/BSNavmeshSearchFilters.h:122
// Asks which state one of an object's entries is in, and answers whether it is in one of the three
// states this caller takes to mean the same thing: the entry does not apply here at all, or it is
// in the lowest state, or in the third.  Any other state is refused.  Everything the answer turns on
// comes out of the entry the object carries 0x18 into itself, and the entry is only addressed here -
// what decides the answer is the value the lookup answers with, not anything read back from a cell.
// src: no name is recoverable for this function.  The only structure in the executable that names
// this range is its own unwind entry, a run of packed four-byte relative addresses bracketing just
// these 40 bytes, so it belongs to no table of routines and is no class's member in a table; nothing
// calls it directly either, it reads no string, and it holds no table of its own.  The two types it
// names for are therefore described only as far as this function can see them.

// The entry whose state is asked for, and the object that carries it 0x18 into itself.  Neither is
// looked inside here.
struct EntryLookup;
struct EntryHolder;

// Answers with the state the entry is in, or with the negative value that stands for "this entry
// does not apply to what is being asked about".
int BSNavmesh_GetEdgeType(EntryLookup* entry);

bool NavmeshSearchLedgeFilter_CanCrossEdge(void* notConsulted, EntryHolder* holder)
{
    int state = BSNavmesh_GetEdgeType((EntryLookup*)((char*)holder + 0x18));

    return state == -1 || state == 0 || state == 2;
}

// @f4 0x1407847b0  bspathfinding/BSNavmeshFlagFilters.h:139
namespace ns_BSNavmeshFlagFilters_CanTraverse {
template<class T, unsigned N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned capacityAndLocalFlag;
    union {
        T local[N];
        T* heap;
    } storage;

    const T* data() const
    {
        return (capacityAndLocalFlag & 0x80000000u) ? storage.local : storage.heap;
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T,N>, public BSTArrayBase
{
public:
    const T& operator[](unsigned index) const { return this->data()[index]; }
};

struct BSNavmeshFlagFilters
{
    struct FlagCosts
    {
        unsigned mask;
        float withFlag, withoutFlag, transition;
    };

    BSTSmallArray<FlagCosts,4> FlagCostsA;
    unsigned uiMustHaveFlags;
    unsigned uiCantHaveFlags;
    bool CanTraverse(unsigned auiFromTriFlags, unsigned auiToTriFlags, float& arfInOutCost) const;
};

// src: PC_PDB_2019 0x1407847b0
bool BSNavmeshFlagFilters::CanTraverse(unsigned auiFromTriFlags, unsigned auiToTriFlags, float& arfInOutCost) const
{
    bool allowed = false;
    if (!(auiToTriFlags & uiCantHaveFlags) && (auiToTriFlags & uiMustHaveFlags) == uiMustHaveFlags)
    {
        const unsigned changed = auiFromTriFlags ^ auiToTriFlags;
        for (unsigned i = 0; i < FlagCostsA.size; ++i)
        {
            const FlagCosts& entry = FlagCostsA[i];
            const unsigned mask = entry.mask;
            if (changed & mask)
                arfInOutCost *= entry.transition;
            if (auiToTriFlags & mask)
                arfInOutCost *= entry.withFlag;
            else
                arfInOutCost *= entry.withoutFlag;
        }
        allowed = true;
    }
    return allowed;
}
}   // namespace ns_BSNavmeshFlagFilters_CanTraverse

// @f4 0x140784850  bspathfinding/astarsearch.h:237
namespace ns_AStarSearch_CheckSearchTimer_BSFastNavmeshTriLocation {
extern "C" uint64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool AStarSearch_CheckSearchTimer_BSFastNavmeshTriLocation(AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = BSPrecisionTimer_GetTimer();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AStarSearch_CheckSearchTimer_BSFastNavmeshTriLocation

// @f4 0x140784890  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
// BSTArray_Clear_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray {
    void BSTArray_Clear_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_Clear_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x1407848d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSNavmeshFlagFilters {
// BSTArray_Clear_BSNavmeshFlagFilters: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

struct SmallArray {
    void BSTArray_Clear_BSNavmeshFlagFilters(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray::BSTArray_Clear_BSNavmeshFlagFilters(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSNavmeshFlagFilters

// @f4 0x140784910  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSNavmesh_256 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Element {
    RefCounted* ptr;
};

struct Container {
    uint32_t flags;
    uint32_t pad04;
    Element* data;
    uint8_t unk10[0xF8];
    uint32_t count;
};

extern "C" void BSTArray_Clear_BSNavmesh_256(Container* self, uint8_t abFreeMemory)
{
    uint32_t flags = self->flags;
    Element* base = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(self) + 8);
    uint32_t isInline = flags >> 31;
    Element* data = base;
    if (isInline == 0) {
        data = reinterpret_cast<Element*>(base->ptr);
    }
    if (data != nullptr) {
        uint32_t count = self->count;
        if (isInline == 0) {
            base = reinterpret_cast<Element*>(base->ptr);
        }
        if (count != 0) {
            Element* p = base;
            for (uint32_t i = 0; i < count; ++i) {
                RefCounted* obj = p->ptr;
                if (obj != nullptr) {
                    if (_InterlockedDecrement(&obj->refCount) == 0) {
                        FUN_VTABLE_DTOR dtor =
                            reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[0]);
                        dtor(obj, 1);
                    }
                }
                ++p;
            }
        }
        if (abFreeMemory != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSNavmesh_256

// @f4 0x1407849b0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct QueueElem {
    uint64_t payload[12];
};

struct QueuePage {
    QueueElem items[512];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140784ae0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {

// A stand-in for AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> (96 bytes, the front pointer's step).  src: reasoned
struct AStarNodeBSFastNavmeshTriLocationBSFastNavmeshEdgeHandleItem {
    uint8_t bytes[0x60];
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

    // BSTObjectArena::RemoveHeadPage  // src: modding community (Buffout 4 PDB)
    void RemoveHeadPage(bool freePage);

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

// Drops the front item (it needs no destructor); past the end of the first page, removes that page.
// src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSFastNavmeshTriLocationBSFastNavmeshEdgeHandleItem, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool abFreeMemory)
{
    ++front;
    if (front >= head->items + 512) {
        RemoveHeadPage(abFreeMemory);
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140784b20  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct Node
{
    char pad000[0x540];
    Node* next;       // 0x540
};

struct Pool
{
    uint32_t count;             // 0x00
    uint32_t pad04;
    char list08[0x8];           // 0x08
    Node* head;       // 0x10
};

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Pool* pool, void* list, uint32_t* scratch, bool release);
void BSTObjectArenaHeapAlloc_Deallocate(Pool* pool, Node* node);

// Resets the pool; with release set, also frees every node in its chain.
void BSTBTreePolicy_ClearImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Pool* pool, bool release)
{
    uint32_t scratch;
    BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(pool, pool->list08, &scratch, release);
    if (release)
    {
        Node* node = pool->head;
        while (node)
        {
            Node* current = node;
            node = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(pool, current);
        }
    }
    pool->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140784c00  bspathfinding/astarsearch.h:666
namespace ns_DefaultConstructNodeHelper_Create_BSFastNavmeshTriLocation {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriEdgeNode {
    TriEdgeNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x38];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeHelper {
public:
    TriEdgeNode* Create();

    TriEdgeNodeArena* arena;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriEdgeNode* TriEdgeNodeHelper::Create()
{
    void* memory = arena->BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle();
    return memory ? new (memory) TriEdgeNode : 0;
}
}   // namespace ns_DefaultConstructNodeHelper_Create_BSFastNavmeshTriLocation

// @f4 0x140784c40  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_Deallocate

// @f4 0x140784c50  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_256_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_256_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_256_Deallocate

// @f4 0x140784c60  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_64_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_64_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_64_Deallocate

// @f4 0x140784c70  bscore/bstbtree.h:1122
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}

// @f4 0x140784cd0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSNavmesh_256 {
class NiRefObject {
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;   // 0x08
};

struct SmallArray {
    uint32_t capacity;    // 0x00: high bit = inline storage
    uint32_t pad04;
    union {
        NiRefObject** heap;
        NiRefObject* local[1];
    };                    // 0x08

    NiRefObject** GetData() { return (capacity & 0x80000000) ? local : heap; }
    void BSTArray_DestructItems_BSNavmesh_256(uint32_t index, uint32_t count);
};

void SmallArray::BSTArray_DestructItems_BSNavmesh_256(uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** p = &GetData()[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++p) {
        NiRefObject* o = *p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy(1);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSNavmesh_256

// @f4 0x140784d40  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct BTreeEntry
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode
{
    BTreeEntry entries[84];   // 000
    BTreeNode* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap
{
    uint64_t unk00;   // 00
    BTreeNode* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(const BTreeMap* map, const uint64_t& arKey, uint64_t& arValue)
{
    if (map->root)
    {
        BTreeNode* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (arKey <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == arKey)
            {
                arValue = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140784e90  bspathfinding/BSNavmesh.inl:209
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t BSNavmesh_GetKey(uint64_t arhTriangle)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arhTriangle);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(value1)->Invoke();
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arhTriangle + 0x8);
    return ((static_cast<uint32_t>(callResult1) << 16) | static_cast<uint32_t>(value4));
}

// @f4 0x140784ee0  bspathfinding/astarsearch.h:719
namespace ns_AStarSearch_GetOrCreateAStarNode_NavMeshSearchClosePoint {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_DefaultConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_GetOrCreateAStarNode_NavMeshSearchClosePoint(Entry* object, void* aiKey, void* afCost, void* arpRetNode)
{
    void* results[1];
    results[0] = &object->unknown010;
    AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_DefaultConstructNodeHelper(object, aiKey, afCost, results, arpRetNode);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_NavMeshSearchClosePoint

// @f4 0x140784f10  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_GetOrCreateAStarNode_NavMeshSearchClosePoint_2 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_CopyConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_GetOrCreateAStarNode_NavMeshSearchClosePoint_2(Entry* object, void* aiKey, void* afCost, void* arNodeData, void* arpRetNode)
{
    void* constructNodeHelper[2];
    constructNodeHelper[0] = &object->unknown010;
    constructNodeHelper[1] = arNodeData;
    AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_CopyConstructNodeHelper(object, aiKey, afCost, constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_NavMeshSearchClosePoint_2

// @f4 0x140784f80  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct Sample
{
    uint64_t first;
    uint64_t second;
};

struct SampleMetadata
{
    uint64_t value;
};

struct SampleBuffer
{
    Sample* Samples() { return reinterpret_cast<Sample*>(this); }
    const Sample* Samples() const { return reinterpret_cast<const Sample*>(this); }

    SampleMetadata* Metadata()
    {
        return reinterpret_cast<SampleMetadata*>(reinterpret_cast<uint8_t*>(this) + 0x548);
    }

    const SampleMetadata* Metadata() const
    {
        return reinterpret_cast<const SampleMetadata*>(reinterpret_cast<const uint8_t*>(this) + 0x548);
    }

    void BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(uint32_t destinationIndex, const SampleBuffer& source,
                       uint32_t sourceIndex, uint32_t count);
};

void SampleBuffer::BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(uint32_t auiDestIndex, const SampleBuffer& apSourceNode,
                               uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount)
    {
        const size_t sampleBytes = static_cast<size_t>(auiCount) * sizeof(Sample);
        memcpy_s(Samples() + auiDestIndex, sampleBytes, apSourceNode.Samples() + auiSourceIndex, sampleBytes);

        const size_t metadataBytes = static_cast<size_t>(auiCount) * sizeof(SampleMetadata);
        memcpy_s(Metadata() + auiDestIndex, metadataBytes, apSourceNode.Metadata() + auiSourceIndex, metadataBytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140785020  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* BSTObjectArenaHeapAlloc_Allocate(Container* container, uint32_t size);

Object* BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x1407852e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xc000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Queue* q, bool abFreeMemory) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140785390  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0xc000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xc000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0xc008);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x60;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140785440  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140785480  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1407854d0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2 {
struct TreeKey {
    uint64_t low;
    uint64_t high;
};

struct TreeNode {
    TreeKey keys[84];
    TreeNode* children[85];
    uint32_t keyCount;
};

struct TreeSplit {
    TreeKey key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaHeapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const TreeKey& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(Tree* tree, const TreeKey& arKey, const uint64_t& arValue) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint(tree, oldRoot, splitNeeded, split, arKey, arValue, position, false);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2

// @f4 0x1407856d0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(void* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(apNode);
    unsigned int count = auiEnd - auiStart;
    if (count != 0) {
        memmove_s(table->entries + auiStart + 1, count * sizeof(SlotEntry), table->entries + auiStart, count * sizeof(SlotEntry));
        memmove_s(table->refs + auiStart + 1, count * sizeof(void*), table->refs + auiStart, count * sizeof(void*));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle

// @f4 0x140785750  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Swap(Container* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[aiIndex1], &object->entries[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Swap

// @f4 0x140785790  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Swap {
struct Record {
    uint8_t unknown000[0x20];
};

struct RecordArray {
    uint8_t unknown000[8];
    Record* elements;
};

void BSTArrayInternal_SwapElements(Record* first, Record* second, Record* result, uint64_t size);

void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Swap(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record));
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Swap

// @f4 0x1407857d0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSFastNavmeshEdgeHandle_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_BSFastNavmeshEdgeHandle_24_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[24];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSFastNavmeshEdgeHandle_24_Swap

// @f4 0x1407857f0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSFastNavmeshTriLocation_32_Swap {
struct Record
{
    uint8_t unknown000[0x20];
};

void BSTArrayInternal_SwapElements(void* object, void* source, Record* record, uint32_t size);

void BSTArrayInternal_SwapItems_BSFastNavmeshTriLocation_32_Swap(void* apItem1, void* apItem2)
{
    Record tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSFastNavmeshTriLocation_32_Swap

// @f4 0x142a65bd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_NavMeshSearchClosePoint {
extern float DEG_1_NavMeshSearchClosePoint;
extern float DEG_15_NavMeshSearchClosePoint;

// Derives one global setting from another at startup.
void init_DEG_15_NavMeshSearchClosePoint()
{
    DEG_15_NavMeshSearchClosePoint = DEG_1_NavMeshSearchClosePoint * 15.0f;
}
}   // namespace ns_init_DEG_15_NavMeshSearchClosePoint

// @f4 0x142a65bf0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_NavMeshSearchClosePoint {
extern float DEG_TO_RAD_NavMeshSearchClosePoint;
extern float DEG_1_NavMeshSearchClosePoint;

void init_DEG_1_NavMeshSearchClosePoint()
{
    DEG_1_NavMeshSearchClosePoint = DEG_TO_RAD_NavMeshSearchClosePoint;
}
}   // namespace ns_init_DEG_1_NavMeshSearchClosePoint

// @f4 0x142a65c10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchClosePoint {
extern float DEG_15_NavMeshSearchClosePoint;
extern float fMaxAngleToConsiderForwardC_NavMeshSearchClosePoint;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchClosePoint()
{
    fMaxAngleToConsiderForwardC_NavMeshSearchClosePoint = DEG_15_NavMeshSearchClosePoint;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchClosePoint

// @f4 0x142a65c30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshSearchClosePoint {
extern float DEG_1_NavMeshSearchClosePoint;
extern float fSmallAngleS_NavMeshSearchClosePoint;

void init_Movement_Constants_fSmallAngleS_NavMeshSearchClosePoint()
{
    fSmallAngleS_NavMeshSearchClosePoint = DEG_1_NavMeshSearchClosePoint;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshSearchClosePoint

// @f4 0x142a65c50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchClosePoint {
extern float DEG_1_NavMeshSearchClosePoint;
extern float fSmallAngleSpeedS_NavMeshSearchClosePoint;

void init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchClosePoint()
{
    fSmallAngleSpeedS_NavMeshSearchClosePoint = DEG_1_NavMeshSearchClosePoint;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchClosePoint
