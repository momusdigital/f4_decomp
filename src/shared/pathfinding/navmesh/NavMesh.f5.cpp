// Functions of shared/pathfinding/navmesh/NavMesh in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include <float.h>
#include <math.h>
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include <utility>
#include "shared/TESChildCell.h"
#include "types/BSNavmeshClosedDoorInfo.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshWaypoint.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshObstacleUndoData.h"
#include "types/BSPathingCell.h"
#include "types/ExtraDataList.h"
#include "types/INTERIOR_DATA.h"
#include "types/LOADED_CELL_DATA.h"
#include "types/BGSLightingTemplate.h"
#include "types/TESFullName.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"

// @f4 0x14073f830  shared/pathfinding/navmesh/NavMesh.cpp:2123
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_NavMesh_CheckNavMesh {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14073f830, Shared/Pathfinding/NavMesh/NavMesh.cpp (NavMesh.obj).
// Q14: Keep GetData and AddUninitialized separate, as in the array helpers for mesh edits.
// This lets the two door removals share a body while only the first expands here.
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->QBuffer()); }
    const T* GetData() const { return static_cast<const T*>(this->QBuffer()); }
    T& operator[](unsigned index) { return GetData()[index]; }
    const T& operator[](unsigned index) const { return GetData()[index]; }
    // Q14: Preserve the caller's 16-bit index through the bound check.
    template<class Index> const T* GetAt(Index index) const { return index < QSize() ? &(*this)[index] : nullptr; }
    unsigned QSize() const { return this->size; }
    unsigned AddUninitialized() {
        unsigned capacity = this->QAllocSize();
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
    }
    unsigned Add(const T& item) {
        unsigned index = AddUninitialized();
        if (index != static_cast<unsigned>(-1))
            new (GetData() + index) T(item);
        return index;
    }
};

// The PDB names both enums but not their values; the value names below are ours.
enum NAV_WARNING_LEVEL { kWarningLevel1 = 1, kWarningLevel4 = 4 };
enum NAV_WARNING_TYPE { kWarningType0 = 0, kWarningType1 = 1, kWarningType2 = 2, kWarningType3 = 3 };

struct NavMeshWarningData {
    NavMeshWarningData(unsigned id, unsigned short triangle0, unsigned short triangle1, NAV_WARNING_LEVEL level,
                       NAV_WARNING_TYPE type)
        : NavmeshID(id), iTriangle0(triangle0), iTriangle1(triangle1), eLevel(level), eType(type) {
        if (iTriangle1 < iTriangle0)
            std::swap(iTriangle0, iTriangle1);
    }

    unsigned NavmeshID;
    unsigned short iTriangle0;
    unsigned short iTriangle1;
    NAV_WARNING_LEVEL eLevel;
    NAV_WARNING_TYPE eType;
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;

    // Q14: GetVert takes an unsigned index for zero extension.
    unsigned short GetVert(unsigned aiVertIndex) const { return Vertices[aiVertIndex]; }
    bool IsEdgeExtraInfo(int edge) const { return (TriangleFlags & (1 << edge)) != 0; }
    bool HasFlag(unsigned flag) const { return (TriangleFlags & flag) > 0; }
    bool EdgeFlag(int edge) const { return ((TriangleFlags >> edge) & 1) != 0; }
    void SetTriangle(int edge, unsigned short triangle) {
        TriangleFlags &= ~(1 << edge);
        Triangles[edge] = triangle;
    }
};

struct BSNavmeshTriangleEdgePortal {
    unsigned OtherMeshID;
    unsigned short sTriangle;
    unsigned char EdgeIndex;
};

struct BSNavmeshEdgeExtraInfo {
    unsigned eType;
    BSNavmeshTriangleEdgePortal Portal;
};

class TESObjectREFR;
// DoorHandle and DoorTeleportData are our names for the handle and teleport record.
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DoorHandle;

class PathingDoor {
public:
    virtual ~PathingDoor();
    DoorHandle QDoor() const;
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}
    ~BSTSmartPointer() {
        T* pointer = object;
        if (pointer && !pointer->DecRef())
            delete pointer;
    }
    T* operator->() const { return object; }
    T* object;
};

struct BSNavmeshTriangleDoorPortal {
    BSTSmartPointer<PathingDoor> spDoor;
    unsigned short iOwningTriangleIndex;
};

