#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/AStarSearchBase.h"

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    BSTSmartPointer() : pPtr(0) {}
    // Q14: Acquire(T *) helper colors the loaded door pointer in plain-pointer pass while keeping both null tests
    void Acquire(T *p) {
        pPtr = p;
        p->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer &r) : pPtr(0) {
        // Q14: Copy into an initially null smart pointer only when the source holds a door (keeps both null tests)
        if (r.pPtr)
            Acquire(r.pPtr);
    }
    ~BSTSmartPointer() {
        T *p = pPtr;
        if (p && !p->DecRef())
            delete p;
    }
    BSTSmartPointer &operator=(const BSTSmartPointer &r) {
        T *old = pPtr;
        if (r.pPtr != old) {
            if (r.pPtr)
                r.pPtr->IncRef();
            pPtr = r.pPtr;
            if (old && !old->DecRef())
                delete old;
        }
        return *this;
    }
    void reset() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            if (!old->DecRef())
                delete old;
        }
    }
    operator bool() const { return pPtr != 0; }
    T *operator->() const { return pPtr; }
    T *pPtr;
};

class BSPathingCell {
  public:
    virtual ~BSPathingCell();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual bool IsLoaded() const;
};

class BSNavmesh;
class BSPathingDoor;
struct BSCompressedNavmeshBounds;

class BSNavmeshInfo {
  public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor> *pConnectedDoorsA;
    unsigned *pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh *pNavMesh;
    BSCompressedNavmeshBounds *pBounds;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;

    unsigned GetAdjacentMeshID(unsigned short ausIndex) const {
        unsigned uiID = 0;
        if (ausIndex < usAdjacentMeshCount) {
            if (pAdjacentMeshesA)
                uiID = pAdjacentMeshesA[ausIndex];
        } else {
            ausIndex -= usAdjacentMeshCount;
            if (ausIndex < AdjacentDynamicMeshesA.size)
                uiID = static_cast<const unsigned *>(AdjacentDynamicMeshesA.QBuffer())[ausIndex];
        }
        return uiID;
    }
};

extern void BSPathingLocation_ctor(BSPathingLocation *);
extern void BSPathingLocation_dtor(BSPathingLocation *);
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation *);

