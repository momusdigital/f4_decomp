// Functions of bsshader/BSShadowParabolicLight in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "shared/NiColor.h"
#include "shared/NiFrustum.h"
#include "NiPointer.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBound.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiFrustumPlanes.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"

// @f4 0x1428dadd0  bsshader/BSShadowParabolicLight.cpp:152
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSShadowParabolicLight_UpdateCamerasI {
// BSShadowParabolicLight::UpdateCamerasI  // src: PC_PDB_2019 0x1428dadd0
// The shared headers' own switches: NiPoint3.h declares NiPoint3's empty and three-float constructors.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).

class BSFadeNode;
class NiLight;
class NiNode;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiVisibleArray;
class ShadowSceneNode;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// NiRefObject::ms_uiObjects (src: PDB 1.10.155), a static the shared map does not name
extern unsigned int NiRefObject_ms_uiObjects;

// src: PDB 1.10.155 (virtual slots 2 to 39)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
};

// NiPoint3's operators and lengths (src: PDB 1.10.155), which the shared NiPoint3.h does not declare yet, written as
// free functions over it
inline NiPoint3 operator-(const NiPoint3& kPoint)
{
    NiPoint3 kResult;
    kResult.x = -kPoint.x;
    kResult.y = -kPoint.y;
    kResult.z = -kPoint.z;
    return kResult;
}

inline NiPoint3 operator-(const NiPoint3& kPoint, const NiPoint3& pt)
{
    NiPoint3 kResult;
    kResult.x = kPoint.x - pt.x;
    kResult.y = kPoint.y - pt.y;
    kResult.z = kPoint.z - pt.z;
    return kResult;
}

inline float Length(const NiPoint3& kPoint)
{
    return sqrtf(kPoint.x * kPoint.x + kPoint.y * kPoint.y + kPoint.z * kPoint.z);
}

inline float SqrLength(const NiPoint3& kPoint)
{
    return kPoint.x * kPoint.x + kPoint.y * kPoint.y + kPoint.z * kPoint.z;
}

// src: PDB 1.10.155 (members, the assignments it declares, Set with its parameters, the __m128 conversion); the
// assignment from a point sets the four members, as the game's copy of it (0x140042b20) does
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    NiPoint4() {}

    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.v.x, arRhs.v.y, arRhs.v.z, arRhs.v.w);
        return *this;
    }
    const NiPoint4& operator=(__m128 arVector)
    {
        _mm_store_ps(m_pt, arVector);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        v.x = fX;
        v.y = fY;
        v.z = fZ;
        v.w = fW;
    }

    operator __m128() const { return _mm_load_ps(m_pt); }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member, the copy constructor and its parameter, GetCol and SetCol with their parameters); the copy
// moves the rows as vectors (the game's copy, 0x14000a150), SetCol clears the fourth member (0x1400dcd30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs)
    {
        m_pEntry[0] = __m128(aRhs.m_pEntry[0]);
        m_pEntry[1] = __m128(aRhs.m_pEntry[1]);
        m_pEntry[2] = __m128(aRhs.m_pEntry[2]);
    }

    void GetCol(unsigned int uiCol, NiPoint3& col) const
    {
        col.x = m_pEntry[uiCol].v.x;
        col.y = m_pEntry[uiCol].v.y;
        col.z = m_pEntry[uiCol].v.z;
    }
    void SetCol(unsigned int uiCol, const NiPoint3& col) { m_pEntry[uiCol].Set(col.x, col.y, col.z, 0.0f); }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (members, SetCenterAndRadius and its parameters)
class NiBound
{
public:
    NiBound() {}

    void SetCenter(const NiPoint3& kCenter) { m_kCenter = kCenter; }
    void SetRadius(float fRadius) { m_fRadius = fRadius; }

    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }

    NiPoint3 m_kCenter;
    union   // the PDB's union of m_fRadius and m_iRadiusAsInt; the unused member as a gap
    {
        float m_fRadius;
        uint8_t unknown00c[0x4];
    };
};



// src: PDB 1.10.155 (members, the constructor and its parameters)
template <class T>
class NiRect
{
public:
    NiRect(T left, T right, T top, T bottom) : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}

    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, the constructor and its parameters)
