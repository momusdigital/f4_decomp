// src/f4staging/f4blk_142830000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <new>

// @f4 0x14283b090
namespace f4m_14283b090 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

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

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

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
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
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
extern const BSFixedString DAT_146723160;
extern const float DAT_142c4caf0;
const char* FUN_140053f30(const char*, const char*);
const char* FUN_141b41fe0(const BSFixedString*);
NiObject* FUN_141b94b00(NiObject*);
void FUN_141ba3be0(NiAVObject*, NiUpdateData*);
uint64_t FUN_141bb1620(const BSGeometry*);
unsigned int FUN_142486b20(BSTArray<NiPointer<BSTriShape>>*, BSTriShape*);
bool FUN_14283e650(const BSTriShape*, const BSTriShape*);
unsigned int FUN_142840920(BSTArray<BSMeshCombiner::DescEntry>*);
}

// src: PC_PDB_2019 0x14283b090
void BSMeshCombiner::AddTriShape(BSTriShape* apShape, bool abPreserveMarkers, unsigned short ausOffset,
    unsigned int auiPrimCount, unsigned int auiLOD, BSLeafAnimNode* apRootLeafAnim,
    unsigned int* apAddIndex) {
    if (apShape->m_uFlags & 1)
        return;

    const uint64_t vertexDesc = FUN_141bb1620(apShape);
    const char* markerName = FUN_141b41fe0(&DAT_146723160);
    const bool isMarker = FUN_140053f30(FUN_141b41fe0(&apShape->m_kName), markerName) != 0;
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
                !(fabsf(apRootLeafAnim->fLeafFrequency - entry.fExtraLeafAnimData[1]) > DAT_142c4caf0) &&
                !(fabsf(apRootLeafAnim->fLeafAmplitudeRefr - entry.fExtraLeafAnimData[0]) > DAT_142c4caf0);

            for (unsigned int lod = 0; lod < 3; ++lod) {
                const BSTArray<ShapeEntry>& shapes = entry.shapes[lod];
                if (shapes.size <= 0)
                    continue;
                BSTriShape* first = shapes.Data()[0].spShape.m_pObject;
                const uint64_t firstDesc = FUN_141bb1620(first);
                const bool sameFormat = FUN_141bb1620(apShape) == firstDesc;
                const bool sameMaterial = FUN_14283e650(apShape, first);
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
        const unsigned int newIndex = FUN_142840920(&entries);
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
        FUN_141ba3be0(apShape, &upd);
        BSTriShape* marker = static_cast<BSTriShape*>(FUN_141b94b00(apShape));
        for (unsigned int row = 0; row < 3; ++row)
            marker->m_kLocal.m_Rotate.m_pEntry[row] = apShape->m_kWorld.m_Rotate.m_pEntry[row];
        marker->m_kLocal.m_Translate = apShape->m_kWorld.m_Translate;
        FUN_141ba3be0(marker, &upd);
        FUN_142486b20(&markers, marker);
    }
}
}   // namespace f4m_14283b090
