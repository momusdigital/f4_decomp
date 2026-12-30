// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include <xmmintrin.h>
#include "shared/NiTFlags.h"
#include "shared/NiTNewInterface.h"
#include "NiPointer.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/BSGeometry.h"
#include "types/NiCamera.h"

// @f4 0x1427ad1f0  bsshader/visibility/BSPrecomputedVisibility.cpp:767
namespace ns_BSPrecomputedVisibility_CellVisibilityData_CheckPointInTome {
extern "C" void Umbra_Tome_getBounds(void* self, void* out1, void* out2);


struct CellVisibilityData {
    uint8_t unk00[8];
    void* pUmbraTome;
};

extern "C" bool BSPrecomputedVisibility_CellVisibilityData_CheckPointInTome(CellVisibilityData* self, const NiPoint3& arPoint)
{
    void* p = self->pUmbraTome;
    if (p != nullptr) {
        float min[4];
        float max[4];
        Umbra_Tome_getBounds(p, min, max);
        float x = arPoint.x;
        if (x > min[0]) {
            float y = arPoint.y;
            if (y > min[1]) {
                float z = arPoint.z;
                if (z > min[2]) {
                    if (x < max[0]) {
                        if (y < max[1]) {
                            if (z < max[2]) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_CheckPointInTome

// @f4 0x1427ae1a0  bsshader/visibility/BSPrecomputedVisibility.cpp:1237
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsPointInBounds {
namespace Umbra
{
class Vector3
{
public:
    float x;
    float y;
    float z;
};

class TomeCollection
{
public:
    void getBounds(Vector3& aabbMin, Vector3& aabbMax) const;
};
}

extern float real_7f7fffff;
extern float real_ff7fffff;
void Umbra_Tome_getBounds(void* tome, Umbra::Vector3* aabbMin, Umbra::Vector3* aabbMax);

namespace BSPrecomputedVisibility
{
class MultiCellVisibilityData
{
public:
    bool IsPointInBounds(NiPoint3 const& arPosition, float aBuffer) const;

private:
    unsigned char pad00[0xd8];
    void* pSingleCellUmbraTome;
    Umbra::TomeCollection* spUmbraTomeCollection;
};
}

// src: PC_PDB_2019 0x1427ae1a0
bool BSPrecomputedVisibility::MultiCellVisibilityData::IsPointInBounds(NiPoint3 const& arPosition, float aBuffer) const
{
    Umbra::Vector3 aabbMin;
    Umbra::Vector3 aabbMax;

    aabbMin.x = real_7f7fffff;
    aabbMin.y = real_7f7fffff;
    aabbMin.z = real_7f7fffff;
    aabbMax.x = real_ff7fffff;
    aabbMax.y = real_ff7fffff;
    aabbMax.z = real_ff7fffff;

    if (*(int*)((unsigned char*)this + 0x80) == 1) {
        if (pSingleCellUmbraTome)
            Umbra_Tome_getBounds(pSingleCellUmbraTome, &aabbMin, &aabbMax);
    } else {
        if (spUmbraTomeCollection) {
            Umbra::TomeCollection* collection = *(Umbra::TomeCollection**)((unsigned char*)spUmbraTomeCollection + 8);
            if (collection)
                collection->getBounds(aabbMin, aabbMax);
        }
    }

    aabbMin.x -= aBuffer;
    aabbMin.y -= aBuffer;
    aabbMin.z -= aBuffer;
    aabbMax.x += aBuffer;
    aabbMax.y += aBuffer;
    aabbMax.z += aBuffer;

    if (arPosition.x < aabbMin.x || arPosition.y < aabbMin.y || arPosition.z < aabbMin.z ||
        arPosition.x > aabbMax.x || arPosition.y > aabbMax.y || arPosition.z > aabbMax.z)
        return false;

    return true;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsPointInBounds

// @f4 0x1427b1e90  bsshader/visibility/BSPrecomputedVisibility.cpp:150
namespace ns_GatherVisible3D_Recursive_OcclusionBuffer_BSTArray {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// `anonymous namespace'::GatherVisible3D_Recursive<Umbra::OcclusionBuffer,BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >  // src: PDB 1.10.155


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};



template <class T, class Interface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiAVObject;
class NiNode;
class BSFadeNode;
class BSMultiBoundNode;

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
};

class NiAVObject : public NiObject
{
public:
    bool GetAppCulled() const { return (m_uFlags.Flags & 1) != 0; }
    bool QTopFadeNode() const { return ((m_uFlags.Flags >> 14) & 1) != 0; }
    bool QScenegraphChange() const { return ((m_uFlags.Flags >> 29) & 1) != 0; }

    uint8_t GetRTTI[0xA0];
    NiBound m_kWorldBound;
    uint8_t IsBhkLimitedHingeConstraint[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    uint8_t unknown11c[0x4];
};


class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t IsNiControllerManager[0x8];
};


template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase::QEmpty (src: PDB 1.10.155), declared here because the shared BSTArrayBase does not declare it
    bool QEmpty() const { return this->size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->data) + this->size); }

    unsigned int Add(const T& aValue);
    unsigned int Add(T&& amValue)
    {
        BSTArrayAllocatorFunctor<BlockAllocator> functor(this);
        const unsigned int uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(std::move(amValue));
        return uiIndex;
    }
};

class BSFadeNode : public NiNode
{
public:
    struct FlattenedGeometryData
    {
        NiBound kBound;
        NiPointer<BSGeometry> spGeometry;
        unsigned int uiFlags;
    };

    const BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator>& QGeomArray() { return kGeomArray; }
    void OnVisible(const NiCamera& aCamera, bool abLockLightAdd);
    void OnVisibleFadeInOnly();
    bool UpdateGeomArray(unsigned int aRenderObjects);

    uint8_t unknown140[0x28];
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    uint8_t unknown180[0x20];
    float fCurrentFade;
};

class BSMultiBoundShape : public NiObject
{
public:
    enum BSMBShapeType
    {
        BS_SHAPE_INVALID = 0,
        BS_SHAPE_AABB = 1
    };

    virtual BSMBShapeType QType() const = 0;

    int kCullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

class BSMultiBound : public NiObject
{
public:
    unsigned int uiBoundFrameCount;
    NiPointer<BSMultiBoundShape> spShape;
};

class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
};

namespace Umbra
{
    class Vector3
    {
    public:
        float v[3];
    };

    // src: PDB 1.10.155 (the enumeration and its values)
    class OcclusionBuffer
    {
    public:
        enum VisibilityTestResult
        {
            OCCLUDED = 0,
            VISIBLE = 1,
            FULLY_VISIBLE = 3
        };

        VisibilityTestResult testAABBVisibility(const Vector3&, const Vector3&, unsigned int, float*) const;   // Umbra::OcclusionBuffer::testAABBVisibility (src: PDB 1.10.155)
    };
}

namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        NiAVObject* pObj;
        unsigned int Flags;
    };
}

// The lambda's closure: its captures, all by reference, in the compiler's order (src: PDB 1.10.155, the closure type);
// the struct's name is ours.
struct GatherGeometryClosure
{
    // <lambda_bc444eb2347b2f877a69513b65529770>::operator() (src: PDB 1.10.155)
    bool BSPrecomputedVisibility_lambda_bc444eb2_operator_call(const BSFadeNode::FlattenedGeometryData& rdata) const;

    Umbra::Vector3& umbraAABBMin;
    Umbra::Vector3& umbraAABBMax;
    const Umbra::OcclusionBuffer*& apUmbraObject;
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>*& apOUTVisibleObjects;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>*& apOUTDynamicObjectBoundsA;
    bool& isVisible;
};

// `anonymous namespace'::GatherVisible3D_Recursive<Umbra::OcclusionBuffer,BSTArray<BSPreCulledObjects::ObjectRecord,
// BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >  (src: PDB 1.10.155)
bool GatherVisible3D_Recursive_OcclusionBuffer_BSTArray(const NiCamera* apCamera, NiAVObject* const ap3D, const Umbra::OcclusionBuffer* apUmbraObject, const bool abUpdateFadeNodes,
                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apOUTVisibleObjects,
                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* apOUTDynamicObjectBoundsA)
{
    bool isVisible = false;
    if (!ap3D->GetAppCulled() && ap3D->m_kWorldBound.m_fRadius > 0.0f)
    {
        Umbra::Vector3 umbraAABBMin = { 0.0f, 0.0f, 0.0f };
        Umbra::Vector3 umbraAABBMax = { 0.0f, 0.0f, 0.0f };
        BSMultiBoundNode* multiBoundNode = ap3D->IsMultiBoundNode();
        if (multiBoundNode && multiBoundNode->spMultiBound && multiBoundNode->spMultiBound->spShape
            && multiBoundNode->spMultiBound->spShape->QType() == BSMultiBoundShape::BS_SHAPE_AABB)
        {
            const BSMultiBoundAABB* aabb = static_cast<const BSMultiBoundAABB*>(static_cast<BSMultiBoundShape*>(multiBoundNode->spMultiBound->spShape));
            const NiPoint3A minPoint = aabb->Center - aabb->HalfExtents;
            umbraAABBMin.v[0] = minPoint.x;
            umbraAABBMin.v[1] = minPoint.y;
            umbraAABBMin.v[2] = minPoint.z;
            const NiPoint3A maxPoint = aabb->Center + aabb->HalfExtents;
            umbraAABBMax.v[0] = maxPoint.x;
            umbraAABBMax.v[1] = maxPoint.y;
            umbraAABBMax.v[2] = maxPoint.z;
        }
        else
        {
            const NiBound& bound = ap3D->m_kWorldBound;
            const float fRadius = bound.m_fRadius;
            umbraAABBMin.v[0] = bound.m_kCenter.x - fRadius;
            umbraAABBMin.v[1] = bound.m_kCenter.y - fRadius;
            umbraAABBMin.v[2] = bound.m_kCenter.z - fRadius;
            umbraAABBMax.v[0] = bound.m_kCenter.x + fRadius;
            umbraAABBMax.v[1] = bound.m_kCenter.y + fRadius;
            umbraAABBMax.v[2] = bound.m_kCenter.z + fRadius;
        }

        if (apUmbraObject->testAABBVisibility(umbraAABBMin, umbraAABBMax, 0, 0) != Umbra::OcclusionBuffer::OCCLUDED)
        {
            BSFadeNode* fadeNode = ap3D->QTopFadeNode() ? ap3D->IsFadeNode() : 0;
            if (fadeNode)
            {
                if (abUpdateFadeNodes)
                    fadeNode->OnVisible(*apCamera, false);
                else
                    fadeNode->OnVisibleFadeInOnly();
                if (fadeNode->fCurrentFade > 0.0f && fadeNode->fFadeAmount > 0.0f)
                {
                    if (fadeNode->QScenegraphChange())
                        fadeNode->UpdateGeomArray(0xFFFFFFFF);
                    const BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>& geomArray = fadeNode->QGeomArray();
                    GatherGeometryClosure gatherGeometry = { umbraAABBMin, umbraAABBMax, apUmbraObject, apOUTVisibleObjects,
                                                            apOUTDynamicObjectBoundsA, isVisible };
                    for (const BSFadeNode::FlattenedGeometryData& rdata : geomArray)
                    {
                        if (!gatherGeometry.BSPrecomputedVisibility_lambda_bc444eb2_operator_call(rdata))
                            break;
                    }
                }
            }
            else
            {
                NiNode* node = ap3D->IsNode();
                if (node && node->GetChildCount())
                {
                    const int childCount = node->GetArrayCount();
                    for (int i = 0; i < childCount; ++i)
                    {
                        NiAVObject* child = node->m_kChildren.GetAt(i);
                        if (child)
                        {
                            const bool childVisible = GatherVisible3D_Recursive_OcclusionBuffer_BSTArray(apCamera, child, apUmbraObject, abUpdateFadeNodes, apOUTVisibleObjects,
                                                                    apOUTDynamicObjectBoundsA);
                            isVisible = isVisible || childVisible;
                        }
                    }
                }
                else
                {
                    BSPreCulledObjects::ObjectRecord newRecord;
                    newRecord.pObj = ap3D;
                    newRecord.Flags = 0;
                    apOUTVisibleObjects->Add(std::move(newRecord));
                    if (apOUTDynamicObjectBoundsA)
                    {
                        apOUTDynamicObjectBoundsA->Add(umbraAABBMin);
                        apOUTDynamicObjectBoundsA->Add(umbraAABBMax);
                    }
                    isVisible = true;
                }
            }
        }
    }
    return isVisible;
}
}   // namespace ns_GatherVisible3D_Recursive_OcclusionBuffer_BSTArray

// @f4 0x1427b2210  bsshader/visibility/BSPrecomputedVisibility.cpp:150
namespace ns_GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena {
namespace Umbra {
class OcclusionBuffer;
struct Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

class NiCamera;
class NiAVObject;
class NiNode;
class BSFadeNode;
class BSMultiBoundNode;

namespace BSPreCulledObjects {
struct ObjectRecord {
    NiAVObject* obj;
    unsigned flags;
    ObjectRecord() : obj(0), flags(0) {}
};
}
template <class T, class A, unsigned N> class BSTObjectArena;
struct BSTObjectArenaScrapAlloc;
template <class T> class BSScrapArray;

class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual int GetType();
    char pad[0x18];
    __m128 center;
    __m128 extents;
};
class BSMultiBound {
public:
    char pad[0x18];
    BSMultiBoundShape* shape;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    char pad0[0xb0 - 8];
    float cx, cy, cz, radius;
    char pad1[0x108 - 0xc0];
    unsigned long long flags;
    char pad2[0x118 - 0x110];
    float fadeAmount;
    bool HasFadeBit() const { return (flags >> 14) & 1; }
    bool HasGeomBit() const { return (flags >> 29) & 1; }
};
class NiNode : public NiAVObject {
public:
    char pad3[0x128 - 0x120];
    NiAVObject** children;
    char pad4[0x132 - 0x130];
    unsigned short childSize;
    unsigned short childCount;
};
class BSMultiBoundNode : public NiNode {
public:
    char pad5[0x140 - 0x138];
    BSMultiBound* multiBound;
};
struct GeomElem { char b[0x20]; };
class BSFadeNode : public NiNode {
public:
    char pad6[0x168 - 0x138];
    GeomElem* geomData;
    char pad7[0x178 - 0x170];
    unsigned geomCount;
    char pad8[0x1a0 - 0x17c];
    float fadeIn;
    GeomElem* Begin() {
        GeomElem* r = 0;
        if (geomCount) r = geomData;
        return r;
    }
    GeomElem* End() {
        GeomElem* r = 0;
        if (geomCount) r = geomData + geomCount;
        return r;
    }
};
struct GeomIter {
    GeomElem* p;
    GeomIter(GeomElem* q) : p(q) {}
    bool operator!=(const GeomIter& o) const { return p != o.p; }
    GeomIter& operator++() { ++p; return *this; }
    GeomElem& operator*() const { return *p; }
};

extern void BSFadeNode_OnVisible_NiCamera(BSFadeNode *self, class NiCamera const & aCamera, bool abLockLightAdd);
extern void BSFadeNode_OnVisibleFadeInOnly(BSFadeNode *self);
extern bool BSFadeNode_UpdateGeomArray(BSFadeNode *self, unsigned int aRenderObjects);
extern void * BSTObjectArena_Reserve_BSPreCulledObjects(void *self);
extern unsigned int BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(void *self, void * aValue);
extern int Umbra_OcclusionBuffer_testAABBVisibility(Umbra::OcclusionBuffer* occ, Umbra::Vector3* aabbMin, Umbra::Vector3* aabbMax, bool a, void* b);

typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;
typedef BSScrapArray<Umbra::Vector3> BoundsArray;

struct GatherClosure {
    Umbra::Vector3* min;
    Umbra::Vector3* max;
    Umbra::OcclusionBuffer** umbra;
    ObjectArena** visible;
    BoundsArray** dynamic;
    bool* isVisible;
};
extern bool BSPrecomputedVisibility_lambda_19e804ba_operator_call(GatherClosure* self, GeomElem* elem);
extern bool GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena(NiCamera* apCamera, NiAVObject* ap3D, Umbra::OcclusionBuffer* apUmbraObject,
                          bool abUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                          BoundsArray* apOUTDynamicObjectBoundsA);

// src: PC_PDB_2019 0x1427b2210
bool GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena(NiCamera* apCamera, NiAVObject* ap3D, Umbra::OcclusionBuffer* apUmbraObject,
                   bool abUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                   BoundsArray* apOUTDynamicObjectBoundsA)
{
    bool isVisible = false;
    if (!(ap3D->flags & 1) && ap3D->radius > 0.0f) {
        Umbra::Vector3 umbraAABBMin;
        Umbra::Vector3 umbraAABBMax;
        BSMultiBoundNode* multi = ap3D->IsMultiBoundNode();
        if (multi && multi->multiBound && multi->multiBound->shape &&
            multi->multiBound->shape->GetType() == 1) {
            BSMultiBoundShape* s = multi->multiBound->shape;
            __m128 lo = _mm_sub_ps(_mm_load_ps((const float*)&s->center), _mm_load_ps((const float*)&s->extents));
            umbraAABBMin.x = _mm_cvtss_f32(lo);
            umbraAABBMin.y = _mm_cvtss_f32(_mm_shuffle_ps(lo, lo, 0x55));
            umbraAABBMin.z = _mm_cvtss_f32(_mm_shuffle_ps(lo, lo, 0xaa));
            __m128 hi = _mm_add_ps(_mm_load_ps((const float*)&s->center), _mm_load_ps((const float*)&s->extents));
            umbraAABBMax.x = _mm_cvtss_f32(hi);
            umbraAABBMax.y = _mm_cvtss_f32(_mm_shuffle_ps(hi, hi, 0x55));
            umbraAABBMax.z = _mm_cvtss_f32(_mm_shuffle_ps(hi, hi, 0xaa));
        } else {
            float r = ap3D->radius;
            umbraAABBMin.x = ap3D->cx - r;
            umbraAABBMin.y = ap3D->cy - r;
            umbraAABBMin.z = ap3D->cz - r;
            umbraAABBMax.x = ap3D->cx + r;
            umbraAABBMax.y = ap3D->cy + r;
            umbraAABBMax.z = ap3D->cz + r;
        }

        if (Umbra_OcclusionBuffer_testAABBVisibility(apUmbraObject, &umbraAABBMin, &umbraAABBMax, false, 0)) {
            BSFadeNode* fade = 0;
            if (ap3D->HasFadeBit())
                fade = ap3D->IsFadeNode();
            if (fade) {
                if (abUpdateFadeNodes)
                    BSFadeNode_OnVisible_NiCamera(fade, *apCamera, false);
                else
                    BSFadeNode_OnVisibleFadeInOnly(fade);
                if (fade->fadeIn > 0.0f && fade->fadeAmount > 0.0f) {
                    if (fade->HasGeomBit())
                        BSFadeNode_UpdateGeomArray(fade, 0xffffffff);
                    GatherClosure c = { &umbraAABBMin, &umbraAABBMax, &apUmbraObject, &apOUTVisibleObjects,
                                        &apOUTDynamicObjectBoundsA, &isVisible };
                    GeomIter it = fade->Begin();
                    GeomIter end = fade->End();
                    for (; it != end; ++it) {
                        if (!BSPrecomputedVisibility_lambda_19e804ba_operator_call(&c, &*it))
                            break;
                    }
                }
            } else {
                NiNode* node = ap3D->IsNode();
                if (node && node->childCount) {
                    int n = node->childSize;
                    for (int i = 0; i < n; ++i) {
                        NiAVObject* child = node->children[i];
                        if (child) {
                            bool r = GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena(apCamera, child, apUmbraObject, abUpdateFadeNodes,
                                                   apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
                            isVisible = isVisible || r;
                        }
                    }
                } else {
                    BSPreCulledObjects::ObjectRecord newRecord;
                    newRecord.obj = ap3D;
                    void* slot = BSTObjectArena_Reserve_BSPreCulledObjects(apOUTVisibleObjects);
                    if (slot)
                        *static_cast<BSPreCulledObjects::ObjectRecord*>(slot) = newRecord;
                    if (apOUTDynamicObjectBoundsA) {
                        BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(apOUTDynamicObjectBoundsA, &umbraAABBMin);
                        BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(apOUTDynamicObjectBoundsA, &umbraAABBMax);
                    }
                    isVisible = true;
                }
            }
        }
    }
    return isVisible;
}
}   // namespace ns_GatherVisible3D_Recursive_OcclusionBuffer_BSTObjectArena

// @f4 0x1427b2560  bsshader/visibility/BSPrecomputedVisibility.cpp:150
namespace ns_GatherVisible3D_Recursive_ShadowCullerExt_BSTArray {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// `anonymous namespace'::GatherVisible3D_Recursive<Umbra::ShadowCullerExt,BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >  // src: PDB 1.10.155


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};



template <class T, class Interface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiAVObject;
class NiNode;
class BSFadeNode;
class BSMultiBoundNode;

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
};

class NiAVObject : public NiObject
{
public:
    bool GetAppCulled() const { return (m_uFlags.Flags & 1) != 0; }
    bool QTopFadeNode() const { return ((m_uFlags.Flags >> 14) & 1) != 0; }
    bool QScenegraphChange() const { return ((m_uFlags.Flags >> 29) & 1) != 0; }

    uint8_t GetRTTI[0xA0];
    NiBound m_kWorldBound;
    uint8_t IsBhkLimitedHingeConstraint[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    uint8_t unknown11c[0x4];
};


class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t IsNiControllerManager[0x8];
};


template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase::QEmpty (src: PDB 1.10.155), declared here because the shared BSTArrayBase does not declare it
    bool QEmpty() const { return this->size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->data) + this->size); }

