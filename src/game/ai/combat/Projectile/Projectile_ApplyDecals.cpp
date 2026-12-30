#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiObject.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "types/BGSDecalGroup.h"
namespace DirectX {
struct XMVECTORF32 { union { float f[4]; __m128 v; }; };
extern const XMVECTORF32 g_XMNegateX;
extern const XMVECTORF32 g_XMIdentityR2;
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
#include <intrin.h>
#include <xmmintrin.h>

extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
extern float fBS2HkScaleSC_Projectile;
extern unsigned char cImpactDecalMaxResults_uValue_str;
extern unsigned __int64 customDecalCollision_Projectile;
extern unsigned int S23_Projectile;

// Our SIMD row wrapper (same shape as matched 0x140d1a280 / 0x14051d500).
struct SimdRow {
    __m128 data;
    SimdRow(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    SimdRow operator+(SimdRow v) const { return _mm_add_ps(data, v.data); }
    SimdRow operator*(SimdRow v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> SimdRow splat() const {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};
inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3 &mat) const {
    NiMatrix3 kResult;
    SimdRow xAxis(_mm_load_ps(mat.m_pEntry[0].m_pt));
    SimdRow yAxis(_mm_load_ps(mat.m_pEntry[1].m_pt));
    SimdRow zAxis(_mm_load_ps(mat.m_pEntry[2].m_pt));
    SimdRow first(_mm_load_ps(m_pEntry[0].m_pt));
    // Q14: Name row 0 X product before Y so row 0 issues 0x00 before 0x55 while keeping addps xmm8, xmm0.
    SimdRow firstX = first.splat<0>() * xAxis;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis);
    SimdRow second(_mm_load_ps(m_pEntry[1].m_pt));
    _mm_store_ps(kResult.m_pEntry[1].m_pt, (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis);
    SimdRow third(_mm_load_ps(m_pEntry[2].m_pt));
    _mm_store_ps(kResult.m_pEntry[2].m_pt, (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis);
    return kResult;
}

// Our DirectXMath XMMatrixRotationZ 3-row matrix helper (matching 0x140d1a280).
struct RotZMat { __m128 r[4]; };
static inline RotZMat MakeRotZMat(float fAngle) {
    float fSin, fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, fAngle);
    __m128 vSin = _mm_set_ss(fSin);
    __m128 vCos = _mm_set_ss(fCos);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    RotZMat M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX::g_XMNegateX.v);
    M.r[1] = vCos;
    M.r[2] = DirectX::g_XMIdentityR2.v;
    return M;
}
static inline void MakeZRotation(NiMatrix3 &kMat, float fAngle) {
    RotZMat m = MakeRotZMat(fAngle);
    _mm_store_ps(kMat.m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(kMat.m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(kMat.m_pEntry[2].m_pt, m.r[2]);
}

// Our helpers matching Gamebryo NiMatrix3::SetCol / GetCol.
static inline void SetCol(NiMatrix3 &kMat, unsigned int uiCol, const NiPoint3 &kPt) {
    kMat.m_pEntry[uiCol].Set(kPt.x, kPt.y, kPt.z, 0.0f);
}

static inline void GetCol(const NiMatrix3 &kMat, unsigned int uiCol, NiPoint3 &kPt) {
    kPt.x = kMat.m_pEntry[uiCol].v.x;
    kPt.y = kMat.m_pEntry[uiCol].v.y;
    kPt.z = kMat.m_pEntry[uiCol].v.z;
}

class NiColor {
  public:
    NiColor() {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    float r, g, b;
};

// ---- Havok types ----
class hknpShape : public hkReferencedObject {};
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() {}
    hknpBodyId(const hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> &h)
        : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>(h) {}
};
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult &) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult *getHits() const = 0;
    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
  public:
    void addHit(const hknpCollisionResult &);
    bool hasHit() const;
    int getNumHits() const;
    const hknpCollisionResult *getHits() const;
    // Q14: Our inline getHitsArray() wrapper aligns the inline layer count for the loop base/index tie (L0475).
    const hkInplaceArray<hknpCollisionResult, 10> &getHitsArray() const { return m_hits; }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

struct bhkCollisionQueryResultHandle {
    unsigned __int64 ullData;
    bhkCollisionQueryResultHandle() {}
};

struct bhkCollisionQueryResult {
    hknpCollisionResult *pCollisionResultA;
    unsigned int uiResultSize;
    unsigned int eQueryType;
    bhkCollisionQueryResult() : pCollisionResultA(0), uiResultSize(0), eQueryType(7) {}
    bool FillCollector(hknpAllHitsCollector &arHitCollector) const;
};

class bhkCollisionQueryRequest {
  public:
    bhkCollisionQueryRequest(const hkVector4f &arPos, float afRadius, unsigned int auiFilter, unsigned char aeType);
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    unsigned int uiFilter;
    unsigned int uiFlags;
    unsigned int uiResultIdx;
};

namespace bhkCollisionQuery {
enum ResultsState { RESULTS_INVALID, RESULTS_READY, RESULTS_PENDING, RESULTS_FAILED };
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest &arRequest);
ResultsState GetResults(const bhkCollisionQueryResultHandle &arRequestHandle, bhkCollisionQueryResult &arResults,
                        bhkCollisionQueryRequest *apOriginalRequest);
} // namespace bhkCollisionQuery

class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Our scoped read-access guard for hknpThreadSafetyCheck.
struct ReadAccess {
    hknpThreadSafetyCheck &check;
    explicit ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ReadAccess() { check.releaseReadAccess(); }
};

class hknpBody {
  public:
    char m_transform[0x40];
    unsigned int m_flags;               // 0x40
    unsigned int m_collisionFilterInfo; // 0x44
    const hknpShape *m_shape;           // 0x48
    char m_aabb[0x10];                  // 0x50
    hknpBodyId m_id;                    // 0x60
    char m_tail[0x90 - 0x64];
};

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
  public:
    hknpWorld *m_world;
    hknpMotionManager *m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
};

class hknpWorld : public hkReferencedObject {
  public:
    __forceinline hkBool32 isBodyValid(hknpBodyId aBodyId) const {
        ReadAccess lock(m_threadSafetyCheck);
        return aBodyId.isValid() &&
               static_cast<unsigned int>(aBodyId.value()) <
                   static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity()) &&
               (m_bodyManager.m_bodies[aBodyId.value()].m_flags & 3) != 0;
    }
    __forceinline const hknpBody &getBody(hknpBodyId aBodyId) const {
        ReadAccess lock(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[aBodyId.value()];
    }
    hknpBodyManager m_bodyManager;
    char pad_0030[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpBSWorld : public hknpWorld {};

class bhkWorld {
  public:
    char worldData[0x60];
    hknpBSWorld *spWorldNP;
};

class TESObjectCELL {
  public:
    bhkWorld *GetHavokWorld();
};

class BSTriShape;
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
  public:
    static BSFadeNode *FindParentFadeNode(NiAVObject *apObject);
};
class BSTriShape : public NiAVObject {
  public:
    char pad_0010[0x130];
    NiRefObject *spSkin; // 0x140
};

class BSXFlags {
  public:
    char pad_0000[0x18];
    int m_iValue;
    static BSXFlags *Find(NiObjectNET *apObject);
};

class bhkNPCollisionObject {
  public:
    static bhkNPCollisionObject *GetbhkNPCollisionObject(NiAVObject *apObj);
    bool IsBodyStatic() const;
};

namespace bhkUtilFunctions {
unsigned int GetMaterialForShape(const hknpShape *apShape, unsigned int aKey);
NiAVObject *GetAVObjectFromBodyID(const hknpBSWorld &arWorld, hknpBodyId aBodyId);
} // namespace bhkUtilFunctions

namespace DecalCaster {
enum CUSTOM_PICK { CUSTOM_PICK_DEFAULT = 0 };
unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK aeCustomPick, bool abIgnoreActorRagdoll);
void GetPenetrations(bhkWorld *apWorld, const NiPoint3A &arPos, float afRadius,
                     hknpCollisionQueryCollector &arCollector, unsigned __int64 aCustomCollideLayers);
} // namespace DecalCaster

namespace BSRandom {
float Float(float aMin, float aMax);
int Int(int aMin, int aMax);
float FloatTwoPi();
} // namespace BSRandom

class BSUtilities {
  public:
    static void GetRotationZToVectorTranspose(const NiPoint3A &apVector, NiMatrix3 &arResult);
};

struct LOADED_REF_DATA {
    char pad_0000[0x20];
    unsigned short iFlags;
    bool GetFlag(unsigned int aBit) const { return (iFlags >> aBit) & 1; }
};

extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *apAVObjectIn); // TESObjectREFR::FindReferenceFor3D
extern bool NodeHasGeometry(NiAVObject *apObject);               // anonymous NodeHasGeometry

