#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkVisualDebugger
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "hknpCollisionTypes.h"
#include "shared/NiColor.h"
#include "types/ScrapHeap.h"
#include "types/BSTriShape.h"

struct hkGeometry : hkReferencedObject {
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
enum GeometryType { kStaticGeometry, kDynamicGeometry };
struct NiColorA {
    float r, g, b, a;
    NiColorA& operator=(const NiColor& color) {
        r = color.r;
        g = color.g;
        b = color.b;
        a = 0.0f;
        return *this;
    }
};
namespace bhkVisualDebugger {
struct ColorQueryI {
    virtual ~ColorQueryI();
    virtual void Reset();
    virtual void Begin(const hkGeometry&, const hknpBody*);
    virtual NiColor GetColor(const hkVector4f&);
};
}

class IRendererResourceManager;
struct RendererMethods {
    void* baseMethods[2];
    BSTriShape* (*CreateTriShape)(IRendererResourceManager*, int, int, NiPoint3*, NiPoint2*, NiColorA*, unsigned short*);
    void* otherShapeMethods[6];
    BSTriShape* (*CreateDynamicTriShape)(IRendererResourceManager*, int, int, int, NiPoint3*, NiPoint2*, NiColorA*, unsigned short*);
};
class IRendererResourceManager {
public:
    const RendererMethods* methods;
};

extern bhkVisualDebugger::ColorQueryI* pColorQuery;
extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern const NiColor NiColor_WHITE;
static const float fHk2BSScaleSC_bhkVisualDebugger = 69.9912491f;

// src: PC_PDB_2019 0x141dc9420
BSTriShape* CreateBSTriShape(const hkGeometry& arhkGeom, const hknpBody* apBody, GeometryType aeGeomType)
{
    BSTriShape* shape = nullptr;
    if (arhkGeom.m_vertices.getSize() > 0 && arhkGeom.m_triangles.getSize() > 0) {
        if (pColorQuery)
            pColorQuery->Begin(arhkGeom, apBody);

        int numVertices = arhkGeom.m_vertices.getSize();
        ScrapHeap* heap = MemoryManager::Instance().GetThreadScrapHeap();
        NiPoint3* vertices = static_cast<NiPoint3*>(heap->Allocate(numVertices * sizeof(NiPoint3), 8));
        NiColorA* colors = static_cast<NiColorA*>(heap->Allocate(numVertices * sizeof(NiColorA), 8));
        for (int i = 0; i < numVertices; ++i) {
            const hkVector4f& v = arhkGeom.m_vertices[i];
            vertices[i].x = v.getComponent(0).getReal() * fHk2BSScaleSC_bhkVisualDebugger;
            vertices[i].y = v.getComponent(1).getReal() * fHk2BSScaleSC_bhkVisualDebugger;
            vertices[i].z = v.getComponent(2).getReal() * fHk2BSScaleSC_bhkVisualDebugger;
            colors[i] = pColorQuery ? pColorQuery->GetColor(arhkGeom.m_vertices[i]) : NiColor_WHITE;
        }

        int numTriangles = arhkGeom.m_triangles.getSize();
        unsigned short* indices = static_cast<unsigned short*>(heap->Allocate(3 * numTriangles * sizeof(unsigned short), 8));
        for (int i = 0; i < numTriangles; ++i) {
            indices[3 * i] = static_cast<unsigned short>(arhkGeom.m_triangles[i].m_a);
            indices[3 * i + 1] = static_cast<unsigned short>(arhkGeom.m_triangles[i].m_b);
            indices[3 * i + 2] = static_cast<unsigned short>(arhkGeom.m_triangles[i].m_c);
        }

        if (aeGeomType == kStaticGeometry)
            shape = IRendererResourceManager_pInstance->methods->CreateTriShape(
                IRendererResourceManager_pInstance, numTriangles, numVertices, vertices, nullptr, colors, indices);
        else
            shape = IRendererResourceManager_pInstance->methods->CreateDynamicTriShape(
                IRendererResourceManager_pInstance, 1, numTriangles, numVertices, vertices, nullptr, colors, indices);
        heap->Deallocate(vertices);
        heap->Deallocate(colors);
        heap->Deallocate(indices);
    }
    return shape;
}