    unsigned int Add(const T& aValue);
    unsigned int Add(T&& amValue)
    {
        BSTArrayAllocatorFunctor<BlockAllocator> functor(this);
        const unsigned int uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(std::move(amValue));
        return uiIndex;
    }
};

class BSFadeNode : public NiNode
{
public:
    struct FlattenedGeometryData
    {
        NiBound kBound;
        NiPointer<BSGeometry> spGeometry;
        unsigned int uiFlags;
    };

    const BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator>& QGeomArray() { return kGeomArray; }
    void OnVisible(const NiCamera& aCamera, bool abLockLightAdd);
    void OnVisibleFadeInOnly();
    bool UpdateGeomArray(unsigned int aRenderObjects);

    uint8_t unknown140[0x28];
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    uint8_t unknown180[0x20];
    float fCurrentFade;
};

class BSMultiBoundShape : public NiObject
{
public:
    enum BSMBShapeType
    {
        BS_SHAPE_INVALID = 0,
        BS_SHAPE_AABB = 1
    };

    virtual BSMBShapeType QType() const = 0;

    int kCullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

class BSMultiBound : public NiObject
{
public:
    unsigned int uiBoundFrameCount;
    NiPointer<BSMultiBoundShape> spShape;
};

class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
};

namespace Umbra
{
    class Vector3
    {
    public:
        float v[3];
    };