class TES {
  public:
    TESObjectCELL *GetCellForPoint(NiPoint3 aLocation);
};
extern TES *tes;

class BGSTextureSet;
class BGSMaterialType {
  public:
    static BGSMaterialType *GetMaterialFromID(unsigned int auiID);
};

struct DECAL_DATA_DATA {
    float fDecalMinWidth;
    float fDecalMaxWidth;
    float fDecalMinHeight;
    float fDecalMaxHeight;
    float fDepth;
    float fShininess;
    float fParallaxScale;
    unsigned char cParallaxPasses;
    unsigned char cFlags;
    unsigned int iColor;
};
class DecalData {
  public:
    DECAL_DATA_DATA Data;
};

inline unsigned char ColorByte(const unsigned int &arColor, int aiChannel) {
    return reinterpret_cast<const unsigned char *>(&arColor)[aiChannel];
}

class BGSImpactData {
  public:
    char pad_0000[0x50];
    struct IMPACT_DATA_DATA {
        float fEffectDuration;
        int eOrient;
        float fAngleThreshold;
        float fPlacementRadius;
        int eSoundLevel;
        unsigned char cFlags;
        unsigned char cResultOverride;
    } Data;                         // 0x50
    BGSTextureSet *pDecalTextureSet;  // 0x68
    BGSTextureSet *pDecalTextureSet2; // 0x70
    char pad_0078[0x20];
    DecalData DData;                  // 0x98
};

