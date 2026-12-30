// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <string.h>
#include <atomic>
#include <stddef.h>
#include <math.h>
#include <type_traits>
#include "shared/AngleSinCos.h"
#include "shared/ArrayCount.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/LookupKey.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/AStarNode.h"
#include "shared/AStarSearchBase.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSTArrayIterator.h"
#include "fields/BSPathSmootherPOVSearch.h"
#include "types/BSPathSmootherPOVLink.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/Sphere.h"
#include "types/AngleSinCosArc.h"
#include "types/BSPathSmootherPOVNode.h"
#include "types/BSPathSmootherPOV.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/IPathSmootherRayCast.h"
#include "types/ISmoothingRayValidator.h"
#include "enums/BSContainer.h"

// @f4 0x1424cc740  bspathfinding/BSPathSmootherPOV.cpp:75
namespace ns_BSPathSmootherPOVSearch_ctor {
struct BSPathSmootherPOVSearch;

class BSNavmesh;
class ScrapHeap;
class BSPathSmootherPOV;
class IPathSmootherTracker;
struct BSPathSmootherPOVSearch
{
    void* m0; // +0x0
    uint8_t pad8[0x1a8];
    void* rRequest; // +0x1b0
    BSNavmesh* StartTriLocation_pNavMesh; // +0x1b8
    unsigned short StartTriLocation_usTriangle; // +0x1c0
    uint8_t pad1c2[0x6];
    float StartTriLocation_Location_x; // +0x1c8
    float StartTriLocation_Location_y; // +0x1cc
    float StartTriLocation_Location_z; // +0x1d0
    uint8_t pad1d4[0x4];
    BSNavmesh* GoalTriLocation_pNavMesh; // +0x1d8
    unsigned short GoalTriLocation_usTriangle; // +0x1e0
    uint8_t pad1e2[0x6];
    float GoalTriLocation_Location_x; // +0x1e8
    float GoalTriLocation_Location_y; // +0x1ec
    float GoalTriLocation_Location_z; // +0x1f0
    uint8_t pad1f4[0x4];
    void* rPreferredRayCast; // +0x1f8
    void* rRayValidator; // +0x200
    void* rNodeGenerator; // +0x208
    void* rTriangles; // +0x210
    void* rEdges; // +0x218
    void* rBadNodes; // +0x220
    ScrapHeap* LeftPOVs_pScrapHeap; // +0x228
    void* LeftPOVs_pBuffer; // +0x230
    int LeftPOVs_uiAllocSize; // +0x238
    uint8_t pad23c[0x4];
    unsigned char m240; // +0x240
    uint8_t pad241[0x7];
    ScrapHeap* RightPOVs_pScrapHeap; // +0x248
    void* RightPOVs_pBuffer; // +0x250
    int RightPOVs_uiAllocSize; // +0x258
    uint8_t pad25c[0x4];
    unsigned char m260; // +0x260
    uint8_t pad261[0x7];
    ScrapHeap* AvoidNodePOVs_pScrapHeap; // +0x268
    void* AvoidNodePOVs_pBuffer; // +0x270
    int AvoidNodePOVs_uiAllocSize; // +0x278
    uint8_t pad27c[0x4];
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    ScrapHeap* StartEdgeHelperPOVs_pScrapHeap; // +0x288
    void* StartEdgeHelperPOVs_pBuffer; // +0x290
    int StartEdgeHelperPOVs_uiAllocSize; // +0x298
    uint8_t pad29c[0x4];
    unsigned char m2a0; // +0x2a0
    uint8_t pad2a1[0x7];
    ScrapHeap* GoalEdgeHelperPOVs_pScrapHeap; // +0x2a8
    void* GoalEdgeHelperPOVs_pBuffer; // +0x2b0
    int GoalEdgeHelperPOVs_uiAllocSize; // +0x2b8
    uint8_t pad2bc[0x4];
    unsigned char m2c0; // +0x2c0
    uint8_t pad2c1[0x7];
    ScrapHeap* AvoidNodeHelpers_pScrapHeap; // +0x2c8
    void* AvoidNodeHelpers_pBuffer; // +0x2d0
    int AvoidNodeHelpers_uiAllocSize; // +0x2d8
    uint8_t pad2dc[0x4];
    unsigned char m2e0; // +0x2e0
    uint8_t pad2e1[0x7];
    BSPathSmootherPOV* pStartPov; // +0x2e8
    BSPathSmootherPOV* pGoalPov; // +0x2f0
    IPathSmootherTracker* pTracker; // +0x2f8
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char BSPathSmootherPOVSearch_vftable[];
void BSTArrayBase_ctor(void*);
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor(void*, void*, void*, void*);

void* BSPathSmootherPOVSearch_ctor(BSPathSmootherPOVSearch* apArg1, void* arRequest, void* arBadNodes, void* arTriSolution, void* arLinks, void* arPreferredRayCast, void* arRayValidator, void* arNodeGenerator)
{
    AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor(apArg1, arRequest, arBadNodes, arTriSolution);
    apArg1->rRequest = arRequest;
    apArg1->m0 = BSPathSmootherPOVSearch_vftable;
    apArg1->StartTriLocation_pNavMesh = 0;
    apArg1->StartTriLocation_usTriangle = 0xffff;
    apArg1->StartTriLocation_Location_x = NiPoint3_ZERO;
    apArg1->StartTriLocation_Location_y = NiPoint3_ZERO_y;
    (&apArg1->StartTriLocation_Location_z)[0] = NiPoint3_ZERO_z;
    apArg1->GoalTriLocation_usTriangle = 0xffff;
    apArg1->GoalTriLocation_pNavMesh = 0;
    apArg1->GoalTriLocation_Location_x = NiPoint3_ZERO;
    apArg1->GoalTriLocation_Location_y = NiPoint3_ZERO_y;
    (&apArg1->GoalTriLocation_Location_z)[0] = NiPoint3_ZERO_z;
    apArg1->rPreferredRayCast = arPreferredRayCast;
    apArg1->rTriangles = arTriSolution;
    apArg1->rRayValidator = arRayValidator;
    apArg1->rBadNodes = arBadNodes;
    apArg1->rNodeGenerator = arNodeGenerator;
    (&apArg1->rEdges)[0] = arLinks;
    apArg1->LeftPOVs_pScrapHeap = 0;
    apArg1->LeftPOVs_pBuffer = 0;
    apArg1->LeftPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m240);
    apArg1->RightPOVs_pScrapHeap = 0;
    apArg1->RightPOVs_pBuffer = 0;
    apArg1->RightPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m260);
    apArg1->AvoidNodePOVs_pScrapHeap = 0;
    apArg1->AvoidNodePOVs_pBuffer = 0;
    apArg1->AvoidNodePOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m280);
    apArg1->StartEdgeHelperPOVs_pScrapHeap = 0;
    apArg1->StartEdgeHelperPOVs_pBuffer = 0;
    apArg1->StartEdgeHelperPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m2a0);
    apArg1->GoalEdgeHelperPOVs_pScrapHeap = 0;
    apArg1->GoalEdgeHelperPOVs_pBuffer = 0;
    apArg1->GoalEdgeHelperPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m2c0);
    apArg1->AvoidNodeHelpers_pScrapHeap = 0;
    apArg1->AvoidNodeHelpers_pBuffer = 0;
    apArg1->AvoidNodeHelpers_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m2e0);
    apArg1->pStartPov = 0;
    apArg1->pGoalPov = 0;
    apArg1->pTracker = 0;
    return apArg1;
}
}   // namespace ns_BSPathSmootherPOVSearch_ctor

// @f4 0x1424cce60  bspathfinding/BSPathSmootherPOV.cpp:1021
namespace ns_BSPathSmootherPOVSearch_GetNodeConnections {
// src: PC_PDB_2019 0x1424cce60

struct BSPathSmootherPOV
{
    int32_t ePovType;   // 0x00
};


struct BSPathSmootherPOVNode
{
    BSPathSmootherPOV* pPov;   // 0x00
    char unk08[8];             // 0x08
};

template <class Node, class Link>
class AStarNode
{
public:
    float fCost;        // 0x00
    float fHeuristic;   // 0x04
    Node NodeData;      // 0x08
};

template <class T>
class BSScrapArray
{
public:
    T* data;             // 0x00
    uint32_t size;       // 0x08
    uint32_t capacity;   // 0x0c
    char unk10[16];      // 0x10
};

template <class T, int N>
class BSTSmallArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
    T inlineData[N];
};

class BSPathSmootherPOVSearch
{
public:
    virtual bool GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

private:
    bool CheckAndAddNodeConnection(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                   const BSPathSmootherPOV& aPov,
                                   BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);
    void CheckAndAddNodeConnections(const BSScrapArray<BSPathSmootherPOV*>& aPovs,
                                    const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

    char unk08[0x220];                                            // 0x08
    BSScrapArray<BSPathSmootherPOV*> LeftPOVs;                    // 0x228
    BSScrapArray<BSPathSmootherPOV*> RightPOVs;                   // 0x248
    BSScrapArray<BSPathSmootherPOV*> AvoidNodePOVs;               // 0x268
    BSScrapArray<BSPathSmootherPOV*> StartEdgeHelperPOVs;         // 0x288
    BSScrapArray<BSPathSmootherPOV*> GoalEdgeHelperPOVs;          // 0x2a8
    BSScrapArray<BSPathSmootherPOV*> AvoidNodeHelpers;            // 0x2c8
    char unk2e8[8];                                               // 0x2e8
    BSPathSmootherPOV* pGoalPov;                                  // 0x2f0
};

bool BSPathSmootherPOVSearch::GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                                 BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes)
{
    CheckAndAddNodeConnection(apNode, *pGoalPov, arRetNodes);

    int32_t ePovType = apNode->NodeData.pPov->ePovType;
    if (ePovType == 0)
    {
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 1)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 2)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(StartEdgeHelperPOVs, apNode, arRetNodes);
    }
    else
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }

    CheckAndAddNodeConnections(AvoidNodePOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(GoalEdgeHelperPOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(AvoidNodeHelpers, apNode, arRetNodes);
    return true;
}
}   // namespace ns_BSPathSmootherPOVSearch_GetNodeConnections

// @f4 0x1424ccf70  bspathfinding/BSPathSmootherPOV.cpp:1298
namespace ns_BSPathSmootherPOVSearch_IsGoalNode {
class BSPathSmootherPOVSearch;

// src: RTTI (slot 2 of BSPathSmootherPOVSearch's vtable); the function's name is not known. Answers whether the state
// record the argument points to (its pointer at +0x8) has the value 3 in its first field.
bool BSPathSmootherPOVSearch_IsGoalNode(BSPathSmootherPOVSearch* object, void** apNode)
{
    return *static_cast<int*>(apNode[1]) == 3;
}
}   // namespace ns_BSPathSmootherPOVSearch_IsGoalNode

// @f4 0x1424ccf90  bspathfinding/BSPathSmootherPOV.cpp:168
namespace ns_BSPathSmootherPOVSearch_BuildPOVList {
class BSPathSmootherPOVSearch;
void BSPathSmootherPOVSearch_AddStartPOV(void*);
void BSPathSmootherPOVSearch_AddPOVsFromTrianglePath(void*);
void BSPathSmootherPOVSearch_AddPOVsFromAvoidNodes(void*);
void BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes(void*);
void BSPathSmootherPOVSearch_AddGoalPOV(void*);
void BSPathSmootherPOVSearch_AddGoalPOVsForGoalsOnNavMeshEdge(void*);

void BSPathSmootherPOVSearch_BuildPOVList(BSPathSmootherPOVSearch* apArg1)
{
    BSPathSmootherPOVSearch_AddStartPOV(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromTrianglePath(apArg1);
    BSPathSmootherPOVSearch_AddGoalPOV(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromAvoidNodes(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes(apArg1);
    BSPathSmootherPOVSearch_AddGoalPOVsForGoalsOnNavMeshEdge(apArg1);
}
}   // namespace ns_BSPathSmootherPOVSearch_BuildPOVList

// @f4 0x1424ccfe0  bspathfinding/BSPathSmootherPOV.cpp:180
namespace ns_BSPathSmootherPOVSearch_ClearPOVList {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator(uint64_t, uint8_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSPathSmootherPOVSearch_ClearPOVList(int64_t self)

{
  uint64_t value1;
  uint64_t threadScrapHeap;

  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x228),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x248),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x268),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x288),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x2a8),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x2c8),(uint8_t)(1));
  value1 = *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pStartPov;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
  ScrapHeap_Deallocate((uint64_t)(threadScrapHeap),(uint64_t)(value1));
  value1 = *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pGoalPov;
  *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pStartPov = 0;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
  ScrapHeap_Deallocate((uint64_t)(threadScrapHeap),(uint64_t)(value1));
  *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pGoalPov = 0;
  return;
}
}   // namespace ns_BSPathSmootherPOVSearch_ClearPOVList

