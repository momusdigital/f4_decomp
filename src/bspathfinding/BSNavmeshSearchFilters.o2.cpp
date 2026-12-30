// Functions of bspathfinding/BSNavmeshSearchFilters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "shared/INavmeshSearchFilterSet.h"
#include "MemoryManager.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmesh.h"

// @f4 0x142519db0  bspathfinding/BSNavmeshSearchFilters.cpp:40
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char INavmeshSearchFilterSet_vftable[];
}

void INavmeshSearchFilterSet_dtor(void* self)
{
    *(void**)self = INavmeshSearchFilterSet_vftable;
}

// @f4 0x142519fe0  bspathfinding/BSNavmeshSearchFilters.cpp:80
namespace ns_BSNavmeshSearchFilters_CanCrossEdge {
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

    char cFilterData[0x10];
};

class NavmeshSearchBadNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    char cFilterData[0x10];
};

class NavmeshSearchAvoidNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    char cFilterData[0x08];
};

class NavmeshSearchEdgeLengthFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    float fPreferredLength;
};

// src: PC_PDB_2019 (NavmeshSearchDistFromCenterFilter; its fields reasoned: keeps the search within a radius of a point)
class NavmeshSearchDistFromCenterFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        bool bInside = true;
        if (fMaxDistanceSquared > 0.0f)
        {
            const float fDX = arTraversalData.ToNodeCenter.x - pCenter->x;
            const float fDY = arTraversalData.ToNodeCenter.y - pCenter->y;
            const float fDZ = arTraversalData.ToNodeCenter.z - pCenter->z;
            bInside = fDX * fDX + fDY * fDY + fDZ * fDZ <= fMaxDistanceSquared;
        }
        return bInside;
    }

    const NiPoint3* pCenter;        // 0x00
    float fMaxDistanceSquared;      // 0x08
};


// src: PC_PDB_2019 (BSNavmeshSearchFilters, 448 bytes)
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet
{
public:
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x008
    NavmeshSearchLedgeFilter LedgeFilter;                           // 0x120
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;         // 0x128
    NavmeshSearchDoorFilter DoorFilter;                             // 0x138
    NavmeshSearchBadNodeFilter BadNodeFilter;                       // 0x148
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;            // 0x158
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;                   // 0x1b0
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;                 // 0x1b8
};

// src: PC_PDB_2019 0x142519fe0
bool BSNavmeshSearchFilters::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    return HighLevelSolutionFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && TriangleFlagsFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DistFromCenterFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && LedgeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DoorFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && BadNodeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && AvoidNodeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && EdgeLengthFilter.CanCrossEdge(arTraversalData, arfInOutCost);
}
}   // namespace ns_BSNavmeshSearchFilters_CanCrossEdge

// @f4 0x14251a1c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSNavmeshSearchFilters_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNavmeshSearchFilters_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x14251a220
namespace ns_INavmeshSearchFilterSet_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (INavmeshSearchFilterSet, vtable slot 0 is its scalar deleting destructor)
class INavmeshSearchFilterSet
{
public:
	virtual ~INavmeshSearchFilterSet() {}

	void* INavmeshSearchFilterSet_scalar_deleting_dtor(unsigned int flags);
};

void* INavmeshSearchFilterSet::INavmeshSearchFilterSet_scalar_deleting_dtor(unsigned int flags)
{
	this->INavmeshSearchFilterSet::~INavmeshSearchFilterSet();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_INavmeshSearchFilterSet_scalar_deleting_dtor

// @f4 0x14251a270  bspathfinding/BSNavmeshSearchFilters.h:319
extern const float real_3f800000;  // the base factor

float BSPathingAvoidNodeArray_GetCostForPoint(void* source, const void* point);

// Scales *factor by the source's value at the point (+0xC of the record, BSPathingAvoidNodeArray_GetCostForPoint) plus real_3f800000, when the
// holder has a source; always answers true.
bool NavmeshSearchAvoidNodeFilter_CanCrossEdge(void** holder, const char* record, float* factor)
{
    if (*holder) {
        *factor = (BSPathingAvoidNodeArray_GetCostForPoint(*holder, record + 0xC) + real_3f800000) * *factor;
    }
    return true;
}

// @f4 0x14251a2b0  bspathfinding/BSNavmeshSearchFilters.h:219
namespace ns_NavmeshSearchBadNodeFilter_CanCrossEdge {

struct BSFastNavmeshTriHandle {
    const BSNavmesh* mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
    bool operator==(const BSFastNavmeshEdgeHandle &rhs) const {
        return mesh == rhs.mesh && triangle == rhs.triangle && edge == rhs.edge;
    }
};

struct NavmeshSearchTraversalData {
    NiPoint3 from;
    NiPoint3 to;
    BSFastNavmeshEdgeHandle edge;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    const T &operator[](unsigned i) const { return static_cast<const T *>(data)[i]; }
};

struct NavmeshSearchBadNodeFilter {
    const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
    float fBadNodeCostMultiplier;
    bool CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData, float &arfInOutCost);
};

// src: PC_PDB_2019 0x14251a2b0
bool NavmeshSearchBadNodeFilter::CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData,
                                              float &arfInOutCost) {
    bool bFound = false;
    const unsigned count = rBadNodes.size;
    for (unsigned i = 0; i < count && !bFound; ++i) {
        if (rBadNodes[i] == arTraversalData.edge) {
            arfInOutCost *= fBadNodeCostMultiplier;
            bFound = true;
        }
    }
    return true;
}
}   // namespace ns_NavmeshSearchBadNodeFilter_CanCrossEdge
