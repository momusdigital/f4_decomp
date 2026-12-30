// Functions of bspathfinding/BSNavmeshInfoSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSPathingLockData.h"
#include "BSTArray_inst.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/AStarSearchBase.h"
#include "types/BSPathingDoor.h"
#include "types/BSNavmesh.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "types/BSPathingSpace.h"

// @f4 0x1424fc480  bspathfinding/BSNavmeshInfoSearch.cpp:289
namespace ns_BSNavmeshInfoSearch_Pathfind {
struct PathingCellHandle;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION : int; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSPathingCell {
public:
    // Preceding virtuals in the cell interface.
    virtual ~BSPathingCell();
    virtual void UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0;
    virtual bool operator==(const PathingCellHandle&) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>&) const = 0;
    virtual void UnknownVirtual38() = 0;
    virtual void UnknownVirtual40() = 0;
    virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>&) const = 0;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};


class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor>* pConnectedDoorsA;
    unsigned* pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell> spCell;
};

typedef const BSNavmeshInfo* Mesh;
typedef BSTSmartPointer<BSPathingDoor> Door;
template<class A> class BSNavmeshInfoPathBase {
public:
    BSTArray<Mesh,A> meshes;
    BSTArray<Door,A> doors;
};
struct BSScrapNavmeshInfoPath : BSNavmeshInfoPathBase<BSScrapArrayAllocator> {};

template<class N, class E> class AStarNode {
public:
    float fCost, fHeuristic;
};
template<class N, class E> class AStarQueue {
    float costLimit;  // guessed name
    AStarNode<N,E>* buckets[20];  // guessed: cost buckets, including the overflow bucket.
public:
    void AddNode(AStarNode<N,E>*);
};

template<class T, class A, unsigned Count> class BSTObjectArena : public A {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};
template<class N, class E, unsigned Count> class AStarNodeHeap :
    public BSTObjectArena<AStarNode<N,E>,BSTObjectArenaHeapAlloc,Count> {};

template<class K,class V,class Entry,class A,unsigned Bytes,unsigned Flags>
class BSTBTreePolicy : public A {
    struct Node;
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};
template<class K,class V,class Table> struct BSTHashMapTraits { typedef Table table_type; };
template<class Traits> class BSTHashMapBase : public Traits, public Traits::table_type {};
template<class K,class V,class Entry,class A,unsigned Bytes,unsigned Flags> class BSTBTree :
    public BSTHashMapBase<BSTHashMapTraits<K,V,BSTBTreePolicy<K,V,Entry,A,Bytes,Flags> > > {};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
    unsigned capacity;
    union { void* heapBuffer; char localBuffer[Bytes]; }; // Inline element storage.
};
template<class T, unsigned Capacity> class BSTSmallArray :
    public BSTArray<T,BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};

enum CREATE_ASTARNODE_RESULT { NodeCreated, CostImproved, CostUnchanged };  // value names guessed
template<class N,class E> struct CopyConstructNodeHelper {
    AStarNodeHeap<N,E,512>& heap;
    const N& data;
};

template<class N,class E,int Connections> class AStarSearch : public AStarSearchBase {
    typedef AStarNode<N,E> Node;
    struct MapEntry { uint64_t Key; Node* Value; };
    AStarNodeHeap<N,E,512> NodeHeap;
    BSTBTree<uint64_t,Node*,MapEntry,BSTObjectArenaHeapAlloc,2048,0> AStarNodeMap;
    AStarQueue<N,E> SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
protected:
    Node* pStartAStarNode;
private:
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<Node*, Connections> ConnectedNodes;
    bool bIsRunningInTasklet;

    template<class H> CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(uint64_t, float, const H&, Node*&);
public:
    Node* AddNode(uint64_t key, const N& data, float cost, float heuristic) {
        Node* node = 0;
        CopyConstructNodeHelper<N,E> helper = { NodeHeap, data };
        switch (GetOrCreateAStarNode(key, cost, helper, node)) {
        case NodeCreated:
            node->fHeuristic = heuristic;
            SearchQueue.AddNode(node);
        case CostImproved:
            return node;
        case CostUnchanged:
            return 0;
        }
        return 0;
    }
public:
    virtual ~AStarSearch();
    template<class A> bool Search(BSTArray<N,A>&, BSTArray<E,A>&, bool);
};

class BSNavmeshInfoSearch : public AStarSearch<Mesh,Door,22> {
    NiPoint3 StartLocation;
    Mesh pStartMesh;
    NiPoint3 GoalLocation;
    Mesh pGoalMesh;
    BSPathingLockData* pActorLockData;
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;
    bool bSameSpace;
    bool bReverseDoorLockCheck;
public:
    bool Pathfind(BSPathingLockData*, const NiPoint3&, Mesh, const NiPoint3&, Mesh,
                  BSScrapNavmeshInfoPath&, BSPathing::DOOR_LOCK_DISPOSITION, bool);
};

