// Functions of shared/pathfinding/builders/PathBuilderClosePoint in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "types/BSNavmeshTriangle.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSPathingGoal.h"

// @f4 0x1407994a0  shared/pathfinding/builders/PathBuilderClosePoint.cpp:26
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    volatile long refCount;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};
struct BSFastNavmeshTriLocation {
    BSNavmesh* navmesh;
    unsigned short triangle;
    unsigned char alignment[6];
    NiPoint3 point;
    BSFastNavmeshTriLocation(BSNavmesh* mesh, unsigned short index)
        : navmesh(mesh), triangle(index) {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other)
        : navmesh(other.navmesh), triangle(other.triangle), point(other.point) {}
};
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
};
template<> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> {
public:
    BSNavmesh* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        BSNavmesh* mesh = pPtr;
        if (mesh && _InterlockedDecrement(&mesh->refCount) == 0) delete mesh;
    }
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(unsigned count) {
        this->size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, count, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T& back() { return static_cast<T*>(this->data)[this->size - 1]; }
};
struct FindTriangleForLocationFilter { void* vtable; float distance, height; };
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter { unsigned char ucTraversalFlags; };
class NavMeshSearchClosePoint { public: NavMeshSearchClosePoint(); ~NavMeshSearchClosePoint(); private: void* searchData[58]; };
class PathingRequestClosePoint {
public:
    char requestBase[16];
    BSPathingLocation Start;
    float startParameters[2];
    BSPathingGoal Goal;
    char restrictionsAndSearchParameters[0x30];
    float actorHeight;
    char actorParameters[0x10];
    unsigned char traversalFlags;
    char avoidanceAndClosePointSettings[0xa5];
    bool bStochastic;
};
extern BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation*, const BSPathingLocation&);
class VirtualPathingNodes {
public:
    // The copy constructor returns the owned location in the argument register.
    unsigned BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(BSPathingLocation*);
private:
    char storage[0x80];
};
class CurrentPathingNodes : public BSTArray<class BSPathingNode, BSTArrayHeapAllocator> {
public:
    // The caller supplies the constructed location and a point by value.
    unsigned BSTArray_Add_BSPathingNode(BSPathingLocation*, NiPoint3);
};
class BSPathingSolution {
public:
    void* base;
    class VirtualPathingNodes VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    class CurrentPathingNodes CurrentPathingNodes;
    void AddVirtualPathingNode(const BSPathingLocation& location) {
        BSPathingLocation copy;
        VirtualPathingNodes.BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(BSPathingLocation_ctor_2(&copy, location));
    }
    void AddPathingNode(const BSPathingLocation& location, const NiPoint3& offset) {
        BSPathingLocation copy;
        CurrentPathingNodes.BSTArray_Add_BSPathingNode(BSPathingLocation_ctor_2(&copy, location), offset);
    }
};
typedef BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> MeshPointer;
typedef BSTSmartPointer<PathingRequestClosePoint,BSTSmartPointerIntrusiveRefCount> RequestPointer;
typedef BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> SolutionPointer;

extern __declspec(thread) unsigned etMemContextS;
class MemoryContextScope {
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned previous;
};
extern const float real_42800000;
extern const NiPoint3 NiPoint3_ZERO;
extern void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter*, unsigned char, float, float);
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation*, FindTriangleForLocationFilter&);
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation*, MeshPointer&, unsigned short&);
// The initializer receives the search object as its storage and returns that address.
extern NavMeshSearchClosePoint* NavMeshSearchClosePoint_ctor(NavMeshSearchClosePoint*);
extern void NavMeshSearchClosePoint_dtor(NavMeshSearchClosePoint*);
inline NavMeshSearchClosePoint::NavMeshSearchClosePoint() { NavMeshSearchClosePoint_ctor(this); }
inline NavMeshSearchClosePoint::~NavMeshSearchClosePoint() { NavMeshSearchClosePoint_dtor(this); }
extern bool NavMeshSearchClosePoint_BuildNodePath(NavMeshSearchClosePoint*, const RequestPointer&, const BSFastNavmeshTriLocation&,
                          BSScrapArray<BSFastNavmeshTriLocation>&, BSScrapArray<BSFastNavmeshEdgeHandle>&);
