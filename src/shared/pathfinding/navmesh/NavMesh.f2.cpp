// Functions of shared/pathfinding/navmesh/NavMesh in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "BSTArray_inst.h"
#include "shared/Point3.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmesh.h"

// @f4 0x14073e4e0  shared/pathfinding/navmesh/NavMesh.cpp:3063

struct HitObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void Release() = 0;

    union
    {
        long countAndFlags;
        struct
        {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct Query
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint32_t unkA8;
    uint32_t material;
    uint64_t unkB0;
    uint64_t unkB8;
    HitObject* hit;
    uint64_t unkC8;
    uint64_t unkD0;
};

void bhkPickData_ctor_NiPoint3(Query* query, uint32_t flags, const Point3* from, const Point3* to);
void* TESObjectCELL_GetbhkWorld(void* cell);
bool bhkWorld_PickObject(void* world, Query* query);
float bhkPickData_GetHitFraction_bhkWorld(Query* query);
extern "C" float sqrtf(float value);
extern float real_bf800000;

static inline void RemoveReference(HitObject* o)
{
    if (o != 0 && o->flags != 0)
    {
        long current;
        long newRefCount;
        do
        {
            current = o->countAndFlags;
            newRefCount = (current & 0xffff0000) | ((current - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&o->countAndFlags, newRefCount, current) != current);
        if ((newRefCount & 0xffff) == 0)
            o->Release();
    }
}

// src: PC_PDB_2019 0x14073e4e0
float NavMesh_HavokPick(void* cell, const Point3* point1, const Point3* point2)
{
    float dx = point1->x - point2->x;
    float dy = point1->y - point2->y;
    float dz = point1->z - point2->z;
#ifdef __clang__
    // GetHitFraction loads the vector at query + 0x30 with movaps.
    alignas(16)
#endif
    Query query;
    bhkPickData_ctor_NiPoint3(&query, 0x6002a, point1, point2);

    void* world = TESObjectCELL_GetbhkWorld(cell);
    float result;
    if (bhkWorld_PickObject(world, &query))
    {
        float fraction = bhkPickData_GetHitFraction_bhkWorld(&query);
        result = fraction * sqrtf(dy * dy + dx * dx + dz * dz);
        uint32_t surface = query.material & 0x7f;
    if (surface == 3 || surface == 26 || surface == 28)
            result = real_bf800000;
    }

    else
        result = real_bf800000;

    RemoveReference(query.hit);
    return result;
}

// @f4 0x140741630  shared/pathfinding/navmesh/NavMesh.cpp:2712
namespace ns_NavMesh_IsValidVertexLocation {
extern float real_56b5e621;

class NavMesh
{
public:
    static bool IsValidVertexLocation(NiPoint3 const& aLocation);
};

// src: PC_PDB_2019 0x140741630
bool NavMesh::IsValidVertexLocation(NiPoint3 const& aLocation)
{
    return _finite(aLocation.x) && fabsf(aLocation.x) <= real_56b5e621
        && _finite(aLocation.y) && fabsf(aLocation.y) <= real_56b5e621
        && _finite(aLocation.z) && fabsf(aLocation.z) <= real_56b5e621;
}
}   // namespace ns_NavMesh_IsValidVertexLocation

// @f4 0x140741ab0  shared/pathfinding/navmesh/NavMesh.cpp:2931
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const float real_3f800000;
extern const float real_358637bd;
extern float BSNavmeshTriangle_fMinHeightS;




class NavMesh
{
public:
    unsigned short AddNewTriangle(unsigned short ausVert1, unsigned short ausVert2, unsigned short ausVert3); // src: PC_PDB_2019 0x140741ab0

    unsigned char pad00[0x28];
    BSNavmesh navmesh;
};

unsigned short NavMesh::AddNewTriangle(unsigned short ausVert1, unsigned short ausVert2, unsigned short ausVert3)
{
    BSNavmeshTriangle tri;
    tri.Vertices[0] = 0xffff;
    tri.Vertices[1] = 0xffff;
    tri.Vertices[2] = 0xffff;
    tri.Triangles[0] = 0xffff;
    tri.Triangles[1] = 0xffff;
    tri.Triangles[2] = 0xffff;
    tri.fHeight = BSNavmeshTriangle_fMinHeightS;
    tri.TriangleFlags = 0;
    tri.ucTraversalFlags = 0;

    NiPoint3 kEdge1 = static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert2].Location - static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert1].Location;
    NiPoint3 kEdge2 = static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert3].Location - static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert1].Location;
    NiPoint3 kNormal(kEdge1.y * kEdge2.z - kEdge1.z * kEdge2.y, kEdge1.z * kEdge2.x - kEdge1.x * kEdge2.z, kEdge1.x * (&kEdge2.y)[0] - kEdge1.y * kEdge2.x);
    float fLength = kNormal.Length();
    if (fLength > real_358637bd && (real_3f800000 / fLength) * kNormal.z < 0.0f)
    {
        tri.Vertices[1] = ausVert3;
        tri.Vertices[2] = ausVert2;
    }
    else
    {
        tri.Vertices[1] = ausVert2;
        tri.Vertices[2] = ausVert3;
    }
    tri.Vertices[0] = ausVert1;
    return navmesh.AddTriangle(tri);
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
