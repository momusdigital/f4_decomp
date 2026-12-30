// Functions of shared/pathfinding/builders/PathBuilderSafeStraightLine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/PolymorphicObject.h"
#include "shared/Filter.h"
#include "BSScrapArray.h"
#include "types/BSNavmeshInfo.h"
#include "types/PathingRequestSafeStraightLine.h"

// @f4 0x1407a6630  shared/pathfinding/builders/PathBuilderSafeStraightLine.cpp:44
namespace ns_PathBuilderSafeStraightLine_BuildPathToSafeStraightLine {
// src: PC_PDB_2019 0x1407a6630
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    void operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    void operator+=(const NiPoint3& p) { x += p.x; y += p.y; z += p.z; }
    void operator*=(float scale) { x *= scale; y *= scale; z *= scale; }
};
struct Triangle {
    unsigned short vertex[3], edge[3];
    float height;
    unsigned int flags, cover;
};
struct BSNavmesh {
    virtual ~BSNavmesh();
    long refCount;
    NiPoint3* vertices;
    unsigned vertexCapacity, vertexAllocator, vertexCount;
    Triangle* triangles;
    BSNavmeshInfo* QNavmeshInfo();
};
struct MeshPointer {
    BSNavmesh* mesh;
    MeshPointer() : mesh(0) {}
    void Release() {
        BSNavmesh* held = mesh;
        if (held && (_InterlockedExchangeAdd(&held->refCount, -1) - 1 == 0)) delete held;
    }
};
Filter* FindTriangleForLocationTraversableFilter_ctor(Filter*, unsigned char, float, float);
struct Location {
    NiPoint3 position;
    BSNavmeshInfo* info;
    void* cell;
    void* space;
    unsigned short triangle;
    bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(Filter&);
    bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(MeshPointer&, unsigned short&) const;
};
struct Request {
    void* vtable;
    long refCount;
    Location start;
    NiPoint3 startOffset;
    unsigned startFlags;
    void* startData;
    Location goal;
    NiPoint3 goalOffset, extents;
    float radius, height;
    void* actor;
    void* agent;
    void* pathingData;
    NiPoint3 heading;
    unsigned movement;
    float speed, tolerance;
    unsigned short restrictions, mode;
    unsigned char traversal;
};
struct TriLocation {
    BSNavmesh* mesh;
    unsigned short triangle;
    NiPoint3 position;
    void* context;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ReserveFunctor;
void BSTArrayBase_ctor(unsigned*);
void BSTArrayBase_dtor(unsigned*);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*);
bool BSTArrayBase_InitialReserve(unsigned*, const ReserveFunctor&, unsigned, unsigned);
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {

    ScrapArray() { heap = 0; data = 0; capacity = 0; BSTArrayBase_ctor(&size); }
    void Reserve(unsigned elementSize) {
        size = 0;
        BSTArrayBase_InitialReserve(&size, ReserveFunctor(this), 32, elementSize);
    }
    void Clear() {
        if (data) { BSScrapArrayAllocator_Deallocate(this); size = 0; }
        BSTArrayBase_dtor(&size);
    }
};
struct Lock {};
void ExpiredNavmeshesAutoReadLock_ctor(Lock*);
void ExpiredNavmeshesAutoReadLock_dtor(Lock*);
// Storage for the NavMeshSearchSLPoint object constructed and destroyed by the search routines.
typedef std::aligned_storage<0x200, 8>::type Search;
void NavMeshSearchSLPoint_ctor(Search*, const Request&, const ScrapArray&, const ScrapArray&);
void NavMeshSearchSLPoint_dtor(Search*);
bool NavMeshSearchSLPoint_BuildPathToSafeStraightLine(Search*, TriLocation&, TriLocation&, ScrapArray&, ScrapArray&);
struct VirtualNodes { unsigned BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(NiPoint3, const BSNavmeshInfo*); };
struct Solution {
    void* base;
    VirtualNodes nodes;
    void BSPathingSolution_SetLoadedVirtualNodeIndices(int,int);
    void AddNode(const NiPoint3& point, BSNavmesh* mesh) {
        const BSNavmeshInfo* info = mesh->QNavmeshInfo();
        nodes.BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(point, info);
    }
};
struct Pathing {
    virtual ~Pathing();
    virtual void Update();
    virtual void Clear();
    virtual void GetLoadedMeshes(ScrapArray&);
    bool BSPathing_PiecewiseSmoothPath_BSPathfind(Request&, Solution&, const NiPoint3&, const NiPoint3&, const ScrapArray&, const ScrapArray&);
};
extern Pathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

