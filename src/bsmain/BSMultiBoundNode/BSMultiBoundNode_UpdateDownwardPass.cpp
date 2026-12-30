#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "shared/NiColorA.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
namespace DirectX {
    typedef __m128 XMVECTOR;
    typedef const XMVECTOR FXMVECTOR;
    struct XMMATRIX {
        XMVECTOR r[4];
        XMMATRIX() {}
        XMMATRIX(FXMVECTOR r0, FXMVECTOR r1, FXMVECTOR r2, FXMVECTOR r3) { r[0]=r0; r[1]=r1; r[2]=r2; r[3]=r3; }
    };
    __declspec(align(16)) struct XMVECTORF32 { union { float f[4]; XMVECTOR v; }; };
    extern const XMVECTORF32 g_XMIdentityR3;
    extern const XMVECTORF32 g_XMOne;
    inline XMVECTOR XMVectorSplatX(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(0,0,0,0)); }
    inline XMVECTOR XMVectorSplatY(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(1,1,1,1)); }
    inline XMVECTOR XMVectorSplatZ(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(2,2,2,2)); }
    inline XMVECTOR XMVectorSplatW(FXMVECTOR V) { return _mm_shuffle_ps(V, V, _MM_SHUFFLE(3,3,3,3)); }
    inline XMVECTOR XMVectorNegate(FXMVECTOR V) { return _mm_sub_ps(_mm_setzero_ps(), V); }
    inline XMVECTOR XMVectorReciprocal(FXMVECTOR V) { return _mm_div_ps(g_XMOne.v, V); }
    inline XMVECTOR XMVectorMultiply(FXMVECTOR V1, FXMVECTOR V2) { return _mm_mul_ps(V1, V2); }
    inline XMVECTOR XMVectorAdd(FXMVECTOR V1, FXMVECTOR V2) { return _mm_add_ps(V1, V2); }
    inline XMMATRIX XMMatrixTranspose(const XMMATRIX& M) {
        XMVECTOR vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(1,0,1,0));
        XMVECTOR vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(3,2,3,2));
        XMVECTOR vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(1,0,1,0));
        XMVECTOR vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(3,2,3,2));
        XMMATRIX R;
        R.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2,0,2,0));
        R.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3,1,3,1));
        R.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2,0,2,0));
        R.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3,1,3,1));
        return R;
    }
    inline XMVECTOR XMVector3TransformNormal(FXMVECTOR V, const XMMATRIX& M) {
        return XMVectorAdd(XMVectorAdd(XMVectorMultiply(XMVectorSplatX(V), M.r[0]), XMVectorMultiply(XMVectorSplatY(V), M.r[1])), XMVectorMultiply(XMVectorSplatZ(V), M.r[2]));
    }
}
#include <intrin.h>

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBound;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSNiNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiBound;
class NiCamera;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiFrustumPlanes;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

namespace BSCullingProcess
{

    enum BSCPCullingType
    {
        BSCP_CULL_NORMAL = 0,
        BSCP_CULL_ALLPASS = 1,
        BSCP_CULL_ALLFAIL = 2,
        BSCP_CULL_IGNOREMULTIBOUNDS = 3,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE = 4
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

class NiBound
{
public:
    NiBound();
    const NiBound& operator=(const NiBound& aRhs);

    void SetRadius(float fRadius) { m_fRadius = fRadius; }

    static float ms_fFuzzFactor;
    static float ms_fTolerance;

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

template <class T0, class T1>
class NiTFlags
{
public:
    bool GetBit(T0 aMask) const { return (Flags & aMask) != 0; }
    void SetBit(bool abSet, T0 aMask)
    {
        if (abSet)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T0 Flags;
};



class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    bool QTopFadeNode() const { return m_uFlags.GetBit(TOP_FADENODE); }
    void SetAlwaysDraw(bool abVal) { m_uFlags.SetBit(abVal, ALWAYS_DRAW); }

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 ALWAYS_DRAW = 0x800;
    static const unsigned __int64 TOP_FADENODE = 0x4000;

    NiNode* m_pkParent;
    unsigned char unknown030[0x40];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    unsigned char unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData& arData);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x20];
};

class BSNiNode : public NiNode
{
public:
    BSNiNode(NiNode* apNode, bool abKeepChildren);
    BSNiNode();

    virtual ~BSNiNode();

    static const NiRTTI ms_RTTI;
};

class BSMultiBoundShape : public NiObject
{
public:

    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0,
        BS_CULL_VISIBLE = 1,
        BS_CULL_CULLED = 2,
        BS_CULL_OCCLUDED = 3
    };
    enum BSMBIntersectResult
    {
        BS_INTERSECT_NONE = 0,
        BS_INTERSECT_PARTIAL = 1,
        BS_INTERSECT_CONTAINSTARGET = 2
    };
    enum BSMBShapeType
    {
        BS_SHAPE_INVALID = 0,
        BS_SHAPE_AABB = 1,
        BS_SHAPE_OBB = 2,
        BS_SHAPE_SPHERE = 3,
        BS_SHAPE_CAPSULE = 4
    };

    BSMultiBoundShape();

    virtual BSMultiBoundShape::BSMBShapeType QType() const = 0;
    virtual float QMultiBoundRadius() const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound& aTargetBound) const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound& aTargetBound) const = 0;
    virtual bool WithinFrustum(const NiFrustumPlanes& akFrustum) const = 0;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& akFrustum) const = 0;
    virtual void GetNiBound(NiBound& akBound) const = 0;
    virtual bool GetPointWithin(const NiPoint3& akPoint) const;
    virtual void SetCenter(const NiPoint3& akCenter);
    virtual bool MoveToWorld(const NiTransform& akWorld);

    static const NiRTTI ms_RTTI;
    static NiColorA DebugVisColors[4];

    BSMultiBoundShape::BSMBCullResult kCullResult;
};

class BSMultiBound : public NiObject
{
public:
    BSMultiBound();

    virtual ~BSMultiBound();

    static const NiRTTI ms_RTTI;
    static unsigned int uiFrameCount;

    unsigned int uiBoundFrameCount;
    NiPointer<BSMultiBoundShape> spShape;
};

class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags);

    bool GetFlag(unsigned int aFlags) const { return (Flags & aFlags) != 0; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class BSMultiBoundNode : public BSNiNode
{
public:
    BSMultiBoundNode(NiNode* apNode);
    BSMultiBoundNode();

    virtual ~BSMultiBoundNode();
    virtual BSMultiBoundRoom* GetMultiBoundRoom();
    virtual bool QPointWithin(const NiPoint3& aPoint);
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound& aTargetBound);
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound& aTargetBound);
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    static const NiRTTI ms_RTTI;

    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};

void BSMultiBoundNode::UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    if (spMultiBound && spMultiBound->spShape && !UpdateData.GetFlag(8))
    {
        NiTransform kinvworld;
        kinvworld.m_fScale = 1.0f;
        m_kWorld.Invert(kinvworld);
        spMultiBound->spShape->MoveToWorld(kinvworld);
    }

    NiNode::UpdateDownwardPass(UpdateData, uFlags);

    if (spMultiBound && spMultiBound->spShape && !UpdateData.GetFlag(8))
        spMultiBound->spShape->MoveToWorld(m_kWorld);

    UpdateWorldBound();

    if (m_pkParent && m_pkParent->QTopFadeNode() && m_pkParent->IsFadeNode())
    {

        bool bAlwaysDraw = (CullingMode == BSCullingProcess::BSCP_CULL_ALLPASS);
        NiNode* pParent = m_pkParent;
        pParent->SetAlwaysDraw(bAlwaysDraw);
        if (bAlwaysDraw)
            pParent->m_kWorldBound.SetRadius(1.0f);

    }
}