// @f4-second-body 0x140748100
void BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_RemoveFast(BSTArray<BSNavmeshTriangleDoorPortal>* portals, unsigned aiIndex, unsigned aiHowMany) {
    unsigned moveCount = aiHowMany;
    const unsigned remaining = portals->size - aiIndex - aiHowMany;
    if (remaining < aiHowMany)
        moveCount = remaining;
    BSNavmeshTriangleDoorPortal* first = &(*portals)[aiIndex];
    for (unsigned i = 0; i < aiHowMany; ++i)
        first[i].~BSNavmeshTriangleDoorPortal();
    portals->MoveItems(portals->data, aiIndex, portals->size - moveCount, moveCount, sizeof(BSNavmeshTriangleDoorPortal));
    portals->size -= aiHowMany;
}

class BSNavmeshInfo;
class TESObjectCELL;

// Our layout name for the 48-byte hash maps and sets.
struct NavTable {
    uint64_t allocator;
    unsigned bucketPolicy, capacity, freeCount, lastFree;
    const void* sentinel;
    void* allocationPolicy;
    void* entries;
};

class BSNavmeshGrid {
public:
    unsigned GridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short>* pGridData;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual unsigned GetNavMeshID() const;
    void DeleteExtraEdgeInfo(unsigned short edgeIndex);
    void FlipTriangle(unsigned short triangleIndex);
    NiPoint3 GetNormal(unsigned short triangleIndex) const;
    void RemoveCoverFromEdge(unsigned short triangleIndex, int edge);
    unsigned short GetCoverIndexForEdge(unsigned short triangleIndex, int edge) const;
    void CreateGrid();

    const NiPoint3* GetVertex(unsigned short index) const { return &Vertices[index].Location; }
    const BSNavmeshEdgeExtraInfo* GetEdgeExtraInfo(unsigned short index, int edge) const {
        const BSNavmeshEdgeExtraInfo* info = nullptr;
        if (edge >= 0 && edge < 3 && Triangles[index].IsEdgeExtraInfo(edge) &&
            Triangles[index].Triangles[edge] < ExtraEdgeInfo.size)
            info = &ExtraEdgeInfo[Triangles[index].Triangles[edge]];
        return info;
    }
    const BSNavmeshEdgeExtraInfo* GetEdgeExtraInfo(const BSNavmeshTriangle& triangle, unsigned char edge) const {
        if (edge < 3 && triangle.IsEdgeExtraInfo(edge)) {
            const unsigned short index = triangle.Triangles[edge];
            return ExtraEdgeInfo.GetAt(index);
        }
        return nullptr;
    }

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge> CoverArray;
    NavTable CoverMap;
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData> > Obstacles;
    NavTable* pTriangleToObstacleMap;
    BSTArray<unsigned short> ObstaclePOVs;
    NavTable Precuts;
    NavTable ActivePrecutsA;
    NavTable PortalSwapsA;
    struct DisabledLink;
    BSTArray<DisabledLink> DisabledLinksA;
    BSTSmartPointer<BSPathingCell> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint> WaypointsA;
};


class TESWorldSpace;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? nullptr : pWorldSpace; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    void* spAutoWater;
    NavTable WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    void* hVisibilityData;
    unsigned RootVisibilityCellID;
    unsigned short usVisCalcDate;
    unsigned short usPreCombineDate;
};

static_assert(sizeof(TESObjectCELL) == 0xf0, "cell layout");

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool CheckNavMesh(bool abFix, BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>* apWarningsA);
    void RemoveBadPortal(const unsigned short* neighbors, int edge, unsigned short i, bool& hasErrors, BSTArray<NavMeshWarningData>* apWarningsA);
    void CheckPortals(bool& hasErrors, BSTArray<NavMeshWarningData>* apWarningsA);
    void CheckTriangles(bool& hasErrors, BSTArray<NavMeshWarningData>* apWarningsA);
    bool CheckNavMeshAgainstNeighbors();
    bool TryFixPortalEdgeIndices();
    void DeleteTriangle(unsigned short triangleIndex);
};

static_assert(sizeof(NavMeshWarningData) == 16, "warning layout");
static_assert(sizeof(BSNavmeshTriangle) == 24, "triangle layout");
static_assert(sizeof(BSNavmeshEdgeExtraInfo) == 12, "portal edge layout");
static_assert(sizeof(BSNavmeshTriangleDoorPortal) == 16, "door portal layout");
static_assert(sizeof(BSNavmesh) == 0x208, "BSNavmesh layout");
static_assert(sizeof(NavMesh) == 0x230, "NavMesh layout");

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh) const;
    unsigned meshID;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned id);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned id);
};

