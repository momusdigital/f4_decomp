#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <intrin.h>

#include <xmmintrin.h>
#include "NiPointer.h"
#include "BSSoundHandle.h"
#include "types/BGSDecalGroup.h"
#include "types/DECAL_DATA_DATA.h"
#include "types/DecalData.h"
#include "types/BGSSoundDescriptorForm.h"

// Gamebryo math
extern const __m128 DirectX_g_XMInfinity;   // infinity in every lane
extern const __m128 DirectX_g_XMNegateX;   // (-1, 1, 1, 1)
extern const __m128 DirectX_g_XMIdentityR2;   // (0, 0, 1, 0)

// The aligned point supports packed loads and stores of all four lanes.
class __declspec(align(16)) AlignedPoint : public NiPoint3A {
public:
    AlignedPoint() {}
    AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
    AlignedPoint(const AlignedPoint& arPt) { _mm_store_ps(&x, _mm_load_ps(&arPt.x)); }
    AlignedPoint(const NiPoint3A& arPt) { _mm_store_ps(&x, _mm_load_ps(&arPt.x)); }
    AlignedPoint& operator=(const AlignedPoint& arPt) {
        _mm_store_ps(&x, _mm_load_ps(&arPt.x));
        return *this;
    }
    AlignedPoint& operator=(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }
    AlignedPoint operator*(float afScalar) const { return AlignedPoint(_mm_mul_ps(_mm_set_ps1(afScalar), _mm_load_ps(&x))); }
    AlignedPoint operator+(const AlignedPoint& arPt) const { return AlignedPoint(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x))); }
    AlignedPoint operator-() const { return AlignedPoint(_mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x))); }
    AlignedPoint& operator+=(const NiPoint3A& arPt) {
        _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&arPt.x), _mm_load_ps(&x)));
        return *this;
    }
    AlignedPoint& operator-=(const AlignedPoint& arPt) {
        _mm_store_ps(&x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x)));
        return *this;
    }
    // Normalize the xyz components and reject zero or infinite length.
    void Unitize() {
        __m128 v = _mm_load_ps(&x);
        __m128 vLengthSq = _mm_mul_ps(v, v);
        __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 vLength = _mm_sqrt_ps(vLengthSq);
        __m128 vZeroMask = _mm_cmpneq_ps(vLength, _mm_setzero_ps());
        __m128 vInfMask = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
        __m128 vResult = _mm_div_ps(v, vLength);
        vResult = _mm_and_ps(vResult, vZeroMask);
        vResult = _mm_and_ps(vResult, vInfMask);
        _mm_store_ps(&x, vResult);
    }
};

// One matrix row held in a register for the row-times-matrix products.
struct SimdRow {
    __m128 data;
    SimdRow(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    SimdRow operator+(SimdRow v) const { return _mm_add_ps(data, v.data); }
    SimdRow operator*(SimdRow v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> SimdRow splat() const { return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane)); }
};

inline void SetRow(NiPoint4& row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}
inline void CopyRotation(NiMatrix3& dest, const NiMatrix3& src) {
    for (unsigned int i = 0; i < 3; ++i) {
        const NiPoint4& row = src.m_pEntry[i];
        SetRow(dest.m_pEntry[i], row.v.x, row.v.y, row.v.z, row.v.w);
    }
}

namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
struct XMMATRIX {
    __m128 r[4];
};
// Rotate in the xy plane and keep the z axis fixed.
inline XMMATRIX XMMatrixRotationZ(float Angle) {
    float fSinAngle;
    float fCosAngle;
    XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    return M;
}
}

