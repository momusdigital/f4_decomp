#include "f4_common.h"
#include "hkcdRay.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#define NDEBUG
#include <DirectXMath.h>
#include "shared/HandleManager.h"
#include "NiPointer.h"

class bhkWorld;
class BGSProjectile;

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};


class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    unsigned int uiFilter;
};


template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

struct BGSProjectileData
{
    unsigned int uiFlags;    // 0xc0
    unsigned int pad_0c4[2];
    float fConeSpread;       // 0xcc
};

class BGSProjectile
{
public:
    unsigned char pad_000[0xc0];
    BGSProjectileData data;
    bool GetFollowsShooter() const { return ((data.uiFlags >> 12) & 1) != 0; }
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() { m_materialId = 0xffff; m_collisionFilterInfo = 0; m_userData = 0; }
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

class hknpCollisionFilter;
struct hknpCollisionQuery
{
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() { m_flags = 0; }
    hkcdRay m_ray;
    unsigned int m_flags;
    hkVector4f m_end;
};

class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpRayCastQuery& arQuery, unsigned char aucFlags);
    ~bhkCollisionQueryRequest() { if (pOwner) pOwner->removeReference(); }
    unsigned char pad_000[0x38];
    hkReferencedObject* pOwner;
    unsigned char pad_040[0x10];
};

struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle() : uiID((unsigned __int64)-1) {}
    unsigned __int64 uiID;
};

namespace bhkCollisionQuery
{
    bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& arRequest);
}

extern __m128 vBS2HkScaleSC_BeamProjectile;
extern unsigned char cBeamMaxRaycastResults_uValue_str;

class Projectile : public TESObjectREFR
{
public:
    BGSProjectile* GetProjectileBase() const;
protected:
    virtual bool RunTargetPick();
    void ComputeCastInfo(const bhkWorld& arWorld, NiPoint3A& arOrigin, NiPoint3A& arCastLength, CFilter& arFilter) const;
public:
    unsigned char pad_110[0x20];
    NiTransform kFollowOffset; // 0x130
    unsigned char pad_170[0x38];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
    unsigned char pad_1ac[0x74];
    float fConeSpread;         // 0x220
    unsigned char pad_224[0x30];
    float fElapsed;            // 0x254
    unsigned char pad_258[0x118];
};

class BeamProjectile : public Projectile
{
protected:
    virtual bool RunTargetPick();
public:
    bhkCollisionQueryResultHandle hCastResult;   // 0x370
};

__forceinline hkVector4f ToHavok(const NiPoint3A& arPoint)
{
    hkVector4f kResult;
    kResult.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&arPoint.x), vBS2HkScaleSC_BeamProjectile), DirectX::g_XMMask3);
    return kResult;
}

extern const __m128 xmm_7f7fffee7f7fffee7f7fffee7f7fffee;

__forceinline void SetReciprocalMax(hkVector4f& self, hkVector4fParameter a)
{
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(a.m_quad, _mm_setzero_ps());
    hkVector4f aNonZero = a;
    hkQuadFloat32 e; e = hkMath::quadReciprocal(aNonZero.m_quad);
    hkQuadFloat32 huge = xmm_7f7fffee7f7fffee7f7fffee7f7fffee;
    const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad),31),31);
    huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
    self.m_quad = _mm_or_ps( _mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e) );
}

// src: PC_PDB_2019 0x140fa5280
bool BeamProjectile::RunTargetPick()
{
    TESObjectCELL* pCell = pParentCell;
    if (pCell) {
        bhkWorld* pWorld = pCell->GetHavokWorld();
        if (pWorld && hCastResult.uiID == (unsigned __int64)-1) {

            if (GetProjectileBase()->GetFollowsShooter()) {
                fConeSpread = GetProjectileBase()->data.fConeSpread;
                fElapsed = 0;
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooterCopy = hShooter;
                NiPointer<TESObjectREFR> spshooter;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hShooterCopy, spshooter);
                if (spshooter) {
                    NiMatrix3& rRot0 = kFollowOffset.m_Rotate;
                    rRot0.FromEulerAnglesZXY(spshooter->data.Angle.z, spshooter->data.Angle.x, 0.0f);
                    __m128 vRow0 = _mm_load_ps(rRot0.m_pEntry[0].m_pt);
                    __m128 vRow1 = _mm_load_ps(rRot0.m_pEntry[1].m_pt);
                    __m128 vRow2 = _mm_load_ps(rRot0.m_pEntry[2].m_pt);
                    __m128 vRow3 = DirectX::g_XMIdentityR3;
                    __m128 vTemp1 = _mm_shuffle_ps(vRow0, vRow1, _MM_SHUFFLE(1, 0, 1, 0));
                    __m128 vTemp3 = _mm_shuffle_ps(vRow0, vRow1, _MM_SHUFFLE(3, 2, 3, 2));
                    __m128 vTemp2 = _mm_shuffle_ps(vRow2, vRow3, _MM_SHUFFLE(1, 0, 1, 0));
                    __m128 vTemp4 = _mm_shuffle_ps(vRow2, vRow3, _MM_SHUFFLE(3, 2, 3, 2));
                    _mm_store_ps(rRot0.m_pEntry[0].m_pt, _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0)));
                    _mm_store_ps(rRot0.m_pEntry[1].m_pt, _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1)));
                    _mm_store_ps(rRot0.m_pEntry[2].m_pt, _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0)));
                    kFollowOffset.m_Translate.x = spshooter->data.Location.x;
                    kFollowOffset.m_Translate.y = spshooter->data.Location.y;
                    kFollowOffset.m_Translate.z = spshooter->data.Location.z;
                }
            }

            CFilter filter;
            __declspec(align(16)) NiPoint3A origin;
            __declspec(align(16)) NiPoint3A castLength;
            ComputeCastInfo(*pWorld, origin, castLength, filter);

            hknpRayCastQuery rayQuery;
            rayQuery.m_filterData.m_collisionFilterInfo = filter.uiFilter;
            hkVector4f kStart = ToHavok(origin);
            rayQuery.m_end.m_quad = _mm_add_ps(_mm_load_ps(&castLength.x), _mm_load_ps(&origin.x));
            hkVector4f kEnd = ToHavok(reinterpret_cast<NiPoint3A&>(rayQuery.m_end));
            hkVector4f kDir;
            kDir.setSub(kEnd, kStart);
            hkVector4f kD;
            kD.setXYZ_W(kDir, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            kD.zeroIfTrue(kD.equalZero());
            hkVector4f kInv;
            kInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(kD);
            rayQuery.m_ray.m_origin = kStart;
            kInv.setInt24W(kD.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
            rayQuery.m_ray.m_direction = kD;
            rayQuery.m_ray.m_invDirection = kInv;

            bhkCollisionQueryRequest req(rayQuery, cBeamMaxRaycastResults_uValue_str);
            hCastResult = bhkCollisionQuery::RequestQuery(req);
        }
    }
    return false;
}
