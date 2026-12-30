#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "Actor.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "shared/hknpQueryFilterData.h"
#include "AIProcess.h"
#include "shared/BGSEquipIndex.h"

class hknpCollisionFilter;
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
struct hknpCollisionResult {
    struct BodyInfo {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void addHit(const hknpCollisionResult &);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
    virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
  public:
    void addHit(const hknpCollisionResult &);
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline ~hknpAllHitsCollector() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

class hknpBSWorld : public hkReferencedObject {};

class CFilter;
class bhkPickData {
  public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    __forceinline ~bhkPickData() {}
    bhkPickData(CFilter aiFilter, const NiPoint3A &arFrom, const NiPoint3A &arTo);
    void SetCollector(hknpCollisionQueryCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 0;
    }
};

class CFilter {
  public:
    CFilter(unsigned info) : uiFilter(info) {}
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned uiFilter;
};

extern const __m128 vBS2HkScaleSC_Actor;
extern const __m128 DirectX_g_XMMask3;

static inline hkVector4f ToHavok(const NiPoint3A &p) {
    hkVector4f result;
    result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&p.x), vBS2HkScaleSC_Actor), DirectX_g_XMMask3);
    return result;
}
static inline void SetEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end) {
    hkVector4f delta, dir, inv;
    delta.setSub(end, start);
    dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dir.zeroIfTrue(dir.equalZero());
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray.m_direction = dir;
    ray.m_invDirection = inv;
    ray.m_origin = start;
}

__forceinline bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3A &arFrom, const NiPoint3A &arTo)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true), AllowFailedPicks(true),
      bPickFailed(false) {
    npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
    SetEndPoints(npCastQuery.m_ray, ToHavok(arFrom), ToHavok(arTo));
}

// Returning by value puts the destination first, as in the constructor call.
// @f4-second-body 0x140de2bc0
bhkPickData bhkPickData_ctor_NiPoint3A(CFilter aiFilter, const NiPoint3A &arFrom, const NiPoint3A &arTo) {
    return bhkPickData(aiFilter, arFrom, arTo);
}
class bhkNPCollisionObject {
  public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkWorld;
class TESObjectCELL {
  public:
    bhkWorld *GetbhkWorld() const;
};
class bhkWorld {
  public:
    bool PickObject(bhkPickData &);
};

class VATS;
class NiAVObject {
  public:
    char avData[0x70];
    NiTransform world;
    const NiPoint3 &GetWorldTranslate() const { return world.m_Translate; }
};
class VATSCommand {
  public:
    NiAVObject *GetAimAtObject() const { return spAimAtObj; }
    char commandData[16];
    NiAVObject *spAimAtObj;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
extern __declspec(align(16)) const NiPoint3A NiTransform_PlayerAdjust;
extern const __m128 vHk2BSScaleSC_Actor;
struct ReferenceVTable {
    void *baseMethods[0x3d8 / 8];
    // The virtual call takes the result buffer second and returns its address.
    NiPoint3 *(*GetLookingAtLocation)(const TESObjectREFR *, NiPoint3 *);
    void *locationMethods[(0x460 - 0x3e0) / 8];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *modelMethod;
    bool (*Is3rdPersonVisible)(const TESObjectREFR *);
};
// The three calls dispatch through the primary reference table.
static inline const ReferenceVTable &Methods(const TESObjectREFR *ref) {
    return **reinterpret_cast<const ReferenceVTable *const *>(ref);
}
static inline TESObjectCELL *GetParentCell(const TESObjectREFR *ref) { return ref->pParentCell; }
class bhkCharacterController : public bhkNPCollisionObject {};
// The command output is one pointer slot, released on both exit paths.
extern bool VATS_GetConditionFunctionAction(VATS *self, VATSCommand **aspCommand);
extern class NiAVObject *Actor_GetFireNode(Actor const *self, class BGSEquipIndex aEquipIndex);
extern class bhkNPCollisionObject *bhkNPCollisionObject_GetbhkNPCollisionObject(class NiAVObject *apObj);
extern bool bhkNPCollisionObject_GetAabb(bhkNPCollisionObject const *self, class hkAabb &arAabbOut);
extern bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern class NiAVObject *bhkPickData_GetNiAVObject_hknpRayCastQueryResult(bhkPickData const *self, struct hknpRayCastQueryResult const &arResult);
extern class TESObjectREFR *TESObjectREFR_FindReferenceFor3D(class NiAVObject *apAVObjectIn);
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(class VATSCommand *apPtr);

// Actor passes its address first and the target second. Its declaration lacks this member.
// src: PC_PDB_2019 0x140da8330
bool GetVATSTargetLimbVisible(Actor *self, TESObjectREFR *apTarget) {
    if (!apTarget || !Methods(apTarget).Get3D(apTarget))
        return false;
    bool visible = false;
    VATSCommand *spvatsCommand = 0;

    if (VATS_GetConditionFunctionAction(BSTSingletonSDMBase_pinstanceS_VATS, &spvatsCommand)) {
        NiAVObject *aim = spvatsCommand->GetAimAtObject();
        if (aim) {
            __declspec(align(16)) NiPoint3A fromPos, toPos;
            NiAVObject *fire = Actor_GetFireNode(self, BGSEquipIndex_DEFAULT);
            if (fire) {
                fromPos = fire->GetWorldTranslate();
                if (self == TESObjectREFR_pPlayerRefr && !Methods(pPlayer_2).Is3rdPersonVisible(pPlayer_2))
                    _mm_store_ps(&fromPos.x, _mm_add_ps(_mm_load_ps(&NiTransform_PlayerAdjust.x), _mm_load_ps(&fromPos.x)));
            } else {
                NiPoint3 lookingAt;
                fromPos = *Methods(self).GetLookingAtLocation(self, &lookingAt);
            }

            toPos = aim->GetWorldTranslate();
            bhkNPCollisionObject *collision = bhkNPCollisionObject_GetbhkNPCollisionObject(spvatsCommand->GetAimAtObject());
            if (collision) {
                hkAabb hkbound;
                bhkNPCollisionObject_GetAabb(collision, hkbound);
                __m128 center = _mm_mul_ps(_mm_add_ps(hkbound.m_max.m_quad, hkbound.m_min.m_quad),
                                           g_vectorfConstants[HK_QUADREAL_INV_2]);
                toPos = _mm_mul_ps(center, vHk2BSScaleSC_Actor);
            }

            bhkNPCollisionObject *controller = self->pCurrentProcess ? AIProcess_GetCharController(self->pCurrentProcess) : 0;
            unsigned group = (controller ? controller->GetCollisionFilterInfo() : CFilter()).GetSystemGroup();
            bhkPickData pd = bhkPickData_ctor_NiPoint3A(CFilter((group << 16) | 39), fromPos, toPos);
            hknpAllHitsCollector collector;
            pd.SetCollector(&collector);
            GetParentCell(pPlayer_2)->GetbhkWorld()->PickObject(pd);
            NiAVObject *hit =
                collector.m_hits.getSize()
                    ? bhkPickData_GetNiAVObject_hknpRayCastQueryResult(&pd, static_cast<const hknpRayCastQueryResult &>(collector.m_hits[0]))
                    : 0;
            visible = !hit || apTarget == TESObjectREFR_FindReferenceFor3D(hit);
        }
    }
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spvatsCommand);
    return visible;
}