inline void MakeZRotation(NiMatrix3& rotation, float angle) {
    DirectX::XMMATRIX matrix = DirectX::XMMatrixRotationZ(angle);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, matrix.r[0]);
    _mm_store_ps(rotation.m_pEntry[1].m_pt, matrix.r[1]);
    _mm_store_ps(rotation.m_pEntry[2].m_pt, matrix.r[2]);
}
inline SimdRow operator*(SimdRow pt, const NiMatrix3& mat) {
    SimdRow xAxis(_mm_load_ps(mat.m_pEntry[0].m_pt));
    SimdRow yAxis(_mm_load_ps(mat.m_pEntry[1].m_pt));
    SimdRow zAxis(_mm_load_ps(mat.m_pEntry[2].m_pt));
    return (pt.splat<1>() * yAxis + pt.splat<0>() * xAxis) + pt.splat<2>() * zAxis;
}
inline AlignedPoint operator*(const NiPoint3A& arPt, const NiMatrix3& mat) {
    return AlignedPoint(SimdRow(_mm_load_ps(&arPt.x)) * mat);
}
inline NiMatrix3 Multiply(const NiMatrix3& lhs, const NiMatrix3& mat) {
    NiMatrix3 prod;
    SimdRow xAxis(_mm_load_ps(mat.m_pEntry[0].m_pt));
    SimdRow yAxis(_mm_load_ps(mat.m_pEntry[1].m_pt));
    SimdRow zAxis(_mm_load_ps(mat.m_pEntry[2].m_pt));

    // Start the second row while the first product is in flight.
    SimdRow first(_mm_load_ps(lhs.m_pEntry[0].m_pt));
    SimdRow firstX = first.splat<0>() * xAxis;
    SimdRow second(_mm_load_ps(lhs.m_pEntry[1].m_pt));
    SimdRow firstXY = first.splat<1>() * yAxis + firstX;
    _mm_store_ps(prod.m_pEntry[0].m_pt, firstXY + first.splat<2>() * zAxis);

    SimdRow secondX = second.splat<0>() * xAxis;
    SimdRow secondXY = second.splat<1>() * yAxis + secondX;
    _mm_store_ps(prod.m_pEntry[1].m_pt, secondXY + second.splat<2>() * zAxis);

    SimdRow third(_mm_load_ps(lhs.m_pEntry[2].m_pt));
    SimdRow thirdX = third.splat<0>() * xAxis;
    SimdRow thirdXY = third.splat<1>() * yAxis + thirdX;
    _mm_store_ps(prod.m_pEntry[2].m_pt, thirdXY + third.splat<2>() * zAxis);
    return prod;
}

class NiColor {
public:
    NiColor() {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    float r;
    float g;
    float b;
};

// ---- scene graph ----
class BSTriShape;
// NiObject's virtual slots 2 to 9 are not used here; IsTriShape is slot 10 (+0x50).
class NiAVObject : public NiObject {
public:
    unsigned char pad_0010[0x20];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};
class BSTriShape : public NiAVObject {
public:
    unsigned char pad_00b0[0x90];
    NiRefObject* spSkin;   // 0x140: member name is a guess; the listing only tests this pointer for null
};


// ---- Havok query types ----
class hknpShape;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
struct hknpBodyId {
    unsigned int m_value;
    int value() const { return m_value; }
};
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
};
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        unsigned m_shapeKey;
        unsigned m_shapeCollisionFilterInfo;
        hkUlong m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};
class hknpBody {
public:
    unsigned char pad_0000[0x48];
    const hknpShape* m_shape;
    unsigned char pad_0050[0x40];
};
class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
};
class hknpWorld : public hkReferencedObject {
public:
    // The body lookup acquires and releases read access inline.
    __forceinline const hknpBody& getBody(hknpBodyId aBodyId) const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& rBody = m_bodyManager.m_bodies[aBodyId.value()];
        m_threadSafetyCheck.releaseReadAccess();
        return rBody;
    }
    hknpBodyManager m_bodyManager;
    unsigned char pad_0030[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpBSWorld : public hknpWorld {};

extern float fBS2HkScaleSC_BGSImpactManager;   // world-to-Havok scale
extern bool bhkWorld_bPickCountOverride;    // bhkWorld's pick count override

class CFilter {
public:
    unsigned int GetSystemGroup() const { return uiFilter >> 16; }
    unsigned int uiFilter;
};
class bhkPickData {
public:
    bhkPickData();
    ~bhkPickData();
    float GetHitFraction() const;
    void SetRay(const NiPoint3& arOrigin, const NiPoint3& arDirection, float afLength) {
        hkVector4f kDirection;
        kDirection(0) = arDirection.x;
        kDirection(1) = arDirection.y;
        kDirection(2) = arDirection.z;
        kDirection(3) = 0.0f;
        hkVector4f kOrigin;
        kOrigin(0) = arOrigin.x * fBS2HkScaleSC_BGSImpactManager;
        kOrigin(1) = arOrigin.y * fBS2HkScaleSC_BGSImpactManager;
        kOrigin(2) = arOrigin.z * fBS2HkScaleSC_BGSImpactManager;
        kOrigin(3) = 0.0f;
        hkSimdFloat32 kFraction(fBS2HkScaleSC_BGSImpactManager * afLength);
        hkVector4f dir;
        dir.setXYZ_W(kDirection, kFraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        npCastQuery.m_ray.m_direction = dir;
        npCastQuery.m_ray.m_invDirection = inv;
        npCastQuery.m_ray.m_origin = kOrigin;
    }
    void SetSystemGroup(unsigned int auiGroup) {
        if (auiGroup == 0)
            auiGroup = 6;
        npCastQuery.m_filterData.m_collisionFilterInfo = auiGroup << 16;
    }
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hkReferencedObject> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned int eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};
class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {};
class bhkWorld {
public:
    static bool GetPickCountOverride() { return bhkWorld_bPickCountOverride; }
    static void SetPickCountOverride(bool abVal);
    bool PickObject(bhkPickData& arPickData);
    unsigned char pad_0000[0x60];
    hknpBSWorld* spWorldNP;
};
namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int aKey);
NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
bool IsRaycastResultBackfaceHit(const hknpRayCastQueryResult& arResult, const bhkWorld& arWorld);
}

