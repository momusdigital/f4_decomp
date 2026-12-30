// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/AStarNode.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"

// @f4 0x140854690  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_CombatProblematicTargets {
// src: PC_PDB_2019 0x140854690


// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

extern float fCombatChargingProblematicTargetIgnoreSeconds_uValue_str;   // the problematic-target timeout (5.0)

// The combat group's list of targets it cannot reach.  src: PC_PDB_2019 (CombatProblematicTargets)
class CombatProblematicTargets {
public:
    // One problematic target and the time it stays flagged (8 bytes).  src: PC_PDB_2019 (CombatProblematicTargets::Target)
    class Target {
    public:
        Target(BSPointerHandle<TESObjectREFR> ahTarget) : hTarget(ahTarget), fTimer(fCombatChargingProblematicTargetIgnoreSeconds_uValue_str) {}
        BSPointerHandle<TESObjectREFR> hTarget;
        float fTimer;
    };
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends a target built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x140854690
template <>
template <>
unsigned int BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR> >(BSPointerHandle<TESObjectREFR> aP0)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(CombatProblematicTargets::Target));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_CombatProblematicTargets

// @f4 0x140854700  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
// src: PC_PDB_2019 0x140854700

class BSNavmesh;

// A navmesh triangle reference.  src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}
};

// A point on a navmesh triangle.  src: PC_PDB_2019 (BSFastNavmeshTriLocation)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;  // +0x10
};

// A navmesh triangle edge.  src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdge;  // +0x10
};

// One node of a combat navmesh search.  src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& a) : BSFastNavmeshTriLocation(a), fDistance(a.fDistance), usUserData(a.usUserData), ucGoalIndex(a.ucGoalIndex), ucFlags(a.ucFlags) {}
};

// A pair of values.  src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a (node, edge) pair built in place; returns its index, or -1.  src: PC_PDB_2019 0x140854700
template <>
template <>
unsigned int BSTArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>, BSScrapArrayAllocator>::Add<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>(CombatNavmeshSearchNode aP0, BSFastNavmeshEdgeHandle aP1)
{
    unsigned int uiCapacity = capacity;
    unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), uiCapacity, sizeof(BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x140855fb0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_CombatNavmeshSearchNode_BSTArrayHeapAllocator {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Makes sure there is room for count more 0x28-byte
// items, asking 0x141b10f40 for the larger capacity only when needed.
void AllocateSufficient_CombatNavmeshSearchNode_BSTArrayHeapAllocator(HeapArrayForResize* arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray->size + auiNumToAdd;
    uint32_t capacity = arArray->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&(*arArray), allocator, capacity, needed, 0x28);
    }
}
}   // namespace ns_AllocateSufficient_CombatNavmeshSearchNode_BSTArrayHeapAllocator

// @f4 0x14085ca40  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_float_BSTTuple_unsigned_int_bool_ctor {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSScrapArray_BSTTuple_float_BSTTuple_unsigned_int_bool_ctor(ScrapArrayC* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 0xc);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_BSTTuple_unsigned_int_bool_ctor

// @f4 0x14085cab0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ctor_CombatNavmeshSearchNode {
// A BSTArray of 0x40-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray40 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x40-byte items.
ScrapArray40* BSScrapArray_ctor_CombatNavmeshSearchNode(ScrapArray40* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 0x40);
    return array;
}
}   // namespace ns_BSScrapArray_ctor_CombatNavmeshSearchNode

// @f4 0x14085cb40  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_bool {
// A BSTArray of 0xc-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArrayC : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0xc-byte items.
ScrapArrayC* BSTArray_ctor_bool(ScrapArrayC* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 0xc);
    return array;
}
}   // namespace ns_BSTArray_ctor_bool

// @f4 0x14085cbb0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
// A BSTArray of 0x40-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray40 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x40-byte items.
ScrapArray40* BSTArray_ctor_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ScrapArray40* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 0x40);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x14086a380  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
// CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
//                      CombatPathingSearchPolicyWithdraw>::AddStartNode
// Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.


template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};


struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};


class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyWithdraw
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    CombatNavmeshSearch* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyWithdraw
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    CombatNavmeshSearch* pSearch;  // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14086a380
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
                     CombatPathingSearchPolicyWithdraw>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw
