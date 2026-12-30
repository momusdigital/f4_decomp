// Functions of bsshader/BSMultiIndexTriShapeUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "Setting.h"
#include <math.h>
#include "NiTransform.h"
#include "NiAVObject.h"
#include "types/NiNode.h"

// @f4 0x142841650  bsshader/BSMultiIndexTriShapeUtils.cpp:196
namespace ns_BSMultiIndexTriShapeUtils_ProcessMultiIndexGeometry {
// Sets the thread's memory context for a scope; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    uint32_t saved;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kOther) : x(kOther.x), y(kOther.y), z(kOther.z) {}

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float x, y, z;
};

// A 16-byte aligned NiPoint3.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& kPoint) : NiPoint3(kPoint) {}
};





class BSMaterialObject {
public:
    struct DIRECTIONAL_DATA {
        char pad00[0x10];
        NiPoint3 kDirection;  // 10
        char pad1c[0x30 - 0x1c];
    };

    virtual ~BSMaterialObject();

    DIRECTIONAL_DATA DirectionalData;  // 08
};

class BSShaderUtil {
public:
    static void GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A& kWorld, const NiMatrix3& kRotate,
                                                       NiPoint3A& kModel);
};

namespace BSVisit {
    enum BSVisitControl { BSVISIT_CONTINUE = 0, BSVISIT_STOP = 1 };

    template <class T>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject* pObject, T& kFunctor);
}

extern bool BSShaderManager_bDirectionalMaterial;          // multi-index geometry processing enabled
extern const float DEG_TO_RAD_BSMultiIndexTriShapeUtils;   // DEG_TO_RAD

namespace BSMultiIndexTriShapeUtils {
    class DoProcessMultiIndexGeometry {
    public:
        BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);

        NiPoint3 vWorldDirection;  // 00
        float fThreshold;          // 0C
        bool& bProcessed;          // 10
    };

    bool ProcessMultiIndexGeometry(NiNode* apNode, const NiTransform& aObjectWorldTrans, BSMaterialObject* apMaterial,
                                   float afThreshold);
}

// src: PC_PDB_2019 0x142841650
bool BSMultiIndexTriShapeUtils::ProcessMultiIndexGeometry(NiNode* apNode, const NiTransform& aObjectWorldTrans,
                                                          BSMaterialObject* apMaterial, float afThreshold)
{
    MemoryContextScope kContext(0x24);
    bool bprocessed = false;
    bool bResult;
    if (BSShaderManager_bDirectionalMaterial) {
        NiPoint3A kWorldDir(-apMaterial->DirectionalData.kDirection);
        NiPoint3A kmodelspacedir;
        BSShaderUtil::GenerateModelSpaceFromWorldSpaceVector(kWorldDir, aObjectWorldTrans.m_Rotate, kmodelspacedir);
        float fCosThreshold = cosf(DEG_TO_RAD_BSMultiIndexTriShapeUtils * afThreshold);
        if (fabsf(fCosThreshold) <= 0.01f)
            fCosThreshold = 0.0f;
        DoProcessMultiIndexGeometry processMultiIndexGeomFunctor = {kmodelspacedir, fCosThreshold, bprocessed};
        BSVisit::TraverseScenegraphAVObjectsPostOrder(apNode, processMultiIndexGeomFunctor);
        bResult = bprocessed;
    } else {
        bResult = false;
    }
    kContext.Restore();
    return bResult;
}
}   // namespace ns_BSMultiIndexTriShapeUtils_ProcessMultiIndexGeometry