    class ShadowCullerExt
    {
    public:
        bool Umbra_ShadowCullerExt_isAABBActive(const Vector3&, const Vector3&) const;   // Umbra::ShadowCullerExt::isAABBActive (src: PDB 1.10.155)
    };
}

namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        NiAVObject* pObj;
        unsigned int Flags;
    };
}

// The lambda's closure: its captures, all by reference, in the compiler's order (src: PDB 1.10.155, the closure type);
// the struct's name is ours.
struct GatherGeometryClosure
{
    // <lambda_c57c01cdcf7597103e6d09a2b57f4430>::operator() (src: PDB 1.10.155)
    bool BSPrecomputedVisibility_lambda_c57c01cd_operator_call(const BSFadeNode::FlattenedGeometryData& rdata) const;

    Umbra::Vector3& umbraAABBMin;
    Umbra::Vector3& umbraAABBMax;
    const Umbra::ShadowCullerExt*& apUmbraObject;
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>*& apOUTVisibleObjects;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>*& apOUTDynamicObjectBoundsA;
    bool& isVisible;
};

// `anonymous namespace'::GatherVisible3D_Recursive<Umbra::ShadowCullerExt,BSTArray<BSPreCulledObjects::ObjectRecord,
// BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >  (src: PDB 1.10.155)
bool GatherVisible3D_Recursive_ShadowCullerExt_BSTArray(const NiCamera* apCamera, NiAVObject* const ap3D, const Umbra::ShadowCullerExt* apUmbraObject, const bool abUpdateFadeNodes,
                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apOUTVisibleObjects,
                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* apOUTDynamicObjectBoundsA)
{
    bool isVisible = false;
    if (!ap3D->GetAppCulled() && ap3D->m_kWorldBound.m_fRadius > 0.0f)
    {
        Umbra::Vector3 umbraAABBMin = { 0.0f, 0.0f, 0.0f };
        Umbra::Vector3 umbraAABBMax = { 0.0f, 0.0f, 0.0f };
        BSMultiBoundNode* multiBoundNode = ap3D->IsMultiBoundNode();
        if (multiBoundNode && multiBoundNode->spMultiBound && multiBoundNode->spMultiBound->spShape
            && multiBoundNode->spMultiBound->spShape->QType() == BSMultiBoundShape::BS_SHAPE_AABB)
        {
            const BSMultiBoundAABB* aabb = static_cast<const BSMultiBoundAABB*>(static_cast<BSMultiBoundShape*>(multiBoundNode->spMultiBound->spShape));
            const NiPoint3A minPoint = aabb->Center - aabb->HalfExtents;
            umbraAABBMin.v[0] = minPoint.x;
            umbraAABBMin.v[1] = minPoint.y;
            umbraAABBMin.v[2] = minPoint.z;
            const NiPoint3A maxPoint = aabb->Center + aabb->HalfExtents;
            umbraAABBMax.v[0] = maxPoint.x;
            umbraAABBMax.v[1] = maxPoint.y;
            umbraAABBMax.v[2] = maxPoint.z;
        }
        else
        {
            const NiBound& bound = ap3D->m_kWorldBound;
            const float fRadius = bound.m_fRadius;
            umbraAABBMin.v[0] = bound.m_kCenter.x - fRadius;
            umbraAABBMin.v[1] = bound.m_kCenter.y - fRadius;
            umbraAABBMin.v[2] = bound.m_kCenter.z - fRadius;
            umbraAABBMax.v[0] = bound.m_kCenter.x + fRadius;
            umbraAABBMax.v[1] = bound.m_kCenter.y + fRadius;
            umbraAABBMax.v[2] = bound.m_kCenter.z + fRadius;
        }

        if (apUmbraObject->Umbra_ShadowCullerExt_isAABBActive(umbraAABBMin, umbraAABBMax))
        {
            BSFadeNode* fadeNode = ap3D->QTopFadeNode() ? ap3D->IsFadeNode() : 0;
            if (fadeNode)
            {
                if (abUpdateFadeNodes)
                    fadeNode->OnVisible(*apCamera, false);
                else
                    fadeNode->OnVisibleFadeInOnly();
                if (fadeNode->fCurrentFade > 0.0f && fadeNode->fFadeAmount > 0.0f)
                {
                    if (fadeNode->QScenegraphChange())
                        fadeNode->UpdateGeomArray(0xFFFFFFFF);
                    const BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>& geomArray = fadeNode->QGeomArray();
                    GatherGeometryClosure gatherGeometry = { umbraAABBMin, umbraAABBMax, apUmbraObject, apOUTVisibleObjects,
                                                            apOUTDynamicObjectBoundsA, isVisible };
                    for (const BSFadeNode::FlattenedGeometryData& rdata : geomArray)
                    {
                        if (!gatherGeometry.BSPrecomputedVisibility_lambda_c57c01cd_operator_call(rdata))
                            break;
                    }
                }
            }
            else
            {
                NiNode* node = ap3D->IsNode();
                if (node && node->GetChildCount())
                {
                    const int childCount = node->GetArrayCount();
                    for (int i = 0; i < childCount; ++i)
                    {
                        NiAVObject* child = node->m_kChildren.GetAt(i);
                        if (child)
                        {
                            const bool childVisible = GatherVisible3D_Recursive_ShadowCullerExt_BSTArray(apCamera, child, apUmbraObject, abUpdateFadeNodes, apOUTVisibleObjects,
                                                                    apOUTDynamicObjectBoundsA);
                            isVisible = isVisible || childVisible;
                        }
                    }
                }
                else
                {
                    BSPreCulledObjects::ObjectRecord newRecord;
                    newRecord.pObj = ap3D;
                    newRecord.Flags = 0;
                    apOUTVisibleObjects->Add(std::move(newRecord));
                    if (apOUTDynamicObjectBoundsA)
                    {
                        apOUTDynamicObjectBoundsA->Add(umbraAABBMin);
                        apOUTDynamicObjectBoundsA->Add(umbraAABBMax);
                    }
                    isVisible = true;
                }
            }
        }
    }
    return isVisible;
}
}   // namespace ns_GatherVisible3D_Recursive_ShadowCullerExt_BSTArray