// Each side of a door owns a location until this iteration ends.
struct DoorLocation : BSPathingLocation {
    DoorLocation() { BSPathingLocation_ctor(this); }
    ~DoorLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingDoor : public BSIntrusiveRefCounted {
  public:
    virtual ~BSPathingDoor();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual bool GetThisSideLocation(BSPathingLocation &arLocation) const;
    virtual bool GetOtherSideLocation(BSPathingLocation &arLocation) const;
    virtual void GetThisSideHeading();
    virtual void GetOtherSideHeading();
    virtual void GetApproachDistance();
    virtual float GetTraversalCost() const;
    virtual void GetLockedDoor(BSTSmartPointer<BSPathingDoor> &aspDoor) const;
};

class BSPathingLockData {
  public:
    virtual ~BSPathingLockData();
    virtual void GetType();
    virtual void Unk02();
    virtual bool CanTraverseDoor(const BSTSmartPointer<BSPathingDoor> &aspDoor, float &afCost) const;
    virtual bool CanUnlockDoor(const BSTSmartPointer<BSPathingDoor> &aspDoor) const;
};

class BSNavmeshInfoMap {
  public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned auiNavMeshID);
    virtual BSNavmeshInfo *GetNavmeshInfo(unsigned auiNavMeshID);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

template <class Data, class Link> class AStarNode {
  public:
    float fCost, fHeuristic;
    Data NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    const AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;
    void unlink() {
        if (ppPrevNode)
            *ppPrevNode = pNextNode;
        if (pNextNode)
            pNextNode->ppPrevNode = ppPrevNode;
        ppPrevNode = 0;
        pNextNode = 0;
    }
    AStarNode() : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
typedef AStarNode<const BSNavmeshInfo *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>> Node;

template <class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>> {
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Storage;
    struct Buffer {
        unsigned flagsAndCapacity;
        union {
            T local[N];
            T *heap;
        };
    };

  public:
    void Add(const T &value) {
        // The capacity bit selects inline storage. Appending can move the elements to the heap.
        Buffer &buffer = *reinterpret_cast<Buffer *>(this->ExtendedBuffer);
        unsigned index = this->AddUninitialized(BSTArrayAllocatorFunctor<Storage>(this),
                                                buffer.flagsAndCapacity & 0x7fffffff, sizeof(T));
        if (index != ~0u) {
            T *data = (buffer.flagsAndCapacity & 0x80000000) ? buffer.local : buffer.heap;
            new (data + index) T(value);
        }
    }
};
typedef BSTSmallArray<Node *, 22> Connections;

template <class T, class Allocator, unsigned N> class BSTObjectArena {
    struct Page;
    Page *pHead, **ppTail, *pCurr, *pAvail;
    char *pCurrAddPos, *pCurrHeadPos;
    unsigned Size;
    void *Reserve();

  public:
    T *Create() { return new (Reserve()) T; }
};

template <class Data, class Link, int N> class AStarNodeHeap {
  public:
    BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, N> Arena;
    AStarNode<Data, Link> *AllocateNode() { return Arena.Create(); }
};

template <class Data, class Link> struct DefaultConstructNodeHelper {
    typedef AStarNodeHeap<Data, Link, 512> Heap;
    Heap &rHeap;
    explicit DefaultConstructNodeHelper(Heap &arHeap) : rHeap(arHeap) {}
    AStarNode<Data, Link> *Create() const { return rHeap.AllocateNode(); }
};

template <class Key, class Value, class Pair, class Allocator, int PageSize, int Flags> class BSTBTreePolicy {
  public:
    bool SetAtImpl(const Key &arKey, const Value &arValue);
    struct Page {
        Pair entries[84];
        Page *children[85];
        unsigned count;
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Page *root, *pAvailNodes;

    // Q14: Key passed by value to Find (by reference to SetAtImpl) and page->count cached in const unsigned count
    bool Find(Key k, Value &out) const {
        for (Page *page = root; page;) {
            const unsigned count = page->count;
            unsigned low = 0, high = count;
            while (low < high) {
                unsigned mid = (low + high) / 2;
                if (k <= page->entries[mid].key)
                    high = mid;
                else
                    low = mid + 1;
            }
            if (high < count && page->entries[high].key == k) {
                out = page->entries[high].value;
                return true;
            }
            page = page->children[high];
        }
        return false;
    }
};


template <class Data, class Link, int N> class AStarSearch : public AStarSearchBase {
  public:
    struct MapEntry {
        unsigned __int64 key;
        AStarNode<Data, Link> *value;
    };
    typedef AStarNode<Data, Link> Node;
    typedef BSTBTreePolicy<unsigned __int64, Node *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeIndex;
    virtual bool GetNodeConnections(const Node *, BSTSmallArray<Node *, N> &) = 0;

  protected:
    AStarNodeHeap<Data, Link, 512> NodeHeap;
    struct NodeMap {
        char traits[8];
        NodeIndex policy;
    } AStarNodeMap;
    char searchData[0x200 - 0x68];

    enum CREATE_ASTARNODE_RESULT { Created, Improved, Unchanged };

    template <class Helper>
    __forceinline CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 key, float cost, const Helper &arHelper,
                                                               Node *&pnode) {
        // Q14: Local reference to map policy keeps index bound across Find and SetAtImpl
        NodeIndex &index = AStarNodeMap.policy;
        if (index.Find(key, pnode)) {
            if (cost >= pnode->fCost)
                return Unchanged;
            pnode->unlink();
            pnode->fCost = cost;
            return Improved;
        }
        pnode = arHelper.Create();
        pnode->iKey = key;
        pnode->fCost = cost;
        index.SetAtImpl(key, pnode);
        return Created;
    }

    __forceinline CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
                                                               Node *&arpRetNode) {
        DefaultConstructNodeHelper<Data, Link> constructNodeHelper(NodeHeap);
        return GetOrCreateAStarNode(aiKey, afCost, constructNodeHelper, arpRetNode);
    }
};

namespace BSPathing {
enum DOOR_LOCK_DISPOSITION { SkipLockedDoors, IgnoreDoorLocks, PenalizeLockedDoors };
}

class BSNavmeshInfoSearch : public AStarSearch<const BSNavmeshInfo *, BSTSmartPointer<BSPathingDoor>, 22> {
  public:
    virtual bool GetNodeConnections(const Node *apNode, Connections &aRetNodes) override;
    NiPoint3 StartLocation;
    const BSNavmeshInfo *pStartMesh;
    NiPoint3 GoalLocation;
    const BSNavmeshInfo *pGoalMesh;
    BSPathingLockData *pActorLockData;
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;
    bool bSameSpace;
    bool bReverseDoorLockCheck;
    bool bRestrictToLoadedArea;
};

extern float fMinimalUsePathingCostSC_uValue_str;
extern const float real_3dcccccd; // heuristic scale (0.1)
extern const float real_40400000; // cost multiplier outside the preferred range (3.0)

// src: PC_PDB_2019 0x1424fbb00
bool BSNavmeshInfoSearch::GetNodeConnections(const Node *apNode, Connections &aRetNodes) {
    const BSNavmeshInfo *pInfo = apNode->NodeData;
    float fNodeCost = apNode->fCost;
    // Q14: Read dynamic mesh count before the preference clamp to match addition order
    unsigned short dynamicCount = static_cast<unsigned short>(pInfo->AdjacentDynamicMeshesA.size);
    float fPreferred = 1.0f - pInfo->fPreferredPercent;
    if (!(fPreferred > 0.1f))
        fPreferred = 0.1f;
    unsigned short usCount = dynamicCount + pInfo->usAdjacentMeshCount;
    for (unsigned short i = 0; i < usCount; ++i) {
        BSNavmeshInfoMap *pInfoMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        BSNavmeshInfo *pOther = pInfoMap->GetNavmeshInfo(pInfo->GetAdjacentMeshID(i));
        if (!pOther)
            continue;
        if (bRestrictToLoadedArea && !(pOther->spCell.pPtr && pOther->spCell.pPtr->IsLoaded()))
            continue;
        const NiPoint3 &from = pInfo == pStartMesh ? StartLocation : pInfo->ApproxLocation;
        const NiPoint3 &to = pOther == pGoalMesh ? GoalLocation : pOther->ApproxLocation;
        float fMultiplier = i >= pInfo->usPreferredStartIndex ? 1.0f : real_40400000;
        unsigned __int64 key = reinterpret_cast<unsigned __int64>(pOther);
        float fCost = (to - from).Length() * fPreferred * fMultiplier + fNodeCost;
        Node *pnode;
        switch (GetOrCreateAStarNode(key, fCost, pnode)) {
        case Created:
            pnode->NodeData = pOther;
            if (bSameSpace)
                pnode->fHeuristic = (GoalLocation - pOther->ApproxLocation).Length() * real_3dcccccd;
            else
                pnode->fHeuristic = 1.0f;
        // Fall through to clear the incoming door.
        case Improved:
            pnode->ParentLink.reset();
            aRetNodes.Add(pnode);
            break;
        }
    }

    if (pActorLockData || DoorLockDisposition == BSPathing::IgnoreDoorLocks) {
        unsigned short usDoorCount = pInfo->usConnectedDoorCount;
        for (unsigned short i = 0; i < usDoorCount; ++i) {
            BSTSmartPointer<BSPathingDoor> spdoorToCheck(pInfo->pConnectedDoorsA[i]);
            if (!spdoorToCheck)
                continue;
            float fdoorAdditionalCost = 0.0f;
            if (pActorLockData) {
                BSTSmartPointer<BSPathingDoor> spLockedDoor(spdoorToCheck);
                if (bReverseDoorLockCheck)
                    spdoorToCheck->GetLockedDoor(spLockedDoor);
                if (spLockedDoor) {
                    if (!pActorLockData->CanUnlockDoor(spLockedDoor)) {
                        switch (DoorLockDisposition) {
                        case BSPathing::SkipLockedDoors:
                            continue;
                        case BSPathing::PenalizeLockedDoors:
                            fdoorAdditionalCost = fMinimalUsePathingCostSC_uValue_str;
                            break;
                        }
                    }
                    if (!pActorLockData->CanTraverseDoor(spLockedDoor, fdoorAdditionalCost))
                        continue;
                }
            }
            DoorLocation thisSideDoorLoc;
            DoorLocation otherSideDoorLoc;
            if (spdoorToCheck->GetThisSideLocation(thisSideDoorLoc) &&
                spdoorToCheck->GetOtherSideLocation(otherSideDoorLoc) && BSPathingLocation_ResolveNavMeshInfo(&otherSideDoorLoc) &&
                (!bRestrictToLoadedArea ||
                 (otherSideDoorLoc.spCell.pPtr && otherSideDoorLoc.spCell.pPtr->IsLoaded()))) {
                const BSNavmeshInfo *pOther = otherSideDoorLoc.pNavMesh;
                const NiPoint3 &from = pInfo == pStartMesh ? StartLocation : pInfo->ApproxLocation;
                const NiPoint3 &to = pOther == pGoalMesh ? GoalLocation : pOther->ApproxLocation;
                NiPoint3 toDoor = thisSideDoorLoc.Location - from;
                NiPoint3 fromDoor = to - otherSideDoorLoc.Location;
                fdoorAdditionalCost += spdoorToCheck->GetTraversalCost();
                unsigned __int64 key = reinterpret_cast<unsigned __int64>(pOther);
                float fCost = toDoor.Length() * real_40400000 + fNodeCost + fromDoor.Length() * real_40400000 +
                              fdoorAdditionalCost;
                Node *pnode;
                switch (GetOrCreateAStarNode(key, fCost, pnode)) {
                case Created:
                    pnode->NodeData = pOther;
                    if (bSameSpace)
                        pnode->fHeuristic = (GoalLocation - thisSideDoorLoc.Location).Length() * real_3dcccccd;
                    else
                        pnode->fHeuristic = 1.0f;
                // Fall through to attach the door.
                case Improved:
                    pnode->ParentLink = spdoorToCheck;
                    aRetNodes.Add(pnode);
                    break;
                }
            }
        }
    }
    return true;
}
