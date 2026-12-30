// Functions of shared/pathfinding/searches/NavMeshSearchClosePoint in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

// @f4 0x140783120  bspathfinding/BSNavmeshSearchFilters.h:257
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavmeshSearchTriangleFlagFilter_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, in use while bit 31 of the capacity word is set)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacityAndLocal(0x80000000) {}

    unsigned int uiCapacityAndLocal;   // 0x00
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};


// src: PC_PDB_2019 (BSNavmeshFlagFilters: the filters, then the traversal flags at 0x54)
struct BSNavmeshFlagFilters
{
    struct FlagFilter
    {
        unsigned int uiFlag;
        float fCosts[3];
    };

    BSNavmeshFlagFilters() : uiFilterMask(0), uiFlags(0) {}

    void AddFlag(unsigned int auiFlag, float afCost, float afMinCost, float afMaxCost);
    void AddFlag(unsigned int auiFlag, bool abRequired, bool abForbidden, float afCost, float afMinCost, float afMaxCost);

    BSTArray<FlagFilter, BSTSmallArrayHeapAllocator<0x40> > kFilters;   // 0x00
    unsigned int uiFilterMask;                                          // 0x50
    unsigned int uiFlags;                                               // 0x54
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter, 88 bytes: its flag filters)
struct NavmeshSearchTriangleFlagFilter
{
    NavmeshSearchTriangleFlagFilter(float afPreferredCostMultiplier, float afPreferredCostCrossingMultiplier, bool abCanWalk, bool abCanSwim,
        bool abCanFloat, bool abCanFly, float afWaterCostMultiplier, float afWaterCrossingCostMultiplier, bool abLargeActor);

    BSNavmeshFlagFilters FlagFilters;   // 0x00
};

// Sets up the triangle filters for a mover: preferred triangles with their cost multipliers; water, required when it
// cannot walk and forbidden when it can neither swim, fly nor float, with its own multipliers; then the float and
// large-actor flags.
// src: PC_PDB_2019 0x140783120
NavmeshSearchTriangleFlagFilter::NavmeshSearchTriangleFlagFilter(float afPreferredCostMultiplier, float afPreferredCostCrossingMultiplier, bool abCanWalk,
    bool abCanSwim, bool abCanFloat, bool abCanFly, float afWaterCostMultiplier, float afWaterCrossingCostMultiplier, bool abLargeActor)
{
    FlagFilters.AddFlag(2, afPreferredCostMultiplier, 1.0f, afPreferredCostCrossingMultiplier);
    FlagFilters.AddFlag(4, !abCanWalk, !(abCanSwim || abCanFly || abCanFloat), afWaterCostMultiplier, 1.0f, afWaterCrossingCostMultiplier);
    if (!abCanFloat)
        FlagFilters.uiFlags |= 0x10;
    if (abLargeActor)
        FlagFilters.uiFlags |= 1;
}
}   // namespace ns_NavmeshSearchTriangleFlagFilter_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140784b90  bspathfinding/astarsearch.h:695
#pragma push_macro("LocalAStarNode")
#pragma push_macro("LocalBSFastNavmeshEdgeHandle")
#pragma push_macro("LocalBSFastNavmeshTriLocation")
#pragma push_macro("LocalBSTObjectArenaHeapAlloc")
#pragma push_macro("LocalBSTObjectArena")
// addr: 0x140784b90
// src: Fallout CopyConstructNodeHelper<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>::Create (PC_PDB_2019 0x140784b90)
// Shared/Pathfinding/Searches/NavMeshSearchClosePoint.cpp
// Reserves an A* node in the arena and copy-constructs it from the stored
// triangle location.


#define LocalBSFastNavmeshTriLocation BSFastNavmeshTriLocation
struct LocalBSFastNavmeshTriLocation
{
    unsigned __int64 iMeshID;        // +0x00
    unsigned short usTriangle;       // +0x08
    unsigned short usPad0A;          // +0x0A
    unsigned int uiPad0C;            // +0x0C
    NiPoint3 Location;     // +0x10
    unsigned int uiPad1C;            // +0x1C

    LocalBSFastNavmeshTriLocation(const LocalBSFastNavmeshTriLocation& arOther)
        : iMeshID(arOther.iMeshID), usTriangle(arOther.usTriangle), Location(arOther.Location) // used fields only
    { }
};

#define LocalBSFastNavmeshEdgeHandle BSFastNavmeshEdgeHandle
struct LocalBSFastNavmeshEdgeHandle
{
    unsigned __int64 unk00;          // +0x00
    unsigned __int64 unk08;          // +0x08
    unsigned __int64 unk10;          // +0x10
};

#define LocalAStarNode AStarNode
template <class T, class Edge>
class LocalAStarNode
{
public:
    float fCost;                             // +0x00
    float fHeuristic;                        // +0x04
    T NodeData;                              // +0x08
    Edge ParentLink;                         // +0x28
    unsigned __int64 iKey;                   // +0x40
    LocalAStarNode* pParentAStarNode;   // +0x48
    LocalAStarNode** ppPrevNode;        // +0x50
    LocalAStarNode* pNextNode;          // +0x58

    LocalAStarNode(const T& arData)
        : fCost(0.0f), fHeuristic(0.0f), NodeData(arData), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) // unlinked
    { }

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

typedef LocalAStarNode<LocalBSFastNavmeshTriLocation, LocalBSFastNavmeshEdgeHandle> NavNode;

struct LocalCopyConstructNodeHelper;

#define LocalBSTObjectArenaHeapAlloc BSTObjectArenaHeapAlloc
struct LocalBSTObjectArenaHeapAlloc
{
};

#define LocalBSTObjectArena BSTObjectArena
template <class T, class Alloc, int Size>
class LocalBSTObjectArena
{
    friend NavNode* CopyConstructNodeHelper_Create_BSFastNavmeshTriLocation(LocalCopyConstructNodeHelper* apThis);

private:
    void* Reserve();
};

struct LocalCopyConstructNodeHelper
{
    LocalBSTObjectArena<NavNode, LocalBSTObjectArenaHeapAlloc, 512>& rHeap;  // +0x00
    const LocalBSFastNavmeshTriLocation& rNode;                                              // +0x08
};

NavNode* CopyConstructNodeHelper_Create_BSFastNavmeshTriLocation(LocalCopyConstructNodeHelper* apThis)
{
    const LocalBSFastNavmeshTriLocation& rData = apThis->rNode;
    return new (apThis->rHeap.Reserve()) NavNode(rData);
}
#pragma pop_macro("LocalAStarNode")
#pragma pop_macro("LocalBSFastNavmeshEdgeHandle")
#pragma pop_macro("LocalBSFastNavmeshTriLocation")
#pragma pop_macro("LocalBSTObjectArenaHeapAlloc")
#pragma pop_macro("LocalBSTObjectArena")
