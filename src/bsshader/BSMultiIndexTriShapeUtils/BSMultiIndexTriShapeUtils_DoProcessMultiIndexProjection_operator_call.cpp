#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <xmmintrin.h>

namespace DirectX
{
    typedef __m128 XMVECTOR;
    typedef const XMVECTOR FXMVECTOR;

    struct XMFLOAT4X4
    {
        float _11, _12, _13, _14;
        float _21, _22, _23, _24;
        float _31, _32, _33, _34;
        float _41, _42, _43, _44;
    };

    __declspec(align(16)) struct XMFLOAT4X4A : public XMFLOAT4X4
    {
    };

    struct XMMATRIX
    {
        XMVECTOR r[4];
        XMMATRIX() {}
        XMMATRIX(FXMVECTOR r0, FXMVECTOR r1, FXMVECTOR r2, FXMVECTOR r3)
        {
            r[0] = r0;
            r[1] = r1;
            r[2] = r2;
            r[3] = r3;
        }
    };

    __declspec(align(16)) struct XMVECTORF32
    {
        union
        {
            float f[4];
            XMVECTOR v;
        };
    };

    extern const XMVECTORF32 g_XMIdentityR3;
    extern const XMVECTORF32 g_XMOne;

    inline XMVECTOR XMVectorSplatX(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0)); }
    inline XMVECTOR XMVectorSplatY(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1)); }
    inline XMVECTOR XMVectorSplatZ(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2)); }
    inline XMVECTOR XMVectorSplatW(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(3, 3, 3, 3)); }
    inline XMVECTOR XMVectorNegate(FXMVECTOR V) { return _mm_sub_ps(_mm_setzero_ps(), V); }
    inline XMVECTOR XMVectorReciprocal(FXMVECTOR V) { return _mm_div_ps(g_XMOne.v, V); }
    inline XMVECTOR XMVectorMultiply(FXMVECTOR V1, FXMVECTOR V2) { return _mm_mul_ps(V1, V2); }
    inline XMVECTOR XMVectorAdd(FXMVECTOR V1, FXMVECTOR V2) { return _mm_add_ps(V1, V2); }
}

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSGeometry;
class BSMultiIndexTriShape;

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkip = 2
    };
}

class BSShaderProperty : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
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
    virtual void Type();
    virtual void Update();
    virtual void UnknownVirtual150(BSGeometry* apGeom);
    void SetFlag(unsigned int aeFlag, bool abSet);
};

class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData();
    virtual void SetSegmentData();
    virtual void GetCustomIndexBuffer();
    virtual void IsBSCombinedTriShape();
    virtual void IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* UnknownVirtual200();

    char m_pad10[0x60];
    NiTransform m_kWorld;
};

class BSGeometry : public NiAVObject
{
};

class BSMultiIndexTriShape : public BSGeometry
{
public:
    char m_padB0[0xCC];
    DirectX::XMFLOAT4X4 MaterialProjection;
    char m_pad1BC[4];
    NiPointer<BSShaderProperty> spAdditionalShaderProperty;
};

class BSShaderUtil
{
public:
    static void GenerateWorldSpaceProjectionFromWorldSpaceVector(
        const NiPoint3& arWorldDirection,
        const NiTransform& arTransform,
        DirectX::XMFLOAT4X4A& arProjection);
};

namespace BSMultiIndexTriShapeUtils
{
    class DoProcessMultiIndexProjection
    {
    public:
        BSVisit::BSVisitControl operator()(BSGeometry* apGeom);
        NiPoint3 vWorldDirection;
        NiTransform kReferenceWorldTransform;
        NiAVObject* pRoot;
    };
}

inline void NiTransform::Invert(NiTransform& arDest) const
{
    using namespace DirectX;
    XMMATRIX mRotation(
        _mm_load_ps(&m_Rotate.m_pEntry[0].v.x),
        _mm_load_ps(&m_Rotate.m_pEntry[1].v.x),
        _mm_load_ps(&m_Rotate.m_pEntry[2].v.x),
        g_XMIdentityR3.v);
    XMMATRIX mInverseRotation;
    XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
    XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTranslateScale = _mm_load_ps(&m_Translate.x);
    XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));
    mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
    mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));
    XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
    XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);
    _mm_store_ps(&arDest.m_Rotate.m_pEntry[0].v.x, mInverseRotation.r[0]);
    _mm_store_ps(&arDest.m_Rotate.m_pEntry[1].v.x, mInverseRotation.r[1]);
    _mm_store_ps(&arDest.m_Rotate.m_pEntry[2].v.x, mInverseRotation.r[2]);
    XMVECTOR vRotatedTranslate = XMVectorAdd(
        XMVectorAdd(
            XMVectorMultiply(XMVectorSplatX(vNegTranslate), mInverseRotation.r[0]),
            XMVectorMultiply(XMVectorSplatY(vNegTranslate), mInverseRotation.r[1])),
        XMVectorMultiply(XMVectorSplatZ(vNegTranslate), mInverseRotation.r[2]));
    XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);
    XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
    vSwapped = _mm_move_ss(vSwapped, vInvScale);
    _mm_store_ps(&arDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

static inline void CopyFloat4x4(DirectX::XMFLOAT4X4& arDst, const DirectX::XMFLOAT4X4& akSrc)
{
    __m128 v1 = _mm_loadu_ps(&akSrc._11);
    __m128 v2 = _mm_loadu_ps(&akSrc._21);
    __m128 v3 = _mm_loadu_ps(&akSrc._31);
    __m128 v4 = _mm_loadu_ps(&akSrc._41);
    _mm_storeu_ps(&arDst._11, v1);
    _mm_storeu_ps(&arDst._21, v2);
    _mm_storeu_ps(&arDst._31, v3);
    _mm_storeu_ps(&arDst._41, v4);
}

extern bool BSMultiIndexTriShapeUtils_bUseInverseWorldTransform;

// src: PC_PDB_2019 0x142842510
BSVisit::BSVisitControl BSMultiIndexTriShapeUtils::DoProcessMultiIndexProjection::operator()(BSGeometry* apGeom)
{
    if (apGeom->UnknownVirtual200())
    {
        DirectX::XMFLOAT4X4A kmodelspaceproj;
        if (BSMultiIndexTriShapeUtils_bUseInverseWorldTransform)
        {
            NiTransform kinvroot;
            // Q14: The root and local inverse are disjoint. This lets VC11 schedule
            // the translation/scale load between the transpose shuffles.
            const NiTransform* __restrict root = &pRoot->m_kWorld;
            kinvroot.m_fScale = 1.0f;
            root->Invert(kinvroot);
            BSShaderUtil::GenerateWorldSpaceProjectionFromWorldSpaceVector(
                vWorldDirection, kReferenceWorldTransform * kinvroot * apGeom->m_kWorld, kmodelspaceproj);
        }
        else
        {
            BSShaderUtil::GenerateWorldSpaceProjectionFromWorldSpaceVector(
                vWorldDirection, kReferenceWorldTransform * apGeom->m_kWorld, kmodelspaceproj);
        }
        BSMultiIndexTriShape* pShape = static_cast<BSMultiIndexTriShape*>(apGeom);
        CopyFloat4x4(pShape->MaterialProjection, kmodelspaceproj);
        if (pShape->spAdditionalShaderProperty.m_pObject)
        {
            pShape->spAdditionalShaderProperty.m_pObject->SetFlag(23, true);
            pShape->spAdditionalShaderProperty.m_pObject->UnknownVirtual150(apGeom);
        }
    }
    return BSVisit::kContinue;
}