extern void BSNavmeshMath_RandomPointOnTriangle(const NiPoint3&, const NiPoint3&, const NiPoint3&, NiPoint3&);
extern BSPathingLocation* BSPathingLocation_ctor_BSFastNavmeshTriLocation(BSPathingLocation*, const BSFastNavmeshTriLocation&);
extern BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation*, const BSPathingLocation&);
extern void BSPathingLocation_dtor(BSPathingLocation*);
extern void BSPathingSolution_SetLoadedVirtualNodeIndices(BSPathingSolution*, int, int);

class PathBuilderClosePointPath {
public:
    bool BuildPath(const RequestPointer& aspRequest, SolutionPointer& aspRetSolution) const;
};
// src: PC_PDB_2019 0x1407994a0
bool PathBuilderClosePointPath::BuildPath(const RequestPointer& aspRequest, SolutionPointer& aspRetSolution) const {
    MemoryContextScope pathingContext(0x47);
    bool result = false;
    FindTriangleForLocationTraversableFilter filter;
    FindTriangleForLocationTraversableFilter_ctor(&filter, aspRequest.pPtr->traversalFlags, 0.0f, real_42800000);
    if (BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&aspRequest.pPtr->Start, filter)) {
        MeshPointer spNavMesh;
        unsigned short stri = 0xffff;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aspRequest.pPtr->Start, spNavMesh, stri)) {
            BSFastNavmeshTriLocation startNode(spNavMesh.pPtr, stri);
            NavMeshSearchClosePoint closePointSearch;
            {
                BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
                BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
                if (NavMeshSearchClosePoint_BuildNodePath(&closePointSearch, aspRequest, startNode, nodes, links)) {
                    if (!aspRequest.pPtr->bStochastic) {
                        BSFastNavmeshTriLocation endNode(nodes.back());
                        BSNavmesh* mesh = endNode.navmesh;
                        unsigned short triangle = endNode.triangle;
                        const BSNavmeshTriangle& tri = static_cast<BSNavmeshTriangle*>(mesh->Triangles.data)[triangle];
                        NiPoint3 verts[3];
                        verts[0] = static_cast<NiPoint3*>(mesh->Vertices.data)[tri.Vertices[0]];
                        verts[1] = static_cast<NiPoint3*>(mesh->Vertices.data)[tri.Vertices[1]];
                        verts[2] = static_cast<NiPoint3*>(mesh->Vertices.data)[tri.Vertices[2]];
                        NiPoint3 goalPt;
                        BSNavmeshMath_RandomPointOnTriangle(verts[0], verts[1], verts[2], goalPt);
                        goalPt.z += aspRequest.pPtr->actorHeight < tri.fHeight ? aspRequest.pPtr->actorHeight : tri.fHeight;
                        BSFastNavmeshTriLocation goalTriLoc(mesh, triangle);
                        goalTriLoc.point = goalPt;
                        BSPathingLocation goal;
                        BSPathingLocation_ctor_BSFastNavmeshTriLocation(&goal, goalTriLoc);
                        BSPathingLocation& target = aspRequest.pPtr->Goal.Location;
                        unsigned char clientData = target.uiClientData;
                        BSPathingLocation_operator_assign(&target, goal);
                        target.uiClientData = clientData;
                        BSPathingLocation_dtor(&goal);
                    }
                    const BSPathingLocation& start = aspRequest.pPtr->Start;
                    aspRetSolution.pPtr->AddVirtualPathingNode(start);
                    aspRetSolution.pPtr->AddVirtualPathingNode(start);
                    BSPathingSolution_SetLoadedVirtualNodeIndices(aspRetSolution.pPtr, 0, 1);
                    aspRetSolution.pPtr->AddPathingNode(start, NiPoint3_ZERO);
                    aspRetSolution.pPtr->AddPathingNode(start, NiPoint3_ZERO);
                    result = true;
                }
            }
        }
    }
    return result;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
