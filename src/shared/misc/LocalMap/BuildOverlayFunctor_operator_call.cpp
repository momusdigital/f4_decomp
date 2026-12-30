#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "NiBound.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/NiColorA.h"
#include "types/ScrapHeap.h"
#include "types/NiUpdateData.h"
#include "types/NiCollisionObject.h"

class TESObjectCELL : public TESForm {
public:
    bool SkipOverlay() const { return ((iFormFlags >> 13) & 1) != 0; }
};
struct TES { char worldState[0x58]; void *interiorCell; };
extern TES *tes_2;
class BSShaderMaterial {
public:
    char materialData[0x48];
    NiPoint3 baseColor;
};
class BSShaderProperty;
class BSTriShape;
class NiObjectNET;
extern float TESObjectCELL_GetWorldY(TESObjectCELL const *self);
extern float TESObjectCELL_GetWorldX(TESObjectCELL const *self);
extern void * ScrapHeap_Allocate(ScrapHeap *self, unsigned __int64 aSize, unsigned __int64 aAlignment);
extern int TESObjectCELL_GetSeenValue(class NiPoint3 const & aCoord);
extern BSTriShape *BSGraphics_Utility_CreateTriShape(
    unsigned int auiNumTriangles, unsigned short *apIndices, unsigned int auiNumVertices,
    NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1, NiPoint3 *apNormals,
    NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors, NiColorA *apSkinBoneWeights,
    unsigned char *apSkinBoneIndices, NiColorA *apLandscapeData1, NiColorA *apLandscapeData2,
    float *apEyeData, bool aGeneratePositionData);
extern void NiObjectNET_SetName_2(NiObjectNET *self, class BSFixedString && amName);
extern void ScrapHeap_Deallocate(ScrapHeap *self, void * apMem);
extern void BSShaderProperty_SetMaterial(BSShaderProperty *self, class BSShaderMaterial * apMaterial, bool abUnique);
extern float NiColor_BLACK, NiColor_BLACK_g, NiColor_BLACK_b;
class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();
public:
    virtual void ObjectSlot02();
    virtual void ObjectSlot03();
    virtual void ObjectSlot04();
    virtual void ObjectSlot05();
    virtual void ObjectSlot06();
    virtual void ObjectSlot07();
    virtual void ObjectSlot08();
    virtual void ObjectSlot09();
    virtual void ObjectSlot10();
    virtual void ObjectSlot11();
    virtual void ObjectSlot12();
    virtual void ObjectSlot13();
    virtual void ObjectSlot14();
    virtual void ObjectSlot15();
    virtual void ObjectSlot16();
    virtual void ObjectSlot17();
    virtual void ObjectSlot18();
    virtual void ObjectSlot19();
    virtual void ObjectSlot20();
    virtual void ObjectSlot21();
    virtual void ObjectSlot22();
    virtual void ObjectSlot23();
    virtual void ObjectSlot24();
    virtual void ObjectSlot25();
    virtual void ObjectSlot26();
    virtual void ObjectSlot27();
    virtual void ObjectSlot28();
    virtual void ObjectSlot29();
    virtual void ObjectSlot30();
    virtual void ObjectSlot31();
    virtual void ObjectSlot32();
    virtual void ObjectSlot33();
    virtual void ObjectSlot34();
    virtual void ObjectSlot35();
    virtual void ObjectSlot36();
    virtual void ObjectSlot37();
    virtual void ObjectSlot38();
    virtual void ObjectSlot39();
    char namedObjectState[0x28 - 0x10];
    void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
class PerformOpFunc;

class NiProperty : public NiObjectNET {
public:
    virtual int Type() const;
    virtual void Update(NiUpdateData& updateData);
};
template<class T, class Owner> class NiTFlags {
public:
    NiTFlags(T value) : m_uFlags(value) {}
    void SetBit(T mask) { m_uFlags |= mask; }
    T m_uFlags;
};
class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}
    virtual int Type() const;
    void EnableBlending() { m_uFlags.SetBit(1); }

    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;
};
class BSGeometry;
class BSShaderProperty : public NiProperty {
public:
    virtual bool SetupGeometry(BSGeometry* shape);
    char propertyState[0x58 - 0x28];
    BSShaderMaterial *pMaterial;
};
class BSEffectShaderProperty : public BSShaderProperty {
public:
    char effectState[0x88 - 0x60];
    BSEffectShaderProperty();
};
class NiNode;
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty* apProp);
    virtual void AVSlot43();
    virtual void AVSlot44();
    virtual void AVSlot45();
    virtual void AVSlot46();
    virtual void AVSlot47();
    virtual void AVSlot48();
    virtual void AVSlot49();
    virtual void AVSlot50();
    virtual void AVSlot51();
    virtual void AVSlot52();
    virtual void AVSlot53();
    virtual void AVSlot54();
    virtual void AVSlot55();
    virtual void AVSlot56();
    virtual void AVSlot57();
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
};
class BSGeometry : public NiAVObject {
public:
    char geometryState[0x130 - 0x110];
    NiProperty *spProperties[2];