bool PathBuilderSafeStraightLine_BuildPathToSafeStraightLine(Request* const& request, Solution* const& aspSolution) {
    bool result = false;
    Filter filter;
    FindTriangleForLocationTraversableFilter_ctor(&filter, request->traversal, 0.0f, 64.0f);
    if (request->start.BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(filter)) {
        MeshPointer spstartNavMesh;
        unsigned short istartTri = 0xffff;
        if (request->start.BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(spstartNavMesh, istartTri)) {
            TriLocation startNode;
            startNode.mesh = spstartNavMesh.mesh;
            startNode.triangle = istartTri;
            NiPoint3 startLocation(request->start.position);
            if (request->goal.BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(filter)) {
                MeshPointer spgoalNavMesh;
                unsigned short sgoalTri = 0xffff;
                if (request->goal.BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(spgoalNavMesh, sgoalTri)) {
                    TriLocation goalNode;
                    goalNode.mesh = spgoalNavMesh.mesh;
                    goalNode.triangle = sgoalTri;
                    Lock lock;
                    ExpiredNavmeshesAutoReadLock_ctor(&lock);
                    {
                        ScrapArray loadedMeshes;
                        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetLoadedMeshes(loadedMeshes);
                        ScrapArray ignoreBadNodes;
                        Search straightLinePointSearch;
                        NavMeshSearchSLPoint_ctor(&straightLinePointSearch, *request, loadedMeshes, ignoreBadNodes);
                        {
                            ScrapArray nodes;
                            nodes.Reserve(sizeof(TriLocation));
                            ScrapArray links;
                            links.Reserve(24);
                            if (NavMeshSearchSLPoint_BuildPathToSafeStraightLine(&straightLinePointSearch, startNode, goalNode, nodes, links)) {
                                TriLocation endNode = static_cast<TriLocation*>(nodes.data)[nodes.size - 1];
                                const Triangle& tri = endNode.mesh->triangles[endNode.triangle];
                                NiPoint3 endLocation(endNode.mesh->vertices[tri.vertex[0]]);
                                endLocation += endNode.mesh->vertices[tri.vertex[1]];
                                endLocation += endNode.mesh->vertices[tri.vertex[2]];
                                endLocation *= 0.333333f;
                                aspSolution->AddNode(startLocation, startNode.mesh);
                                aspSolution->AddNode(endLocation, endNode.mesh);
                                aspSolution->BSPathingSolution_SetLoadedVirtualNodeIndices(0, 1);
                                result = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BSPathing_PiecewiseSmoothPath_BSPathfind(*request, *aspSolution, startLocation, endLocation, nodes, links);
                            }
                            links.Clear();
                            nodes.Clear();
                        }
                        NavMeshSearchSLPoint_dtor(&straightLinePointSearch);
                        ignoreBadNodes.Clear();
                        loadedMeshes.Clear();
                    }
                    ExpiredNavmeshesAutoReadLock_dtor(&lock);
                }
                spgoalNavMesh.Release();
            }
        }
        spstartNavMesh.Release();
    }
    return result;
}
}   // namespace ns_PathBuilderSafeStraightLine_BuildPathToSafeStraightLine

// @f4 0x1407a6b10  bspathfinding/BSPathfind.h:553
class PathBuilderSafeStraightLine
{
public:
    class PathBuilderSafeStraightLinePath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestSafeStraightLine, PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1407a6c00
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestSafeStraightLine {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestSafeStraightLine(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestSafeStraightLine

// @f4 0x142a66fc0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderSafeStraightLine {
extern float DEG_1_PathBuilderSafeStraightLine;
extern float DEG_15_PathBuilderSafeStraightLine;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderSafeStraightLine()
{
    DEG_15_PathBuilderSafeStraightLine = DEG_1_PathBuilderSafeStraightLine * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderSafeStraightLine

// @f4 0x142a66fe0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathBuilderSafeStraightLine {
extern float DEG_TO_RAD_PathBuilderSafeStraightLine;
extern float DEG_1_PathBuilderSafeStraightLine;

void init_DEG_1_PathBuilderSafeStraightLine()
{
    DEG_1_PathBuilderSafeStraightLine = DEG_TO_RAD_PathBuilderSafeStraightLine;
}
}   // namespace ns_init_DEG_1_PathBuilderSafeStraightLine

// @f4 0x142a67000  shared/pathfinding/builders/PathBuilderSafeStraightLine.cpp:35
namespace ns_init_PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath {
extern char PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath;
int PathingRequestSafeStraightLine_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestSafeStraightLine(void* apThis, int aiValue);
void atexit_PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestSafeStraightLine(&PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath, PathingRequestSafeStraightLine_GetClassType());
	atexit_atonexit(atexit_PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath);
}
}   // namespace ns_init_PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath

// @f4 0x142a67030  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderSafeStraightLine {
extern float DEG_15_PathBuilderSafeStraightLine;
extern float fMaxAngleToConsiderForwardC_PathBuilderSafeStraightLine;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderSafeStraightLine()
{
    fMaxAngleToConsiderForwardC_PathBuilderSafeStraightLine = DEG_15_PathBuilderSafeStraightLine;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderSafeStraightLine

// @f4 0x142a67050  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderSafeStraightLine {
extern float DEG_1_PathBuilderSafeStraightLine;
extern float fSmallAngleS_PathBuilderSafeStraightLine;

void init_Movement_Constants_fSmallAngleS_PathBuilderSafeStraightLine()
{
    fSmallAngleS_PathBuilderSafeStraightLine = DEG_1_PathBuilderSafeStraightLine;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderSafeStraightLine

// @f4 0x142a67070  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderSafeStraightLine {
extern float DEG_1_PathBuilderSafeStraightLine;
extern float fSmallAngleSpeedS_PathBuilderSafeStraightLine;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderSafeStraightLine()
{
    fSmallAngleSpeedS_PathBuilderSafeStraightLine = DEG_1_PathBuilderSafeStraightLine;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderSafeStraightLine

// @f4 0x142bbe810
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath;

void atexit_PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath()
{
    PathBuilderSafeStraightLine_autoRegisterPathBuilderSafeStraightLinePath = &IPathBuilderFactoryBase_vftable;
}