// @f4 0x1424cd0e0  bspathfinding/BSPathSmootherPOV.cpp:197
namespace ns_BSPathSmootherPOVSearch_AddStartPOV {
struct Object;
struct BSPathSmootherPOVSearch;
struct BSPathSmootherPOV;
struct IPathSmootherTracker;

struct Object
{
    unsigned int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x1c];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
};

struct BSPathSmootherPOVSearch
{
    uint8_t pad0[0x1c8];
    int StartTriLocation_Location_x; // +0x1c8
    int StartTriLocation_Location_y; // +0x1cc
    int StartTriLocation_Location_z; // +0x1d0
    uint8_t pad1d4[0x114];
    BSPathSmootherPOV* pStartPov; // +0x2e8
    uint8_t pad2f0[0x8];
    IPathSmootherTracker* pTracker; // +0x2f8
    void AddStartPOV();
};

struct BSPathSmootherPOV
{
    uint8_t pad0[0x4];
    int SphereData_Center_x; // +0x4
    int SphereData_Center_y; // +0x8
    int SphereData_Center_z; // +0xc
    int SphereData_fRadius; // +0x10
};

struct IPathSmootherTracker
{
    virtual void vf0();
    virtual void* AddPOV(void*);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_UpdateInitState(void*, void*);
Object* ScrapHeap_Allocate(void*, int, int);

void BSPathSmootherPOVSearch::AddStartPOV()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    Object* result3 = (Object*)(ScrapHeap_Allocate(result2, 0x40, 0x40 - 0x38));
    Object* value4;
    if (result3 != 0)
    {
        result3->m0 = 0xffffffff;
        result3->m4 = NiPoint3_ZERO;
        result3->m8 = NiPoint3_ZERO_y;
        (&result3->mc)[0] = NiPoint3_ZERO_z;
        result3->m10 = 0;
        result3->m30 = 0x3f800000;
        result3->m38 = 0;
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    pStartPov = (BSPathSmootherPOV*)value4;
    value4->m0 = 2;
    BSPathSmootherPOV* value5 = pStartPov;
    pStartPov->SphereData_Center_x = StartTriLocation_Location_x;
    value5->SphereData_Center_y = StartTriLocation_Location_y;
    value5->SphereData_Center_z = StartTriLocation_Location_z;
    pStartPov->SphereData_fRadius = 0;
    if (pTracker != 0)
    {
        pTracker->AddPOV(&pStartPov->SphereData_Center_x); return;
    }
}
}   // namespace ns_BSPathSmootherPOVSearch_AddStartPOV

// @f4 0x1424ce500  bspathfinding/BSPathSmootherPOV.cpp:212
namespace ns_BSPathSmootherPOVSearch_AddGoalPOV {
extern char     MemoryManager_Instance_cbuffer[];  // MemoryManager instance
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager init state

class ScrapHeap
{
public:
	void* Allocate(size_t aSize, size_t aAlignment) throw();
};

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}
	ScrapHeap* GetThreadScrapHeap() throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

class NiPoint3
{
public:
	NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
	float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

struct BSPathSmootherPOV
{
	BSPathSmootherPOV() : eType(0xFFFFFFFF), Position(NiPoint3_ZERO), SphereData_fRadius(0), fWeight(1.0f), pParent(0) {}

	static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(aSize, 8); }
	static void operator delete(void*) {}

	uint32_t eType;        // 00
	NiPoint3 Position;     // 04
	uint32_t SphereData_fRadius;        // 10
	uint8_t unk14[0x1C];   // 14
	float fWeight;         // 30
	uint32_t pad34;        // 34
	BSPathSmootherPOV* pParent;         // 38
};

class IPathSmootherTracker
{
public:
	virtual void Unk00();
	virtual void OnGoalPOVAdded(const NiPoint3& arPosition);  // 08
};

class BSPathSmootherPOVSearch
{
public:
	void AddGoalPOV();

	uint8_t unk000[0x1E8];
	NiPoint3 GoalPosition;                        // 1E8
	uint8_t unk1F4[0xFC];
	BSPathSmootherPOV* pGoalPOV;                  // 2F0
	IPathSmootherTracker* pListener;   // 2F8
};

// src: PC_PDB_2019 0x1424ce500
void BSPathSmootherPOVSearch::AddGoalPOV()
{
	pGoalPOV = new BSPathSmootherPOV();
	pGoalPOV->eType = 3;
	pGoalPOV->Position = GoalPosition;
	pGoalPOV->SphereData_fRadius = 0;
	if (pListener)
		pListener->OnGoalPOVAdded(pGoalPOV->Position);
}
}   // namespace ns_BSPathSmootherPOVSearch_AddGoalPOV

// @f4 0x1424cf300  bspathfinding/BSPathSmootherPOV.cpp:963
namespace ns_BSPathSmootherPOVSearch_CreatePathingNodes {
struct AngleSinCos {
    AngleSinCos(const AngleSinCos& angle) : fCos(angle.fCos), fSin(angle.fSin) {}

    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION : int {};

struct AngleSinCosArc {
    // Body of the kept constructor at 0x1424d3940.
    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION dir)
        : Start(start), End(end), Dir(dir) {}

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};







struct BSPathSmootherPOVNode {
    const BSPathSmootherPOV& uiUnknown00;  // meaning unknown
    ANGLE_DIRECTION uiUnknown08;  // meaning unknown
};

struct BSPathSmootherPOVLink {
    AngleSinCos uiUnknown00;  // meaning unknown
    AngleSinCos uiUnknown08;  // meaning unknown
    BSFastNavmeshEdgeLocation uiUnknown10;  // meaning unknown
    BSFastNavmeshEdgeLocation uiUnknown38;  // meaning unknown
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation&, const NiPoint3&);
    virtual bool GenerateNodesForArc(const AngleSinCosArc&, const BSPathSmootherPOV&,
                                     const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeLocation&) = 0;
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeLocation&) = 0;
};


template<class T, class Alloc, unsigned PageSize>
class BSTObjectArena : public Alloc {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};

template<class N, class E, unsigned Count>
class AStarNodeHeap : public BSTObjectArena<AStarNode<N, E>, BSTObjectArenaHeapAlloc, Count> {};

template<class K, class V, class Entry, class Alloc, unsigned Bytes, unsigned Flags>
class BSTBTreePolicy : public Alloc {
    struct Node;
    uint32_t uiUnknown00;  // meaning unknown
    uint32_t uiUnknown04;  // meaning unknown
    Node* uiUnknown08;  // meaning unknown
    Node* uiUnknown10;  // meaning unknown
};

template<class K, class V, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template<class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template<class K, class V, class Entry, class Alloc, unsigned Bytes, unsigned Flags>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<K, V,
    BSTBTreePolicy<K, V, Entry, Alloc, Bytes, Flags> > > {};

template<class N, class E>
class AStarQueue {
    float uiUnknown00;  // meaning unknown
    AStarNode<N, E>* uiUnknown08[20];  // meaning unknown; queue buckets
};


template<int Bytes>
class BSTSmallArrayHeapAllocator {
    uint32_t uiUnknown00;  // meaning unknown
    union {
        void* uiUnknown08;  // meaning unknown
        unsigned char ExtendedBuffer[Bytes];  // Inline element storage used when the array has no heap allocation.
    };
};

template<class T, unsigned Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};


template<class N, class E, int Connections>
class AStarSearch : public AStarSearchBase {
    typedef AStarNode<N, E> Node;
    struct MapEntry;
    AStarNodeHeap<N, E, 512> NodeHeap;
    BSTBTree<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<N, E> SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<Node*, Connections> ConnectedNodes;
    bool bIsRunningInTasklet;

public:
    virtual ~AStarSearch();
};


class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
    void CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode>& arNodes,
                            const BSScrapArray<BSPathSmootherPOVLink>& arLinks);

    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    IPathSmootherRayCast& rPreferredRayCast;
    ISmoothingRayValidator& rRayValidator;
    IPathingNodeGenerator& rNodeGenerator;
};

// src: PC_PDB_2019 0x1424cf300
void BSPathSmootherPOVSearch::CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode>& arNodes,
                                               const BSScrapArray<BSPathSmootherPOVLink>& arLinks)
{
    rNodeGenerator.AddPathingNode(arLinks[0].uiUnknown10, NiPoint3::ZERO);
    rNodeGenerator.GenerateNodesForSegment(arLinks[0].uiUnknown10, arLinks[0].uiUnknown38);
    if (arLinks.size - 1) {
        uint32_t linkIndex = 1;
        do {
            const BSPathSmootherPOVNode& node = arNodes[linkIndex];
            AngleSinCosArc arc(arLinks[linkIndex - 1].uiUnknown08, (*(const BSPathSmootherPOVLink*)(linkIndex * sizeof(BSPathSmootherPOVLink) + (uintptr_t)arLinks.data)).uiUnknown00, node.uiUnknown08);
            const BSPathSmootherPOVLink* links = &arLinks[0];
            rNodeGenerator.GenerateNodesForArc(arc, node.uiUnknown00, links[linkIndex - 1].uiUnknown38, links[linkIndex].uiUnknown10);
            rNodeGenerator.GenerateNodesForSegment(links[linkIndex].uiUnknown10, links[linkIndex].uiUnknown38);
            ++linkIndex;
        } while (linkIndex - 1 < arLinks.size - 1);
    }
    rNodeGenerator.AddPathingNode(arLinks[arLinks.size - 1].uiUnknown38, NiPoint3::ZERO);
}
}   // namespace ns_BSPathSmootherPOVSearch_CreatePathingNodes

// @f4 0x1424cf490  bspathfinding/BSPathSmootherPOV.cpp:1532
namespace NavEdges {
struct Point {
    float x, y, z;
    Point() {}
    float distanceSquared(const Point& p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return dx * dx + dy * dy + dz * dz;
    }
};
struct Mesh {
    bool BSNavmesh_GetEdgeVertices_NiPoint3(unsigned short triangle, int edge, Point& first, Point& second) const;
};
struct Edge {
    Mesh* mesh;
    unsigned short triangle;
    unsigned short flags;
    unsigned adjacency;
    int side;
    unsigned state;
    bool operator==(const Edge& other) const {
        return mesh == other.mesh && triangle == other.triangle && side == other.side;
    }
};
struct EdgeList {
    void* allocator;
    Edge* data;
    unsigned capacity, allocationState, count;
    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(const Edge& edge);
    void AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(const Edge& edge);
    void addUnique(const Edge& edge) {
        int index = -1;
        unsigned size = count;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if (data[i] == edge)
                index = i;
        if (index == -1)
            BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(edge);
    }
};
struct Obstacle {
    unsigned type;
    Point center;
    float radius;
};
struct Agent {
    char movement[0xc0];
    float radius;
};
struct Query {
    char searchState[0x1b0];
    Agent* agent;
    char pathState[0x60];
    EdgeList* edges;
    EdgeList* selected;
    char obstacleState[0x48];
    Obstacle** obstacles;
    unsigned capacity, allocationState, obstacleCount;
};
bool BSPathSmootherPOVSearch_AddIntersectingPOVsAsBadNodes(Query* query) {
    bool selected = false;
    float diameter = query->agent->radius * 2.0f;
    float limit = diameter * diameter;
    for (unsigned i = 0; i < query->edges->count; ++i) {
        Point a, b;
        query->edges->data[i].mesh->BSNavmesh_GetEdgeVertices_NiPoint3(
            query->edges->data[i].triangle, query->edges->data[i].side, a, b);
        if (!(a.distanceSquared(b) >= limit)) {
            query->selected->addUnique(query->edges->data[i]);
            selected = true;
        } else {
            bool inside = false;
            for (unsigned j = 0; !inside && j < query->obstacleCount; ++j) {
                const Obstacle* obstacle = query->obstacles[j];
                if (obstacle->type == 5) {
                    float reach = query->agent->radius + obstacle->radius;
                    float radiusSquared = reach * reach;
                    if (!(a.distanceSquared(obstacle->center) >= radiusSquared) &&
                        !(b.distanceSquared(obstacle->center) >= radiusSquared)) {
                        query->selected->AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(query->edges->data[i]);
                        selected = true;
                        inside = true;
                    }
                }
            }
        }
    }
    return selected;
}
}

// @f4 0x1424cff50  bspathfinding/BSPathSmootherPOV.cpp:1003
void BSPathSmootherPOVSearch_CheckAndAddNodeConnection(uint64_t, uint64_t, uint64_t, uint64_t);

void BSPathSmootherPOVSearch_CheckAndAddNodeConnections(uint64_t self,int64_t arArray,int64_t apNode,uint64_t arRetNodes)