class DoorTeleportData {
public:
    uint64_t pTransitionCell;
    unsigned destination;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    DoorTeleportData* GetTeleport() const;
};

struct SmartPtr;
bool ResolveHandle(const unsigned* handle, SmartPtr& result);

// The slot the handle resolver fills with a counted reference.
struct SmartPtr {
    explicit SmartPtr(const DoorHandle& handle) : object(nullptr) {
        ResolveHandle(&handle.iBits, *this);
    }
    TESObjectREFR* object;
};

// Q14: ReferencePointer is our name. Transfer ownership from the temporary resolver slot to a register.
class ReferencePointer {
public:
    explicit ReferencePointer(const DoorHandle& handle) : object(SmartPtr(handle).object) {}
    ~ReferencePointer() {
        if (object)
            object->DecRefCount();
    }

    TESObjectREFR* object;
};
void* ResolveOptionalFormReferenceAt0(const void* pathing, void* const* reference);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned id);  // TESForm::GetFormByNumericID
extern "C" const void* BSTSingletonSDMBase_pinstanceS_Pathing;            // Pathing singleton
extern "C" BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;       // BSNavmeshInfoMap singleton
extern "C" const unsigned NAVMESH_COVER_EDGE_HAS_COVER_MASK[3];     // NAVMESH_COVER_EDGE_HAS_COVER_MASK
extern "C" bool bFixPortalEdgeindices_uValue_str;                   // portal index repair switch
extern "C" const __m128 DirectX_g_XMInfinity;           // packed positive infinity

namespace {
const unsigned short kNoIndex = 0xffff;

// Q14: AddWarning is our helper for expanding the optional append at each warning site.
inline void AddWarning(BSTArray<NavMeshWarningData>* warnings, const NavMeshWarningData& warning) {
    if (warnings)
        warnings->Add(warning);
}

// Q14: ValidCoordinate is our helper for the three inlined coordinate checks.
inline bool ValidCoordinate(const float& value) {
    return _finite(value) && !(fabsf(value) > 1.0e14f);
}

// Q14: AlignedPoint is our name for NiPoint3A with the alignment needed for packed loads and stores.
struct __declspec(align(16)) AlignedPoint : public NiPoint3A {
    AlignedPoint(const __m128& vector) { _mm_store_ps(&x, vector); }
    AlignedPoint(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    __m128 Load() const { return _mm_load_ps(&x); }
    AlignedPoint operator-(const AlignedPoint& point) const { return AlignedPoint(_mm_sub_ps(Load(), point.Load())); }
    // Zero when the length is infinite.
    float Length() const {
        const __m128 vector = Load();
        __m128 lengthSq = _mm_mul_ps(vector, vector);
        __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 2, 1, 2));
        lengthSq = _mm_add_ss(lengthSq, temp);
        temp = _mm_shuffle_ps(temp, temp, _MM_SHUFFLE(1, 1, 1, 1));
        lengthSq = _mm_add_ss(lengthSq, temp);
        lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 length = _mm_sqrt_ps(lengthSq);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
    }
};

// Q14: ResolveCell is our helper for inlining the lookup through the pathing singleton.
inline TESObjectCELL* ResolveCell(const BSTSmartPointer<BSPathingCell>* reference) {
    return static_cast<TESObjectCELL*>(
        ResolveOptionalFormReferenceAt0(BSTSingletonSDMBase_pinstanceS_Pathing, reinterpret_cast<void* const*>(&reference->object)));
}
}

// Q14: Our name for the area threshold. Static storage keeps the comparison against memory.
static const float kMinAreaSquared = 1.0f;

// Q14: RemoveBadPortal, CheckPortals and CheckTriangles are our names. Inline the nested
// checks to keep each warning at its failure site and let only the first RemoveFast expand.
__forceinline void NavMesh::RemoveBadPortal(const unsigned short* neighbors, int edge, unsigned short i, bool& hasErrors, BSTArray<NavMeshWarningData>* apWarningsA) {
    DeleteExtraEdgeInfo(neighbors[edge]);
    hasErrors = true;
    AddWarning(apWarningsA, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel1, kWarningType2));
}