    void SetShaderProperty(BSShaderProperty *property) {
        NiProperty *old = spProperties[1];
        if (old != property) {
            property->IncRefCount();
            spProperties[1] = property;
            if (old) old->DecRefCount();
        }
    }
};
class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject *child, bool firstAvailable);
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
class BuildOverlayFunctor {
public:
    NiNode *pparent;
    unsigned short ussampleDensity;
    mutable NiPoint3 minExtent, maxExtent;
    BSContainer::ForEachResult operator()(TESObjectCELL &) const;
};

// src: PC_PDB_2019 0x1401dfa20
BSContainer::ForEachResult BuildOverlayFunctor::operator()(TESObjectCELL &arCell) const {
    if (!arCell.SkipOverlay()) {
        if (!tes_2->interiorCell) {
            float y = TESObjectCELL_GetWorldY(&arCell);
            float x = TESObjectCELL_GetWorldX(&arCell);
            minExtent = NiPoint3(x, y, 0);
            maxExtent = NiPoint3(x + 4096.0f, y + 4096.0f, 0);
        }

        ScrapHeap *heap = MemoryManager::Instance().GetThreadScrapHeap();
        unsigned short vertexCount = ussampleDensity * ussampleDensity;
        NiPoint3 *positions = static_cast<NiPoint3 *>(ScrapHeap_Allocate(heap, vertexCount * sizeof(NiPoint3), 8));
        NiColorA *colors = static_cast<NiColorA *>(ScrapHeap_Allocate(heap, vertexCount * sizeof(NiColorA), 8));
        NiPoint2 *uvs = static_cast<NiPoint2 *>(ScrapHeap_Allocate(heap, vertexCount * sizeof(NiPoint2), 8));
        unsigned short indexCount = (ussampleDensity - 1) * (ussampleDensity - 1) * 6;
        unsigned short triangleCount = indexCount / 3;
        MemoryManager::AutoScrapBuffer buffer(indexCount * sizeof(unsigned short), 8);
        unsigned short *indices = static_cast<unsigned short *>(buffer.pPtr);

        NiPoint3 extent = maxExtent - minExtent;
        float step = 1.0f / (ussampleDensity - 1);
        for (unsigned x = 0; x < ussampleDensity; ++x) {
            for (unsigned y = 0; y < ussampleDensity; ++y) {
                unsigned index = y * ussampleDensity + x;
                NiPoint2 uv = { x * step, y * step };
                NiPoint3 &position = positions[index];
                uvs[index] = uv;
                position = NiPoint3(extent.x * uv.x, extent.y * uv.y, 0.0f);
                NiPoint3 sampleVert = position + minExtent;
                int seen = TESObjectCELL_GetSeenValue(sampleVert);
                NiColorA color = { 0, 0, 0, seen * 0.25f };
                colors[index] = color;
            }
        }

        unsigned short k = 0;
        for (unsigned short x = 0; x < ussampleDensity - 1; ++x) {
            for (unsigned short y = 0; y < ussampleDensity - 1; ++y) {
                indices[k++] = y * ussampleDensity + x;
                indices[k++] = y * ussampleDensity + x + 1;
                indices[k++] = (y + 1) * ussampleDensity + x + 1;
                indices[k++] = y * ussampleDensity + x;
                indices[k++] = (y + 1) * ussampleDensity + x + 1;
                indices[k++] = (y + 1) * ussampleDensity + x;
            }
        }

        BSTriShape *shape = BSGraphics_Utility_CreateTriShape(triangleCount, indices, vertexCount, positions, uvs, 0,
                                         positions, 0, 0, colors, 0, 0, 0, 0, 0, false);
        NiObjectNET_SetName_2(shape, BSFixedString("FogOfWarOverlay"));
        ScrapHeap_Deallocate(heap, positions);
        ScrapHeap_Deallocate(heap, colors);
        ScrapHeap_Deallocate(heap, uvs);

        BSEffectShaderProperty *effect = new BSEffectShaderProperty;
        BSShaderProperty_SetMaterial(effect, effect->pMaterial, true);
        effect->pMaterial->baseColor.x = NiColor_BLACK;
        effect->pMaterial->baseColor.y = NiColor_BLACK_g;
        effect->pMaterial->baseColor.z = NiColor_BLACK_b;
        effect->SetupGeometry(shape);
        shape->SetShaderProperty(effect);

        NiAlphaProperty *alpha = new NiAlphaProperty;
        alpha->EnableBlending();
        shape->AttachProperty(alpha);
        shape->m_uFlags |= 0x800;
        shape->m_kWorldBound.m_fRadius = 1.0f;
        shape->m_kLocal.m_Translate = NiPoint3(minExtent.x, minExtent.y, 0);
        pparent->AttachChild(shape, true);
    }
    return BSContainer::kContinue;
}