// @f4 0x1427b28d0  bsshader/visibility/BSPrecomputedVisibility.cpp:150
namespace ns_GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena {
namespace Umbra {
class ShadowCullerExt;
struct Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

class NiCamera;
class NiAVObject;
class NiNode;
class BSFadeNode;
class BSMultiBoundNode;

namespace BSPreCulledObjects {
struct ObjectRecord {
    NiAVObject* obj;
    unsigned flags;
    ObjectRecord() : obj(0), flags(0) {}
};
}
template <class T, class A, unsigned N> class BSTObjectArena;
struct BSTObjectArenaScrapAlloc;
template <class T> class BSScrapArray;

class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual int GetType();
    char pad[0x18];
    __m128 center;
    __m128 extents;
};
class BSMultiBound {
public:
    char pad[0x18];
    BSMultiBoundShape* shape;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    char pad0[0xb0 - 8];
    float cx, cy, cz, radius;
    char pad1[0x108 - 0xc0];
    unsigned long long flags;
    char pad2[0x118 - 0x110];
    float fadeAmount;
    bool HasFadeBit() const { return (flags >> 14) & 1; }
    bool HasGeomBit() const { return (flags >> 29) & 1; }
};
class NiNode : public NiAVObject {
public:
    char pad3[0x128 - 0x120];
    NiAVObject** children;
    char pad4[0x132 - 0x130];
    unsigned short childSize;
    unsigned short childCount;
};
class BSMultiBoundNode : public NiNode {
public:
    char pad5[0x140 - 0x138];
    BSMultiBound* multiBound;
};
struct GeomElem { char b[0x20]; };
class BSFadeNode : public NiNode {
public:
    char pad6[0x168 - 0x138];
    GeomElem* geomData;
    char pad7[0x178 - 0x170];
    unsigned geomCount;
    char pad8[0x1a0 - 0x17c];
    float fadeIn;
    GeomElem* Begin() { GeomElem* e = 0; if (geomCount) e = geomData; return e; }
    GeomElem* End() { GeomElem* e = 0; if (geomCount) e = geomData + geomCount; return e; }
};

extern void BSFadeNode_OnVisible_NiCamera(BSFadeNode *self, class NiCamera const & aCamera, bool abLockLightAdd);
extern void BSFadeNode_OnVisibleFadeInOnly(BSFadeNode *self);
extern bool BSFadeNode_UpdateGeomArray(BSFadeNode *self, unsigned int aRenderObjects);
extern void * BSTObjectArena_Reserve_BSPreCulledObjects(void *self);
extern unsigned int BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(void *self, void * aValue);
extern bool Umbra_ShadowCullerExt_isAABBActive(const Umbra::ShadowCullerExt* occ, Umbra::Vector3* aabbMin, Umbra::Vector3* aabbMax);

typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;
typedef BSScrapArray<Umbra::Vector3> BoundsArray;

struct GatherClosure {
    Umbra::Vector3* min;
    Umbra::Vector3* max;
    const Umbra::ShadowCullerExt** umbra;
    ObjectArena** visible;
    BoundsArray** dynamic;
    bool* isVisible;
};
extern bool BSPrecomputedVisibility_lambda_1b5e2df3_operator_call(GatherClosure* self, GeomElem* elem);
extern bool GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena(NiCamera* apCamera, NiAVObject* ap3D, const Umbra::ShadowCullerExt* apUmbraObject,
                          bool abUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                          BoundsArray* apOUTDynamicObjectBoundsA);


struct GeomIter {
    GeomElem* p;
    GeomIter(GeomElem* q) : p(q) {}
    bool operator!=(const GeomIter& o) const { return p != o.p; }
    GeomIter& operator++() { ++p; return *this; }
    GeomElem& operator*() const { return *p; }
};
// src: PC_PDB_2019 0x1427b28d0
bool GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena(NiCamera* apCamera, NiAVObject* ap3D, const Umbra::ShadowCullerExt* apUmbraObject,
                   bool abUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                   BoundsArray* apOUTDynamicObjectBoundsA)
{
    bool isVisible = false;
    if (!(ap3D->flags & 1) && ap3D->radius > 0.0f) {
        Umbra::Vector3 umbraAABBMin;
        Umbra::Vector3 umbraAABBMax;
        BSMultiBoundNode* multi = ap3D->IsMultiBoundNode();
        if (multi && multi->multiBound && multi->multiBound->shape &&
            multi->multiBound->shape->GetType() == 1) {
            BSMultiBoundShape* s = multi->multiBound->shape;
            __m128 lo = _mm_sub_ps(_mm_load_ps((const float*)&s->center), _mm_load_ps((const float*)&s->extents));
            umbraAABBMin.x = _mm_cvtss_f32(lo);
            umbraAABBMin.y = _mm_cvtss_f32(_mm_shuffle_ps(lo, lo, 0x55));
            umbraAABBMin.z = _mm_cvtss_f32(_mm_shuffle_ps(lo, lo, 0xaa));
            __m128 hi = _mm_add_ps(_mm_load_ps((const float*)&s->center), _mm_load_ps((const float*)&s->extents));
            umbraAABBMax.x = _mm_cvtss_f32(hi);
            umbraAABBMax.y = _mm_cvtss_f32(_mm_shuffle_ps(hi, hi, 0x55));
            umbraAABBMax.z = _mm_cvtss_f32(_mm_shuffle_ps(hi, hi, 0xaa));
        } else {
            float r = ap3D->radius;
            umbraAABBMin.x = ap3D->cx - r;
            umbraAABBMin.y = ap3D->cy - r;
            umbraAABBMin.z = ap3D->cz - r;
            umbraAABBMax.x = ap3D->cx + r;
            umbraAABBMax.y = ap3D->cy + r;
            umbraAABBMax.z = ap3D->cz + r;
        }

        if (Umbra_ShadowCullerExt_isAABBActive(apUmbraObject, &umbraAABBMin, &umbraAABBMax)) {
            BSFadeNode* fade = 0;
            if (ap3D->HasFadeBit())
                fade = ap3D->IsFadeNode();
            if (fade) {
                if (abUpdateFadeNodes)
                    BSFadeNode_OnVisible_NiCamera(fade, *apCamera, false);
                else
                    BSFadeNode_OnVisibleFadeInOnly(fade);
                if (fade->fadeIn > 0.0f && fade->fadeAmount > 0.0f) {
                    if (fade->HasGeomBit())
                        BSFadeNode_UpdateGeomArray(fade, 0xffffffff);
                    GatherClosure c = { &umbraAABBMin, &umbraAABBMax, &apUmbraObject, &apOUTVisibleObjects,
                                        &apOUTDynamicObjectBoundsA, &isVisible };
                    GeomIter it = fade->Begin();
                    GeomIter end = fade->End();
                    for (; it != end; ++it) {
                        if (!BSPrecomputedVisibility_lambda_1b5e2df3_operator_call(&c, &*it))
                            break;
                    }
                }
            } else {
                NiNode* node = ap3D->IsNode();
                if (node && node->childCount) {
                    int n = node->childSize;
                    for (int i = 0; i < n; ++i) {
                        NiAVObject* child = node->children[i];
                        if (child) {
                            bool r = GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena(apCamera, child, apUmbraObject, abUpdateFadeNodes,
                                                   apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
                            isVisible = isVisible || r;
                        }
                    }
                } else {
                    BSPreCulledObjects::ObjectRecord newRecord;
                    newRecord.obj = ap3D;
                    void* slot = BSTObjectArena_Reserve_BSPreCulledObjects(apOUTVisibleObjects);
                    if (slot)
                        *static_cast<BSPreCulledObjects::ObjectRecord*>(slot) = newRecord;
                    if (apOUTDynamicObjectBoundsA) {
                        BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(apOUTDynamicObjectBoundsA, &umbraAABBMin);
                        BSTArray_Umbra_Vector3_BSScrapArrayAllocator_Add(apOUTDynamicObjectBoundsA, &umbraAABBMax);
                    }
                    isVisible = true;
                }
            }
        }
    }
    return isVisible;
}
}   // namespace ns_GatherVisible3D_Recursive_ShadowCullerExt_BSTObjectArena
