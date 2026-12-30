// Functions of shared/facegen/BSFaceGenMorphData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1406849c0  shared/facegen/BSFaceGenMorphData.cpp:275
class BSGeometry;
class BSTriShape;

extern unsigned __int64 BSGeometry_GetVertexDesc(BSGeometry const *self);
extern void * BSGraphics_Utility_GetTriShapeDataAccess(class BSTriShape * apTriShape, bool abWaitUntilReady);
extern void BSGraphics_Utility_ConvertUByteToFloatStream(float * apDestBuffer, unsigned int auiDestStride, unsigned char const * apSourceBuffer, unsigned int auiSourceStride, unsigned int auiCount, float afMin, float afMax, unsigned short * apVertexMap);
extern void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void *self, void * apTSDA);
extern unsigned char BSGraphics_gRenderer[];

namespace BSVisit { enum BSVisitControl { BS_VISIT_CONTINUE = 0, BS_VISIT_STOP = 1 }; }

struct TriShapeDataAccess {
    char pad0[0x28];
    unsigned char *pVertexData;
};

class BSGeometry {
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips();
    virtual BSTriShape *IsTriShape();
};

class BSTriShape : public BSGeometry {
public:
    char pad8[0x140];
    void *pRendererData;        // 0x148
    unsigned __int64 vertexDesc; // 0x150
    char pad158[0x0c];
    unsigned short usVertices;  // 0x164
};

class ExtractWrinkleDataFunctor {
public:
    float *pfWeights;
    unsigned int &uiRLE;
    unsigned int &uiLastNonZero;
    unsigned int uiMaxWeights;
    unsigned int uiCurrWeights;
    BSVisit::BSVisitControl operator()(BSGeometry *apGeometry);
};

// src: PC_PDB_2019 0x1406849c0
BSVisit::BSVisitControl ExtractWrinkleDataFunctor::operator()(BSGeometry *apGeometry)
{
    BSTriShape *pTriShape = apGeometry->IsTriShape();
    if (pTriShape && (BSGeometry_GetVertexDesc(pTriShape) & 0x802000000000000ull)) {
        unsigned int uiVerts = pTriShape->usVertices;
        if (pTriShape->pRendererData && uiCurrWeights + uiVerts <= uiMaxWeights) {
            uiCurrWeights += uiVerts;
            TriShapeDataAccess *pAccess = (TriShapeDataAccess *)BSGraphics_Utility_GetTriShapeDataAccess(pTriShape, true);
            unsigned __int64 desc = pTriShape->vertexDesc;
            BSGraphics_Utility_ConvertUByteToFloatStream(pfWeights, 1,
                pAccess->pVertexData + ((desc >> 22) & 0x3c) + 3,
                (unsigned int)(desc << 2) & 0x3c, uiVerts, 0.0f, 1.0f, 0);
            BSGraphics_Renderer_ReleaseTriShapeDataAccess(BSGraphics_gRenderer, pAccess);
            bool bFound = false;
            for (unsigned int i = 0; i < uiVerts; ++i) {
                if (pfWeights[i] != 0.0f) {
                    uiLastNonZero = i;
                    bFound = true;
                } else if (!bFound) {
                    ++uiRLE;
                }
            }
        }
    }
    return BSVisit::BS_VISIT_CONTINUE;
}
