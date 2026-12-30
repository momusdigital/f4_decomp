#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BSDismemberUtils
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include <new>
#include <DirectXMath.h>
#include "NiObject.h"
using namespace DirectX;
extern const __m128 vHk2BSScaleSC_BSDismemberUtils;
extern const XMVECTORF32 DirectX_g_XMInfinity;
extern const NiTransform NiTransform_IDENTITY;
// Q14: NiPoint3A declares no alignment: a private subclass, aligned to 16 bytes, for the points used as SIMD values.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }
};
// A transform constructed with unit scale, then copied a row at a time.
static inline void CopyTransform(NiTransform& kDest, const NiTransform& kSource)
{
    kDest.m_fScale = 1.0f;
    _mm_store_ps(kDest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(kSource.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(kDest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(kSource.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(kDest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(kSource.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&kDest.m_Translate.x, _mm_load_ps(&kSource.m_Translate.x));
}
static inline XMMATRIX RotationMatrix(const NiTransform& kXform)
{
    return XMMATRIX(_mm_load_ps(kXform.m_Rotate.m_pEntry[0].m_pt), _mm_load_ps(kXform.m_Rotate.m_pEntry[1].m_pt), _mm_load_ps(kXform.m_Rotate.m_pEntry[2].m_pt), g_XMIdentityR3);
}
static inline AlignedPoint3A TransformPoint(const NiTransform& kXform, const NiPoint3A& kPoint)
{
    const XMVECTOR vTranslate = _mm_load_ps(&kXform.m_Translate.x);
    return AlignedPoint3A(XMVectorAdd(XMVectorMultiply(XMVector3TransformNormal(kPoint, RotationMatrix(kXform)), XMVectorSplatW(vTranslate)), vTranslate));
}
static inline AlignedPoint3A RotatePoint(const NiTransform& kXform, const NiPoint3A& kPoint)
{
    return AlignedPoint3A(XMVector3TransformNormal(kPoint, RotationMatrix(kXform)));
}
// Q14: the right-hand translation is read before the rows.
inline NiTransform NiTransform::operator*(const NiTransform& xform) const
{
    const XMVECTOR vPosition = _mm_load_ps(&xform.m_Translate.x);
    const XMMATRIX mThis(_mm_load_ps(m_Rotate.m_pEntry[0].m_pt), _mm_load_ps(m_Rotate.m_pEntry[1].m_pt), _mm_load_ps(m_Rotate.m_pEntry[2].m_pt), _mm_load_ps(&m_Translate.x));
    NiTransform kResult;
    kResult.m_fScale = 1.0f;
    XMMATRIX mProduct;
    mProduct.r[0] = XMVector3TransformNormal(_mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt), mThis);
    mProduct.r[1] = XMVector3TransformNormal(_mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt), mThis);
    mProduct.r[2] = XMVector3TransformNormal(_mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt), mThis);
    _mm_store_ps(kResult.m_Rotate.m_pEntry[0].m_pt, mProduct.r[0]);
    _mm_store_ps(kResult.m_Rotate.m_pEntry[1].m_pt, mProduct.r[1]);
    _mm_store_ps(kResult.m_Rotate.m_pEntry[2].m_pt, mProduct.r[2]);
    const XMVECTOR vMoved = _mm_or_ps(_mm_and_ps(XMVector3TransformNormal(vPosition, mThis), g_XMMask3), _mm_and_ps(vPosition, g_XMMaskW));
    _mm_store_ps(&kResult.m_Translate.x, _mm_add_ps(_mm_mul_ps(vMoved, XMVectorSplatW(mThis.r[3])), _mm_and_ps(mThis.r[3], g_XMMask3)));
    return kResult;
}
static inline XMVECTOR SetW(XMVECTOR vValue, XMVECTOR vW)
{
    XMVECTOR vResult = _mm_shuffle_ps(vValue, vValue, _MM_SHUFFLE(0, 2, 1, 3));
    vResult = _mm_move_ss(vResult, vW);
    return _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(0, 2, 1, 3));
}
inline void NiTransform::Invert(NiTransform& kDest) const
{
    XMVECTOR vRow0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    XMVECTOR vRow1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    XMVECTOR vRow2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    XMVECTOR vRow3 = g_XMIdentityR3;
    const XMVECTOR vTranslate = _mm_load_ps(&m_Translate.x);
    _MM_TRANSPOSE4_PS(vRow0, vRow1, vRow2, vRow3);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[0].m_pt, vRow0);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[1].m_pt, vRow1);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[2].m_pt, vRow2);
    const XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslate));
    XMVECTOR vMoved = XMVector3TransformNormal(XMVectorNegate(vTranslate), XMMATRIX(vRow0, vRow1, vRow2, vRow3));
    vMoved = XMVectorMultiply(vMoved, vInvScale);
    _mm_store_ps(&kDest.m_Translate.x, SetW(vMoved, vInvScale));
}
static inline float SafeLength(const XMVECTOR vValue)
{
    XMVECTOR vLen = XMVector3Length(vValue);
    vLen = _mm_and_ps(_mm_cmpneq_ps(vLen, DirectX_g_XMInfinity), vLen);
    return XMVectorGetX(vLen);
}
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class BSGeometrySegmentData;
namespace BSSkin { class Instance; class BoneData; }
class NiCollisionObject;
class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);
    void Update(NiUpdateData& akData);
    BSFixedString m_kName;
    uint64_t m_spControllers_m_pObject;     uint64_t unk020;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t unk0b0;     uint64_t unk0b8;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
    bool QNoDismemberValidity() const { return (m_uFlags & (1ui64 << 21)) != 0; }
};
class NiNode : public NiAVObject {};
class TESObjectREFR
{
public:
    const char* GetModel() const;
};
class Actor : public TESObjectREFR {};
class NiCamera;
class NiUpdateData
{
public:
    NiUpdateData() : m_fTime(0.0f), m_pCamera(0), m_pParent(0), m_uiFlags(0) {}
    float m_fTime;
    NiCamera* m_pCamera;
    void* m_pParent;
    unsigned int m_uiFlags;
};
namespace BSResource { enum ErrorCode; }
namespace BSModelDB
{
    namespace DBTraits
    {
        struct ArgsType
        {
            ArgsType() : unk00(0), uiFlags(0), bLoadTextures(1) {}
            uint64_t unk00;
            unsigned char uiFlags : 5;
            unsigned char bLoadTextures : 1;
        };
    }
    BSResource::ErrorCode Demand(const char* apModel, NiPointer<NiNode>& aspNode, const DBTraits::ArgsType& akArgs);
}
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& akName, bool abFlattened, bool abDeep);
};
namespace BSDismember
{
// The bone's world transform in the actor's unposed model.
// @f4-second-body 0x140299250
bool GetReferencePoseForBone(Actor* apActor, const BSFixedString& akBoneName, NiTransform& akReferencePose)
{
    bool bFound = false;
    if (apActor)
    {
        NiPointer<NiNode> spModel;
        const char* pModelName = apActor->GetModel();
        const BSModelDB::DBTraits::ArgsType kArgs;
        BSModelDB::Demand(pModelName, spModel, kArgs);
        NiUpdateData kUpdateData;
        spModel->Update(kUpdateData);
        const NiAVObject* pBone = BSUtilities::GetObjectByName(spModel, akBoneName, true, true);
        if (pBone)
        {
            akReferencePose = pBone->m_kWorld;
            bFound = true;
        }
    }
    return bFound;
}
}
namespace BSSkin
{
    struct BoneDataEntry
    {
        uint64_t unk000;         uint64_t unk008;
        NiTransform transform;
    };
    class BoneData
    {
    public:
        uint64_t unk000;         uint64_t unk008;
        BoneDataEntry* pEntries;
    };
    class Instance
    {
    public:
        uint64_t unk000;         uint64_t unk008;         uint64_t unk010;         uint64_t m_spControllers_m_pObject;         uint64_t unk020;         uint64_t unk028;         uint64_t unk030;         uint64_t unk038;
        BoneData* spBoneData;
        uint64_t unk048;         uint64_t unk050;         uint64_t unk058;
        NiTransform kPivotOriginOffset;
        uint64_t unk0a0;         uint64_t unk0a8;         uint64_t unk0b0;         uint64_t unk0b8;
    };
}
class BSGeometry : public NiAVObject
{
public:
    virtual BSSkin::Instance* unknownVirtual1d0();
    virtual BSGeometrySegmentData* GetSegmentData();
    uint64_t unk120;     uint64_t unk128;     uint64_t unk130;     uint64_t unk138;
    BSSkin::Instance* pSkinInstance;
};
class hknpCapsuleShape : public hknpShape
{
public:
    uint64_t unk030;     uint64_t unk038;     uint64_t unk040;     uint64_t unk048;
    hkVector4f a;
    hkVector4f b;
};
// The length of a capsule's axis in game units.
static inline float CapsuleLength(const hknpCapsuleShape& kCapsule)
{
    NiPoint3A kEnds[2];
    kEnds[0] = _mm_mul_ps(kCapsule.a.m_quad, vHk2BSScaleSC_BSDismemberUtils);
    kEnds[1] = _mm_mul_ps(kCapsule.b.m_quad, vHk2BSScaleSC_BSDismemberUtils);
    return SafeLength(kEnds[0] - kEnds[1]);
}
class hknpScaledConvexShape : public hknpShape
{
public:
    hknpShape* m_childShape;
};
class ScrapHeap
{
public:
    void* Allocate(unsigned __int64 uiSize, unsigned __int64 uiAlign);
    void Deallocate(void* pData);
};
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();
};
template <int Alignment>
struct BSTObjectArenaScrapAlignAlloc : BSTObjectArenaScrapAllocBase
{
};
namespace BSContainer { enum ForEachResult { Continue = 0 }; }
template <typename T, typename Allocator, int BufferCount>
class BSTObjectArena : Allocator
{
public:
    struct Page
    {
        T data[BufferCount];
        Page* next;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    __forceinline ~BSTObjectArena()
    {
        while (Size)
            PopFront();
        FreeUsedPages();
        FreeAvailablePages();
    }
    void PopFront()
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= reinterpret_cast<char*>(pHead) + sizeof(T) * BufferCount)
            RemoveHeadPage();
        --Size;
    }
    void FreeUsedPages()
    {
        while (pHead)
            RemoveHeadPage();
        pCurr = 0;
        pCurrAddPos = 0;
        ppTail = &pHead;
        pCurrHeadPos = 0;
    }
    void FreeAvailablePages()
    {
        while (pAvail)
        {
            Page* page = pAvail;
            Page* next = page->next;
            this->pScrapHeap->Deallocate(page);
            pAvail = next;
        }
    }
    void RemoveHeadPage()
    {
        Page* page = pHead;
        Page* next = page->next;
        if (page == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
            pCurrHeadPos = reinterpret_cast<char*>(next);
        this->pScrapHeap->Deallocate(page);
        pHead = next;
    }
    unsigned int QSize() const { return Size; }
    T* Allocate()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr) + sizeof(T) * BufferCount)
            AddPage();
        ++Size;
        char* addPos = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return reinterpret_cast<T*>(addPos);
    }
    void AddPage()
    {
        Page* page;
        if (pAvail)
        {
            page = pAvail;
            pAvail = page->next;
        }
        else
            page = static_cast<Page*>(this->pScrapHeap->Allocate(sizeof(T) * BufferCount + sizeof(Page*), 0x10));
        if (page)
        {
            page->next = 0;
            *ppTail = page;
            ppTail = &page->next;
            pCurr = page;
        }
        else
            pCurr = 0;
        if (!pCurrHeadPos)
            pCurrHeadPos = reinterpret_cast<char*>(pCurr);
        pCurrAddPos = reinterpret_cast<char*>(pCurr);
    }
};
typedef BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32> SubSegmentArena;
// The game calls this destructor out of line.
template <> SubSegmentArena::~BSTObjectArena();
namespace BSGraphics
{
    class TriShapeDataAccess;
    class Renderer
    {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* pData);
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern int BGSDismembermentManager_iNumSteps_uValue_str;
extern float fHk2BSScaleSC_BSDismemberUtils;
extern hkTransformf g_vectorfConstants_29_m128_f32_0;
// Q14: negone, the function's local static (-1, 0, 0), and its init guard, declared by address and initialised by hand.
extern AlignedPoint3A negone;
extern unsigned int S11_BSDismemberUtils;
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* pObject);
    const hknpShape* GetShape() const;
};
class BSGeometrySegmentData
{
public:
    void GetSubSegmentIndicesForBoneName(unsigned int uiSegment, const BSFixedString& kBoneName, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>& kSubSegments, bool bFull) const;
};
namespace BSDismember
{
    unsigned int FindSkinnedBoneIndex(BSSkin::Instance* pSkinInstance, const BSFixedString& kBoneName);
    class DismembermentData
    {
    public:
        struct InitParams
        {
            NiTransform kSharedXForm;
            NiTransform kOriginOffset;
            __m128 vCutPos;
            __m128 vCutNormal;
            BSSubIndexTriShape* pOriginalTri;
            InitParams(const NiTransform& akSharedXForm, const NiTransform& akOriginOffset, const NiPoint3A& akCutPos, const NiPoint3A& akCutNormal, BSSubIndexTriShape* apOriginalTri)
            {
                pOriginalTri = apOriginalTri;
                CopyTransform(kSharedXForm, akSharedXForm);
                CopyTransform(kOriginOffset, akOriginOffset);
                vCutPos = akCutPos;
                vCutNormal = akCutNormal;
            }
        };
        DismembermentData(const InitParams& kInitParams);
        ~DismembermentData()
        {
            if (pFlags)
                MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pFlags);
            if (pTriData)
                BSGraphics_gRenderer.ReleaseTriShapeDataAccess(pTriData);
            if (pCustomData)
                BSGraphics_gRenderer.ReleaseTriShapeDataAccess(pCustomData);
        }
        uint8_t unknown000[0x347010];
        NiTransform kRefPose;
        NiTransform kSharedXForm;
        NiTransform kOriginOffset;
        __m128 vCutPos;
        __m128 vCutNormal;
        __m128 vMinExtents;
        __m128 vMaxExtents;
        BSSubIndexTriShape* pOriginalTri;
        BSGraphics::TriShapeDataAccess* pTriData;
        BSGraphics::TriShapeDataAccess* pCustomData;
        const unsigned char* pVerts;
        const unsigned short* pIndices;
        const unsigned char* pBones;
        unsigned char* pFlags;
        unsigned __int64 uiVertDesc;
        unsigned int uiStride;
        unsigned int uiSegment;
        unsigned int uiSubSegment;
        unsigned int uiNumTris;
        bool bNoBodyStump;
        bool bForceBody;
        bool bForceLimb;
        bool bValid;
        uint32_t unk347164; uint32_t unk347168; uint32_t unk34716c;
    };
}
struct CalculateValidDismembermentLocationsLambda
{
    BSGeometrySegmentData*& psegdata;
    Actor*& apActor;
    BSGeometry*& apGeometry;
    struct InnerLambda
    {
        BSDismember::DismembermentData** pddata;
        BSGeometrySegmentData** psegData;
        unsigned int* auiSegmentID;
        BSGeometrySegmentData** psegdata;
        float* curroffset;
        bool* bfull;
        InnerLambda(BSDismember::DismembermentData** apddata, BSGeometrySegmentData** apsegData, unsigned int* apuiSegmentID, BSGeometrySegmentData** apsegdata, float* apcurroffset, bool* apbfull)
            : pddata(apddata), psegData(apsegData), auiSegmentID(apuiSegmentID), psegdata(apsegdata), curroffset(apcurroffset), bfull(apbfull) {}
    };
    void operator()(NiAVObject* apBoneNode, unsigned int auiSegmentID) const;
};
BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_58e31d7c(const SubSegmentArena* pArena, const CalculateValidDismembermentLocationsLambda::InnerLambda& kFunctor);
// src: PC_PDB_2019 0x14029c9c0
void CalculateValidDismembermentLocationsLambda::operator()(NiAVObject* apBoneNode, unsigned int auiSegmentID) const
{
    const BSFixedString& kBoneName = apBoneNode->m_kName;
    bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(apBoneNode);
    SubSegmentArena subSegsPerBipedPartA;
    psegdata->GetSubSegmentIndicesForBoneName(auiSegmentID, kBoneName, subSegsPerBipedPartA, true);
    if (subSegsPerBipedPartA.QSize() > 0)
    {
        float fShapeSize = 0.0f;
        if (pCollisionObject)
        {
            const hknpShape* pShape = pCollisionObject->GetShape();
            switch (pShape->getType())
            {
            case hknpShapeType::SPHERE:
                {
                    hkAabb shapeAABB;
                    pShape->calcAabb(g_vectorfConstants_29_m128_f32_0, shapeAABB);
                    hkVector4f vExtent;
                    vExtent.setSub(shapeAABB.m_max, shapeAABB.m_min);
                    fShapeSize = vExtent.getComponent(0).getReal() * fHk2BSScaleSC_BSDismemberUtils;
                }
                break;
            case hknpShapeType::CAPSULE:
                {
                    const hknpCapsuleShape* pCapsule = static_cast<const hknpCapsuleShape*>(pShape);
                    fShapeSize = CapsuleLength(*pCapsule);
                }
                break;
            case hknpShapeType::SCALED_CONVEX:
                {
                    const hknpShape* pChild = static_cast<const hknpScaledConvexShape*>(pShape)->m_childShape;
                    if (pChild && pChild->getType() == hknpShapeType::CAPSULE)
                    {
                        const hknpCapsuleShape* pCapsule = static_cast<const hknpCapsuleShape*>(pChild);
                        fShapeSize = CapsuleLength(*pCapsule);
                    }
                }
                break;
            }
            const unsigned int uiSteps = static_cast<unsigned int>(BGSDismembermentManager_iNumSteps_uValue_str);
            bool bfull = false;
            float curroffset = 0.0f;
            const float fStep = fShapeSize / static_cast<float>(uiSteps);
            for (unsigned int uiStep = 0; !bfull && uiStep < uiSteps; ++uiStep)
            {
                if (!apGeometry->QNoDismemberValidity())
                {
                    NiTransform referencePoseTransform;
                    CopyTransform(referencePoseTransform, NiTransform_IDENTITY);
                    BSDismember::GetReferencePoseForBone(apActor, kBoneName, referencePoseTransform);
                    if (!(S11_BSDismemberUtils & 1))
                    {
                        S11_BSDismemberUtils |= 1;
                        new (&negone) AlignedPoint3A(NiPoint3(-1.0f, 0.0f, 0.0f));
                    }
                    AlignedPoint3A kcutPosition = TransformPoint(referencePoseTransform, AlignedPoint3A(NiPoint3(curroffset > 0.0f ? curroffset : 0.0f, 0.0f, 0.0f)));
                    AlignedPoint3A kcutNormal = RotatePoint(referencePoseTransform, negone);
                    NiTransform bonedataxform;
                    CopyTransform(bonedataxform, NiTransform_IDENTITY);
                    BSSkin::Instance* pSkinInstance = apGeometry->pSkinInstance;
                    unsigned int uiBoneIndex = BSDismember::FindSkinnedBoneIndex(pSkinInstance, kBoneName);
                    if (uiBoneIndex == 0xffffffffu)
                        break;
                    bonedataxform = pSkinInstance->spBoneData->pEntries[uiBoneIndex].transform;
                    NiTransform pivotoffset;
                    pivotoffset = pSkinInstance->kPivotOriginOffset;
                    NiTransform invpivotoffset;
                    invpivotoffset.m_fScale = 1.0f;
                    pivotoffset.Invert(invpivotoffset);
                    bonedataxform = bonedataxform * invpivotoffset;
                    NiTransform koriginOffset;
                    koriginOffset = pSkinInstance->kPivotOriginOffset;
                    NiTransform kinvOriginOffset;
                    kinvOriginOffset.m_fScale = 1.0f;
                    koriginOffset.Invert(kinvOriginOffset);
                    AlignedPoint3A kcutPos = TransformPoint(kinvOriginOffset, kcutPosition);
                    kcutNormal = RotatePoint(kinvOriginOffset, kcutNormal);
                    BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1> dismemberDataA;
                    BSDismember::DismembermentData::InitParams kParams(bonedataxform, koriginOffset, kcutPos, kcutNormal, apGeometry->IsSubIndexTriShape());
                    BSDismember::DismembermentData* pddata = new (dismemberDataA.Allocate()) BSDismember::DismembermentData(kParams);
                    BSGeometrySegmentData* psegData = apGeometry->GetSegmentData();
                    pddata->uiSegment = auiSegmentID;
                    pddata->uiSubSegment = 0xff;
                    pddata->kRefPose = referencePoseTransform;
                    BSTObjectArena_ForEach_lambda_58e31d7c(&subSegsPerBipedPartA, InnerLambda(&pddata, &psegData, &auiSegmentID, &psegdata, &curroffset, &bfull));
                }
                curroffset += fStep;
            }
        }
    }
}