// ---- game types ----
class BGSTextureSet;
class NiNode;
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};
struct LOADED_REF_DATA {
    unsigned char pad_0000[0x20];
    unsigned short iFlags;
    short iUnderwaterCount;
    bool GetFlag(unsigned short aiFlag) const { return (iFlags & aiFlag) != 0; }
};
// Get3D and Is3rdPersonVisible occupy reference slots 140 and 142.
class TESObjectREFRVirtuals : public TESObjectREFR {
public:
    virtual void ReferenceVirtual74();
    virtual void ReferenceVirtual75();
    virtual void ReferenceVirtual76();
    virtual void ReferenceVirtual77();
    virtual void ReferenceVirtual78();
    virtual void ReferenceVirtual79();
    virtual void ReferenceVirtual80();
    virtual void ReferenceVirtual81();
    virtual void ReferenceVirtual82();
    virtual void ReferenceVirtual83();
    virtual void ReferenceVirtual84();
    virtual void ReferenceVirtual85();
    virtual void ReferenceVirtual86();
    virtual void ReferenceVirtual87();
    virtual void ReferenceVirtual88();
    virtual void ReferenceVirtual89();
    virtual void ReferenceVirtual90();
    virtual void ReferenceVirtual91();
    virtual void ReferenceVirtual92();
    virtual void ReferenceVirtual93();
    virtual void ReferenceVirtual94();
    virtual void ReferenceVirtual95();
    virtual void ReferenceVirtual96();
    virtual void ReferenceVirtual97();
    virtual void ReferenceVirtual98();
    virtual void ReferenceVirtual99();
    virtual void ReferenceVirtual100();
    virtual void ReferenceVirtual101();
    virtual void ReferenceVirtual102();
    virtual void ReferenceVirtual103();
    virtual void ReferenceVirtual104();
    virtual void ReferenceVirtual105();
    virtual void ReferenceVirtual106();
    virtual void ReferenceVirtual107();
    virtual void ReferenceVirtual108();
    virtual void ReferenceVirtual109();
    virtual void ReferenceVirtual110();
    virtual void ReferenceVirtual111();
    virtual void ReferenceVirtual112();
    virtual void ReferenceVirtual113();
    virtual void ReferenceVirtual114();
    virtual void ReferenceVirtual115();
    virtual void ReferenceVirtual116();
    virtual void ReferenceVirtual117();
    virtual void ReferenceVirtual118();
    virtual void ReferenceVirtual119();
    virtual void ReferenceVirtual120();
    virtual void ReferenceVirtual121();
    virtual void ReferenceVirtual122();
    virtual void ReferenceVirtual123();
    virtual void ReferenceVirtual124();
    virtual void ReferenceVirtual125();
    virtual void ReferenceVirtual126();
    virtual void ReferenceVirtual127();
    virtual void ReferenceVirtual128();
    virtual void ReferenceVirtual129();
    virtual void ReferenceVirtual130();
    virtual void ReferenceVirtual131();
    virtual void ReferenceVirtual132();
    virtual void ReferenceVirtual133();
    virtual void ReferenceVirtual134();
    virtual void ReferenceVirtual135();
    virtual void ReferenceVirtual136();
    virtual void ReferenceVirtual137();
    virtual void ReferenceVirtual138();
    virtual void ReferenceVirtual139();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
};
inline NiAVObject* Get3D(const TESObjectREFR* apRef) { return static_cast<const TESObjectREFRVirtuals*>(apRef)->Get3D(); }