class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    class NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (members, APP_CULLED_MASK, TOP_FADENODE, GetParent, SetTranslate, SetRotate, GetWorldTranslate,
// GetWorldRotate, GetWorldBound, GetAppCulled, QTopFadeNode, IsTopFadeNode, QFadeAmount, Update and their parameters);
// the two flags' values are read from the bits the game's code tests (the PDB gives only their declarations)
class NiAVObject : public NiObject
{
public:
    static const unsigned __int64 APP_CULLED_MASK = 0x1;
    static const unsigned __int64 TOP_FADENODE = 0x4000;

    NiNode* GetParent() { return m_pkParent; }
    void SetTranslate(const NiPoint3& kTrn) { m_kLocal.m_Translate = kTrn; }
    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return m_kWorld.m_Rotate; }
    const NiBound& GetWorldBound() const { return m_kWorldBound; }
    bool GetAppCulled() const { return m_uFlags.GetBit(APP_CULLED_MASK); }
    bool QTopFadeNode() const { return m_uFlags.GetBit(TOP_FADENODE); }
    BSFadeNode* IsTopFadeNode() { return QTopFadeNode() ? IsFadeNode() : 0; }
    float QFadeAmount() const { return fFadeAmount; }

    void Update(NiUpdateData& arData);

protected:
    uint8_t unknown010[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    uint8_t unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t unknown110[0x8];
    float fFadeAmount;
    uint8_t unknown11c[0x4];
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (base, members, GetSpecularColor)
class NiLight : public NiAVObject
{
public:
    const NiColor& GetSpecularColor() const { return m_kSpec; }

protected:
    uint8_t unknown120[0x18];
    NiColor m_kSpec;
};

// src: PDB 1.10.155 (base, members, GetWorldLocation, GetViewFrustum, SetViewPort, GetLODAdjust and their parameters)
class NiCamera : public NiAVObject
{
public:
    const NiPoint3& GetWorldLocation() const { return m_kWorld.m_Translate; }
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }
    void SetViewPort(const NiRect<float>& kPort) { m_kPort = kPort; }
    float GetLODAdjust() const { return m_fLODAdjust; }

protected:
    uint8_t unknown120[0x40];
    NiFrustum m_kViewFrustum;
    uint8_t unknown17c[0x8];
    NiRect<float> m_kPort;
    float m_fLODAdjust;
    uint8_t unknown198[0x8];
};

// src: PDB 1.10.155 (base, members, FadeUpdateData and its constructor's parameter, OnVisibleFrameOnly,
// UpdateFadeAmount and its parameters, QCurrentFade)
class BSFadeNode : public NiNode
{
public:
    struct FadeUpdateData
    {
        FadeUpdateData(const NiCamera& arCamera) : Pos(arCamera.GetWorldLocation()), fFadeAdjust(arCamera.GetLODAdjust())
        {
        }

        NiPoint3 Pos;
        float fFadeAdjust;
    };

    void OnVisibleFrameOnly();
    bool UpdateFadeAmount(float afMaxAlpha, const FadeUpdateData& arData);
    float QCurrentFade() const { return fCurrentFade; }

protected:
    uint8_t unknown120[0x80];
    float fCurrentFade;
};

// src: PDB 1.10.155 (members, the constructor, the destructor, SetCamera, SetFrustum, GetFrustumPlanes and their
// parameters)
class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray* apVisibleSet);
    virtual ~NiCullingProcess();

    void SetCamera(const NiCamera* apCamera) { m_pkCamera = apCamera; }
    void SetFrustum(const NiFrustum& kFrustum);
    const NiFrustumPlanes& GetFrustumPlanes() const { return m_kPlanes; }

protected:
    uint8_t unknown008[0x10];
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    uint8_t unknown0ac[0x74];
};

// src: PDB 1.10.155 (base, member, virtual slots 40 to 49, the default constructor)
class BSMultiBoundShape : public NiObject
{
public:
    enum BSMBShapeType
    {
    };
    enum BSMBIntersectResult
    {
    };
    enum BSMBCullResult
    {
    };

    BSMultiBoundShape();

    virtual BSMBShapeType QType() const = 0;  // slot 40
    virtual float QMultiBoundRadius() const = 0;  // slot 41
    virtual BSMBIntersectResult CheckBound(const NiBound&) const = 0;  // slot 43
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const = 0;  // slot 42
    virtual bool WithinFrustum(const NiFrustumPlanes&) const = 0;  // slot 44
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes&) const = 0;  // slot 45
    virtual void GetNiBound(NiBound&) const = 0;  // slot 46
    virtual bool GetPointWithin(const NiPoint3&) const;  // slot 47
    virtual void SetCenter(const NiPoint3&);  // slot 48
    virtual bool MoveToWorld(const NiTransform&);  // slot 49

protected:
    BSMBCullResult kCullResult;
};

// src: PDB 1.10.155 (base, members, the constructor and its parameters, the overrides of slots 2 and 26 to 49)
class BSMultiBoundSphere : public BSMultiBoundShape
{
public:
    BSMultiBoundSphere(const NiPoint3& arCenter, float afRadius) : Center(arCenter), Radius(afRadius) {}

    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual BSMBShapeType QType() const;
    virtual float QMultiBoundRadius() const;
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const;
    virtual bool WithinFrustum(const NiFrustumPlanes&) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes&) const;
    virtual void GetNiBound(NiBound&) const;
    virtual bool GetPointWithin(const NiPoint3&) const;
    virtual void SetCenter(const NiPoint3&);
    virtual bool MoveToWorld(const NiTransform&);