class BGSImpactDataSet {
  public:
    BGSImpactData *GetImpactData(const BGSMaterialType *apType);
};

class EffectSetting {
  public:
    BGSImpactDataSet *GetImpactDataSet(bool abDualCasting);
};

class TESObjectWEAP {
  public:
    struct InstanceData {
        char pad_0000[0x58];
        BGSImpactDataSet *pImpactDataSet;
    };
    char pad_0000[0x1f0];
    BGSImpactDataSet *pImpactDataSet;
};

template <class T> class BGSObjectInstanceT {
  public:
    T *pObject;
    typename T::InstanceData *pInstanceData;
};


class DECAL_CREATION_DATA {
  public:
    DECAL_CREATION_DATA();
    NiMatrix3 kProjection;
    NiPoint3A pOrigin;
    NiPoint3A pDirection;
    NiPoint3A pSurfaceNormal;
    unsigned int hObjRefr;
    NiPointer<NiAVObject> spAVObj;
    NiNode *pClone;
    BGSTextureSet *pTexSet;
    BGSTextureSet *pTexSet2;
    int iIndex;
    float fDecalWidth;
    float fDecalHeight;
    float fDecalDepth;
    TESObjectCELL *pParentCell;
    float fParallaxOcclusionScale;
    NiNode *pSkinnedDecalNode;
    float fSpecular;
    float fDecalEpsilon;
    float fPlacementRadius;
    NiColor fVertexColor;
    unsigned int iBodyParts;
    unsigned char cSubTex;
    bool bPermanent;
    bool bParallaxOcclusionShadows;
    bool bAlphaTesting;
    bool bAlphaBlending;
    bool bMultiplicativeBlending;
    unsigned char ucParallaxOcclusionMaxPasses;
    bool bModelSpace;
    bool bForceFade;
    bool bTwoSided;
    bool bPreprocessed;
    bool bManualSaveLoad;
    unsigned int uiSceneGraphIndex;
    float fDecalLifetime;
    bool bDynamic;
    bool bUseGbufferNormal;
};

class BGSDecalManager {
  public:
    static bool IsValidDecalImpact(TESObjectREFR *apCollidee);
    void AddDecal(DECAL_CREATION_DATA &arDecalData, bool abForceAdd, BGSDecalGroup *apDecalGroup);
};
extern BGSDecalManager *BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

