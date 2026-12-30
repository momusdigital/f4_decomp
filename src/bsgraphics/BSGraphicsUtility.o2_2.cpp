// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141d2ed10  bsmain/bsnodevisitation.h:130
namespace BSVisit {
enum BSVisitControl { Continue = 0, Stop = 1 };
}

struct Visitor {
    int32_t* counter;
    BSVisit::BSVisitControl operator()(struct BSGeometry* geom);
};

struct BSGeometry {
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual void v4(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void* GetGeometryData();
};

struct NiAVObject;
struct NiNode {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
    NiAVObject* GetAt(uint32_t i) const { return children[i]; }
};

struct NiAVObject {
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

BSVisit::BSVisitControl Visitor::operator()(BSGeometry* geom) {
    if (geom->GetGeometryData()) ++(*counter);
    return BSVisit::Continue;
}BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec(NiAVObject* apAVObject, Visitor& visitor) {
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (apAVObject) {
        BSGeometry* geom = apAVObject->IsGeometry();
        if (geom) {
            result = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->count;
                for (uint32_t i = 0; i < count && result != BSVisit::Stop; ++i) {
                    result = BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}