{

  int64_t value1;

  int64_t index;

  uint64_t value3;

  if (*(uint32_t *)(arArray + 0x18) != 0) {

    value3 = (uint64_t)*(uint32_t *)(arArray + 0x18);

    index = 0;

    do {

      value1 = *(int64_t *)(index + *(int64_t *)(arArray + 8));

      if ((value1 != 0) && (value1 != *(int64_t *)(apNode + 8))) {

        BSPathSmootherPOVSearch_CheckAndAddNodeConnection((uint64_t)(self),(uint64_t)(apNode),(uint64_t)(value1),(uint64_t)(arRetNodes));

      }

      index = index + 8;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}

// @f4 0x1424d1540  bspathfinding/BSPathSmootherPOV.cpp:1089
namespace ns_FindValidTangents {
// src: PC_PDB_2019, direction argument to ComputeTangentPoints
enum ANGLE_DIRECTION
{
    kLeft,
    kRight
};


// src: PC_PDB_2019, sine and cosine components of a planar angle
struct AngleSinCos
{
    float sine;
    float cosine;

    // src: reasoned from the sine and cosine of the angle
    void Set(float newSine, float newCosine)
    {
        sine = newSine;
        cosine = newCosine;
    }
};

// src: PC_PDB_2019, fields used for tangent selection
struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        kStart = 0,
        kSphere = 1,
        kCorner = 2,
        kPortal = 3,
        kStartCorner = 8,
        kGoalPortal = 9
    };

    // src: reasoned from the point types requiring an entry turn test
    bool IsCircle() const
    {
        return eType == kStart || eType == kSphere;
    }

    // src: reasoned from the direct corner traversal
    bool IsCorner() const
    {
        return eType == kCorner;
    }

    POV_TYPE eType;
    Sphere SphereData;
};

// src: PC_PDB_2019
struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

// src: PC_PDB_2019, angular fields of a link
struct BSPathSmootherPOVLink
{
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
};

// src: PC_PDB_2019 0x1424c8ce0
class BSNavmeshMath
{
public:
    // src: reasoned from the tangent directions, angles, and side indices
    struct CCTResult
    {
        unsigned int side;
        float directionX;
        float directionY;
        AngleSinCos angle;
    };

    struct CCTResults
    {
        unsigned int count;
        CCTResult tangents[2];
    };

    static int ComputeTangentPoints(const Sphere& from, const Sphere& to, ANGLE_DIRECTION direction, CCTResults& results);
};

extern const AngleSinCos AngleSinCos_AngleSinCosPI2;

namespace
{
    // src: PC_PDB_2019, output layout of FindValidTangents
    struct BSPathSmootherPOVTangent
    {
        float directionX;
        float directionY;
        AngleSinCos angle;
        unsigned int side;

        // src: reasoned from the start direction of the traversal
        void SetDirection(float x, float y)
        {
            directionX = x;
            directionY = y;
        }
    };

    // src: reasoned from the sine and cosine of the relative turn
    inline unsigned int GetTurnQuadrant(float directionX, float directionY, float sine, float cosine,
        ANGLE_DIRECTION direction)
    {
        float dot = directionX * sine + directionY * cosine;
        float cross = directionY * sine - directionX * cosine;
        unsigned int quadrant = 0;
        if (!(cross >= 0.0f))
            quadrant = 3;
        if (!(dot >= 0.0f))
            quadrant ^= 1;
        if (direction == kRight)
            quadrant -= 2;
        return quadrant;
    }

    // src: PC_PDB_2019 0x1424d1540
    unsigned int FindValidTangents(const BSPathSmootherPOVNode& arParentPOVNode,
        const BSPathSmootherPOVLink& arParentPOVLink, const BSPathSmootherPOV& arThisPOV,
        BSPathSmootherPOVTangent* const apOutTraversals)
    {
        unsigned int validCount = 0;
        if ((arParentPOVNode.rPOV.IsCorner() ||
                arParentPOVNode.rPOV.eType == BSPathSmootherPOV::kStartCorner) &&
            (arThisPOV.eType == BSPathSmootherPOV::kPortal ||
                arThisPOV.eType == BSPathSmootherPOV::kGoalPortal))
        {
            validCount = 1;
            apOutTraversals[0].SetDirection(0.0f, 1.0f);
            apOutTraversals[0].angle.sine = 0.0f;
            apOutTraversals[0].angle.cosine = 1.0f;
            apOutTraversals[0].side = 0;
        }
        else
        {
            BSNavmeshMath::CCTResults tangentResults;
            unsigned int count = BSNavmeshMath::ComputeTangentPoints(
                arParentPOVNode.rPOV.SphereData, arThisPOV.SphereData, arParentPOVNode.eDir, tangentResults);
            for (const BSNavmeshMath::CCTResult* tangent = tangentResults.tangents; count >= 1; ++tangent, --count)
            {
                const AngleSinCos& entry = arParentPOVNode.rPOV.IsCorner()
                    ? AngleSinCos_AngleSinCosPI2
                    : arParentPOVLink.EntryAngle;
                float sine = entry.sine;
                float cosine = entry.cosine;
                float directionX = tangent->directionX;
                float directionY = tangent->directionY;

                if (!arParentPOVNode.rPOV.IsCircle() ||
                    GetTurnQuadrant(directionX, directionY, sine, cosine, arParentPOVNode.eDir) <= 1)
                {
                    BSPathSmootherPOVTangent& out = apOutTraversals[validCount++];
                    out.SetDirection(directionX, directionY);
                    out.angle.Set(tangent->angle.sine, tangent->angle.cosine);
                    out.side = tangent->side;
                }
            }
        }
        return validCount;
    }
}
}   // namespace ns_FindValidTangents

// @f4 0x1424d1800  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1424d1800
class BSScrapArrayAllocator { };

struct BSFastNavmeshTriHandle {
    uint64_t surfaceId;
    uint16_t vertexIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

template <class T, class Allocator>
struct BSTArray : Allocator {
    void* unk0;
    T* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase entries;

    unsigned int Add(const T& value);
};

// Real name: AddUnique<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>
// src: PC_PDB_2019 0x1424d1800
unsigned int AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           BSFastNavmeshEdgeHandle const& arValue) {
    unsigned int index = 0xFFFFFFFF;
    unsigned int count = arArray.entries.size;
    for (unsigned int i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (arArray.data[i].surfaceId == arValue.surfaceId &&
            arArray.data[i].vertexIndex == arValue.vertexIndex &&
            arArray.data[i].iEdgeIndex == arValue.iEdgeIndex)
            index = i;
    }
    unsigned int result = index;
    if (result == 0xFFFFFFFF)
        result = arArray.Add(arValue);
    return result;
}
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator

// @f4 0x1424d1880  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_BSPathSmootherPOVNode {
struct BSPathSmootherPOV
{
    unsigned __int64 unk00;
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_NONE = 0
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV)
        , eDir(arOther.eDir)
    {
    }

    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

struct BSPathSmootherPOVLink
{
    unsigned __int64 unk00[12];
};