// Value-returning test of the loaded-data flag (the listing materializes the flag in al before the branch).
inline bool HasLoadedDataFlag(const TESObjectREFR* apRef) { return apRef->pLoadedData ? apRef->pLoadedData->GetFlag(1) : false; }
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player reference
extern TESObjectREFR* pPlayer_2;   // PlayerCharacter singleton
extern const AlignedPoint NiTransform_PlayerAdjust;  // first-person offset added to the node position

class TESModel {
public:
    virtual void ModelVirtual0();
    virtual void ModelVirtual1();
    virtual void ModelVirtual2();
    virtual void ModelVirtual3();
    virtual void ModelVirtual4();
    virtual void ModelVirtual5();
    virtual void ModelVirtual6();
    virtual const char* GetModel() const;
    unsigned char pad_0008[0x28];
};
class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);
};
// The listing reads the color one byte at a time; the member is one 32-bit iColor, so the bytes are read through it.
inline unsigned char ColorByte(const unsigned int& arColor, int aiChannel) { return reinterpret_cast<const unsigned char*>(&arColor)[aiChannel]; }
class BGSExplosion;
class BGSHazard;
class BGSImpactData : public TESForm, public TESModel {
public:
    enum ORIENTATION {};
    struct IMPACT_DATA_DATA {
        float fEffectDuration;
        ORIENTATION eOrient;
        float fAngleThreshold;
        float fPlacementRadius;
        int eSoundLevel;
        unsigned char cFlags;
        unsigned char cResultOverride;
    };
    static void CalculateOrientationVector(ORIENTATION aeOrientation, const NiPoint3A& arProjectileMovement,
                                           const NiPoint3A& arSurfaceNormal, bool abBackface, NiPoint3A& arOrientationVec);
    IMPACT_DATA_DATA Data;                // 0x50
    BGSTextureSet* pDecalTextureSet;      // 0x68
    BGSTextureSet* pDecalTextureSet2;     // 0x70
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
    BGSExplosion* pExplosion;
    BGSHazard* pHazard;
    DecalData DData;                      // 0x98
    float MaxFootstepParticleDist;
};
class BGSImpactDataSet {
public:
    BGSImpactData* GetImpactData(const BGSMaterialType* apType);
};
// Actor::GetCharController passes the actor in the first argument register.
extern bhkCharacterController* Actor_GetCharController(const Actor* self);
class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph, bool abDefer);
    static void GetRotationZToVectorTranspose(const NiPoint3A& apVector, NiMatrix3& arResult);
};
namespace BSRandom {
float FloatTwoPi();
float Float(float aMin, float aMax);
unsigned int UnsignedInt(unsigned int aMin, unsigned int aMax);
}
class BSTempEffectParticle {
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const char* apParticleFilename, const NiPoint3& aVector,
                                       const NiPoint3& aPosition, float afScale, unsigned int aiFlags, NiAVObject* apFollowObject);
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const TESModel& arModel, const NiPoint3& aVector,
                                       const NiPoint3& aPosition) {
        return Spawn(apCell, afLifetime, arModel.GetModel(), aVector, aPosition, 1.0f, 7, 0);
    }
};
// TESObjectREFR::FindReferenceFor3D takes only the hit object.
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apAVObjectIn);
class TES {
public:
    TESObjectCELL* GetCellForPoint(NiPoint3 aLocation);
};
extern TES* tes_2;

// The three NiPoint3A members are typed AlignedPoint because the listing stores them with movaps.
class DECAL_CREATION_DATA {
public:
    DECAL_CREATION_DATA();
    NiMatrix3 kProjection;
    AlignedPoint pOrigin;
    AlignedPoint pDirection;
    AlignedPoint pSurfaceNormal;
    unsigned int hObjRefr;
    NiPointer<NiAVObject> spAVObj;
    NiNode* pClone;
    BGSTextureSet* pTexSet;
    BGSTextureSet* pTexSet2;
    int iIndex;
    float fDecalWidth;
    float fDecalHeight;
    float fDecalDepth;
    TESObjectCELL* pParentCell;
    float fParallaxOcclusionScale;
    NiNode* pSkinnedDecalNode;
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
    static bool IsValidDecalImpact(TESObjectREFR* apCollidee);
    void AddDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd, BGSDecalGroup* apDecalGroup);
};
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