__forceinline void NavMesh::CheckPortals(bool& hasErrors, BSTArray<NavMeshWarningData>* apWarningsA) {
    for (unsigned short i = 0; i < Triangles.QSize(); ++i) {
        // Q14: Take the neighbor array first so each access can fold in its offset from the triangle.
        unsigned short* neighbors = Triangles[i].Triangles;
        BSNavmeshTriangle& triangle = Triangles[i];
        for (int edge = 0; edge < 3; ++edge) {
            // Q14: Read the flags once for the test and clear. This also preserves the later cover mask load order.
            const unsigned flags = triangle.TriangleFlags;
            if (!(flags & (1u << edge)))
                continue;
            if (neighbors[edge] >= ExtraEdgeInfo.QSize()) {
                hasErrors = true;
                triangle.TriangleFlags = flags & ~(1u << edge);
                neighbors[edge] = kNoIndex;
                AddWarning(apWarningsA, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel1, kWarningType2));
                continue;
            }
            const BSNavmeshTriangleEdgePortal* portal = &GetEdgeExtraInfo(i, edge)->Portal;
            if (!portal->OtherMeshID || !BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavMeshInfo(portal->OtherMeshID)) {
                RemoveBadPortal(neighbors, edge, i, hasErrors, apWarningsA);
                continue;
            }
            if (portal->sTriangle == kNoIndex) {
                RemoveBadPortal(neighbors, edge, i, hasErrors, apWarningsA);
                continue;
            }
            // Q14: Read the other mesh ID before initializing the smart pointer.
            const unsigned otherID = portal->OtherMeshID;
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherNavMesh;
            BSNavmeshInfo* info = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavMeshInfo(otherID);
            if (!info || !info->GetNavMesh(spotherNavMesh)) {
                RemoveBadPortal(neighbors, edge, i, hasErrors, apWarningsA);
                continue;
            }
            if (portal->sTriangle >= spotherNavMesh->Triangles.QSize()) {
                RemoveBadPortal(neighbors, edge, i, hasErrors, apWarningsA);
                continue;
            }
            NavMesh* otherNavMesh = static_cast<NavMesh*>(TESForm_GetFormByNumericID(info->meshID));
            if (otherNavMesh && ResolveCell(&otherNavMesh->spParentCell) &&
                ResolveCell(&spParentCell)->GetWorldSpace() != ResolveCell(&otherNavMesh->spParentCell)->GetWorldSpace()) {
                RemoveBadPortal(neighbors, edge, i, hasErrors, apWarningsA);
                continue;
            }
            const BSNavmeshEdgeExtraInfo* otherPortal =
                otherNavMesh->GetEdgeExtraInfo(otherNavMesh->Triangles[portal->sTriangle], portal->EdgeIndex);
            if (!otherPortal || otherPortal->Portal.OtherMeshID != GetNavMeshID() ||
                otherPortal->Portal.sTriangle != i || otherPortal->Portal.EdgeIndex != edge) {
                RemoveBadPortal(neighbors, edge, i, hasErrors, apWarningsA);
                continue;
            }
        }
    }
}

__forceinline void NavMesh::CheckTriangles(bool& hasErrors, BSTArray<NavMeshWarningData>* apWarningsA) {
    for (unsigned short i = 0; i < Triangles.QSize(); ++i) {
        BSNavmeshTriangle& triangle = Triangles[i];
        bool valid = true;
        for (int corner = 0; corner < 3 && valid; ++corner) {
            if (triangle.Vertices[corner] >= Vertices.QSize()) {
                DeleteTriangle(i);
                valid = false;
                hasErrors = true;
                AddWarning(apWarningsA, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel1, kWarningType1));
            }
        }
        if (valid) {
            for (int edge = 0; edge < 3; ++edge) {
                if (!triangle.IsEdgeExtraInfo(edge) && triangle.Triangles[edge] != kNoIndex &&
                    triangle.Triangles[edge] >= Triangles.QSize()) {
                    hasErrors = true;
                    triangle.SetTriangle(edge, kNoIndex);
                    AddWarning(apWarningsA, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel1, kWarningType1));
                }
            }
            const NiPoint3 normal = GetNormal(i);
            if (normal.z < 0.0f) {
                FlipTriangle(i);
                hasErrors = true;
                AddWarning(apWarningsA, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel1, kWarningType3));
            }
        }
    }

    CheckPortals(hasErrors, apWarningsA);
}