protected:
    NiPoint3 Center;
    float Radius;
};

// src: PDB 1.10.155 (member, SetShadowSceneNode and its parameter)
class BSShaderAccumulator
{
public:
    void SetShadowSceneNode(ShadowSceneNode* apShadowSceneNode) { pActiveShadowSceneNode = apShadowSceneNode; }

protected:
    uint8_t unknown000[0x558];
    ShadowSceneNode* pActiveShadowSceneNode;
};

// src: PDB 1.10.155 (State and its member, GetShadowSceneNode and its parameter)
class BSShaderManager
{
public:
    struct State;

    static ShadowSceneNode* GetShadowSceneNode(int aiIndex);
};

struct BSShaderManager::State
{
    ShadowSceneNode* pShadowSceneNode[5];
    uint8_t unknown028[0x3C8];
};

// BSShaderManager::St (src: PDB 1.10.155), a static the shared map does not name
extern BSShaderManager::State BSShaderManager_St;

inline ShadowSceneNode* BSShaderManager::GetShadowSceneNode(int aiIndex)
{
    return BSShaderManager_St.pShadowSceneNode[aiIndex];
}

// src: PDB 1.10.155 (QShadowMapArrayDepthStencil)
namespace BSGraphics
{
class RenderTargetManager
{
public:
    unsigned int QShadowMapArrayDepthStencil();
};
}

// BSGraphics::gRenderTargetManager (src: PDB 1.10.155), a global the shared map does not name
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and its parameter)
template <class T, class AllocatorPolicy>
class BSTArray : public AllocatorPolicy, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (members)
class BSLight : public NiRefObject
{
protected:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    uint8_t unknown01c[0x9C];
    NiPointer<NiLight> spLight;
    uint8_t unknown0c0[0xB2];
    bool bDynamicLight;
    uint8_t unknown173[0x4];
    bool bLODFade;
    uint8_t unknown178[0x18];
};

// BSShadowLight::uiPrimaryResolution and BSShadowLight::fFadeDistanceSquared (src: PDB 1.10.155), statics the shared
// map does not name
extern unsigned int BSShadowLight_uiPrimaryResolution;
extern float BSShadowLight_fFadeDistanceSquared;

// src: PDB 1.10.155 (members, ShadowMapData and its members)
class BSShadowLight : public BSLight
{
public:
    struct ShadowMapData
    {
        uint8_t unknown000[0x40];
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        int iShadowMap;
        uint8_t unknown054[0x7C];
        NiRect<unsigned int> kShadowMapRect;
        uint8_t unknown0e0[0x10];
    };

protected:
    unsigned int uiShadowMapCount;
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> lShadowMapData;
    uint8_t unknown1b0[0x50];
};

// src: PDB 1.10.155 (base, slot 14 UpdateCamerasI and its parameter)
class BSShadowParabolicLight : public BSShadowLight
{
public:
    virtual bool UpdateCamerasI(const NiCamera* apViewCamera);
};

// src: PDB 1.10.155 (the float overload and its parameters), as the game's copy of it (0x1403132a0)
inline float NiMin(float fA, float fB)
{
    return (fA < fB) ? fA : fB;
}

inline unsigned int NiMin(unsigned int uiA, unsigned int uiB)
{
    return (uiA < uiB) ? uiA : uiB;
}

inline unsigned int NiMax(unsigned int uiA, unsigned int uiB)
{
    return (uiA > uiB) ? uiA : uiB;
}

extern SettingT<INIPrefSettingCollection> flocalShadowMapHalveEveryXUnit;

