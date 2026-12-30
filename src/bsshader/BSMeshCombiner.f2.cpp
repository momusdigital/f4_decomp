// Functions of bsshader/BSMeshCombiner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiBound.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "BSFixedString.h"
#include "NiObjectNET.h"

// @f4 0x14283b090  bsshader/BSMeshCombiner.cpp:60
namespace ns_BSMeshCombiner_AddTriShape {

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = other.m_pObject;
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCamera;
class NiCollisionObject;
class NiProperty;
namespace BSSkin { class Instance; }


struct NiPoint4 {
    float x, y, z, w;

    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    NiPoint4& operator=(const NiPoint4& rhs) {
        Set(rhs.x, rhs.y, rhs.z, rhs.w);
        return *this;
    }
};
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};
class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    bool Registered;
};
class __declspec(align(16)) BSTriShape : public BSGeometry {
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
    unsigned char alignmentPadding[10];
};
class BSMeshLODTriShape : public BSTriShape {
public:
    unsigned int uiNumPrimitivesA[3];
};

class BSShaderProperty {
public:
    char shadeProperty[0x28];
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};
class BSLeafAnimNode {
public:
    char fadeNode[0x1c0];
    float fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
    unsigned int Add(const T& item) throw() {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned int index = this->AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* slot = Data() + index;
            if (slot)
                new (slot) T(item);
        }
        return index;
    }
};

class BSMeshCombiner {
public:
    struct ShapeEntry {
        NiPointer<BSTriShape> spShape;
        unsigned short uiOffset;
        unsigned int uiPrimCount;
    };
    struct DescEntry {
        uint64_t uldesc;
        BSTArray<ShapeEntry> shapes[3];
        unsigned int uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;
    };

    BSTArray<DescEntry> entries;
    BSTArray<NiPointer<BSTriShape>> markers;
    bool bGenerateExtra;

    void AddTriShape(BSTriShape* apShape, bool abPreserveMarkers, unsigned short ausOffset,
        unsigned int auiPrimCount, unsigned int auiLOD, BSLeafAnimNode* apRootLeafAnim,
        unsigned int* apAddIndex);
};

extern "C" {
extern const BSFixedString MarkerName;
extern const float real_38d1b717;
const char* BSstristr_BGSModelMaterialSwap(const char*, const char*);
const char* BSFixedString_QString(const BSFixedString*);
NiObject* NiObject_Clone(NiObject*);
void NiAVObject_Update(NiAVObject*, NiUpdateData*);
uint64_t BSGeometry_GetVertexDesc(const BSGeometry*);
unsigned int BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Add_BSTriShape(BSTArray<NiPointer<BSTriShape>>*, BSTriShape*);
bool BSMeshCombiner_MaterialsCompatible(const BSTriShape*, const BSTriShape*);
unsigned int BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add(BSTArray<BSMeshCombiner::DescEntry>*);
}

