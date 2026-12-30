// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include "types/ScrapHeap.h"

// @f4 0x142512240  bspathfinding/BSNavmeshBounds.cpp:556
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

extern bool BSTArray_CopyTo_EditorNavMeshBoundsTriangle(void* self, void* arDestArray);
extern float BSNavmeshMath_ComputeTriangleXYArea(const NiPoint3& aVert1, const NiPoint3& aVert2, const NiPoint3& aVert3);
extern void BSNavmeshMath_ComputeTriangleNormalAndXYArea(const NiPoint3& aVert1, const NiPoint3& aVert2, const NiPoint3& aVert3, NiPoint3* apRetNormal, float* apRetArea);
extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3& aTriVert1Loc, const NiPoint3& aTriVert2Loc, const NiPoint3& aTriVert3Loc, const NiPoint3& aLocation, float& afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);

struct EditorNavMeshBoundsVertex;
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

struct ScrapTriangles {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapTriangles() {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~ScrapTriangles() {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    EditorNavMeshBoundsTriangle** Data() const { return static_cast<EditorNavMeshBoundsTriangle**>(allocator.data); }
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 Position;
    float pad;
    ScrapTriangles Triangles;
};

class EditorNavMeshBounds {
public:
    ScrapTriangles Vertices;
    ScrapTriangles Triangles;
private:
    float ComputeVertCollapseBoundsAreaDelta(const EditorNavMeshBoundsVertex* apVertToCollapse, const EditorNavMeshBoundsVertex* apVertToCollapseTo) const;
};

// src: PC_PDB_2019 0x142512240
float EditorNavMeshBounds::ComputeVertCollapseBoundsAreaDelta(const EditorNavMeshBoundsVertex* apVertToCollapse, const EditorNavMeshBoundsVertex* apVertToCollapseTo) const
{
    ScrapTriangles modifiedTris;
    BSTArray_CopyTo_EditorNavMeshBoundsTriangle(const_cast<ScrapTriangles*>(&apVertToCollapse->Triangles), &modifiedTris);

    float fArea = 0.0f;
    for (unsigned i = 0; i < modifiedTris.base.size; ++i) {
        EditorNavMeshBoundsTriangle* tri = modifiedTris.Data()[i];
        fArea += BSNavmeshMath_ComputeTriangleXYArea(tri->Vertices[0]->Position, tri->Vertices[1]->Position, tri->Vertices[2]->Position);
    }

    for (unsigned j = 0; j < apVertToCollapseTo->Triangles.base.size; ++j) {
        unsigned found = 0xFFFFFFFFu;
        EditorNavMeshBoundsTriangle** tdata = apVertToCollapseTo->Triangles.Data();
        EditorNavMeshBoundsTriangle** p = modifiedTris.Data();
        unsigned sz = modifiedTris.base.size;
        for (unsigned k = 0; k < sz && found == 0xFFFFFFFFu; ++k) {
            if (p[k] == tdata[j])
                found = k;
        }
        if (found != 0xFFFFFFFFu) {
            unsigned n = modifiedTris.base.size - found - 1;
            n = n < 1 ? n : 1;
            modifiedTris.base.MoveItems(modifiedTris.Data(), found, modifiedTris.base.size - n, n, 8);
            --modifiedTris.base.size;
        }
    }

    fArea = -fArea;
    for (unsigned i = 0; i < modifiedTris.base.size && fArea != -FLT_MAX; ++i) {
        EditorNavMeshBoundsTriangle* tri = modifiedTris.Data()[i];
        const EditorNavMeshBoundsVertex* v0 = tri->Vertices[0];
        const EditorNavMeshBoundsVertex* v1 = tri->Vertices[1];
        const EditorNavMeshBoundsVertex* v2 = tri->Vertices[2];
        if (v0 == apVertToCollapse) v0 = apVertToCollapseTo;
        if (v1 == apVertToCollapse) v1 = apVertToCollapseTo;
        if (v2 == apVertToCollapse) v2 = apVertToCollapseTo;
        NiPoint3 normal;
        float farea;
        BSNavmeshMath_ComputeTriangleNormalAndXYArea(v0->Position, v1->Position, v2->Position, &normal, &farea);
        float fzdist = 0.0f;
        if (normal.z < 0.0f) {
            fArea = -FLT_MAX;
        } else if (BSNavmeshMath_IsPointInsideTriangle(v0->Position, v1->Position, v2->Position, apVertToCollapse->Position, fzdist, FLT_MAX, FLT_MAX)) {
            if (fzdist > 180.0f || fzdist < -64.0f)
                fArea = -FLT_MAX;
            else
                fArea += farea;
        } else {
            fArea += farea;
        }
    }
    return fArea;
}