class BGSImpactManager {
public:
    struct SoundHandlePool;
    struct ImpactSoundData {
        const BGSImpactData& rImpactData;
        const NiPoint3& rLocation;
        NiAVObject* pObjectToFollow;
        BSSoundHandle* pSoundHandle1;
        BSSoundHandle* pSoundHandle2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bLowPriority;
        SoundHandlePool* pPool;
    };
    struct ImpactSoundDebugData {};
    bool PlayImpactEffect(TESObjectREFR* apRefObject, BGSImpactDataSet* apImpactDataSet, const BSFixedString& arNodeString,
                          const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    bool PlayImpactDataSounds(ImpactSoundData& arSD, const ImpactSoundDebugData& arDD);
};
extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;

// src: PC_PDB_2019 0x140d1a280
bool BGSImpactManager::PlayImpactEffect(TESObjectREFR* apRefObject, BGSImpactDataSet* apImpactDataSet, const BSFixedString& arNodeString,
                                        const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation,
                                        bool abUseNodeLocalRotation)
{
    bool bResult = false;
    // The pick locals use aligned SIMD copies of NiPoint3A.
    AlignedPoint pickDir(aPickDir);
    if (apRefObject && apRefObject->pParentCell && apRefObject->pParentCell->GetHavokWorld() && apImpactDataSet) {
        NiMatrix3 pickRotation;
        AlignedPoint pickOrigin(apRefObject->data.Location);
        AlignedPoint angle(apRefObject->data.Angle);
        pickRotation.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
        if (arNodeString.QLength() != 0) {
            NiAVObject* pNode = BSUtilities::GetObjectByName(Get3D(apRefObject), arNodeString, true, true);
            if (pNode) {
                pickOrigin = pNode->m_kWorld.m_Translate;
                if (apRefObject == TESObjectREFR_pPlayerRefr && !static_cast<TESObjectREFRVirtuals*>(pPlayer_2)->Is3rdPersonVisible())
                    pickOrigin += NiTransform_PlayerAdjust;
                if (abApplyNodeRotation) {
                    if (abUseNodeLocalRotation)
                        CopyRotation(pickRotation, pNode->m_kLocal.m_Rotate);
                    else
                        CopyRotation(pickRotation, pNode->m_kWorld.m_Rotate);
                }
            }
        }
        if (abApplyNodeRotation)
            pickDir = aPickDir * pickRotation;
        bool bPickCountOverride = bhkWorld::GetPickCountOverride();
        pickDir.Unitize();
        AlignedPoint pickRay = pickDir * afPickLength;
        pickOrigin -= pickDir * 5.0f;
        bhkWorld::SetPickCountOverride(true);
        bhkPickData pd;
        pd.SetRay(pickOrigin, pickDir, afPickLength);
        Actor* pActor = apRefObject->cFormType == 0x41 ? static_cast<Actor*>(apRefObject) : 0;
        if (HasLoadedDataFlag(apRefObject)) {
            if (pActor) {
                if (Actor_GetCharController(pActor))
                    pd.SetSystemGroup(Actor_GetCharController(pActor)->GetCollisionFilterInfo().GetSystemGroup());
            } else {
                NiPointer<NiAVObject> sp3D(Get3D(apRefObject));
                if (sp3D) {
                    bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(sp3D);
                    if (pCollisionObject)
                        pd.SetSystemGroup(pCollisionObject->GetCollisionFilterInfo().GetSystemGroup());
                }
            }
        } else {
            pd.SetSystemGroup(0);
        }
        pd.CustomCollideLayers = 0x320022f16ui64;
        if (apRefObject->pParentCell->GetHavokWorld()->PickObject(pd)) {
            AlignedPoint contactPoint = pickRay * pd.GetHitFraction() + pickOrigin;
            bool bGroupOne = reinterpret_cast<const unsigned short*>(&pd.npResult.m_hitBodyInfo.m_shapeCollisionFilterInfo)[1] == 1;
            unsigned int uiShapeKey = pd.npResult.m_hitBodyInfo.m_shapeKey;
            AlignedPoint contactNormal(pd.npResult.m_normal.m_quad);
            const hknpBSWorld* pWorld = apRefObject->pParentCell->GetHavokWorld()->spWorldNP;
            unsigned int uiMaterialID = bhkUtilFunctions::GetMaterialForShape(pWorld->getBody(pd.npResult.m_hitBodyInfo.m_bodyId).m_shape, uiShapeKey);
            NiAVObject* pHitObject = bhkUtilFunctions::GetAVObjectFromBodyID(*pWorld, pd.npResult.m_hitBodyInfo.m_bodyId);
            BSTriShape* pTriShape = pHitObject ? pHitObject->IsTriShape() : 0;
            bool bSkinned = pTriShape && pTriShape->spSkin;
            BGSMaterialType* pMaterial;
            BGSImpactData* pImpactData;
            if (uiMaterialID != 0 && (pMaterial = BGSMaterialType::GetMaterialFromID(uiMaterialID)) != 0 &&
                (pImpactData = apImpactDataSet->GetImpactData(pMaterial)) != 0) {
                AlignedPoint effectVec;
                bool bBackface = bhkUtilFunctions::IsRaycastResultBackfaceHit(pd.npResult, *apRefObject->pParentCell->GetHavokWorld());
                BGSImpactData::CalculateOrientationVector(pImpactData->Data.eOrient, pickDir, contactNormal, bBackface, effectVec);
                BSTempEffectParticle::Spawn(apRefObject->pParentCell, pImpactData->Data.fEffectDuration, *pImpactData, effectVec, contactPoint);
                ImpactSoundData soundData = { *pImpactData, contactPoint, 0, 0, 0, true, true, false, 0 };
                ImpactSoundDebugData debugData;
                BSTSingletonSDMBase_pinstanceS_BGSImpactManager->PlayImpactDataSounds(soundData, debugData);
                bResult = true;
                BGSTextureSet* pDecalTextureSet = pImpactData->pDecalTextureSet;
                if (pDecalTextureSet) {
                    NiPointer<TESObjectREFR> spCollidee(TESObjectREFR_FindReferenceFor3D(pHitObject));
                    if (bGroupOne || (spCollidee && BGSDecalManager::IsValidDecalImpact(spCollidee))) {
                        TESObjectCELL* pCell = 0;
                        if (!spCollidee)
                            pCell = tes_2->GetCellForPoint(contactPoint);
                        NiMatrix3 decalRot;
                        BSUtilities::GetRotationZToVectorTranspose(-contactNormal, decalRot);
                        NiMatrix3 randomZRot;
                        MakeZRotation(randomZRot, -BSRandom::FloatTwoPi());
                        DECAL_CREATION_DATA decalData;
                        decalData.pOrigin = contactPoint;
                        decalData.pDirection = contactNormal;
                        decalData.pParentCell = pCell;
                        decalData.fDecalWidth = BSRandom::Float(pImpactData->DData.Data.fDecalMinWidth, pImpactData->DData.Data.fDecalMaxWidth);
                        decalData.fDecalHeight = BSRandom::Float(pImpactData->DData.Data.fDecalMinHeight, pImpactData->DData.Data.fDecalMaxHeight);
                        decalData.fDecalDepth = pImpactData->DData.Data.fDepth;
                        decalData.spAVObj = bSkinned ? pHitObject : 0;
                        decalData.pTexSet = pDecalTextureSet;
                        decalData.pTexSet2 = pImpactData->pDecalTextureSet2;
                        CopyRotation(decalData.kProjection, Multiply(randomZRot, decalRot));
                        if (pImpactData->DData.Data.cFlags & 8)
                            decalData.cSubTex = 0xff;
                        else
                            decalData.cSubTex = static_cast<unsigned char>(BSRandom::UnsignedInt(0, 4));
                        decalData.fParallaxOcclusionScale = pImpactData->DData.Data.fParallaxScale;
                        decalData.fDecalEpsilon = pImpactData->Data.fAngleThreshold;
                        decalData.bAlphaBlending = ((pImpactData->DData.Data.cFlags >> 1) & 1) != 0;
                        decalData.fSpecular = pImpactData->DData.Data.fShininess;
                        decalData.bAlphaTesting = ((pImpactData->DData.Data.cFlags >> 2) & 1) != 0;
                        decalData.bMultiplicativeBlending = ((pImpactData->DData.Data.cFlags >> 4) & 1) != 0;
                        decalData.bParallaxOcclusionShadows = (pImpactData->DData.Data.cFlags & 1) != 0;
                        decalData.ucParallaxOcclusionMaxPasses = pImpactData->DData.Data.cParallaxPasses;
                        decalData.fVertexColor = NiColor(ColorByte(pImpactData->DData.Data.iColor, 0) * 0.0039215689f, ColorByte(pImpactData->DData.Data.iColor, 1) * 0.0039215689f,
                                                         ColorByte(pImpactData->DData.Data.iColor, 2) * 0.0039215689f);
                        BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(decalData, true, 0);
                    }
                }
            }
        }
        bhkWorld::SetPickCountOverride(bPickCountOverride);
    }
    return bResult;
}