// src: PC_PDB_2019 0x14283b090
void BSMeshCombiner::AddTriShape(BSTriShape* apShape, bool abPreserveMarkers, unsigned short ausOffset,
    unsigned int auiPrimCount, unsigned int auiLOD, BSLeafAnimNode* apRootLeafAnim,
    unsigned int* apAddIndex) {
    if (apShape->m_uFlags & 1)
        return;

    const uint64_t vertexDesc = BSGeometry_GetVertexDesc(apShape);
    const char* markerName = BSFixedString_QString(&MarkerName);
    const bool isMarker = BSstristr_BGSModelMaterialSwap(BSFixedString_QString(&apShape->m_kName), markerName) != 0;
    bool addVertices = true;
    if (auiLOD != 0) {
        const BSMeshLODTriShape* lodShape = static_cast<const BSMeshLODTriShape*>(apShape);
        if (lodShape->uiNumPrimitivesA[0] != 0)
            addVertices = false;
        else if (auiLOD > 1 && lodShape->uiNumPrimitivesA[1] != 0)
            addVertices = false;
    }

    if (!isMarker) {
        int index = static_cast<int>(entries.size) - 1;
        if (!addVertices && apAddIndex && *apAddIndex != UINT32_MAX)
            index = static_cast<int>(*apAddIndex);

        for (; index >= 0; --index) {
            DescEntry& entry = entries.Data()[index];
            const bool leafAnimMatches = entry.bHasExtraLeafAnimData && apRootLeafAnim &&
                !(fabsf(apRootLeafAnim->fLeafFrequency - entry.fExtraLeafAnimData[1]) > real_38d1b717) &&
                !(fabsf(apRootLeafAnim->fLeafAmplitudeRefr - entry.fExtraLeafAnimData[0]) > real_38d1b717);

            for (unsigned int lod = 0; lod < 3; ++lod) {
                const BSTArray<ShapeEntry>& shapes = entry.shapes[lod];
                if (shapes.size <= 0)
                    continue;
                BSTriShape* first = shapes.Data()[0].spShape.m_pObject;
                const uint64_t firstDesc = BSGeometry_GetVertexDesc(first);
                const bool sameFormat = BSGeometry_GetVertexDesc(apShape) == firstDesc;
                const bool sameMaterial = BSMeshCombiner_MaterialsCompatible(apShape, first);
                if (sameFormat && sameMaterial) {
                    const BSShaderProperty* property = reinterpret_cast<const BSShaderProperty*>(
                        apShape->spProperties[1].m_pObject);
                    const BSShaderProperty* firstProperty = reinterpret_cast<const BSShaderProperty*>(
                        first->spProperties[1].m_pObject);
                    const uint64_t ignoredFlags = uint64_t(1) << 41;
                    if ((~ignoredFlags & (firstProperty->ulFlags ^ property->ulFlags)) == 0 &&
                        (!addVertices || entry.uiNumVerts + apShape->VertexCount < UINT16_MAX) &&
                        ((!entry.bHasExtraLeafAnimData && !apRootLeafAnim) || leafAnimMatches)) {
                        ShapeEntry shape = {apShape, ausOffset, auiPrimCount};
                        entry.uiNumVerts += addVertices ? apShape->VertexCount : 0;
                        entry.shapes[auiLOD].Add(shape);
                        if (apAddIndex)
                            *apAddIndex = index;
                        return;
                    }
                }
            }
        }

        ShapeEntry shape = {apShape, ausOffset, auiPrimCount};
        const unsigned int newIndex = BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add(&entries);
        DescEntry& entry = entries.Data()[newIndex];
        entry.uldesc = vertexDesc;
        entry.uiNumVerts = apShape->VertexCount;
        entry.shapes[auiLOD].Add(shape);
        if (apRootLeafAnim) {
            entry.bHasExtraLeafAnimData = true;
            entry.fExtraLeafAnimData[0] = apRootLeafAnim->fLeafAmplitudeRefr;
            entry.fExtraLeafAnimData[1] = apRootLeafAnim->fLeafFrequency;
        } else {
            entry.bHasExtraLeafAnimData = false;
            entry.fExtraLeafAnimData[0] = 0.0f;
            entry.fExtraLeafAnimData[1] = 0.0f;
        }
        if (apAddIndex)
            *apAddIndex = entries.size - 1;
    } else if (abPreserveMarkers) {
        NiUpdateData upd;
        upd.pCamera = 0;
        upd.Flags = 0;
        upd.RenderObjects = 0;
        upd.FadeNodeDepth = 0;
        upd.fTime = 0.0f;
        NiAVObject_Update(apShape, &upd);
        BSTriShape* marker = static_cast<BSTriShape*>(NiObject_Clone(apShape));
        for (unsigned int row = 0; row < 3; ++row)
            marker->m_kLocal.m_Rotate.m_pEntry[row] = apShape->m_kWorld.m_Rotate.m_pEntry[row];
        marker->m_kLocal.m_Translate = apShape->m_kWorld.m_Translate;
        NiAVObject_Update(marker, &upd);
        BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Add_BSTriShape(&markers, marker);
    }
}
}   // namespace ns_BSMeshCombiner_AddTriShape
