#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <type_traits>
#include "shared/MovementMessage.h"
#include "types/BSPathingNode.h"
#include "types/BSVirtualPathingNode.h"

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPtr;

// src: PC_PDB_2019 class names and method symbols. Reference count inferred from release.
struct BSIntrusiveRefCounted {
    long refCount;
};

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell();

private:
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void UnresolvedSlot09();
    virtual void UnresolvedSlot10();

public:
    virtual bool IsInSameSpace(const PathingCellPtr& other) const = 0;
};

class BSPathingCellManager {
public:
    virtual float GetExteriorCellWidth();
    // src: PC_PDB_2019 override Pathing::GetPathingCell.
    virtual bool GetPathingCell(const NiPoint3& location, const PathingCellPtr& hint, PathingCellPtr& result) = 0;
};

// src: PC_PDB_2019 singleton name.
extern BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

// src: PC_PDB_2019 target callee symbols.
extern const PathingCellPtr* BSPathingLocation_GetCell(const BSPathingLocation* location);
extern void BSPathingLocation_SetLocationAndCell(BSPathingLocation* location, const NiPoint3& point, const PathingCellPtr& cell);



// src: PC_PDB_2019 BSVirtualPathingNode::IsVirtualTeleportDoorNode.
extern bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(const BSVirtualPathingNode* node);

template<class T, int InlineCount> class BSTSmallArray;

// src: small array allocator layout inferred from inline and heap storage selection.
template<>
class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > {
    struct Storage {
        unsigned int allocSize : 31;
        unsigned int usingInternalBuffer : 1;
        union {
            const BSVirtualPathingNode* heapNodes;
            std::aligned_storage<sizeof(BSVirtualPathingNode[2]), __alignof(BSVirtualPathingNode)>::type inlineNodes;
        };
    };
    static_assert(sizeof(Storage) == sizeof(BSTSmallArrayHeapAllocator<112>), "Small-array storage layout");

public:
    unsigned int UsesInlineBuffer() const
    {
        return reinterpret_cast<const Storage*>(ExtendedBuffer)->usingInternalBuffer;
    }

    const BSVirtualPathingNode* GetInlineBuffer() const
    {
        const Storage* storage = reinterpret_cast<const Storage*>(ExtendedBuffer);
        return reinterpret_cast<const BSVirtualPathingNode*>(&storage->inlineNodes);
    }

    const BSVirtualPathingNode* GetBuffer(unsigned int usesInlineBuffer, const BSVirtualPathingNode* inlineBuffer) const
    {
        const Storage* storage = reinterpret_cast<const Storage*>(ExtendedBuffer);
        return usesInlineBuffer ? inlineBuffer : storage->heapNodes;
    }

    const BSVirtualPathingNode* GetBuffer() const
    {
        const Storage* storage = reinterpret_cast<const Storage*>(ExtendedBuffer);
        return GetBuffer(storage->usingInternalBuffer, GetInlineBuffer());
    }

    const BSVirtualPathingNode& operator[](unsigned int index) const { return GetBuffer()[index]; }
    unsigned int GetSize() const { return size; }
};

// src: PC_PDB_2019 class layout.
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    bool ComputeApproxLocationForParameter(float afParameter, BSPathingLocation& arRetLocation) const;

    // src: PC_PDB_2019 0x14249e930
    void GetPrevAndNextNodeIndex(float afParameter, int& firstIndex, int& secondIndex) const
    {
        unsigned int nodeCount = VirtualPathingNodes.GetSize();
        if (afParameter == static_cast<float>(nodeCount - 1)) {
            firstIndex = nodeCount - 2;
            secondIndex = nodeCount - 1;
        } else {
            firstIndex = static_cast<int>(afParameter);
            if (afParameter - static_cast<float>(firstIndex) == 0.0f &&
                BSVirtualPathingNode_IsVirtualTeleportDoorNode(&VirtualPathingNodes[static_cast<unsigned int>(firstIndex)])) {
                --firstIndex;
            }
            secondIndex = firstIndex + 1;
        }
    }

private:
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

static_assert(sizeof(BSVirtualPathingNode) == 0x38, "Virtual pathing node stride");
static_assert(sizeof(BSPathingSolution) == 0xb0, "Pathing solution layout");

// src: PC_PDB_2019 0x14249ecd0
bool BSPathingSolution::ComputeApproxLocationForParameter(float afParameter, BSPathingLocation& arRetLocation) const
{
    int firstIndex;
    int secondIndex;
    GetPrevAndNextNodeIndex(afParameter, firstIndex, secondIndex);

    const unsigned int fromIndex = static_cast<unsigned int>(firstIndex);
    const unsigned int toIndex = static_cast<unsigned int>(secondIndex);
    const BSVirtualPathingNode& firstNode = VirtualPathingNodes[fromIndex];
    const BSVirtualPathingNode& secondNode = VirtualPathingNodes[toIndex];
    bool found = BSPathingLocation_GetCell(&firstNode.Location)->pPtr->IsInSameSpace(
        *BSPathingLocation_GetCell(&secondNode.Location));
    if (found) {
        // Q14: Keep the manager lookup and cell initialization ordered around the interpolation.
        float fraction = afParameter - static_cast<float>(firstIndex);
        BSPathingCellManager* manager = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
        const NiPoint3& origin = firstNode.Location.Location;
        const NiPoint3& destination = secondNode.Location.Location;
        NiPoint3 resultLoc(origin);
        resultLoc += (destination - origin) * fraction;
        PathingCellPtr spcell;
        spcell.pPtr = nullptr;
        const BSVirtualPathingNode& hintNode = VirtualPathingNodes[fromIndex];
        found = manager->GetPathingCell(resultLoc, *BSPathingLocation_GetCell(&hintNode.Location), spcell);
        if (found)
            BSPathingLocation_SetLocationAndCell(&arRetLocation, resultLoc, spcell);

        BSPathingCell* cell = spcell.pPtr;
        if (cell && _InterlockedDecrement(&cell->refCount) == 0)
            delete cell;
    }

    return found;
}