// Places the light's cameras for this frame: each shadow map takes the array's depth stencil; a dynamic light moves
// its front camera (and, with two maps, its back camera, turned around) to the light. The light's sphere is tested
// against the viewer's frustum; when visible, a light past the fade distance is faded out, otherwise its top fade node
// sets the dimmer. The shadow maps shrink by half every set number of units from the viewer, to no less than 128.
bool BSShadowParabolicLight::UpdateCamerasI(const NiCamera* apViewCamera)
{
    for (unsigned int i = 0; i < uiShadowMapCount; ++i)
        lShadowMapData[i].iShadowMap = BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil();

    usFrustumCull = 0xFF;
    if (!spLight->GetAppCulled())
    {
        bool bDualMaps = uiShadowMapCount == 2;
        NiCamera* pCamera = lShadowMapData[0].spCamera;
        if (bDynamicLight)
        {
            pCamera->SetTranslate(spLight->GetWorldTranslate());
            pCamera->SetRotate(spLight->GetWorldRotate());
            NiUpdateData kupdata(0.0f, 0);
            pCamera->Update(kupdata);

            if (uiShadowMapCount == 2)
            {
                NiCamera* pBackCamera = lShadowMapData[1].spCamera;
                pBackCamera->SetTranslate(spLight->GetWorldTranslate());
                NiMatrix3 krotate(spLight->GetWorldRotate());
                NiPoint3 kcol;
                krotate.GetCol(1, kcol);
                krotate.SetCol(1, -kcol);
                pBackCamera->SetRotate(krotate);
                NiUpdateData kbackupdata(0.0f, 0);
                pBackCamera->Update(kbackupdata);
            }
        }

        lShadowMapData[0].spAccumulator->SetShadowSceneNode(BSShaderManager::GetShadowSceneNode(0));
        if (uiShadowMapCount == 2)
            lShadowMapData[1].spAccumulator->SetShadowSceneNode(BSShaderManager::GetShadowSceneNode(0));

        BSMultiBoundSphere kmbsphere(spLight->GetWorldTranslate(), spLight->GetSpecularColor().r);
        NiCullingProcess kcullproc(0);
        kcullproc.SetCamera(apViewCamera);
        kcullproc.SetFrustum(apViewCamera->GetViewFrustum());
        bool bWithin = kmbsphere.WithinFrustum(kcullproc.GetFrustumPlanes());
        usFrustumCull = bWithin ? 0 : 0xFF;

        float fDimmer = fLODDimmer;
        NiBound kbound;
        kbound.SetCenter(spLight->GetWorldTranslate());
        kbound.SetRadius(spLight->GetSpecularColor().r);
        if (usFrustumCull != 0xFF)
        {
            NiPoint3 kdiff = kbound.m_kCenter - apViewCamera->GetWorldLocation();
            if (!bLODFade || (SqrLength(kdiff) - kbound.m_fRadius * kbound.m_fRadius) * apViewCamera->GetLODAdjust() <
                                 BSShadowLight_fFadeDistanceSquared)
            {
                NiNode* pParent = spLight->GetParent();
                BSFadeNode* pFadeNode = pParent ? pParent->IsTopFadeNode() : 0;
                if (pFadeNode)
                {
                    if (usFrustumCull != 0xFF)
                        pFadeNode->OnVisibleFrameOnly();
                    BSFadeNode::FadeUpdateData udData(*apViewCamera);
                    pFadeNode->UpdateFadeAmount(pFadeNode->QFadeAmount(), udData);
                    fDimmer = pFadeNode->QCurrentFade();
                }
            }
            else
            {
                fDimmer = 0.0f;
                usFrustumCull = 0xFF;
            }
        }
        fLODDimmer = fDimmer;

        unsigned int uiPrimaryRes = BSShadowLight_uiPrimaryResolution;
        float fDistance = Length(spLight->GetWorldBound().m_kCenter - apViewCamera->GetWorldLocation()) -
                          spLight->GetWorldBound().m_fRadius;
        fDistance /= flocalShadowMapHalveEveryXUnit.uValue.f;
        if (fDistance < 0.0f)
            fDistance = 0.0f;
        float fPrimaryRes = static_cast<float>(uiPrimaryRes);
        unsigned int uiRes = static_cast<unsigned int>(fPrimaryRes / powf(2.0f, fDistance));
        uiRes = NiMax(128u, NiMin(uiPrimaryRes, uiRes));

        // the game's code writes these four members in this order, the third one twice
        lShadowMapData[0].kShadowMapRect.m_bottom = 0;
        lShadowMapData[0].kShadowMapRect.m_right = uiRes;
        lShadowMapData[0].kShadowMapRect.m_top = 0;
        lShadowMapData[0].kShadowMapRect.m_top = uiRes;
        if (bDualMaps)
        {
            lShadowMapData[1].kShadowMapRect.m_bottom = 0;
            lShadowMapData[1].kShadowMapRect.m_right = uiRes;
            lShadowMapData[1].kShadowMapRect.m_top = 0;
            lShadowMapData[1].kShadowMapRect.m_top = uiRes;
        }

        float fPortSize = NiMin(1.0f, static_cast<float>(uiRes) / fPrimaryRes);
        lShadowMapData[0].spCamera->SetViewPort(NiRect<float>(0.0f, fPortSize, fPortSize, 0.0f));
        if (bDualMaps)
            lShadowMapData[1].spCamera->SetViewPort(NiRect<float>(0.0f, fPortSize, fPortSize, 0.0f));
    }
    return usFrustumCull != 0xFF;
}
}   // namespace ns_BSShadowParabolicLight_UpdateCamerasI
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