template <class Node, class Link>
class AStarNode
{
public:
    AStarNode(const Node& arNodeData)
        : fCost(0.0f)
        , fHeuristic(0.0f)
        , NodeData(arNodeData)
        , iKey(0)
        , pParentAStarNode(nullptr)
        , ppPrevNode(nullptr)
        , pNextNode(nullptr)
    {
    }

    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc
{
private:
    struct Page
    {
        Page* pNext;
        unsigned __int64 unk08;
    };

    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    template <class U>
    T* Allocate(const U& arU0);
};

// src: PC_PDB_2019 0x1424d1880
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate(const U& arU0)
{
    return new (Reserve()) T(arU0);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace ns_BSTObjectArena_Allocate_BSPathSmootherPOVNode

// @f4 0x1424d1960  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_AngleSinCosArc {
class ScrapHeap;

enum ANGLE_DIRECTION : int;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef int ArcOrder(const AngleSinCosArc&, const AngleSinCosArc&);

template <>
// src: PC_PDB_2019 0x1424d1960
unsigned ArrayPartitionRecursive<AngleSinCosArc, ArcOrder, BSScrapArrayAllocator>(BSTArray<AngleSinCosArc, BSScrapArrayAllocator>& arArray,
                                 ArcOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const AngleSinCosArc& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(AngleSinCosArc)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_AngleSinCosArc

// @f4 0x1424d1a50  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_AngleSinCosArc {
uint32_t ArrayPartitionRecursive_AngleSinCosArc(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_AngleSinCosArc(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_AngleSinCosArc(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_AngleSinCosArc(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_AngleSinCosArc

// @f4 0x1424d1ae0  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator {
void BSTArrayInternal_SwapElements(uint64_t, uint64_t, uint64_t, uint64_t);

void ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator(int64_t arArray,uint32_t auiStart,uint32_t auiEnd)

{

  uint8_t value1 [96];

  if (auiStart < auiEnd) {

    do {

      BSTArrayInternal_SwapElements((uint64_t)((uint64_t)auiStart * 0x60 + *(int64_t *)(arArray + 8)),(uint64_t)(

                    (uint64_t)auiEnd * 0x60 + *(int64_t *)(arArray + 8)),(uint64_t)(value1),(uint64_t)(0x60));

      auiStart = auiStart + 1;

      auiEnd = auiEnd - 1;

    } while (auiStart < auiEnd);

  }

  return;

}
}   // namespace ns_ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator

// @f4 0x1424d1b50  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSPathSmootherPOVNode_BSScrapArrayAllocator {
struct Entry16 {
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray {
    BSTArrayBase base;
    BSTArrayHeapAllocator allocator;
};

void BSTArrayInternal_SwapElements(void* dest, void* src, void* temp, uint32_t size);

void ArrayReverse_BSPathSmootherPOVNode_BSScrapArrayAllocator(EntryArray* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    uint32_t i = auiStart;
    uint32_t j = auiEnd;
    do {
        Entry16 temp;
        BSTArrayInternal_SwapElements(
            static_cast<char*>(arArray->allocator.data) + (uint64_t)i * 16,
            static_cast<char*>(arArray->allocator.data) + (uint64_t)j * 16,
            &temp,
            sizeof(Entry16));
        ++i;
        --j;
    } while (i < j);
}
}   // namespace ns_ArrayReverse_BSPathSmootherPOVNode_BSScrapArrayAllocator

// @f4 0x1424d1bb0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator {
// src: reasoned name unknown; kept as the placeholder.

class ScrapHeap
{
public:
    void Deallocate(void* p);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;   // the engine memory manager
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialisation state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// A scrap-heap array of scrap-heap blocks.
struct BlockArray : BSScrapArrayAllocator, BSTArrayBase
{
    void** begin() { return size == 0 ? 0 : (void**)data; }
    void** end() { return size == 0 ? 0 : (void**)data + size; }

    void ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator(bool freeMemory);
};

void BlockArray::ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator(bool abFreeMemory)
{
    for (void* block : *this)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Deallocate(block);
    }
    if (data)
    {
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator

// @f4 0x1424d1c80  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSPathSmootherPOVNode {
// Applies one removal step through the shared array helper.  src: reasoned name
extern "C" void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(void* self, void* entry, void* arg, bool flag);

// Releases one list node through the memory manager.  src: reasoned name
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

// One node of the list: the link to the next node is far into the record.
// src: reasoned name
struct ListNode
{
    uint8_t unknown000[0x540];  // 0x000
    ListNode* next;             // 0x540
};

// The object cleared here.  src: reasoned name
struct ClearTarget
{
    uint32_t count;        // 0x00
    uint8_t unknown004[0x04];
    uint64_t item;         // 0x08
    ListNode* head;        // 0x10
};

// Clears the entry and, when asked, releases every node of the list.
// src: reasoned name
void BSTBTreePolicy_ClearEachImpl_BSPathSmootherPOVNode(ClearTarget* self, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(self, &self->item, arFunctor, abFreeMemory);

    if (abFreeMemory) {
        ListNode* node = self->head;
        while (node != NULL) {
            ListNode* current = node;
            node = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, current);
        }
    }

    self->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSPathSmootherPOVNode

// @f4 0x1424d1ce0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode {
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

void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(TreePool* pool, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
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
				BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(pool, child, arFunctor, abFreeMemory);
				++child;
			} while (--count);
			BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(pool, child, arFunctor, abFreeMemory);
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
}   // namespace ns_BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode

// @f4 0x1424d1e70  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathSmootherPOVLink {
class BSNavmeshInfo;
class ScrapHeap;

struct MeshTriangle {
    BSNavmeshInfo *mesh;
    unsigned short triangle;
    MeshTriangle(const MeshTriangle &src) : mesh(src.mesh), triangle(src.triangle) {}
};

struct TriangleReference {
    MeshTriangle location;
    unsigned edge;
};

struct PathPosition {
    float x;
    float y;
    float z;
    PathPosition(const PathPosition &src) : x(src.x), y(src.y), z(src.z) {}
};

struct BSFastNavmeshEdgeLocation {
    TriangleReference triangle;
    PathPosition Location;
};

struct BSPathSmootherPOVLink {
    PathPosition ExitAngle;
    unsigned EntryAngle_fSin;
    BSFastNavmeshEdgeLocation ExitLocation;
    BSFastNavmeshEdgeLocation EntryLocation;
};

struct PathSegmentStorage {
    ScrapHeap *heap;
    BSPathSmootherPOVLink *entries;
};

void BSTArray_ConstructItems_BSPathSmootherPOVLink(PathSegmentStorage *storage, unsigned int aiStartIndex, unsigned int aiCount,
                   const BSPathSmootherPOVLink &aP0) {
    BSPathSmootherPOVLink *dest = storage->entries + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++dest)
        new (dest) BSPathSmootherPOVLink(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSPathSmootherPOVLink

// @f4 0x1424d21e0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_AngleSinCosArc {
class ScrapHeap;

struct AngleSinCos {
    float fCos, fSin;
    AngleSinCos(const AngleSinCos& rhs) : fCos(rhs.fCos), fSin(rhs.fSin) {}
};
enum ANGLE_DIRECTION : int;
struct AngleSinCosArc {
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION dir)
        : Start(start), End(end), Dir(dir) {}
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q, class R> void ConstructItems(unsigned, unsigned, P, Q, R);
};

typedef BSTArray<AngleSinCosArc, BSScrapArrayAllocator> ArcArray;

template<> template<>
// src: PC_PDB_2019 0x1424d21e0
void ArcArray::ConstructItems(unsigned aiStartIndex, unsigned aiCount,
                              AngleSinCos aP0, AngleSinCos aP1, ANGLE_DIRECTION aP2) {
    AngleSinCosArc* next = static_cast<AngleSinCosArc*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AngleSinCosArc(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_AngleSinCosArc

// @f4 0x1424d2370  bscore/bstarrayalg.h:197
// An array of pointer-sized items held after an 8-byte header:
// data +8, capacity +0x10, size +0x18.
struct PtrArray {
    void* unk00;
    void** data;       // +0x08
    uint32_t capacity; // +0x10
    uint32_t pad14;
    uint32_t size;     // +0x18
    int Find_BSNavmesh_BSScrapArrayAllocator(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::Find_BSNavmesh_BSScrapArrayAllocator(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (data[i] == item)
            result = i;
    }
    return result;
}

// @f4 0x1424d23c0  bscore/bstarrayalg.h:220
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BSNavmesh_BSScrapArrayAllocator_BSNavmesh(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}

// @f4 0x1424d2410  bscore/bstarrayalg.h:197
namespace ns_Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor_BSScrapArrayAllocator {
struct BSFastNavmeshEdgeHandle
{
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    uint32_t unk14;
};

struct EntryArray
{
    uint64_t unk00;
    BSFastNavmeshEdgeHandle* items;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

uint32_t Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor_BSScrapArrayAllocator(EntryArray* arArray, const BSFastNavmeshEdgeHandle* arValue, uint32_t aiStartIndex)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t index = aiStartIndex;
    while (index < arArray->size && found == 0xFFFFFFFF)
    {
        const BSFastNavmeshEdgeHandle* item = &arArray->items[index];
        if (item->pNavMesh == arValue->pNavMesh &&
            item->usTriangle == arValue->usTriangle &&
            item->iEdgeIndex == arValue->iEdgeIndex)
        {
            found = index;
        }
        ++index;
    }
    return found;
}
}   // namespace ns_Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x1424d2470  bscore/bstarrayalg.h:220
// 24-byte record addressed by the array; only the first three fields take part
// in the equality test performed here.
struct SearchRecord {
    uint64_t mField00;
    uint16_t mField08;
    uint32_t mField0c;
    uint32_t mField10;
    uint32_t mField14;
};

struct SearchKey {
    uint64_t mField00;
    uint16_t mField08;
    uint32_t mField0c;
    uint32_t mField10;
};

class RecordArray {
public:
    int Find_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_BSTArray(const SearchKey* key) const;

private:
    void* mUnk00;
    SearchRecord* mData;
    uint32_t mUnk10;
    uint32_t mUnk14;
    uint32_t mCount;
};

int RecordArray::Find_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_BSTArray(const SearchKey* key) const
{
    int index = -1;
    for (uint32_t i = 0; i < mCount; ++i) {
        if (index != -1)
            break;
        const SearchRecord* rec = &mData[i];
        if (rec->mField00 == key->mField00 &&
            rec->mField08 == key->mField08 &&
            rec->mField10 == key->mField10)
            index = static_cast<int>(i);
    }
    return index;
}

// @f4 0x1424d24d0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BSPathSmootherPOV {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

class ScrapHeap;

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

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class ScrapHeap {
public:
    void Deallocate(void* pBlock);
};


namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

// A point of view along a smoothed path, kept on the thread's scrap heap.  src: PC_PDB_2019 (class name)
struct BSPathSmootherPOV {
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pvMem); }
};

// src: PC_PDB_2019 0x1424d24d0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSPathSmootherPOV>&);
}   // namespace ns_BSTArray_ForEach_BSPathSmootherPOV

// @f4 0x1424d2560  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper {
// src: PC_PDB_2019 0x1424d2560

enum CREATE_ASTARNODE_RESULT {
    CREATE_ASTARNODE_RESULT_CREATED = 0,
    CREATE_ASTARNODE_RESULT_UPDATED = 1,
    CREATE_ASTARNODE_RESULT_OLD_BETTER = 2
};

struct BSPathSmootherPOVNode {
    void* rPOV;
    unsigned int eDir;
};

struct Node {
    float fCost;
    float fHeuristic;
    BSPathSmootherPOVNode nodeData;
    char pad[0x60];
    unsigned __int64 iKey;
    Node* pParent;
    Node** ppPrev;
    Node* pNext;
};

struct Helper {
    void* arena;
    BSPathSmootherPOVNode* rNodeData;
};

struct Search {
    char pad[0x50];
    void* map;
};

bool BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode(void* map, unsigned __int64 const& key, Node*& out);
Node* BSTObjectArena_Reserve_BSPathSmootherPOVNode(void* arena);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(void* map, unsigned __int64 const& key, Node* const& out);

CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(
    Search* self,
    unsigned __int64 aiKey,
    float afCost,
    Helper const& arHelper,
    Node*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT result;
    if (BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode(&self->map, aiKey, arpRetNode)) {
        Node* node = arpRetNode;
        if (afCost >= node->fCost) {
            result = CREATE_ASTARNODE_RESULT_OLD_BETTER;
            goto done;
        }
        if (node->ppPrev)
            *node->ppPrev = node->pNext;
        if (node->pNext)
            node->pNext->ppPrev = node->ppPrev;
        node->ppPrev = 0;
        node->pNext = 0;
        arpRetNode->fCost = afCost;
        result = CREATE_ASTARNODE_RESULT_UPDATED;
        goto done;
    }

    BSPathSmootherPOVNode const* pData = arHelper.rNodeData;
    Node* zeroNode = 0;
    Node* node = BSTObjectArena_Reserve_BSPathSmootherPOVNode(arHelper.arena);
    if (node) {
        node->fCost = 0.0f;
        node->fHeuristic = 0.0f;
        node->nodeData.rPOV = pData->rPOV;
        unsigned int* pValue = &node->nodeData.eDir;
        *pValue = pData->eDir;
        node->iKey = 0;
        node->pParent = 0;
        node->ppPrev = 0;
        node->pNext = 0;
    } else {
        node = zeroNode;
    }
    arpRetNode = node;
    node->iKey = aiKey;
    arpRetNode->fCost = afCost;
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(&self->map, aiKey, arpRetNode);
    result = CREATE_ASTARNODE_RESULT_CREATED;
done:
    return result;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper

// @f4 0x1424d2680  bspathfinding/astarsearch.h:450
namespace ns_AStarSearch_GetPathToNode_BSPathSmootherPOVNode {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

const uint32_t kUnknown_Reserve = 0x20;

// A BSScrapArray of items of the given size.
template <class T>
struct Unknown_Array {
    T* Data() const { return static_cast<T*>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t needed = base.size + count;
        if (needed > allocator.capacity) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &allocator;
            BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, needed, sizeof(T));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        }
    }

    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return index;
    }

    void Push(const T& item)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xffffffff) {
            new (&Data()[index]) T(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The key of a node.
struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& other) : unk00(other.unk00), unk08(other.unk08) {}

    void* unk00;
    uint32_t unk08;
};

// The value of a node (0x60 bytes).
struct BSPathSmootherPOVLink {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t ExitLocation_pNavMesh;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t EntryLocation_pNavMesh;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// A node of a singly linked list.
struct Unknown_Node {
    uint64_t unk00;
    BSPathSmootherPOVNode key;
    BSPathSmootherPOVLink value;
    uint64_t unk78;
    Unknown_Node* next;
};

typedef Unknown_Array<BSPathSmootherPOVNode> Unknown_Keys;
typedef Unknown_Array<BSPathSmootherPOVLink> Unknown_Values;

void BSTArray_ConstructItems_BSPathSmootherPOVLink(Unknown_Values* values, uint32_t index, uint32_t count, const BSPathSmootherPOVLink* source);
void Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator(Unknown_Keys* keys);
void ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator(Unknown_Values* values, uint32_t first, uint32_t last);

class Unknown {
public:
    void AStarSearch_GetPathToNode_BSPathSmootherPOVNode(Unknown_Node* node, Unknown_Keys* keys, Unknown_Values* values);
};

// Copies the keys and values of the list starting at node into the two arrays, then sorts them.
void Unknown::AStarSearch_GetPathToNode_BSPathSmootherPOVNode(Unknown_Node* apFinalNode, Unknown_Keys* arReturnArray, Unknown_Values* arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray->Clear();
        arReturnLinkArray->Clear();
        arReturnArray->Reserve(kUnknown_Reserve);
        arReturnLinkArray->Reserve(kUnknown_Reserve);
        while (apFinalNode->next) {
            arReturnArray->Push(apFinalNode->key);
            uint32_t index = arReturnLinkArray->AddUninitialized();
            if (index != 0xffffffff) {
                BSTArray_ConstructItems_BSPathSmootherPOVLink(arReturnLinkArray, index, 1, &apFinalNode->value);
            }
            apFinalNode = apFinalNode->next;
        }
        arReturnArray->Push(apFinalNode->key);
        Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator(arReturnArray);
        uint32_t count = arReturnLinkArray->base.size;
        if (count > 1) {
            ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator(arReturnLinkArray, 0, count - 1);
        }
    }
}
}   // namespace ns_AStarSearch_GetPathToNode_BSPathSmootherPOVNode

// @f4 0x1424d2880  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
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
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_BSPathSmootherPOVNode(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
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
    bool success = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(tree, apNode->children[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.entry.key = arKey;
    accum.entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(apNode, last, count);
    putEntry(apNode, last, accum);
    apNode->count = count + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_BSPathSmootherPOVNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(&arAccum, apNode, 41);
      BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(apNode, last, 41);
      putEntry(apNode, last, accum);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), apNode->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               apNode->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(&arAccum, apNode, 42);
        BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(right, 0, apNode, 43, distance - 1);
        putEntry(right, distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 42)
        BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(right, index, apNode, 42 + index, 42 - index);
    }
    apNode->count = 42;
    right->count = 42;
    right->children[0] = arAccum.right;
    arAccum.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV

// @f4 0x1424d2bb0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2 {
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

bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(Pool* pool, Block** arpNode, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    Block* base = *arpNode;
    Result accum;
    accum.third = 0;
    int count = 0;
    Item pvhid;
    pvhid.value = arPreviousValue;
    pvhid.count = 1;
    bool found = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(pool, base, &count, &accum, arKey, arValue, &pvhid, abRequireUnique);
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
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2

// @f4 0x1424d2ca0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode {
// BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2. The pool and its pages
// are private stand-ins in own words (the page layout as BSTBTreePolicy_MoveToNode_ParentSpaceNode copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(this, &current, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode

// @f4 0x1424d2d50  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_AngleSinCosArc {
uint32_t ArrayPartitionRecursive_AngleSinCosArc(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_AngleSinCosArc(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_AngleSinCosArc(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_AngleSinCosArc(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_AngleSinCosArc(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_AngleSinCosArc(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_AngleSinCosArc

// @f4 0x1424d2df0  bscore/bstarrayalg.inl:415
namespace ns_Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator {
void BSTArrayInternal_SwapElements(void* a, void* b, void* tmp, unsigned long long size);

struct Elem { char b[16]; };
struct Arr {
    char pad0[8];
    Elem* data;
    char pad10[8];
    unsigned int count;

    void Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator();
};

void Arr::Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator()
{
    unsigned int n = count;
    if (n > 1) {
        unsigned int lo = 0;
        unsigned int hi = n - 1;
        while (lo < hi) {
            char tmp[16];
            BSTArrayInternal_SwapElements(&data[lo], &data[hi], tmp, 16);
            ++lo;
            --hi;
        }
    }
}
}   // namespace ns_Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator

// @f4 0x1424d2e50  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSPathSmootherPOVNode {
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

// src: PC_PDB_2019 0x1424d2e50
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
}   // namespace ns_BSTBTreePolicy_Search_BSPathSmootherPOVNode

// @f4 0x1424d2ef0  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_Search_BSPathSmootherPOVNode {
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;

namespace BSPathManagerUtils
{
	bool QIsTaskletThread();
}


template <class Node, class Link, int N> class AStarSearch
{
public:
	virtual ~AStarSearch();

	template <class Alloc> bool Search(BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray,
		bool abReturnBestPathIfFailed);

	AStarNode<Node, Link>* BuildNodePath();
	template <class Alloc> void GetPathToNode(const AStarNode<Node, Link>* apNode, BSTArray<Node, Alloc>& aReturnArray,
		BSTArray<Link, Alloc>& aReturnLinkArray);

	char pad008[0x110 - 0x8];
	AStarNode<Node, Link>* pBestNodeSoFar;
	AStarNode<Node, Link>* pLastSearchedNode;
	char pad120[0x1a8 - 0x120];
	bool bIsRunningInTasklet;
};

// src: PC_PDB_2019 0x1424d2ef0 (BSPathfinding/BSPathSmootherPOV.cpp)
template <class Node, class Link, int N> template <class Alloc> bool AStarSearch<Node, Link, N>::Search(
	BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray, bool abReturnBestPathIfFailed)
{
	bIsRunningInTasklet = BSPathManagerUtils::QIsTaskletThread();
	AStarNode<Node, Link>* pNode = BuildNodePath();
	abReturnBestPathIfFailed = pNode ? true : (abReturnBestPathIfFailed ? (pNode = pBestNodeSoFar, false) : false);
	if (pNode && !pLastSearchedNode)
		GetPathToNode(pNode, aReturnArray, aReturnLinkArray);
	return abReturnBestPathIfFailed;
}

template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::Search<BSScrapArrayAllocator>(
	BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>& aReturnArray,
	BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>& aReturnLinkArray, bool abReturnBestPathIfFailed);
}   // namespace ns_AStarSearch_Search_BSPathSmootherPOVNode

// @f4 0x1424d2f90  bscore/bstbtree.h:251
void* BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(void* object, void* first, void* second, void* third, bool flag);

// Calls BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode with every argument passed through and the flag cleared.
void* BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(void* object, void* first, void* second, void* third)
{
    return BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(object, first, second, third, false);
}

// @f4 0x1424d3000  bspathfinding/astarqueue.h:77
// Sets the first float to -1 and clears the 0xA0 bytes after it (from +0x8); returns the object.
char* AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_ctor(char* object)
{
    *reinterpret_cast<float*>(object) = -1.0f;
    memset(object + 8, 0, 0xA0);
    return object;
}

// @f4 0x1424d3030  bspathfinding/astarsearch.h:281
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor {
// The shared header's own switch: it declares the array base's constructor, which the game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424d3030 (function name)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)


// src: PDB 1.10.155 (members, Initialize with the body of the game's own copy 0x14000e110); the buffer union is not
// used here
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    uint64_t unknown008[0x1];
};

// src: PDB 1.10.155 (the buffer union, the constructor with the body of the game's own copy 0x14000d360); the union's
// byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, the constructor with the body of the game's own copy 0x14000d3e0)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base)
class AStarSearchBase : public BSIntrusiveRefCounted
{
};


// src: PDB 1.10.155 (base, members, the page type, the constructor with the body of the game's own copy 0x1424d3880)
template <class T, class PageAllocator, unsigned int PageItems>
class BSTObjectArena : protected PageAllocator
{
public:
    struct Page;

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};


// src: PDB 1.10.155 (member, the constructor, as the game's own copy 0x1424d2fe0 builds it)
template <class SearchNode, class SearchLink, unsigned int ArenaItems>
class AStarNodeHeap
{
public:
    AStarNodeHeap() {}

private:
    BSTObjectArena<AStarNode<SearchNode, SearchLink>, BSTObjectArenaHeapAlloc, ArenaItems> Arena;
};

// src: PDB 1.10.155 (base, members, the node type and its members, the constructor with the body of the game's own copy
// 0x1424d37d0: the root node is allocated at once); the node holds as many entries as fit in a page, with one more child
// pointer than entries (the count's name is ours)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    static const unsigned int ENTRY_COUNT =
        (PageBytes - sizeof(void*) - sizeof(unsigned int)) / (sizeof(EntryType) + sizeof(void*));

    struct Node
    {
        EntryType Entries[ENTRY_COUNT];
        Node* pNodes[ENTRY_COUNT + 1];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(ENTRY_COUNT), pRoot(0), pAvailNodes(0)
    {
        Node* root = static_cast<Node*>(this->Allocate(PageBytes));
        root->uiUsedEntries = 0;
        root->pNodes[0] = 0;
        pRoot = root;
    }

private:    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (the traits of a map)
template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

// src: PDB 1.10.155 (bases, the default constructor, as the game's own copy 0x1424d3820 builds it)
template <class Traits, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    BSTHashMapBase() {}
};

// src: PDB 1.10.155 (base, the default constructor, as the game's own copy 0x1424d3770 builds it)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTree
    : public BSTHashMapBase<
          BSTHashMapTraits<KeyType, StoredType,
                           BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >,
          BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >
{
public:
    BSTBTree() {}
};

// src: PDB 1.10.155 (members, the constructor with the body of the game's own copy 0x1424d3000, Clear with the body of
// its copies (0x14078cc20))
template <class SearchNode, class SearchLink>
class AStarQueue
{
public:
    AStarQueue() : fMaxFitness(-1.0f) { Clear(); }

    void Clear() { memset(Buckets, 0, sizeof(Buckets)); }

private:
    float fMaxFitness;
    AStarNode<SearchNode, SearchLink>* Buckets[20];
};

// src: PDB 1.10.155 (members, the default constructor with the body of the game's own copy 0x1400e9b00)
class BSPrecisionTimer
{
public:
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}

private:
    __int64 iStartTime;
    __int64 iTargetTime;
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (base, members, the map entry type, the constructor, the virtual destructor and the two pure
// virtual functions in their slots); a private stand-in until include/ has it
template <class SearchNode, class SearchLink, unsigned int ConnectionCount>
class AStarSearch : public AStarSearchBase
{
public:
    struct MapEntry : protected BSTTuple<unsigned __int64, AStarNode<SearchNode, SearchLink>*>
    {
    };

    AStarSearch();
    virtual ~AStarSearch();

    virtual bool GetNodeConnections(const AStarNode<SearchNode, SearchLink>*,
                                    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount>&) = 0;
    virtual bool IsGoalNode(const AStarNode<SearchNode, SearchLink>*) = 0;

private:
    AStarNodeHeap<SearchNode, SearchLink, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<SearchNode, SearchLink>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<SearchNode, SearchLink> SearchQueue;
    AStarNode<SearchNode, SearchLink>* pBestNodeSoFar;
    AStarNode<SearchNode, SearchLink>* pLastSearchedNode;
    AStarNode<SearchNode, SearchLink>* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount> ConnectedNodes;
    bool bIsRunningInTasklet;
};


// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for these node and link types. A new search: no nodes, an empty
// node map with its root node, an empty queue, no timer and no connections yet, not running in a tasklet.
template <>
AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::AStarSearch()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), bIsRunningInTasklet(false)
{
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424d3120  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSPathSmootherPOV_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSPathSmootherPOV_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOV_ctor

// @f4 0x1424d3230  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_ctor_BSPathSmootherPOV {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_BSFastNavmeshEdgeLocation_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_ctor_BSPathSmootherPOV

// @f4 0x1424d3260  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSPathSmootherPOVLink_ctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSScrapArrayAllocator  // src: PDB 1.10.155
class ScrapHeap;
struct __declspec(align(8)) BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSScrapArray<BSPathSmootherPOVLink>  // src: PDB 1.10.155
struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* apFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);

// BSScrapArray<BSPathSmootherPOVLink>::BSScrapArray  // src: PDB 1.10.155
ScrapArray* BSScrapArray_BSPathSmootherPOVLink_ctor(ScrapArray* apArray, uint32_t auiReserveSize)
{
    apArray->allocator.pScrapHeap = nullptr;
    apArray->allocator.pBuffer = nullptr;
    apArray->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&apArray->base);

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.pAllocator = &apArray->allocator;
    BSTArrayBase_InitialReserve(&apArray->base, &arFunctor, auiReserveSize, 0x60);
    return apArray;
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOVLink_ctor

// @f4 0x1424d3420  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_ctor

// @f4 0x1424d3450  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPathSmootherPOVNode {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Sets the first field to 0x80000000 and constructs the array at +0x68; returns the object.
char* BSTArray_ctor_BSPathSmootherPOVNode(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x68);
    return object;
}
}   // namespace ns_BSTArray_ctor_BSPathSmootherPOVNode

// @f4 0x1424d34f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor {
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

struct BSTArrayBaseInit_BSTArrayBase_ctor : public BSTArrayBase
{
    BSTArrayBaseInit_BSTArrayBase_ctor() throw();
    void BSTArrayBase_InitialReserve(BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize) throw();
};

class ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor : public BSScrapArrayAllocator
{
public:
    ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor(uint32_t capacity) throw();

    BSTArrayBaseInit_BSTArrayBase_ctor base;    // 0x18
};

ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor::ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize) throw()
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    base.BSTArrayBase_InitialReserve(functor, aiReserveSize, 0x14);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor

// @f4 0x1424d3560  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor_BSPathSmootherPOV {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor_BSPathSmootherPOV

// @f4 0x1424d3770  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSPathSmootherPOVNode {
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

PoolOwner* BSTBTree_ctor_BSPathSmootherPOVNode(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTBTree_ctor_BSPathSmootherPOVNode

// @f4 0x1424d37d0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSPathSmootherPOVNode {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* BSTObjectArenaHeapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_BSPathSmootherPOVNode(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSPathSmootherPOVNode

// @f4 0x1424d3820  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSPathSmootherPOVNode {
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

PoolOwner* BSTHashMapBase_ctor_BSPathSmootherPOVNode(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSPathSmootherPOVNode

// @f4 0x1424d38a0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSPathSmootherPOVNode {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Marks the first field with 0x80000000, constructs the array at +0x68 and returns the object.
char* BSTSmallArray_ctor_BSPathSmootherPOVNode(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x68);
    return object;
}
}   // namespace ns_BSTSmallArray_ctor_BSPathSmootherPOVNode

// @f4 0x1424d3bb0  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor {
// The class's vtable, installed while its members are torn down.
// src: RTTI (AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>)
extern "C" char AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_vftable[];

// Releases the small array's storage.  src: traced callee
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);

// Trivial array-base destructor.  src: traced callee
extern "C" void BSTArrayBase_dtor(void* base);

// Destroys the members at 0x50 and 0x10.  src: traced callee
extern "C" void BSTBTreePolicy_dtor_BSPathSmootherPOVNode(void* member);
extern "C" void BSTObjectArena_dtor_BSPathSmootherPOVNode(void* member);

// A small array: flags at 0, an inline block or heap pointer at 8, and the
// element count at 0x68.  src: reasoned name
struct SmallArray {
    uint32_t flags;            // 0x000
    uint32_t capacity;         // 0x004
    void* data;                // 0x008
    uint8_t pad10[0x58];       // 0x010
    uint32_t count;            // 0x068
};

// The object being destroyed.  src: RTTI (AStarSearch)
struct SearchObject {
    void* vtable;              // 0x000
    uint8_t pad08[0x08];       // 0x008
    uint8_t member10[1];       // 0x010
    uint8_t pad11[0x3f];       // 0x011
    uint8_t member50[1];       // 0x050
    uint8_t pad51[0xe7];       // 0x051
    SmallArray array;          // 0x138
};

// Tears the object down, releasing its arrays and members.
// src: RTTI (AStarSearch)
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor(SearchObject* self)
{
    *(void**)self = AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_vftable;

    SmallArray* array = &self->array;
    void* data = (array->flags & 0x80000000u) != 0
        ? (void*)&array->data
        : array->data;
    if (data != NULL) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);

    BSTBTreePolicy_dtor_BSPathSmootherPOVNode(self->member50);
    BSTObjectArena_dtor_BSPathSmootherPOVNode(self->member10);
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor

// @f4 0x1424d3c20
namespace ns_BSScrapArray_BSPathSmootherPOV_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathSmootherPOV_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathSmootherPOV_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOV_dtor

// @f4 0x1424d3c50
namespace ns_BSScrapArray_BSNavmesh_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSNavmesh_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSNavmesh_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSNavmesh_dtor

// @f4 0x1424d3c80
namespace ns_BSScrapArray_AngleSinCosArc_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AngleSinCosArc_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AngleSinCosArc_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AngleSinCosArc_dtor

// @f4 0x1424d3cb0
namespace ns_BSScrapArray_BSPathSmootherPOVLink_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathSmootherPOVLink_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathSmootherPOVLink_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOVLink_dtor

// @f4 0x1424d3ce0
namespace ns_BSScrapArray_BSPathSmootherPOVNode_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathSmootherPOVNode_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathSmootherPOVNode_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOVNode_dtor

// @f4 0x1424d3d10
namespace ns_BSScrapArray_PathEdgeVert_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_PathEdgeVert_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_PathEdgeVert_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_PathEdgeVert_dtor

// @f4 0x1424d3d40
namespace ns_BSScrapArray_StaticAvoidNode_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_StaticAvoidNode_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_StaticAvoidNode_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_StaticAvoidNode_dtor

// @f4 0x1424d3d70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor

// @f4 0x1424d3da0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPathSmootherPOVNode {
// BSTArray_dtor_BSPathSmootherPOVNode: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_dtor_BSPathSmootherPOVNode();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray::BSTArray_dtor_BSPathSmootherPOVNode()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BSPathSmootherPOVNode

// @f4 0x1424d3de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor

// @f4 0x1424d3e10  bscore/BSTArray.inl:155
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor

// @f4 0x1424d3e40  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor

// @f4 0x1424d3e70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor

// @f4 0x1424d3ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor

// @f4 0x1424d3ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor

// @f4 0x1424d3f30  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSPathSmootherPOVNode {
// One key/value slot of a tree node.
struct TreeEntry {
    uint64_t key;
    uint64_t value;
};

// Tree node: 84 entries, 85 children, entry count.
struct TreeNode {
    TreeEntry entries[84];
    TreeNode* children[85];  // +0x540; children[0] links free nodes
    uint32_t count;          // +0x7e8
};

// Empty visitor handed to the subtree release.
struct TreeClearVisitor {
};

// Ordered tree with a pool of free nodes.
struct NodeTree {
    uint32_t size;
    uint32_t unk04;
    TreeNode* root;       // +0x08
    TreeNode* freeNodes;  // +0x10

    void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(TreeNode** child, TreeClearVisitor& visitor, bool release);
    void BSTObjectArenaHeapAlloc_Deallocate(TreeNode* node);
    void BSTBTreePolicy_dtor_BSPathSmootherPOVNode();
};

// Releases every node: the root's subtrees, the root, then the free-node list.
void NodeTree::BSTBTreePolicy_dtor_BSPathSmootherPOVNode() {
    TreeNode* node = root;
    if (node) {
        uint32_t count = node->count;
        if (count) {
            TreeClearVisitor visitor;
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(child, visitor, true);
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(child, visitor, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(node);
        unk04 -= 0x54;
    }
    TreeNode** slot = &root;
    *slot = 0;
    TreeNode* freeNode = freeNodes;
    while (freeNode) {
        TreeNode* current = freeNode;
        freeNode = freeNode->children[0];
        BSTObjectArenaHeapAlloc_Deallocate(current);
    }
    size = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_BSPathSmootherPOVNode

// @f4 0x1424d3ff0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSPathSmootherPOVNode {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18;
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
    void BSTObjectArena_dtor_BSPathSmootherPOVNode();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_dtor_BSPathSmootherPOVNode() {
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
}   // namespace ns_BSTObjectArena_dtor_BSPathSmootherPOVNode

// @f4 0x1424d40f0
namespace ns_BSTSmallArray_dtor_BSPathSmootherPOVNode {
// BSTSmallArray_dtor_BSPathSmootherPOVNode: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_dtor_BSPathSmootherPOVNode();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray::BSTSmallArray_dtor_BSPathSmootherPOVNode()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_dtor_BSPathSmootherPOVNode

// @f4 0x1424d4140  bspathfinding/bspathsmootherpovdata.h:89
namespace ns_BSPathSmootherPOV_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSPathSmootherPOV_operator_new(size_t aiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, aiSize, 8);
}
}   // namespace ns_BSPathSmootherPOV_operator_new

// @f4 0x1424d4190  bspathfinding/bspathsmootherpovdata.h:93
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSPathSmootherPOV_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x1424d43a0  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BSPathSmootherPOV_operator_call {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Deallocate(void*, void*);

uint32_t BSContainer_ArrayElementDeleter_BSPathSmootherPOV_operator_call(void*, void* apThing)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), apThing);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BSPathSmootherPOV_operator_call

// @f4 0x1424d4420
namespace ns_AStarNode_scalar_deleting_dtor_BSPathSmootherPOVNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_scalar_deleting_dtor_BSPathSmootherPOVNode(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_AStarNode_scalar_deleting_dtor_BSPathSmootherPOVNode

// @f4 0x1424d4470
namespace ns_AStarSearch_scalar_deleting_dtor_BSPathSmootherPOVNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor(void*, int);

void* AStarSearch_scalar_deleting_dtor_BSPathSmootherPOVNode(void* apArg1, int apArg2)
{
    AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor(apArg1, apArg2);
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
}   // namespace ns_AStarSearch_scalar_deleting_dtor_BSPathSmootherPOVNode

// @f4 0x1424d44d0
namespace ns_BSPathSmootherPOVSearch_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathSmootherPOVSearch_dtor(void*, int);

void* BSPathSmootherPOVSearch_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathSmootherPOVSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPathSmootherPOVSearch_scalar_deleting_dtor

// @f4 0x1424d4750  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode {

// src: PC_PDB_2019 (AStarNode<Node, Link>, reduced to the fields used here)
template <class Node, class Link>
class AStarNode
{
public:
    float fCost;                     // 00
    float fHeuristic;                // 04
    char NodeData[0x78 - 0x08];      // 08 NodeData, ParentLink
    unsigned __int64 iKey;           // 78
    AStarNode* pParentAStarNode;     // 80
    AStarNode** ppPrevNode;          // 88
    AStarNode* pNextNode;            // 90
};

// src: PC_PDB_2019 (AStarQueue<Node, Link>): open list bucketed by fitness (cost + heuristic), each bucket sorted.
template <class Node, class Link>
class AStarQueue
{
public:
    enum { kNumBuckets = 20 };

    void AddNode(AStarNode<Node, Link>* apNode);

    float fMaxFitness;                               // 00
    AStarNode<Node, Link>* Buckets[kNumBuckets];     // 08
};

// src: PC_PDB_2019 0x1424d4750
template <class Node, class Link>
void AStarQueue<Node, Link>::AddNode(AStarNode<Node, Link>* apNode)
{
    float fFitness = apNode->fHeuristic + apNode->fCost;
    unsigned int uiBucket;
    if (fFitness >= fMaxFitness)
        uiBucket = kNumBuckets - 1;
    else
        uiBucket = (unsigned int)(fFitness * (float)(kNumBuckets - 1) / fMaxFitness);

    AStarNode<Node, Link>** ppNode = &Buckets[uiBucket];
    while (*ppNode) {
        if ((*ppNode)->fHeuristic + (*ppNode)->fCost >= fFitness)
            break;
        ppNode = &(*ppNode)->pNextNode;
    }

    if (*ppNode)
        (*ppNode)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppNode;
    apNode->ppPrevNode = ppNode;
    *ppNode = apNode;
}

template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AddNode(
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode);
}   // namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode

// @f4 0x1424d47e0  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode {
// Looks up or inserts an entry for a_key; a newly inserted entry gets a_value stored at +4 and is linked into the list
// at +0x68. Returns the entry, or null when the lookup fails.

struct Entry
{
	uint32_t unk00;  // 00
	float value;     // 04
};

struct EntryList
{
	void AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(Entry* a_entry);
};

struct LookupContext
{
	void* storage;  // 00
	void* data;     // 08
};

struct Table
{
	int32_t AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(uint64_t a_key, float a_weight, LookupContext* a_context, Entry** a_entry);
	Entry* AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode(uint64_t a_key, void* a_data, float a_weight, float a_value);

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint64_t unk20;     // 20
	uint64_t unk28;     // 28
	uint64_t unk30;     // 30
	uint64_t unk38;     // 38
	uint64_t unk40;     // 40
	uint64_t unk48;     // 48
	uint64_t unk50;     // 50
	uint64_t unk58;     // 58
	uint64_t unk60;     // 60
	EntryList unk68;    // 68
};

Entry* Table::AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode(uint64_t aiKey, void* aNodeData, float afCost, float afHeuristic)
{
	Entry* pastarNode = 0;
	LookupContext context = { &unk10, aNodeData };
	switch (AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(aiKey, afCost, &context, &pastarNode)) {
	case 0:
		pastarNode->value = afHeuristic;
		unk68.AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(pastarNode);
		return pastarNode;
	case 1:
		return pastarNode;
	case 2:
		return 0;
	default:
		return 0;
	}
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode

// @f4 0x1424d4860  bspathfinding/astarsearch.h:312
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode {
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(void* object, void* first, void* second, float start, float value);

// Calls AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2 with a start of 0 and the given value, passing the other arguments through.
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode(void* object, void* aiKey, void* aNodeData, float afHeuristic)
{
    AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(object, aiKey, aNodeData, 0.0f, afHeuristic);
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode

// @f4 0x1424d4880  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2 {
struct TreeNode {
    uint32_t unk00;
    float value;
};

struct NodeSearch {
    void* nodes;
    void* data;
};

struct WeightedTree;
uint32_t AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(WeightedTree* tree, void* key, float weight, NodeSearch* search, TreeNode** node);

struct NodeHeap;
void AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(NodeHeap* heap, TreeNode* node);

struct WeightedTree {
    TreeNode* AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(void* key, void* data, float weight, float value);

    uint8_t unk000[0x10];
    uint8_t nodes[0x58];
    uint8_t heap[0xb8];
    TreeNode* root;
};

// Finds or inserts the node for the key; a new node takes the value and joins the heap.
TreeNode* WeightedTree::AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(void* aiKey, void* aNodeData, float afCost, float afHeuristic) {
    TreeNode* result = 0;
    TreeNode* node = 0;
    NodeSearch search;
    search.nodes = nodes;
    search.data = aNodeData;
    switch (AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(this, aiKey, afCost, &search, &node)) {
    case 0:
        node->value = afHeuristic;
        AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(reinterpret_cast<NodeHeap*>(heap), node);
    case 1:
        result = node;
        break;
    case 2:
        result = 0;
        break;
    }
    if (!root) {
        root = result;
    }
    return result;
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2

// @f4 0x1424d4ad0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode {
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

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(Dest* object, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(object, 16, &apNode->unknown000[auiIndex], 16);
    object->unknown010 = apNode->unknown540[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode

// @f4 0x1424d4b20  bspathfinding/astarnodeheap.h:110
namespace ns_AStarNodeHeap_AllocateNode_BSPathSmootherPOVNode {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct BSPathSmootherPOV
{
    unsigned __int64 unk00;
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_NONE = 0
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV)
        , eDir(arOther.eDir)
    {
    }

    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

struct BSPathSmootherPOVLink
{
    unsigned __int64 unk00[12];
};

template <class Node, class Link>
class AStarNode
{
public:
    AStarNode(const Node& arNodeData)
        : fCost(0.0f)
        , fHeuristic(0.0f)
        , NodeData(arNodeData)
        , iKey(0)
        , pParentAStarNode(nullptr)
        , ppPrevNode(nullptr)
        , pNextNode(nullptr)
    {
    }

    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc
{
private:
    struct Page
    {
        Page* pNext;
        unsigned __int64 unk08;
    };

    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    template <class U>
    T* Allocate(const U& arU0);
};

// src: PC_PDB_2019 0x1424d4b20
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate(const U& arNodeData)
{
    return new (Reserve()) T(arNodeData);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace ns_AStarNodeHeap_AllocateNode_BSPathSmootherPOVNode

// @f4 0x1424d4b80  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildNodePath {


template <class N, class L>
class AStarQueue
{
public:
    AStarNode<N, L>* PopFront();
    __int64 data[0x15];
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    __int64 StartTime;      // 0x00
    __int64 TimeLimit;      // 0x08
};


template <class N, class L, int Size>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    AStarNode<N, L>* BuildNodePath();
    bool BuildPathStep();

    char pad10[0x68 - 0x10];
    AStarQueue<N, L> SearchQueue;           // 0x68
    AStarNode<N, L>* pBestNodeSoFar;        // 0x110
    AStarNode<N, L>* pLastSearchedNode;     // 0x118
    AStarNode<N, L>* pStartAStarNode;       // 0x120
    BSPrecisionTimer SearchTimer;           // 0x128
};

// src: PC_PDB_2019 0x1424d4b80
template <>
AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildNodePath()
{
    if (!pLastSearchedNode)
        pBestNodeSoFar = pLastSearchedNode = SearchQueue.PopFront();
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* result = 0;
    bool done = false;
    while (!done)
    {
        if (!pLastSearchedNode)
            done = true;
        else if (SearchTimer.TimeLimit && BSPrecisionTimer::GetTimer() - SearchTimer.StartTime > SearchTimer.TimeLimit)
            done = true;
        else if (BuildPathStep())
        {
            result = pBestNodeSoFar;
            done = true;
        }
    }
    return result;
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildNodePath

// @f4 0x1424d4c00  bspathfinding/astarsearch.h:502
void* AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront(void* member);

// Creates the object's cached entry from its member at +0x68 (AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront) unless it exists; stores it at +0x118
// and +0x110.
void AStarSearch_BuildPathStart_BSPathSmootherPOVNode(char* object)
{
    if (!*reinterpret_cast<void**>(object + 0x118)) {
        void* entry = AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront(object + 0x68);
        *reinterpret_cast<void**>(object + 0x118) = entry;
        *reinterpret_cast<void**>(object + 0x110) = entry;
    }
}

// @f4 0x1424d4e20  bspathfinding/astarsearch.h:237
int64_t BSPrecisionTimer_GetTimer();  // the current tick count

// Answers whether the timer's limit (+0x130) is set and more ticks than that have passed since its start (+0x128).
bool AStarSearch_CheckSearchTimer_BSPathSmootherPOVNode(char* object)
{
    int64_t limit = *reinterpret_cast<int64_t*>(object + 0x130);
    if (limit && BSPrecisionTimer_GetTimer() - *reinterpret_cast<int64_t*>(object + 0x128) > *reinterpret_cast<int64_t*>(object + 0x130)) {
        return true;
    }
    return false;
}

// @f4 0x1424d4e60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear

// @f4 0x1424d4e90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPathSmootherPOVNode {
// BSTArray_Clear_BSPathSmootherPOVNode: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

struct SmallArray {
    void BSTArray_Clear_BSPathSmootherPOVNode(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray::BSTArray_Clear_BSPathSmootherPOVNode(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPathSmootherPOVNode

// @f4 0x1424d4ed0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f90  bscore/BSTArray.inl:1188
struct BufferHolder
{
    void* unk00;
    void* buffer;
    int unk10;
    int unk14;
    int count;
    void BSScrapArrayAllocator_Deallocate();
    void BSTArray_PathEdgeVert_BSScrapArrayAllocator_Clear(bool release);
};

// Empties the holder when it has a buffer: frees the buffer first when release is set, then clears the count.
void BufferHolder::BSTArray_PathEdgeVert_BSScrapArrayAllocator_Clear(bool release)
{
    if (buffer)
    {
        if (release)
            BSScrapArrayAllocator_Deallocate();
        count = 0;
    }
}

// @f4 0x1424d4fc0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSPathSmootherPOVNode {
struct Item {
    uint8_t data[0x98];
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
}   // namespace ns_BSTObjectArena_Clear_BSPathSmootherPOVNode

// @f4 0x1424d50f0  bscore/BSTObjectArena.h:346
void BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode(void* allocator);

// Steps the allocator's cursor (+0x28) by one 0x98-byte item; past the end of the 0x13000-byte block (+0x0) moves on
// with BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode. Lowers the count at +0x30 either way.
void BSTObjectArena_ClearFront_BSPathSmootherPOVNode(char** allocator)
{
    char* blockEnd = allocator[0] + 0x13000;
    char*& cursor = allocator[5];
    cursor += 0x98;
    if (cursor >= blockEnd) {
        BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode(allocator);
    }
    --*reinterpret_cast<uint32_t*>(allocator + 6);
}

// @f4 0x1424d5130  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode {
// BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode: empties a block pool: BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode clears what hangs from its root; when asked to release, every block
// of its chain (linked at +0x540) is given back (BSTObjectArenaHeapAlloc_Deallocate); the count goes to 0. The pool and its blocks are
// private stand-ins in own words.

struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    void BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode(bool release);
    void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(PoolRoot* root, uint32_t* scratch, bool release);
    void BSTObjectArenaHeapAlloc_Deallocate(PoolBlock* block);   // gives a block back

    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

void BlockPool::BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode(bool release)
{
    uint32_t scratch;
    BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(&root, &scratch, release);
    if (release)
    {
        PoolBlock* block = blocks;
        while (block)
        {
            PoolBlock* freed = block;
            block = block->next;
            BSTObjectArenaHeapAlloc_Deallocate(freed);
        }
    }
    count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode

// @f4 0x1424d5190  bspathfinding/astarsearch.h:695
namespace ns_CopyConstructNodeHelper_Create_BSPathSmootherPOVNode {
// src: PC_PDB_2019 0x1424d5190


enum ANGLE_DIRECTION
{
    kAngleDirection_Forward,
    kAngleDirection_Backward
};

struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV* rPOV;  // +0x00
    ANGLE_DIRECTION eDir;           // +0x08

    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV), eDir(arOther.eDir)
    {
    }
};


template <class TNode, class TLink>
class AStarNode;

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap;

// One page buffer of AStarNode objects; Reserve hands out the next slot.
template <class T, class TAlloc, int uiBlockSize>
class BSTObjectArena
{
    template <class TNode, class TLink, int uiHeapBlockSize>
    friend class AStarNodeHeap;

private:
    void* Reserve();
};

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap
{
public:
    AStarNode<TNode, TLink>* Reserve()
    {
        return static_cast<AStarNode<TNode, TLink>*>(Arena.Reserve());
    }

private:
    BSTObjectArena<AStarNode<TNode, TLink>, BSTObjectArenaHeapAlloc, uiBlockSize> Arena;  // +0x00
};

template <class TNode, class TLink>
class AStarNode
{
public:
    AStarNode(const TNode& arNodeData)
        : fCost(0.0f),
          fHeuristic(0.0f),
          NodeData(arNodeData),
          iKey(0),
          pParentAStarNode(0),
          ppPrevNode(0),
          pNextNode(0)
    {
    }

    float fCost;                   // +0x00
    float fHeuristic;              // +0x04
    TNode NodeData;                // +0x08
    TLink ParentLink;              // +0x18
    unsigned __int64 iKey;         // +0x78
    AStarNode* pParentAStarNode;   // +0x80
    AStarNode** ppPrevNode;        // +0x88
    AStarNode* pNextNode;          // +0x90
};

template <class TNode, class TLink>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<TNode, TLink, 512>& rHeap;  // +0x00
    const TNode& rNodeData;                   // +0x08

    AStarNode<TNode, TLink>* Create() const;
};

template <class TNode, class TLink>
AStarNode<TNode, TLink>* CopyConstructNodeHelper<TNode, TLink>::Create() const
{
    // Q14: the pointer local keeps the node data live across Reserve, as the original does.
    const TNode* pData = &rNodeData;
    AStarNode<TNode, TLink>* pNode = rHeap.Reserve();
    return pNode ? new (pNode) AStarNode<TNode, TLink>(*pData) : 0;
}

template struct CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>;
}   // namespace ns_CopyConstructNodeHelper_Create_BSPathSmootherPOVNode

// @f4 0x1424d51f0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSPathSmootherPOVNode {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSPathSmootherPOVNode(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apNode + 0x7e8)) = 0;
        *((void**)((uintptr_t)apNode + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSPathSmootherPOVNode

// @f4 0x1424d52a0  bspathfinding/AngleSinCos.h:198

extern float AngleSinCos_fAngleSinCosDefaultToleranceC;

static inline float InverseSquareRoot(float value)
{
    const float half = value * 0.5f;
    union { float f; int i; } u;
    u.f = value;

    u.i = 0x5f3759df - (u.i >> 1);
    const float estimate = u.f;
    return estimate * (1.5f - half * estimate * estimate);
}

// src: PC_PDB_2019 0x1424d52a0
void AngleSinCos::DivideBy2()
{
    const float cosine = fCos + 1.0f;
    const float sine = fSin;
    const float inverseLength = InverseSquareRoot(sine * sine + cosine * cosine);
    if (inverseLength >= AngleSinCos_fAngleSinCosDefaultToleranceC * AngleSinCos_fAngleSinCosDefaultToleranceC)
    {
        fCos = cosine * inverseLength;
        fSin = sine * inverseLength;
    }
    else
    {
        fCos = 0.0f;
        fSin = 1.0f;
    }
}

// @f4 0x1424d5340  bspathfinding/AngleSinCos.h:180
// src: reasoned - atan2f(self[1], self[0])
float AngleSinCos_GetAngle(float* self)
{
    return atan2f(self[1], self[0]);
}

// @f4 0x1424d53f0  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode {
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
bool BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode(const BTreeMap* map, const uint64_t& arKey, uint64_t& arValue)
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
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode

// @f4 0x1424d5570  bspathfinding/AngleSinCos.h:480
float AngleSinCosArc_GetAngleLength(void* object, float value);

// Returns AngleSinCosArc_GetAngleLength's result for the value, scaled by the value again.
float AngleSinCosArc_GetLength(void* object, float value)
{
    return AngleSinCosArc_GetAngleLength(object, value) * value;
}

// @f4 0x1424d56b0  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOV {
struct Pair {
    void* member;
    void* extra;
};

void AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(void* object, void* first, void* second, Pair* pair, void* fourth);

// Calls AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper with a local pair of the object's member at +0x10 and the third argument.
void AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOV(char* object, void* aiKey, void* afCost, void* arNodeData, void* arpRetNode)
{
    Pair constructNodeHelper;
    constructNodeHelper.member = object + 0x10;
    constructNodeHelper.extra = arNodeData;
    AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(object, aiKey, afCost, &constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOV

// @f4 0x1424d5860  bscore/BSTArray.inl:1478
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_MoveItems {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Moves `count` 0x14-byte items of the array at +0x8 from index `source` to index `target`.
void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_MoveItems(char* object, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    Array* array = reinterpret_cast<Array*>(object + 8);
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, 0x14);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_MoveItems

// @f4 0x1424d5890  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode {
// BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(Store* apDestNode, uint32_t auiDestIndex, const Store* apSourceNode, uint32_t auiSourceIndex,
                   uint32_t auiCount)
{
    if (auiCount)
    {
        memcpy_s(&apDestNode->slots[auiDestIndex], auiCount * sizeof(Slot), &apSourceNode->slots[auiSourceIndex],
                 auiCount * sizeof(Slot));
        memcpy_s(&apDestNode->values[auiDestIndex], auiCount * sizeof(uint64_t), &apSourceNode->values[auiSourceIndex],
                 auiCount * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode

// @f4 0x1424d5930  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSPathSmootherPOVNode {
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

Object* BSTBTreePolicy_NewNode_BSPathSmootherPOVNode(Container* container)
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
}   // namespace ns_BSTBTreePolicy_NewNode_BSPathSmootherPOVNode

// @f4 0x1424d5990  bspathfinding/astarqueue.h:131
namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront {


template <class TNode, class TEdge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNode, class TEdge>
class AStarQueue {
public:
    float fMaxFitness;
    AStarNode<TNode, TEdge>* Buckets[20];

    // src: PC_PDB_2019 0x1424d5990
    AStarNode<TNode, TEdge>* PopFront();
};

template <class TNode, class TEdge>
AStarNode<TNode, TEdge>* AStarQueue<TNode, TEdge>::PopFront()
{
    AStarNode<TNode, TEdge>* ret = 0;
    for (unsigned int i = 0; i < 20; ++i) {
        AStarNode<TNode, TEdge>** p = Buckets + i;
        if (*p) {
            ret = *p;
            if (ret->pNextNode) {
                ret->pNextNode->ppPrevNode = p;
                *p = (*p)->pNextNode;
            } else {
                *p = 0;
            }
            ret->ppPrevNode = 0;
            ret->pNextNode = 0;
            break;
        }
    }
    return ret;
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::PopFront();
}   // namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront

// @f4 0x1424d5a00  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_QAllocSize {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_QAllocSize(const Record* record)
{
    return record->unk10;
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_QAllocSize

// @f4 0x1424d5a10  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_QAllocSize {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_QAllocSize(const Record* record)
{
    return record->unk10;
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_QAllocSize

// @f4 0x1424d5a20  bspathfinding/bspathsmootherpovdata.h:66
bool BSPathSmootherPOV_QAvoidActor(const unsigned int* value)
{
    return *value == 0x5u;
}

// @f4 0x1424d5a30  bspathfinding/AStarNode.h:192
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QCost {
struct UnkObject {
    float unk00;
};

float AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QCost(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QCost

// @f4 0x1424d5a40  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_AStarNode {
// BSTObjectArena_QEmpty_AStarNode: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BSTObjectArena_QEmpty_AStarNode();
};

bool Object::BSTObjectArena_QEmpty_AStarNode()
{
    return value == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_AStarNode

// @f4 0x1424d5a50  bspathfinding/AStarNode.h:221
// Returns the sum of the two floats at the start of the object (the second plus the first).
float AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QFitness(const float* pair)
{
    return pair[1] + pair[0];
}

// @f4 0x1424d5a60  bspathfinding/bspathsmootherpovdata.h:59
bool BSPathSmootherPOV_QGoal(const unsigned int* value)
{
    return *value == 0x3u;
}

// @f4 0x1424d5a70  bspathfinding/bspathsmootherpovdata.h:69
bool BSPathSmootherPOV_QGoalAvoidHelper(const unsigned int* value)
{
    return *value == 0x9u;
}

// @f4 0x1424d5a80  bspathfinding/bspathsmootherpovdata.h:65
bool BSPathSmootherPOV_QGoalEdgeHelper(const unsigned int* value)
{
    return *value == 0x7u;
}

// @f4 0x1424d5a90  bspathfinding/AStarNode.h:206
struct LocalS { int f00; float value04; };
float AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QHeuristic(LocalS* self) { return self->value04; }

// @f4 0x1424d5aa0  bscore/bstsingleton.h:341
extern void* BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;

bool BSTSingletonExplicit_IStaticAvoidNodeManager_QInitialized()
{
    return BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS != 0;
}

// @f4 0x1424d5ab0  bspathfinding/astarsearch.h:139
namespace ns_AStarSearch_MapEntry_QKey {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t AStarSearch_MapEntry_QKey(const Object* object)
{
    return object->value;
}
}   // namespace ns_AStarSearch_MapEntry_QKey

// @f4 0x1424d5ac0  bscore/bstbtree.h:180
// Returns pointer `index` of the pointer table at offset 0x540 of the object.
void* BSTBTreePolicy_Node_QLeftEntryNode_uint64(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index];
}

// @f4 0x1424d5ad0  bspathfinding/bspathsmootherpovdata.h:60
namespace ns_BSPathSmootherPOV_QLeftVert {
struct BSPathSmootherPOV {
    int eType;
    bool QLeftVert();
};

bool BSPathSmootherPOV::QLeftVert() { return eType == 0; }
}   // namespace ns_BSPathSmootherPOV_QLeftVert

// @f4 0x1424d5ae0  bspathfinding/AStarNode.h:154
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QNodeData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QNodeData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QNodeData

// @f4 0x1424d5af0  bspathfinding/AStarNode.h:179
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink

// @f4 0x1424d5b00  bspathfinding/AStarNode.h:173
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink_2 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink_2(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink_2

// @f4 0x1424d5b10  bscore/bstbtree.h:184
// Returns the pointer that follows entry `index` in the pointer table at offset 0x540 of the object.
void* BSTBTreePolicy_Node_QRightEntryNode_uint64(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index + 1];
}

// @f4 0x1424d5b20  bspathfinding/bspathsmootherpovdata.h:61
bool BSPathSmootherPOV_QRightVert(const unsigned int* value)
{
    return *value == 0x1u;
}

// @f4 0x1424d5b30  bspathfinding/astarsearch.h:211
// Answers whether the object's pointer at offset 0x118 is null.
bool AStarSearch_QSearchFinished(void* object)
{
    return *reinterpret_cast<void**>(static_cast<char*>(object) + 0x118) == 0;
}

// @f4 0x1424d5b40  bspathfinding/astarsearch.h:210
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

bool AStarSearch_QSearchStarted(Obj* self) { return self->m_value != 0; }

// @f4 0x1424d5b50  bspathfinding/bspathsmootherpovdata.h:58
bool BSPathSmootherPOV_QStart(const unsigned int* value)
{
    return *value == 0x2u;
}

// @f4 0x1424d5b60  bspathfinding/bspathsmootherpovdata.h:68
bool BSPathSmootherPOV_QStartAvoidHelper(const unsigned int* value)
{
    return *value == 0x8u;
}

// @f4 0x1424d5b70  bspathfinding/bspathsmootherpovdata.h:64
bool BSPathSmootherPOV_QStartEdgeHelper(const unsigned int* value)
{
    return *value == 0x6u;
}

// @f4 0x1424d5b80  bspathfinding/astarsearch.h:141
namespace ns_AStarSearch_MapEntry_QValue {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* AStarSearch_MapEntry_QValue(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_AStarSearch_MapEntry_QValue

// @f4 0x1424d5b90  bspathfinding/bspathsmootherpovdata.h:62
bool BSPathSmootherPOV_QVert(const unsigned int* value)
{
    return *value <= 0x1u;
}

// @f4 0x1424d5ba0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast {
class Container
{
public:
	void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast(uint32_t index, uint32_t count);

	char pad00[0x8];
	void* data;                 // 0x08
	char pad10[0x18 - 0x10];
	BSTArrayBase base;          // 0x18
};

void Container::BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t moved = aiHowMany;
	uint32_t tail = base.size - aiIndex - aiHowMany;
	if (tail < moved)
		moved = tail;
	uint32_t newEnd = base.size - moved;
	base.MoveItems(data, aiIndex, newEnd, moved, 0x14);
	base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast

// @f4 0x1424d5c00  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaHeapAlloc_Deallocate(void* block);
};

// A stand-in for AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> (152 bytes, read from the page size).  src: reasoned
struct AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem {
    uint8_t bytes[0x98];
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

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode

// @f4 0x1424d5cd0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSPathSmootherPOVNode {
struct ArenaEntry
{
    std::aligned_storage<0x98, 8>::type entryState;
};

struct ArenaBlock
{
    ArenaEntry entries[512];
    ArenaBlock* next;
};

struct EntryArena
{
    ArenaBlock* blocks;
    ArenaBlock** tailLink;
    ArenaBlock* active;
    ArenaBlock* recycled;
    ArenaEntry* cursor;
    ArenaEntry* firstEntry;
    uint32_t count;
};

ArenaBlock* BSTObjectArenaHeapAlloc_Allocate(EntryArena* arena, uint32_t size);

ArenaEntry* BSTObjectArena_Reserve_BSPathSmootherPOVNode(EntryArena* arena)
{
    ArenaBlock* active = arena->active;
    if (!active || arena->cursor == active->entries + 512)
    {
        ArenaBlock* block = arena->recycled;
        if (block)
        {
            arena->recycled = block->next;
        }
        else
        {
            block = BSTObjectArenaHeapAlloc_Allocate(arena, sizeof(ArenaBlock));
        }

        if (block)
        {
            block->next = 0;
            *arena->tailLink = block;
            arena->tailLink = &block->next;
        }

        arena->active = block;
        arena->cursor = block ? block->entries : 0;
        if (!arena->firstEntry)
        {
            arena->firstEntry = arena->cursor;
        }
    }

    ArenaEntry* entry = arena->cursor;
    ++arena->count;
    arena->cursor = entry + 1;
    return entry;
}
}   // namespace ns_BSTObjectArena_Reserve_BSPathSmootherPOVNode

// @f4 0x1424d5e50  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2 {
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
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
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

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(Tree* tree, const TreeKey& arKey, const uint64_t& arValue) {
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
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(tree, oldRoot, splitNeeded, split, arKey, arValue, position, false);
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
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2

// @f4 0x1424d6010  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, size_t destinationSize, const void* source,
                                                        size_t count);

// Shifts count elements starting at index up by one slot.
template <class T>
inline void ShiftUp(T* items, uint32_t index, uint32_t count)
{
    memmove_s(items + index + 1, count * sizeof(T), items + index, count * sizeof(T));
}

// A 16-byte entry.
struct Entry16
{
    uint64_t first;
    uint64_t second;
};

// Two parallel fixed arrays: 16-byte entries and their 8-byte keys.
struct ParallelArrays
{
    Entry16 entries[84];
    uint64_t pad540;
    uint64_t keys[84];  // 0x548

    void BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(uint32_t first, uint32_t last);
};

// Shifts the entries and keys in [first, last) up by one slot.
void ParallelArrays::BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count != 0)
    {
        ShiftUp(entries, auiStart, count);
        size_t index = auiStart;
        memmove_s(&keys[index + 1], count * sizeof(uint64_t), &keys[index], count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode

// @f4 0x1424d6090  bscore/BSTArray.inl:1300
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Swap {
struct Item {
    char bytes[0x14];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x14-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Swap(char* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Item* items = *reinterpret_cast<Item**>(array + 8);
    char scratch[0x14];
    BSTArrayInternal_SwapElements(&items[aiIndex1], &items[aiIndex2], scratch, 0x14);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Swap

// @f4 0x1424d60d0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Swap {
struct Item {
    char bytes[0x60];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x60-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Swap(char* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Item* items = *reinterpret_cast<Item**>(array + 8);
    char scratch[0x60];
    BSTArrayInternal_SwapElements(&items[aiIndex1], &items[aiIndex2], scratch, 0x60);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Swap

// @f4 0x1424d6120  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Swap {
struct Item {
    char bytes[0x10];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 16-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Swap(char* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Item* items = *reinterpret_cast<Item**>(array + 8);
    char scratch[0x10];
    BSTArrayInternal_SwapElements(&items[aiIndex1], &items[aiIndex2], scratch, 0x10);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Swap

// @f4 0x1424d6160  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_AngleSinCosArc_20_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t size);

// src: reasoned name — swaps one 20-byte element through a temporary buffer.
void SwapElement(void* apItem1, void* apItem2)
{
    char tempBuffer[0x14];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x14);
}
}   // namespace ns_BSTArrayInternal_SwapItems_AngleSinCosArc_20_Swap

// @f4 0x1424d6180  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVLink_96_Swap {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x60-byte items with room for one item on the stack.
void BSTArrayInternal_SwapItems_BSPathSmootherPOVLink_96_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[0x60];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x60);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVLink_96_Swap

// @f4 0x1424d61a0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVNode_16_Swap {
// A 16-byte array element.
struct Element16
{
    uint64_t first;
    uint64_t second;
};

struct ArrayStorage;

void BSTArrayInternal_SwapElements(ArrayStorage* array, uint32_t index, Element16* scratch, uint32_t itemSize);

// Calls the shared array code for 16-byte elements, giving it a scratch element on the stack.
void BSTArrayInternal_SwapItems_BSPathSmootherPOVNode_16_Swap(ArrayStorage* apItem1, uint32_t apItem2)
{
    Element16 tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVNode_16_Swap

// @f4 0x142b39260  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPathSmootherPOV {
extern float DEG_1_BSPathSmootherPOV;
extern float real_41700000;
extern float DEG_15_BSPathSmootherPOV;

void init_DEG_15_BSPathSmootherPOV()
{
	DEG_15_BSPathSmootherPOV = real_41700000 * DEG_1_BSPathSmootherPOV;
}
}   // namespace ns_init_DEG_15_BSPathSmootherPOV

// @f4 0x142b39280  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSPathSmootherPOV {
extern float DEG_TO_RAD_BSPathSmootherPOV;
extern float DEG_1_BSPathSmootherPOV;

void init_DEG_1_BSPathSmootherPOV()
{
    DEG_1_BSPathSmootherPOV = DEG_TO_RAD_BSPathSmootherPOV;
}
}   // namespace ns_init_DEG_1_BSPathSmootherPOV

// @f4 0x142b392a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathSmootherPOV {
extern float DEG_15_BSPathSmootherPOV;
extern float fMaxAngleToConsiderForwardC_BSPathSmootherPOV;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathSmootherPOV()
{
    fMaxAngleToConsiderForwardC_BSPathSmootherPOV = DEG_15_BSPathSmootherPOV;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathSmootherPOV

// @f4 0x142b39330  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathSmootherPOV {
extern float DEG_1_BSPathSmootherPOV;
extern float fSmallAngleS_BSPathSmootherPOV;

void init_Movement_Constants_fSmallAngleS_BSPathSmootherPOV()
{
    fSmallAngleS_BSPathSmootherPOV = DEG_1_BSPathSmootherPOV;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathSmootherPOV

// @f4 0x142b39350  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathSmootherPOV;
extern float fSmallAngleSpeedS_BSPathSmootherPOV;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathSmootherPOV()
{
    fSmallAngleSpeedS_BSPathSmootherPOV = DEG_1_BSPathSmootherPOV;
}