// Our capture struct matching the anonymous lambda passed to BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a.
struct TraverseCapture {
    bhkNPCollisionObject *&pcol;
    NiAVObject *&pavobj;
    bool &avObjectHasGeometry;
    bool &battachRef;
    bool &dynamicApplied;
    DECAL_CREATION_DATA &data;
    bool &abForceAdd;
    BGSDecalGroup *&apDecalGroup;
    bool &bstaticapplied;
    TraverseCapture(bhkNPCollisionObject *&a, NiAVObject *&b, bool &c, bool &d, bool &e,
                    DECAL_CREATION_DATA &f, bool &g, BGSDecalGroup *&h, bool &i)
        : pcol(a), pavobj(b), avObjectHasGeometry(c), battachRef(d), dynamicApplied(e),
          data(f), abForceAdd(g), apDecalGroup(h), bstaticapplied(i) {}
};
extern int BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a(NiAVObject *apNode, const TraverseCapture &arFunctor);

class Projectile : public TESObjectREFR {
  public:
    struct ImpactData {
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        char pad_0020[0x2c];
        float fDecalSize;
        char pad_0050[0x10];
    };

    bool IsRune() const;
    void ApplyDecals(const NiPoint3 &arContactPoint, const NiPoint3 &arContactNormal, unsigned int aeMaterial,
                     bool abPermanent, BGSImpactData *apImpactData, BGSDecalGroup *apDecalGroup, bool abForceAdd,
                     ImpactData *apImpactInstance);

    char pad_0110[0x1d8 - 0x110];
    EffectSetting *pAVEffect;                  // 0x1d8
    char pad_01e0[0x238 - 0x1e0];
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource; // 0x238
    char pad_0248[0x260 - 0x248];
    unsigned __int64 uiFlags;                  // 0x260
    bool bArtRequested;
    bool bAnimationsLoaded;
};

// Our helper name: scales a game-space point into a Havok vector (same idea as ToHavok in matched 0x140843de0).
static inline hkVector4f ToHavokScaled(const NiPoint3 &arPoint, float afScale) {
    hkVector4f result;
    result(0) = arPoint.x * afScale;
    result(1) = arPoint.y * afScale;
    result(2) = arPoint.z * afScale;
    result(3) = 0.0f;
    return result;
}

// Our helper name: negates the X and Y columns of a rotation.
static inline void NegateXYColumns(NiMatrix3 &kMat) {
    NiPoint3 kCol0, kCol1;
    GetCol(kMat, 0, kCol0);
    GetCol(kMat, 1, kCol1);
    SetCol(kMat, 0, -kCol0);
    SetCol(kMat, 1, -kCol1);
}