// src: PC_PDB_2019 0x14073f830
bool NavMesh::CheckNavMesh(bool abFix, BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>* apWarningsA) {
    // The PDB names cellName, normal, spotherNavMesh, verts, pverts, vertPos, edgeLengths and spdoor.
    // The remaining local names here and in the inlined checks are ours.
    // Q14: A local pointer frees the parameter home for the loop counters.
    BSTArray<NavMeshWarningData>* const warnings = apWarningsA;
    bool hasErrors = false;
    // The original requests the description even though no later check reads the buffer.
    char cellName[512];
    TESObjectCELL* cell = ResolveCell(&spParentCell);
    if (cell)
        cell->GetFormDetailedString(cellName, sizeof(cellName));
    else
        cellName[0] = '\0';

    for (unsigned short i = 0; i < static_cast<unsigned short>(Vertices.QSize()); ++i) {
        const NiPoint3& vertex = Vertices[i].Location;
        if (!ValidCoordinate(vertex.x) || !ValidCoordinate(vertex.y) || !ValidCoordinate(vertex.z)) {
            hasErrors = true;
            break;
        }
    }

    CheckTriangles(hasErrors, warnings);

    for (unsigned short i = 0; i < Triangles.QSize(); ++i) {
        const BSNavmeshTriangle& triangle = Triangles[i];
        if (triangle.Vertices[0] == triangle.Vertices[1]) {
            hasErrors = true;
            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel4, kWarningType0));
        }
        if (triangle.Vertices[0] == triangle.Vertices[2]) {
            hasErrors = true;
            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel4, kWarningType0));
        }
        if (triangle.Vertices[1] == triangle.Vertices[2]) {
            hasErrors = true;
            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel4, kWarningType0));
        }
        const unsigned short verts[3] = {triangle.Vertices[0], triangle.Vertices[1], triangle.Vertices[2]};
        const unsigned short vertexCount = static_cast<unsigned short>(Vertices.QSize());
        if (verts[0] < vertexCount && verts[1] < vertexCount && verts[2] < vertexCount) {
            const NiPoint3* pverts[3] = {GetVertex(verts[0]), GetVertex(verts[1]), GetVertex(verts[2])};
            if (pverts[0] && pverts[1] && pverts[2]) {
                // Q14: Initialize all three points together to avoid a separate construction loop.
                AlignedPoint vertPos[3] = {*pverts[0], *pverts[1], *pverts[2]};
                float edgeLengths[3];
                edgeLengths[0] = (vertPos[1] - vertPos[0]).Length();
                edgeLengths[1] = (vertPos[2] - vertPos[1]).Length();
                edgeLengths[2] = (vertPos[0] - vertPos[2]).Length();
                const float halfPerimeter = (edgeLengths[0] + edgeLengths[1] + edgeLengths[2]) * 0.5f;
                const float areaSquared = (halfPerimeter - edgeLengths[0]) * halfPerimeter *
                                          (halfPerimeter - edgeLengths[1]) * (halfPerimeter - edgeLengths[2]);
                if (areaSquared < kMinAreaSquared) {
                    AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel4, kWarningType0));
                    hasErrors = true;
                }
            }
        }
    }

    for (unsigned short i = 0; i < Triangles.QSize(); ++i) {
        const BSNavmeshTriangle& triangle = Triangles[i];
        if (triangle.Triangles[0] == triangle.Triangles[1] && triangle.Triangles[0] != kNoIndex &&
            triangle.EdgeFlag(0) == triangle.EdgeFlag(1)) {
            hasErrors = true;
            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel4, kWarningType2));
        }
        if (triangle.Triangles[0] == triangle.Triangles[2] && triangle.Triangles[0] != kNoIndex &&
            triangle.EdgeFlag(0) == triangle.EdgeFlag(2)) {
            hasErrors = true;
            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel4, kWarningType2));
        }
        if (triangle.Triangles[1] == triangle.Triangles[2] && triangle.Triangles[1] != kNoIndex &&
            triangle.EdgeFlag(1) == triangle.EdgeFlag(2)) {
            hasErrors = true;
            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, kNoIndex, kWarningLevel4, kWarningType2));
        }
    }

    for (unsigned short i = 0; i < Triangles.QSize(); ++i) {
        const BSNavmeshTriangle& triangle = Triangles[i];
        // Q14: A constant-first bound keeps the signed and unsigned indices separate.
        for (int edge = 0; 3 > edge; ++edge) {
            const int nextEdge = edge + 1 == 3 ? 0 : edge + 1;
            const unsigned short first = triangle.GetVert(edge);
            const unsigned short second = triangle.GetVert(nextEdge);
            for (unsigned short j = 0; j < Triangles.QSize(); ++j) {
                if (j == i)
                    continue;
                const BSNavmeshTriangle& other = Triangles[j];
                // Q14: Use a 16-bit counter for the reverse edge search.
                for (unsigned short otherEdge = 0; otherEdge < 3; ++otherEdge) {
                    if (other.GetVert(otherEdge) != second)
                        continue;
                    unsigned short otherNext = otherEdge + 1;
                    if (otherNext == 3)
                        otherNext = 0;
                    for (int corner = 0; corner < 3; ++corner) {
                        if (corner == otherEdge || other.GetVert(corner) != first)
                            continue;
                        if (corner != otherNext) {
                            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), j, i, kWarningLevel4, kWarningType1));
                            hasErrors = true;
                        }
                        if (triangle.Triangles[edge] != j || other.Triangles[otherEdge] != i) {
                            AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), j, i, kWarningLevel4, kWarningType1));
                            hasErrors = true;
                        }
                    }
                }
            }
        }
    }

    for (unsigned short i = 0; i < Triangles.QSize(); ++i) {
        const BSNavmeshTriangle& triangle = Triangles[i];
        // Q14: A constant-first bound keeps the signed and unsigned indices separate.
        for (int edge = 0; 3 > edge; ++edge) {
            if (triangle.IsEdgeExtraInfo(edge))
                continue;
            const unsigned short neighbor = triangle.Triangles[edge];
            // Q14: Nest the neighbor checks so the warning append reloads the loop state after the index test.
            if (neighbor != kNoIndex) {
                const BSNavmeshTriangle& other = Triangles[neighbor];
                bool found = false;
                int otherEdge;
                for (otherEdge = 0; otherEdge < 3; ++otherEdge) {
                    if (!other.IsEdgeExtraInfo(otherEdge) && other.Triangles[otherEdge] != kNoIndex &&
                        other.Triangles[otherEdge] == i) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    hasErrors = true;
                    AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, neighbor, kWarningLevel4, kWarningType1));
                }
                if (otherEdge < 3) {
                    const int nextEdge = edge + 1 == 3 ? 0 : edge + 1;
                    const int otherNext = otherEdge + 1 == 3 ? 0 : otherEdge + 1;
                    if (triangle.GetVert(edge) != other.GetVert(otherNext) ||
                        triangle.GetVert(nextEdge) != other.GetVert(otherEdge)) {
                        hasErrors = true;
                        AddWarning(warnings, NavMeshWarningData(GetNavMeshID(), i, triangle.Triangles[edge], kWarningLevel4, kWarningType1));
                    }
                }
            }
        }
    }

    for (unsigned short i = 0; i < Triangles.QSize(); ++i) {
        const BSNavmeshTriangle& triangle = Triangles[i];
        for (unsigned edge = 0; edge < 3; ++edge) {
            const unsigned short cover = GetCoverIndexForEdge(i, edge);
            if (triangle.HasFlag(NAVMESH_COVER_EDGE_HAS_COVER_MASK[edge])) {
                // Q14: Separate the three repairs so the compiler keeps the mesh base live until it merges them.
                if (cover == kNoIndex) {
                    RemoveCoverFromEdge(i, edge);
                    hasErrors = true;
                } else if (cover >= CoverArray.QSize()) {
                    RemoveCoverFromEdge(i, edge);
                    hasErrors = true;
                } else if (triangle.Triangles[edge] != kNoIndex) {
                    RemoveCoverFromEdge(i, edge);
                    hasErrors = true;
                }
            } else if (cover != kNoIndex) {
                RemoveCoverFromEdge(i, edge);
                hasErrors = true;
            }
        }
    }

    for (unsigned short i = 0; i < DoorPortals.QSize(); ++i) {
        // Q14: Hold the pathing door explicitly and scope spdoor so the resolved reference drops first.
        PathingDoor* door = DoorPortals[i].spDoor.object;
        if (door)
            _InterlockedIncrement(&door->uiRefCount);
        {
            ReferencePointer spdoor(door->QDoor());
            if (!spdoor.object) {
                BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_RemoveFast(&DoorPortals, i, 1);
                hasErrors = true;
                --i;
            } else {
                const DoorTeleportData* teleport = spdoor.object->GetTeleport();
                if (!teleport || !teleport->destination) {
                    BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_RemoveFast(&DoorPortals, i, 1);
                    hasErrors = true;
                    --i;
                }
            }
        }
        if (door && !door->DecRef())
            delete door;
    }

    CheckNavMeshAgainstNeighbors();
    if (hasErrors)
        CreateGrid();
    if (bFixPortalEdgeindices_uValue_str && !TryFixPortalEdgeIndices())
        hasErrors = true;
    return !hasErrors;
}
}   // namespace ns_NavMesh_CheckNavMesh
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