// src: PC_PDB_2019 0x1424fc480
bool BSNavmeshInfoSearch::Pathfind(BSPathingLockData* apActorLockData,
    const NiPoint3& aStartLocation, Mesh apStartMesh, const NiPoint3& aGoalLocation,
    Mesh apGoalMesh, BSScrapNavmeshInfoPath& arReturnPath,
    BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition, bool abReverseDoorLockCheck)
{
    StartLocation = aStartLocation;
    pStartMesh = apStartMesh;
    GoalLocation = aGoalLocation;
    pGoalMesh = apGoalMesh;
    DoorLockDisposition = aeDoorLockDisposition;
    pActorLockData = apActorLockData;
    bReverseDoorLockCheck = abReverseDoorLockCheck;
    bSameSpace = apStartMesh->spCell.pPtr->IsInSameSpace(apGoalMesh->spCell);

    float heuristic;
    if (bSameSpace) {
        const NiPoint3& start = pStartMesh->ApproxLocation;
        float dx = GoalLocation.x - start.x;
        float dy = GoalLocation.y - start.y;
        float dz = GoalLocation.z - start.z;
        float squaredDistance = dx * dx + dy * dy + dz * dz;
        heuristic = sqrtf(squaredDistance) * 0.1f;
    } else {
        heuristic = 1.0f;
    }
    AStarNode<Mesh,Door>* node = AddNode(reinterpret_cast<uint64_t>(apStartMesh),
                                         apStartMesh, 0.0f, heuristic);
    if (!pStartAStarNode)
        pStartAStarNode = node;
    return Search(arReturnPath.meshes, arReturnPath.doors, true);
}
}   // namespace ns_BSNavmeshInfoSearch_Pathfind

// @f4 0x1424fc820  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch {
struct Node;

struct Node
{
    __int64 m0; // +0x0
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    __int64 m28; // +0x28
    __int64 m30; // +0x30
};

signed char BSTBTreePolicy_GetAtImpl_BSNavmeshInfo(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_BSNavmeshInfo(__int64);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2(__int64, __int64, __int64);

int AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch(__int64 self, __int64 aiKey, float afCost, __int64 arHelper, __int64 arpRetNode)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned char bSNavmeshInfo;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    v1006 = (__int64)((__int64)(arpRetNode));
    v1007 = (__int64)((__int64)(self) + (__int64)80);
    v1008 = (__int64)((__int64)&aiKey);
    v1009 = (float)((float)(afCost));
    v1010 = (__int64)(v1007);
    v1011 = (__int64)(v1006);
    v1012 = (__int64)((__int64)(arHelper));
    bSNavmeshInfo = (unsigned char)BSTBTreePolicy_GetAtImpl_BSNavmeshInfo((__int64)(v1010), (__int64)(v1008), (__int64)(v1011));
    if (bSNavmeshInfo != (unsigned char)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1006)));
        if (!(v1009 < (float)*(float*)((char*)(v1026)))) {
            v1027 = (unsigned int)((int)2);
            goto LocalL;
        }
        v1028 = (__int64)(*(__int64*)((char*)(v1026) + 40));
        if (v1028 != (__int64)0) {
            v1029 = (__int64)(*(__int64*)((char*)(v1026) + 48));
            *(__int64*)((char*)(v1028)) = (__int64)(v1029);
        }
        v1030 = (__int64)(*(__int64*)((char*)(v1026) + 48));
        if (v1030 != (__int64)0) {
            v1031 = (__int64)(*(__int64*)((char*)(v1026) + 40));
            *(__int64*)((char*)(v1030) + 40) = (__int64)(v1031);
        }
        v1032 = (unsigned int)((unsigned int)0);
        *(__int64*)((char*)(v1026) + 40) = (__int64)(v1032);
        *(__int64*)((char*)(v1026) + 48) = (__int64)(v1032);
        v1033 = (__int64)(*(__int64*)((char*)(v1006)));
        *(float*)((char*)(v1033)) = (float)(v1009);
        v1027 = (unsigned int)((unsigned int)(v1032) + (unsigned int)1);
        goto LocalL;
    }
    v1034 = (__int64)(*(__int64*)((char*)(v1012)));
    v1035 = (__int64)(*(__int64*)((char*)(v1012) + 8));
    v1040 = (__int64)BSTObjectArena_Reserve_BSNavmeshInfo((__int64)(v1034));
    v1049 = (unsigned int)((unsigned int)0);
    if (v1040 != (__int64)0) {
        ((Node*)v1040)->m0 = (__int64)(v1049);
        v1050 = (__int64)(*(__int64*)((char*)(v1035)));
        (&((Node*)v1040)->m8)[0] = (__int64)(v1050);
        ((Node*)v1040)->m10 = (__int64)(v1049);
        ((Node*)v1040)->m18 = (__int64)(v1049);
        ((Node*)v1040)->m20 = (__int64)(v1049);
        ((Node*)v1040)->m28 = (__int64)(v1049);
        ((Node*)v1040)->m30 = (__int64)(v1049);
    } else {
        v1040 = (__int64)(v1049);
    }
    v1051 = (__int64)((__int64)(aiKey));
    *(__int64*)((char*)(v1006)) = (__int64)(v1040);
    v1052 = (__int64)(v1006);
    *(__int64*)((char*)(v1040) + 24) = (__int64)(v1051);
    v1053 = (__int64)(*(__int64*)((char*)(v1006)));
    v1054 = (__int64)(v1007);
    *(float*)((char*)(v1053)) = (float)(v1009);
    v1055 = (__int64)((__int64)&aiKey);
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2((__int64)(v1054), (__int64)(v1055), (__int64)(v1052));
    v1027 = (unsigned int)((unsigned int)(v1049));
    LocalL:;
    return (int)((int)(v1027));
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch

// @f4 0x1424fe150  bspathfinding/astarsearch.h:521
namespace ns_AStarSearch_BuildPathStep_BSNavmeshInfo {
struct Node {
    float f00;
    float f04;
    uint8_t pad08[0x18];
    Node* parent;
    Node** prev;
    Node* next;
};

struct SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Node** heapData;
        Node* inlineData[22];
    };
    uint32_t size;

    Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(Node* n, SmallArray* out) = 0;
    virtual bool IsGoal(Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    Node* buckets[20];
    Node* bestNode;
    Node* curNode;
    uint8_t pad120[0x18];
    SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_AddNode(void* ctx, Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    Node* next = 0;
    uint32_t i = 0;
    Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
}   // namespace ns_AStarSearch_BuildPathStep_BSNavmeshInfo