// src: PC_PDB_2019 0x140fd1030
void Projectile::ApplyDecals(const NiPoint3 &arContactPoint, const NiPoint3 &arContactNormal, unsigned int aeMaterial,
                             bool abPermanent, BGSImpactData *apImpactData, BGSDecalGroup *apDecalGroup,
                             bool abForceAdd, ImpactData *apImpactInstance) {
    if (!apImpactData) {
        BGSImpactDataSet *pImpactSet = 0;
        if (WeaponSource.pObject) {
            if (WeaponSource.pInstanceData)
                pImpactSet = WeaponSource.pInstanceData->pImpactDataSet;
            else
                pImpactSet = WeaponSource.pObject->pImpactDataSet;
        } else if (pAVEffect) {
            pImpactSet = pAVEffect->GetImpactDataSet(((uiFlags >> 28) & 1) != 0);
        }
        BGSMaterialType *pMaterial = BGSMaterialType::GetMaterialFromID(aeMaterial);
        if (!pImpactSet || !pMaterial)
            return;
        apImpactData = pImpactSet->GetImpactData(pMaterial);
        if (!apImpactData)
            return;
    }

    BGSTextureSet *pDecalTexSet = apImpactData->pDecalTextureSet;
    bhkWorld *pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    if (!pDecalTexSet || !pWorld)
        return;

    hknpAllHitsCollector collector;
    float fDecalSize;
    if (apImpactInstance) {
        fDecalSize = apImpactInstance->fDecalSize;
        if (apImpactInstance->hImpactDecalQuery.ullData != ~0ui64) {
            bhkCollisionQueryResult decalResults;
            bhkCollisionQuery::ResultsState eState =
                bhkCollisionQuery::GetResults(apImpactInstance->hImpactDecalQuery, decalResults, 0);
            if (eState == bhkCollisionQuery::RESULTS_READY) {
                decalResults.FillCollector(collector);
                apImpactInstance->hImpactDecalQuery.ullData = ~0ui64;
            } else if (eState != bhkCollisionQuery::RESULTS_PENDING) {
                apImpactInstance->hImpactDecalQuery.ullData = ~0ui64;
            }
        } else {
            float fScale = fBS2HkScaleSC_Projectile;
            // Q14: Reloading apImpactInstance->fDecalSize keeps fDecalSize as left OPMUL operand so fScale takes xmm3.
            float fScaledRad = apImpactInstance->fDecalSize * fScale;
            bhkCollisionQueryRequest req(ToHavokScaled(arContactPoint, fScale), fScaledRad, 0x60000, cImpactDecalMaxResults_uValue_str);
            req.CustomCollideLayers = 0x20026636ui64;
            apImpactInstance->hImpactDecalQuery = bhkCollisionQuery::RequestQuery(req);
        }
    } else {
        fDecalSize = BSRandom::Float(apImpactData->DData.Data.fDecalMinWidth, apImpactData->DData.Data.fDecalMaxWidth);
        unsigned __int64 ullLayers;
        // Explicit guard for function-local static decal collision layers (L0639).
        if (!(S23_Projectile & 1)) {
            S23_Projectile |= 1;
            ullLayers = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_DEFAULT, true);
            customDecalCollision_Projectile = ullLayers;
        } else {
            ullLayers = customDecalCollision_Projectile;
        }
        NiPoint3A hkpos(arContactPoint);
        DecalCaster::GetPenetrations(pWorld, hkpos, fDecalSize, collector, ullLayers);
    }

    if (collector.m_hits.getSize() > 0) {
        unsigned char cSubTex;
        if (IsRune())
            cSubTex = 0xff;
        else
            cSubTex = static_cast<unsigned char>(BSRandom::Int(0, 4));

        NiMatrix3 rot;
        if (IsRune()) {
            rot.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
            NegateXYColumns(rot);
        } else {
            BSUtilities::GetRotationZToVectorTranspose(NiPoint3A(-arContactNormal), rot);
            NiMatrix3 kzrot;
            MakeZRotation(kzrot, -BSRandom::FloatTwoPi());
            rot = kzrot * rot;
        }

        hknpBodyId lastBodyId = hknpBodyId::invalid();
        bool bstaticapplied = false;
        unsigned int uiNumHits = static_cast<unsigned int>(collector.m_hits.getSize());
        for (unsigned int i = 0; i < uiNumHits; ++i) {
            const hknpCollisionResult &rHit = collector.getHitsArray()[i];
            if (!pWorld->spWorldNP->isBodyValid(rHit.m_hitBodyInfo.m_bodyId))
                continue;
            const hknpBody &rBody = pWorld->spWorldNP->getBody(rHit.m_hitBodyInfo.m_bodyId);
            if (!rBody.m_shape || rBody.m_id == lastBodyId)
                continue;
            if (bhkUtilFunctions::GetMaterialForShape(rBody.m_shape, rHit.m_hitBodyInfo.m_shapeKey) != aeMaterial)
                continue;

            lastBodyId = rBody.m_id;
            NiAVObject *pavobj = bhkUtilFunctions::GetAVObjectFromBodyID(*pWorld->spWorldNP, rHit.m_hitBodyInfo.m_bodyId);
            DECAL_CREATION_DATA data;
            data.bPermanent = abPermanent;
            data.pParentCell = tes->GetCellForPoint(arContactPoint);
            data.fDecalWidth = fDecalSize;
            data.pOrigin = arContactPoint;
            data.pDirection = -arContactNormal;
            data.pTexSet = pDecalTexSet;
            data.pTexSet2 = apImpactData->pDecalTextureSet2;
            data.cSubTex = (apImpactData->DData.Data.cFlags & 8) ? 0xff : cSubTex;
            data.fDecalDepth = apImpactData->DData.Data.fDepth;
            data.fDecalHeight = fDecalSize;
            data.fDecalEpsilon = apImpactData->Data.fAngleThreshold;
            data.kProjection = rot;
            data.bAlphaBlending = ((apImpactData->DData.Data.cFlags >> 1) & 1) != 0;
            data.bAlphaTesting = ((apImpactData->DData.Data.cFlags >> 2) & 1) != 0;
            data.bMultiplicativeBlending = ((apImpactData->DData.Data.cFlags >> 4) & 1) != 0;
            data.bParallaxOcclusionShadows = (apImpactData->DData.Data.cFlags & 1) != 0;
            data.fParallaxOcclusionScale = apImpactData->DData.Data.fParallaxScale;
            // Q14: Assigning fSpecular after ucParallaxOcclusionMaxPasses keeps fSpecular in xmm0 instead of xmm1.
            data.ucParallaxOcclusionMaxPasses = apImpactData->DData.Data.cParallaxPasses;
            data.fSpecular = apImpactData->DData.Data.fShininess;
            // Q14: Local bool bManual merges the null branch onto al without an extra store or xor.
            bool bManual = apDecalGroup ? apDecalGroup->bManualSaveLoad : false;
            data.bManualSaveLoad = bManual;
            data.fVertexColor = NiColor(ColorByte(apImpactData->DData.Data.iColor, 0) * 0.0039215689f,
                                        ColorByte(apImpactData->DData.Data.iColor, 1) * 0.0039215689f,
                                        ColorByte(apImpactData->DData.Data.iColor, 2) * 0.0039215689f);

            NiPointer<TESObjectREFR> spRef(TESObjectREFR_FindReferenceFor3D(pavobj));
            if (spRef && BGSDecalManager::IsValidDecalImpact(spRef)) {
                BSFadeNode *pFadeNode = BSFadeNode::FindParentFadeNode(pavobj);
                // Q14: Ternary form preserves shr cx, 0xd; and cl, 1; je (0x1403ee090 pattern).
                bool battachRef = pFadeNode && (spRef->pLoadedData ? spRef->pLoadedData->GetFlag(13) : false);
                BSXFlags *pFlags = pFadeNode ? BSXFlags::Find(pFadeNode) : 0;
                // Q14: Ternary form preserves mov eax, [rax+0x18]; and eax, 2; je without folding to test byte.
                if (pFlags ? (pFlags->m_iValue & 2) : 0) {
                    bool dynamicApplied = false;
                    bhkNPCollisionObject *pcol = bhkNPCollisionObject::GetbhkNPCollisionObject(pavobj);
                    bool avObjectHasGeometry = false;
                    if (pcol) {
                        avObjectHasGeometry = NodeHasGeometry(pavobj);
                        bool bDyn = !pcol->IsBodyStatic() || battachRef;
                        if (avObjectHasGeometry && bDyn) {
                            data.spAVObj = pavobj;
                            data.bDynamic = true;
                            BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(data, abForceAdd, apDecalGroup);
                            dynamicApplied = true;
                        }
                    }
                    BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a(pFadeNode, TraverseCapture(pcol, pavobj, avObjectHasGeometry, battachRef,
                                                             dynamicApplied, data, abForceAdd, apDecalGroup,
                                                             bstaticapplied));
                    if (!bstaticapplied && !dynamicApplied) {
                        data.spAVObj = battachRef ? pFadeNode : 0;
                        data.bDynamic = battachRef;
                        BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(data, abForceAdd, apDecalGroup);
                    }
                } else {
                    if (battachRef) {
                        data.spAVObj = pFadeNode;
                        data.bDynamic = true;
                    } else {
                        BSTriShape *pTri = pavobj ? pavobj->IsTriShape() : 0;
                        bool bSkinned = pTri && pTri->spSkin;
                        data.spAVObj = bSkinned ? pavobj : 0;
                        data.bDynamic = false;
                    }
                    BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(data, abForceAdd, apDecalGroup);
                }
            } else {
                unsigned short usLayer = reinterpret_cast<const unsigned short *>(&rBody.m_collisionFilterInfo)[1];
                if (usLayer == 1 || usLayer == 7) {
                    BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(data, abForceAdd, apDecalGroup);
                }
            }
        }
    }
}
