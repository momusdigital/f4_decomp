// Functions of bsmain/BSTestObjects in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include "shared/NiColorA.h"
#include "NiAVObject.h"
#include "types/BSTestObjects.h"
#include "types/NiNode.h"
#include "types/BSShaderUtil.h"

// @f4 0x141cdea80  bsmain/BSTestObjects.cpp:154
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSTestObjects_CreateBox {
#define NIPOINT3_SPECIAL_MEMBERS

class NiColorA {
public:
    NiColorA() : r(0), g(0), b(0), a(0) {}

    float r, g, b, a;
};

class BSGeometry;
class NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*DeleteThis)(NiProperty*);
    void* inherited[40];
    bool (*SetupGeometry)(NiProperty*, BSGeometry*);
};
class NiProperty {
public:
    const NiPropertyMethods* methods;
    long m_uiRefCount;
};
class BSEffectShaderProperty : public NiProperty {};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld) {
                unsigned int uiCount = _InterlockedDecrement(&pOld->m_uiRefCount);
                if (uiCount == 0)
                    pOld->methods->DeleteThis(pOld);
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSGeometry : public NiAVObject {
public:
    float kModelBound[4];
    NiPointer<NiProperty> spProperties[2];
};
class BSTriShape : public BSGeometry {};

class BSShaderResourceManager;
struct BSShaderResourceManagerMethods {
    void* destructor;
    BSTriShape* (*CreateTriShape)(BSShaderResourceManager*, unsigned int, const unsigned short*, unsigned int,
                                  const NiPoint3*, void*, void*, void*, void*, void*, const NiColorA*,
                                  void*, void*, void*, void*, void*, bool);
    void* inherited[40];
    BSEffectShaderProperty* (*CreateEffectShaderProperty)(BSShaderResourceManager*, bool, bool);
};
class BSShaderResourceManager {
public:
    const BSShaderResourceManagerMethods* methods;
};

// the box's 12 triangles
extern const unsigned short Box_BSTestObjects[36];
// the resource manager singleton
extern BSShaderResourceManager* IRendererResourceManager_pInstance;
// The eight unit corners and their initialisation guard: a function-local static in the game. The shared map has
// no name for the array, so both are written as data placeholders with the guard spelled out.
extern __declspec(align(16)) NiPoint3 BoxPoints[8];
extern unsigned int S4_BSTestObjects;

class BSTestObjects {
public:
    static NiAVObject* CreateBox(const NiPoint3& arExtents, const NiColorA* apColor);
};

// src: PC_PDB_2019 0x141cdea80
NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arExtents, const NiColorA* apColor) {
    if (!(S4_BSTestObjects & 1)) {
        S4_BSTestObjects |= 1;
        new (&BoxPoints[0]) NiPoint3(0.5f, 0.5f, 0.5f);
        new (&BoxPoints[1]) NiPoint3(0.5f, 0.5f, -0.5f);
        new (&BoxPoints[2]) NiPoint3(0.5f, -0.5f, 0.5f);
        new (&BoxPoints[3]) NiPoint3(0.5f, -0.5f, -0.5f);
        new (&BoxPoints[4]) NiPoint3(-0.5f, 0.5f, 0.5f);
        new (&BoxPoints[5]) NiPoint3(-0.5f, 0.5f, -0.5f);
        new (&BoxPoints[6]) NiPoint3(-0.5f, -0.5f, 0.5f);
        new (&BoxPoints[7]) NiPoint3(-0.5f, -0.5f, -0.5f);
    }

    NiPoint3 pvertex[8];
    for (int i = 0; i < 8; ++i) {
        pvertex[i].x = BoxPoints[i].x * arExtents.x;
        pvertex[i].y = BoxPoints[i].y * arExtents.y;
        pvertex[i].z = BoxPoints[i].z * arExtents.z;
    }

    NiColorA pcolorA[8];
    if (apColor) {
        for (unsigned int i = 0; i < 8; ++i)
            pcolorA[i] = *apColor;
    }

    unsigned short ptrilist[36];
    for (int i = 0; i < 36; ++i)
        ptrilist[i] = Box_BSTestObjects[i];
    BSTriShape* pShape = IRendererResourceManager_pInstance->methods->CreateTriShape(IRendererResourceManager_pInstance, 12, ptrilist, 8, pvertex,
        0, 0, 0, 0, 0, apColor ? pcolorA : 0, 0, 0, 0, 0, 0, false);
    BSEffectShaderProperty* pProperty = IRendererResourceManager_pInstance->methods->CreateEffectShaderProperty(IRendererResourceManager_pInstance, false, false);
    if (pProperty)
        pProperty->methods->SetupGeometry(pProperty, pShape);
    pShape->spProperties[1] = pProperty;
    return pShape;
}
}   // namespace ns_BSTestObjects_CreateBox
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cdee90  bsmain/BSTestObjects.cpp:231
// src: PC_PDB_2019 0x141cdee90



extern "C" NiAVObject* BSTestObjects_CreateBox(const NiPoint3& arMin, const NiPoint3& arMax, float afBottom, float afTop,
                                     float afLeft, float afRight, const NiColorA* apColor, const NiColorA* apColor2);


NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arCenter, float afRadius, const NiColorA* apColor)
{
    NiPoint3 rightCorner(arCenter.x, arCenter.y - afRadius, arCenter.z);
    NiPoint3 leftCorner(arCenter.x, arCenter.y + afRadius, arCenter.z);
    return BSTestObjects_CreateBox(rightCorner, leftCorner, afRadius, afRadius, afRadius, afRadius, apColor, apColor);
}

// @f4 0x141cdf890  bsmain/BSTestObjects.cpp:428

extern const NiColorA NiColorA_WHITE; // the default sphere colour




// src: PC_PDB_2019 0x141cdf890 (BSMain/BSTestObjects.cpp)
NiAVObject* BSTestObjects::CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA* apColor)
{
	const NiColorA& color = apColor ? *apColor : NiColorA_WHITE;
	return BSShaderUtil::GenerateSphere(afRadius, color, color, aiSlices, aiStacks);
}
