#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <limits.h>
#include "shared/BSPathingRequest.h"
#include "shared/MovementMessage.h"
#include "shared/IPathBuilder.h"
#include "types/BSVirtualPathingNode.h"

// The two location calls take the receiver first. The shared layout has no methods.
extern bool BSPathingLocation_ResolveNavMeshInfoOnly(BSPathingLocation *self);
extern const BSNavmeshInfo *BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation *self);

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;

  public:
    void Reserve(unsigned reserve) {
        size = 0;
        Functor f(this);
        InitialReserve(f, reserve > size ? reserve : size, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void Clear() {
        if (data)
            size = 0;
    }
    T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
    unsigned AddUninitialized() {
        Functor f(this);
        return BSTArrayBase::AddUninitialized(f, capacity, sizeof(T));
    }
    __forceinline void Add(const T &v) {
        unsigned i = AddUninitialized();
        if (i != ~0u)
            new (&(*this)[i]) T(v);
    }
    unsigned Find(unsigned start, T value) const {
        unsigned found = ~0u;
        for (unsigned i = start; i < size && found == ~0u; ++i)
            if ((*this)[i] == value)
                found = i;
        return found;
    }
};

class BSNavmeshInfo {
  public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<class BSPathingDoor, BSTSmartPointerIntrusiveRefCount> *pConnectedDoorsA;
    unsigned *pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;

    unsigned short QAdjacentMeshCount() const {
        const unsigned &fixedCount = usAdjacentMeshCount;
        return static_cast<unsigned short>(fixedCount + AdjacentDynamicMeshesA.size);
    }
    unsigned QAdjacentMesh(unsigned short aIndex) const {
        unsigned id = 0;
        if (aIndex < usAdjacentMeshCount) {
            if (pAdjacentMeshesA)
                id = pAdjacentMeshesA[aIndex];
        } else {
            aIndex -= usAdjacentMeshCount;
            if (aIndex < AdjacentDynamicMeshesA.size)
                id = static_cast<unsigned *>(AdjacentDynamicMeshesA.data)[aIndex];
        }
        return id;
    }
    __forceinline bool ContainsAdjacentMesh(unsigned auiID) const {
        bool found = false;
        const unsigned short count = QAdjacentMeshCount();
        for (unsigned short i = 0; !found && i < count; ++i) {
            found = QAdjacentMesh(i) == auiID;
        }
        return found;
    }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSPathingRequest *pPtr;
};

class BSPathingSolution;
template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSPathingSolution *pPtr;
    BSPathingSolution *operator->() const { return pPtr; }
};

template <> class BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> {
  public:
    MovementMessage *pPtr;
};


template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>> {
    // The top capacity bit selects the two embedded nodes in the shared buffer.
    struct Storage {
        unsigned capacity;
        union {
            BSVirtualPathingNode *heap;
            BSVirtualPathingNode local[2];
        };
    };
    Storage &Buffer() { return *reinterpret_cast<Storage *>(ExtendedBuffer); }
  public:
    BSVirtualPathingNode *begin() {
        Storage &s = Buffer();
        return (static_cast<int>(s.capacity) & INT_MIN) ? s.local : s.heap;
    }

  private:
    BSVirtualPathingNode *QBuffer() {
        Storage &s = Buffer();
        return (s.capacity & 0x80000000) ? s.local : s.heap;
    }

  public:
    BSVirtualPathingNode &operator[](const unsigned &i) { return QBuffer()[i]; }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
  public:
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    BSVirtualPathingNode *GetVirtualNode(unsigned aiIndex) { return &VirtualPathingNodes[aiIndex]; }
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
};


class BSPathBuilder : public IPathBuilder {
    BSPathingLocation StartLocation;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    ScrapHeap *pScrapHeap;
    bool bPathUpdate;
    struct VirtualNodeSegment {
        int first, last;
        bool hasNavMesh;
    };
    bool FindVirtualNodeSegments(BSScrapArray<VirtualNodeSegment> &);
};

// src: PC_PDB_2019 0x142522880
bool BSPathBuilder::FindVirtualNodeSegments(BSScrapArray<VirtualNodeSegment> &aRetSegmentArray) {
    aRetSegmentArray.Clear();
    const int first = spSolution->iFirstLoadedVirtualNodeIndex;
    const int last = spSolution->iLastLoadedVirtualNodeIndex;
    BSScrapArray<bool> NodesHaveNavMeshInfo;
    NodesHaveNavMeshInfo.Reserve(last - first + 1);
    for (int i = first; i <= last; ++i) {
        const unsigned char clientData = spSolution->GetVirtualNode(i)->Location.uiClientData;
        unsigned index = NodesHaveNavMeshInfo.AddUninitialized();
        new (&NodesHaveNavMeshInfo[index]) bool((clientData & 1) != 0);
    }

    int current = first;
    while (current <= last) {
        unsigned begin = NodesHaveNavMeshInfo.Find(current - first, true);
        if (begin != ~0u) {
            int end = static_cast<int>(NodesHaveNavMeshInfo.Find(begin, false)) - 1;
            if (end == -2)
                end = NodesHaveNavMeshInfo.size - 1;
            int start = begin + first;
            end += first;
            if (start > current) {
                VirtualNodeSegment noNavmeshSegment = {current, start - 1, false};
                aRetSegmentArray.Add(noNavmeshSegment);
            }

            for (int i = start + 1; i <= end; ++i) {
                BSVirtualPathingNode *nodes = spSolution->VirtualPathingNodes.begin();
                BSPathingLocation &prev = nodes[static_cast<unsigned>(i - 1)].Location;
                BSPathingLocation &next = spSolution->GetVirtualNode(i)->Location;
                BSPathingLocation_ResolveNavMeshInfoOnly(&prev);
                BSPathingLocation_ResolveNavMeshInfoOnly(&next);
                const BSNavmeshInfo *before = BSPathingLocation_GetBestNavMeshInfo(&prev), *after = BSPathingLocation_GetBestNavMeshInfo(&next);
                if (!before || !after)
                    return false;

                if (before != after) {
                    const unsigned nextMeshID = after->NavMeshID;
                    if (!before->ContainsAdjacentMesh(nextMeshID)) {
                        VirtualNodeSegment navmeshSegment = {start, i - 1, true};
                        aRetSegmentArray.Add(navmeshSegment);
                        start = i;
                    }
                }
            }

            VirtualNodeSegment navmeshSegment = {start, end, true};
            aRetSegmentArray.Add(navmeshSegment);
            current = end + 1;
        } else {
            VirtualNodeSegment noNavmeshSegment = {current, last, false};
            aRetSegmentArray.Add(noNavmeshSegment);
            current = last + 1;
        }
    }
    return true;
}
